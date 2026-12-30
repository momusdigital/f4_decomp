// src: PC_PDB_2019 0x141d2b8b0 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and local names, layouts; PrepareSkinningData, ReleaseSkinningData and
// their parameters)
#include "f4_common.h"
#include "BSTArray.h"

// The game is a release build: its units were compiled with NDEBUG, so the SDK's inline asserts are not in its code.
#ifndef NDEBUG
#define NDEBUG
#endif

#include <string.h>
#include <DirectXMath.h>
#include <DirectXPackedVector.h>
#include "NiPoint3.h"
#include "NiTransform.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "types/ScrapHeap.h"

// Private stand-ins until include/ has the types.






namespace BSSkin
{
    // src: PDB 1.10.155 (members)
    class Instance
    {
    public:
        uint8_t unknown000[0x28];
        BSTArray<const NiTransform*, BSTArrayHeapAllocator> BoneTransA;  // 28
        uint8_t unknown040[0x60];
        void* pvBoneMatrices;                                           // A0
    };
}

class BSDynamicTriShape
{
public:
    void UnlockDynamicData();
    void UpdateDynamicPositions(NiPoint3* apPositions, bool abForce);
};

// BSDynamicTriShape::LockDynamicDataForRead (src: PDB 1.10.155)
const void* BSDynamicTriShape_LockDynamicDataForRead(BSDynamicTriShape* apShape);

// src: PDB 1.10.155 (members, GetVertexDesc; the destructor in slot 0, IsDynamicTriShape in slot 11); the other
// slots by their offset
class BSGeometry
{
public:
    virtual ~BSGeometry();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual void unknownVirtual018();
    virtual void unknownVirtual020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknownVirtual038();
    virtual void unknownVirtual040();
    virtual void unknownVirtual048();
    virtual void unknownVirtual050();
    virtual BSDynamicTriShape* IsDynamicTriShape();

    unsigned __int64 GetVertexDesc() const;

    uint8_t unknown008[0x68];
    NiTransform m_kWorld;                        // 070
    uint8_t unknown0AC[0x94];
    NiPointer<BSSkin::Instance> spSkinInstance;  // 140
    void* pRendererData;                         // 148
    unsigned __int64 uiVertexDesc;               // 150
    unsigned char ucType;                        // 158
};

// src: PDB 1.10.155 (members)
class BSTriShape : public BSGeometry
{
public:
    uint8_t unknown160[4];
    unsigned short VertexCount;  // 164
};


extern char MemoryManager_Instance_cbuffer[];        // the buffer the memory manager lives in (MemoryManager::Instance's cbuffer)
extern unsigned int MemoryManager_Instance_uiinitFence;  // its initialization state (MemoryManager::Instance's uiinitFence)

class MemoryManager
{
public:
    // src: PDB 1.10.155 (members)
    struct AutoScrapBuffer
    {
        AutoScrapBuffer(unsigned __int64 auiSize, unsigned __int64 auiAlignment);
        ~AutoScrapBuffer();
        void* QPtr() const { return pPtr; }

        void* pPtr;
    };

    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
};

namespace BSGraphics
{
    class TriShape;
    class DynamicTriShape;

    // src: PDB 1.10.155 (members)
    class TriShapeDataAccess
    {
    public:
        uint8_t unknown000[0x28];
        void* pData;  // 28
    };

    class Renderer
    {
    public:
        void ReleaseTriShapeDataAccess(TriShapeDataAccess* apAccess);
    };

    namespace Utility
    {
        // src: PDB 1.10.155 (members)
        struct SoftwareSkinningData
        {
            TriShape* ptrishape;                 // 00
            TriShapeDataAccess* ptridata;        // 08
            BSDynamicTriShape* pdtrishape;       // 10
            unsigned int uivertcount;            // 18
            unsigned char* pvertices;            // 20
            unsigned int uiposstream;            // 28
            const unsigned char* ppositions;     // 30
            unsigned int uibonecount;            // 38
            unsigned char* pbones;               // 40
            unsigned int uiskindataoffset;       // 48
            unsigned int uivertstride;           // 4C
            unsigned int uiposstride;            // 50
            DirectX::XMMATRIX* pbonetransf;      // 58
        };

        void CalculateBoneMatrices(const BSGeometry& arGeometry);
        void SkinVertex(__m128& arSkinned, const __m128& arPosition, unsigned char* apSkinData,
                        DirectX::XMMATRIX* apBoneTransforms, bool abSecond);
        void BakeSkinningToSkinnedGeometry(BSTriShape* apDestTriShape, BSTriShape* apSrcTriShape,
                                           unsigned char* apExtraSkinData);
    }
}

// BSGraphics::Renderer::GetTriShapeDataAccess (src: PDB 1.10.155)
BSGraphics::TriShapeDataAccess* BSGraphics_Renderer_GetTriShapeDataAccess_TriShape(BSGraphics::Renderer* apRenderer, BSGraphics::TriShape* apShape,
                                              bool abFlag);
