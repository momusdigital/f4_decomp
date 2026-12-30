#include "f4_common.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include <new>
#include "types/ScrapHeap.h"
#include "BSTArray_inst.h"
#include "BSNonReentrantSpinLock.h"



template<class TElement> class BSTArray<TElement, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    TElement& operator[](uint32_t auiIndex) { return static_cast<TElement*>(QBuffer())[auiIndex]; }
    const TElement& operator[](uint32_t auiIndex) const { return static_cast<TElement*>(data)[auiIndex]; }
    uint32_t GetSize() const { return size; }
};

template<class TElement> class BSScrapArray : public BSTArray<TElement, BSScrapArrayAllocator>
{
};

namespace BSGraphics {
    struct ResourceCacheAllocator {};
    class Buffer;

    class VertexBuffer {
    public:
        uint64_t unk00;
        void* pData;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint32_t unk30;
        uint32_t uiSize;
    };

    class IndexBuffer {
    public:
        uint64_t unk00;
        void* pData;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint32_t unk30;
        uint32_t uiSize;
    };

    class TriShape {
    public:
        TriShape() : uiVertexDesc(0), pVB(0), pIB(0), uiRefCount(0) {}
        uint64_t uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        uint32_t uiRefCount;
    };
}


namespace BSSmallBlockAllocatorUtil {
    template <unsigned int N, class A, class L>
    class TLockingUserPool {
    public:
        void* Allocate();
    };
}

class BSD3DResourceCreator {
public:
    struct BufferCreationRequest {
        uint64_t unk00;
        uint32_t eType;
        uint32_t uiSize;
        uint8_t ucFlag;
    };
    BSGraphics::Buffer* AddBufferToCreate(const BufferCreationRequest& request, const void* data);
};

extern BSSmallBlockAllocatorUtil::TLockingUserPool<32, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>* BSGraphics_TriShapeCache_pAlloc;
extern __declspec(thread) uint8_t BSD3DResourceCreator_bCreateBypassHeap;

namespace BSGraphics {
    class Renderer {
    public:
        bool bSkipNextPresent;
        void* ResetRenderTargets;
        uint64_t unk10;
        BSD3DResourceCreator* pResourceCreator;
        VertexBuffer* CreateVertexBuffer(uint32_t& size, void* data, uint32_t stride, uint64_t desc);
        TriShape* CreateTriShape(const BSScrapArray<TriShape*>& apTriShapes);
    };
}

// Q14: same-unit body of CreateVertexBuffer (main path: positions split into 12-byte records, the rest uploaded as
// one buffer); the caller keeps its size total in a register through the sizing loop only when this body is visible
BSGraphics::VertexBuffer* BSGraphics::Renderer::CreateVertexBuffer(uint32_t& ruiSize, void* apData, uint32_t auiStride, uint64_t)
{
    uint32_t uiNumVerts = ruiSize / auiStride;
    uint32_t uiPositionSize = uiNumVerts * 12;
    uint32_t uiOtherStride = auiStride - 8;
    uint32_t uiOtherSize = uiOtherStride * uiNumVerts;
    uint8_t* pPositions = (uint8_t*)MemoryManager::Instance().GetThreadScrapHeap()->Allocate(uiPositionSize, 8);
    uint8_t* pOther = (uint8_t*)MemoryManager::Instance().GetThreadScrapHeap()->Allocate(uiOtherSize * 2, 8);
    uint8_t* pSrc = (uint8_t*)apData;
    uint8_t* pPosDest = pPositions;
    uint8_t* pOtherDest = pOther;
    for (uint32_t i = 0; i < uiNumVerts; ++i) {
        memcpy_s(pPosDest, 8, pSrc, 8);
        pPosDest[8] = 0;
        pSrc += 8;
        pPosDest += 12;
        memcpy_s(pOtherDest, uiOtherStride, pSrc, uiOtherStride);
        pSrc += uiOtherStride;
        pOtherDest += uiOtherStride;
    }
    BSD3DResourceCreator::BufferCreationRequest kRequest;
    kRequest.eType = 0;
    kRequest.uiSize = uiOtherSize;
    kRequest.ucFlag = BSD3DResourceCreator_bCreateBypassHeap;
    VertexBuffer* pBuffer = (VertexBuffer*)pResourceCreator->AddBufferToCreate(kRequest, pOther);
    ruiSize = uiPositionSize;
    memcpy_s(apData, uiPositionSize, pPositions, uiPositionSize);
    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pOther);
    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pPositions);
    return pBuffer;
}