// BSGraphics::Renderer::GetDynamicTriShapeStaticDataAccess (src: PDB 1.10.155)
BSGraphics::TriShapeDataAccess* BSGraphics_Renderer_GetDynamicTriShapeStaticDataAccess(BSGraphics::Renderer* apRenderer,
                                              BSGraphics::DynamicTriShape* apShape, bool abFlag);

extern BSGraphics::Renderer BSGraphics_gRenderer;  // BSGraphics::gRenderer (src: PDB 1.10.155)
extern const DirectX::XMVECTORF32 xmm_3f800000000000000000000000000000;  // the vector (0, 0, 0, 1)

namespace BSGraphics
{
    namespace Utility
    {
        // Fills in what skinning the shape's vertices needs: the renderer's access to its vertex data, the vertex
        // stride and where the skinning data sits in a vertex, where the positions are (the dynamic shape's own
        // stream when the vertex data holds none), and the shape's bone matrices with its world position taken out,
        // in scrap memory.
        // Defined here beside the function below, as in the original unit (its own copy is at 0x141d2dd50); the
        // compiler keeps it out of line there, as in the game.
        void PrepareSkinningData(BSTriShape* apTriShape, SoftwareSkinningData* apSkinningData)
        {
            ScrapHeap* pscrapheap = MemoryManager::Instance().GetThreadScrapHeap();
            unsigned __int64 uivertexdesc = apTriShape->GetVertexDesc();
            BSSkin::Instance* pskininstance = apTriShape->spSkinInstance;

            apSkinningData->ptrishape = static_cast<TriShape*>(apTriShape->pRendererData);
            if (apTriShape->ucType != 4)  // not a dynamic tri-shape
                apSkinningData->ptridata = BSGraphics_Renderer_GetTriShapeDataAccess_TriShape(&BSGraphics_gRenderer,
                                                         static_cast<TriShape*>(apTriShape->pRendererData), true);
            else
                apSkinningData->ptridata = BSGraphics_Renderer_GetDynamicTriShapeStaticDataAccess(&BSGraphics_gRenderer,
                                                         static_cast<DynamicTriShape*>(apTriShape->pRendererData), true);
            apSkinningData->pdtrishape = apTriShape->IsDynamicTriShape();
            apSkinningData->uivertcount = apTriShape->VertexCount;
            apSkinningData->pvertices = static_cast<unsigned char*>(apSkinningData->ptridata->pData);

            // With bit 44 of the vertex description clear, the positions come from the dynamic shape's locked data.
            apSkinningData->uiposstream = (uivertexdesc & (1ui64 << 44)) == 0;
            if (!apSkinningData->uiposstream)
                apSkinningData->ppositions = static_cast<const unsigned char*>(apSkinningData->ptridata->pData);
            else
                apSkinningData->ppositions =
                    static_cast<const unsigned char*>(BSDynamicTriShape_LockDynamicDataForRead(apSkinningData->pdtrishape));

            // Each 4-bit field of the vertex description counts 4-byte units: the vertex size in the lowest, the
            // dynamic vertex size in the next, and the skinning data's offset in bits 28 to 31.
            apSkinningData->uibonecount = pskininstance->BoneTransA.size;
            apSkinningData->pbones = static_cast<unsigned char*>(apSkinningData->ptridata->pData) +
                                     ((uivertexdesc >> 28 & 0xF) << 2);
            apSkinningData->uiskindataoffset = static_cast<unsigned int>((uivertexdesc >> 28 & 0xF) << 2);
            apSkinningData->uivertstride = static_cast<unsigned int>((uivertexdesc & 0xF) << 2);
            apSkinningData->uiposstride = apSkinningData->uivertstride;
            if (apSkinningData->pdtrishape)
                apSkinningData->uiposstride = static_cast<unsigned int>((apTriShape->uiVertexDesc >> 4 & 0xF) << 2);

            apSkinningData->pbonetransf = static_cast<DirectX::XMMATRIX*>(
                pscrapheap->Allocate(sizeof(DirectX::XMMATRIX) * apSkinningData->uibonecount, 16));
            CalculateBoneMatrices(*apTriShape);

            // The bone matrices are three rows of four floats each.
            const float* pbonematrices = static_cast<const float*>(pskininstance->pvBoneMatrices);
            DirectX::XMFLOAT4X4A kbonetransf;
            for (unsigned int i = 0; i < apSkinningData->uibonecount; ++i)
            {
                memcpy_s(&kbonetransf, sizeof(kbonetransf), pbonematrices + i * 12, 12 * sizeof(float));
                DirectX::XMMATRIX kbone = DirectX::XMLoadFloat4x4A(&kbonetransf);
                kbone.r[3] = xmm_3f800000000000000000000000000000;
                kbone = DirectX::XMMatrixTranspose(kbone);
                DirectX::XMMATRIX ktranslation = DirectX::XMMatrixTranslationFromVector(DirectX::XMVectorNegate(
                    DirectX::XMLoadFloat3A(
                        reinterpret_cast<const DirectX::XMFLOAT3A*>(&apTriShape->m_kWorld.m_Translate))));
                apSkinningData->pbonetransf[i] = DirectX::XMMatrixMultiplyTranspose(kbone, ktranslation);
            }
        }

        // Gives back what PrepareSkinningData took: the bone transforms' scrap memory, the dynamic shape's lock when
        // the positions came from its stream, and the renderer's access to the shape's data.
        // Defined here beside the function below, as in the original unit (its own copy is at 0x141d2e360); the
        // compiler inlines it there, as in the game.
        void ReleaseSkinningData(SoftwareSkinningData* apSkinningData)
        {
            ScrapHeap* pscrapheap = MemoryManager::Instance().GetThreadScrapHeap();
            pscrapheap->Deallocate(apSkinningData->pbonetransf);
            if (apSkinningData->uiposstream)
                apSkinningData->pdtrishape->UnlockDynamicData();
            if (apSkinningData->ptridata)
                BSGraphics_gRenderer.ReleaseTriShapeDataAccess(apSkinningData->ptridata);
        }
    }
}

// Skins the source shape's vertices with its bones, then with the destination's bones (or with the extra skin data
// when there is some and the destination is dynamic), and writes the resulting positions to the destination: into
// a dynamic shape's positions, else as half floats into its vertices.
void BSGraphics::Utility::BakeSkinningToSkinnedGeometry(BSTriShape* apDestTriShape, BSTriShape* apSrcTriShape,
                                                        unsigned char* apExtraSkinData)
{
    SoftwareSkinningData kskinsrc;
    SoftwareSkinningData kskindest;
    kskindest.pdtrishape = 0;
    kskindest.uivertstride = 0;
    kskindest.pvertices = 0;
    kskindest.uivertcount = 0;

    PrepareSkinningData(apSrcTriShape, &kskinsrc);
    bool bpreparedest = !apExtraSkinData || !apDestTriShape->IsDynamicTriShape();
    if (bpreparedest)
        PrepareSkinningData(apDestTriShape, &kskindest);

    unsigned int uivertcount = kskinsrc.uivertcount;
    MemoryManager::AutoScrapBuffer vertbuff(sizeof(NiPoint3) * uivertcount, 8);
    NiPoint3* ppositions = static_cast<NiPoint3*>(vertbuff.QPtr());
    __m128 xmpos;
    __m128 xmskinned;
    for (unsigned int i = 0; i < uivertcount; ++i)
    {
        xmpos = DirectX::XMVectorSetW(
            DirectX::PackedVector::XMLoadHalf4(reinterpret_cast<const DirectX::PackedVector::XMHALF4*>(
                kskinsrc.ppositions + i * kskinsrc.uiposstride)),
            1.0f);
        SkinVertex(xmskinned, xmpos, kskinsrc.pvertices + i * kskinsrc.uivertstride + kskinsrc.uiskindataoffset,
                   kskinsrc.pbonetransf, false);
        xmskinned = DirectX::XMVectorSetW(xmskinned, 1.0f);
        if (apExtraSkinData)
            SkinVertex(xmpos, xmskinned, apExtraSkinData + i * 12, kskinsrc.pbonetransf, true);
        else
            SkinVertex(xmpos, xmskinned,
                       kskindest.pvertices + i * kskindest.uivertstride + kskindest.uiskindataoffset,
                       kskindest.pbonetransf, true);
        DirectX::XMStoreFloat3(reinterpret_cast<DirectX::XMFLOAT3*>(&ppositions[i]), xmpos);
    }

    if (!apDestTriShape->IsDynamicTriShape())
    {
        DirectX::PackedVector::HALF* pdest = reinterpret_cast<DirectX::PackedVector::HALF*>(kskindest.pvertices);
        DirectX::PackedVector::XMConvertFloatToHalfStream(pdest, kskindest.uivertstride, &ppositions->x,
                                                          sizeof(NiPoint3), kskindest.uivertcount);
        DirectX::PackedVector::XMConvertFloatToHalfStream(pdest + 1, kskindest.uivertstride, &ppositions->y,
                                                          sizeof(NiPoint3), kskindest.uivertcount);
        DirectX::PackedVector::XMConvertFloatToHalfStream(pdest + 2, kskindest.uivertstride, &ppositions->z,
                                                          sizeof(NiPoint3), kskindest.uivertcount);
    }
    else
    {
        BSDynamicTriShape* pdynamic = apDestTriShape->IsDynamicTriShape();
        pdynamic->UpdateDynamicPositions(ppositions, false);
    }

    ReleaseSkinningData(&kskinsrc);
    if (bpreparedest)
        ReleaseSkinningData(&kskindest);
}