// src: PC_PDB_2019 0x141d0f850
BSGraphics::TriShape* BSGraphics::Renderer::CreateTriShape(const BSScrapArray<TriShape*>& apTriShapes)
{
    uint32_t uiCount = apTriShapes.GetSize();
    if (uiCount == 0)
        return 0;
    if (uiCount == 1) {
        ++apTriShapes[0]->uiRefCount;
        return apTriShapes[0];
    }

    const uint64_t uiColorFlags = 0x802000000000000ull;
    bool bAddColors = false;
    for (uint32_t i = 0; i < uiCount && !bAddColors; ++i) {
        if (apTriShapes[i]->uiVertexDesc & uiColorFlags)
            bAddColors = true;
    }

    uint32_t uitotalVBSize = 0;
    uint32_t uiTotalIBSize = 0;
    for (uint32_t i = 0; i < uiCount; ++i) {
        TriShape* pShape = apTriShapes[i];
        uint64_t uiDesc = pShape->uiVertexDesc;
        uint32_t uiStride = (uint32_t)((uiDesc << 2) & 0x3c);
        bool bPad = bAddColors && !(uiDesc & uiColorFlags);
        VertexBuffer* pVB = pShape->pVB;
        IndexBuffer* pIB = pShape->pIB;
        uint32_t uiNumVerts = pVB->uiSize / uiStride;
        // Q14: the per-shape size as its own local, added after the index size, keeps the index-buffer load early
        uint32_t uiShapeSize = pVB->uiSize + uiNumVerts * sizeof(float) + (bPad ? uiNumVerts * sizeof(uint32_t) : 0);
        uiTotalIBSize += pIB->uiSize;
        uitotalVBSize += uiShapeSize;
    }

    // Q14: a copy of the total for the allocation and the copies; the total itself goes to CreateVertexBuffer by reference
    uint32_t uiVBSize = uitotalVBSize;
    uint8_t* pVertices = (uint8_t*)MemoryManager::Instance().GetThreadScrapHeap()->Allocate(uiVBSize, 8);
    uint8_t* pDest = pVertices;
    for (uint32_t i = 0; i < uiCount; ++i) {
        TriShape* pShape = apTriShapes[i];
        uint64_t uiDesc = pShape->uiVertexDesc;
        uint32_t uiStride = (uint32_t)((uiDesc << 2) & 0x3c);
        bool bPad = bAddColors && !(uiDesc & uiColorFlags);
        uint32_t uiNumVerts = pShape->pVB->uiSize / uiStride;
        uint8_t* pSrc = (uint8_t*)pShape->pVB->pData;
        for (uint32_t j = 0; j < uiNumVerts; ++j) {
            memcpy_s(pDest, uiVBSize, pSrc, uiStride);
            pDest += uiStride;
            pSrc += uiStride;
            if (bPad) {
                *(uint32_t*)pDest = 0xffffffff;
                pDest += 4;
            }
            *(float*)pDest = (float)i;
            pDest += 4;
        }
    }

    uint32_t uiBaseVertex = 0;
    uint32_t uiNumIndices = 0;
    uint32_t* pIndices = (uint32_t*)MemoryManager::Instance().GetThreadScrapHeap()->Allocate(uiTotalIBSize * 2, 8);
    uint32_t* pIndexDest = pIndices;
    for (uint32_t i = 0; i < uiCount; ++i) {
        TriShape* pShape = apTriShapes[i];
        uint32_t uiStride = (uint32_t)((pShape->uiVertexDesc << 2) & 0x3c);
        uint32_t uiShapeIndices = pShape->pIB->uiSize >> 1;
        uint16_t* pSrc = (uint16_t*)pShape->pIB->pData;
        for (uint32_t j = 0; j < uiShapeIndices; ++j)
            *pIndexDest++ = *pSrc++ + uiBaseVertex;
        uiNumIndices += uiShapeIndices;
        uiBaseVertex += pShape->pVB->uiSize / uiStride;
    }

    uint64_t uiDesc = apTriShapes[0]->uiVertexDesc;
    uint32_t uiStride = (uint32_t)((uiDesc << 2) & 0x3c);
    bool bPad = bAddColors && !(uiDesc & uiColorFlags);
    if (bPad)
        uiDesc = (uiDesc & ~0x0f000000ull) | (((uint64_t)uiStride | (1ull << 27)) << 22);
    // Q14: the colour size as a named value, added in both expressions, keeps the select in its own register
    uint32_t uiColorSize = bPad ? 4 : 0;
    uint64_t uiNewDesc = ((((uint64_t)(uiStride + uiColorSize + 4) | (1ull << 54)) >> 2) | ((uint64_t)(uiStride + uiColorSize) << 34)) | (uiDesc & 0xffffff0ffffffff0ull);
    uint32_t uiNewVertexSize = (uint32_t)((uiNewDesc << 2) & 0x3c);

    TriShape* pResult = new (BSGraphics_TriShapeCache_pAlloc->Allocate()) TriShape();
    pResult->pVB = CreateVertexBuffer(uitotalVBSize, pVertices, uiNewVertexSize, uiNewDesc);

    BSD3DResourceCreator::BufferCreationRequest kRequest;
    kRequest.eType = 1;
    kRequest.uiSize = uiNumIndices * 4;
    kRequest.ucFlag = BSD3DResourceCreator_bCreateBypassHeap;
    pResult->pIB = (IndexBuffer*)pResourceCreator->AddBufferToCreate(kRequest, pIndices);
    pResult->uiVertexDesc = uiNewDesc;
    pResult->uiRefCount = 1;

    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pIndices);
    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pVertices);
    return pResult;
}

