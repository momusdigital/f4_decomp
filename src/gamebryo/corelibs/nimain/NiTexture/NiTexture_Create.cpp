// Source: disassembly of 0x141ba4d20 and of its same-unit callee 0x141ba4e70; PDB function facts (NiTexture::Create both
// overloads, params and the local kFileName); PDB class layouts of BSResourceNiBinaryStream, BSResource::StreamBase,
// NiTexture; PDB function facts of BSResource::StreamBase::IncRef / DecRef; shared MemoryManager.h, NiRefObject.h.
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <string.h>
#include "shared/NiBinaryStream.h"
#include "NiPoint3.h"
#include "NiPoint2.h"
#include "shared/NiColorA.h"

namespace BSResource {
    // src: PC_PDB_2019 BSResource::StreamBase (size 0x10, vtable pointer at 0x0)
    class StreamBase {
    public:
        virtual ~StreamBase();   // src: reasoned (vtable slot 0 is called with 1 when the count reaches zero)
        // src: PC_PDB_2019 0x1401293a0 BSResource::StreamBase::IncRef (unsigned int, no params)
        unsigned int IncRef()
        {
            unsigned int uiOld = uiFlags;
            unsigned int uiExpected;
            unsigned int uiNew;
            do {
                uiExpected = uiOld;
                uiNew = uiExpected + 0x1000;
                uiOld = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiNew, uiExpected);   // Q14: atomic count step
            } while (uiOld != uiExpected);
            return uiNew & 0xfffff000;
        }
        // src: PC_PDB_2019 0x140003ee0 BSResource::StreamBase::DecRef (unsigned int, no params)
        unsigned int DecRef()
        {
            unsigned int uiOld = uiFlags;
            unsigned int uiExpected;
            unsigned int uiNew;
            do {
                uiExpected = uiOld;
                uiNew = uiExpected - 0x1000;
                uiOld = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiNew, uiExpected);   // Q14: atomic count step
            } while (uiOld != uiExpected);
            return uiNew & 0xfffff000;
        }
        unsigned int uiTotalSize;   // 0x08
        unsigned int uiFlags;       // 0x0c
    };

    // src: PC_PDB_2019 BSResource::Stream (base StreamBase, size 0x10)
    class Stream : public StreamBase {
    };
}

// src: reasoned (the smart pointer's reference policy: Acquire / Release use the object's own count)
template<class T0> struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T0* apObject) {
        apObject->IncRef();
    }
    static void Release(T0*& arpObject) {   // Q14: takes the holder's pointer by reference, so the delete reads it again as the game does
        if (arpObject->DecRef() == 0) {
            delete arpObject;
        }
    }
};
template<class T0, template<class> class T1> class BSTSmartPointer;

// src: PC_PDB_2019 BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount> (8 bytes: pPtr)
template<> class BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> {
public:
    BSTSmartPointer() : pPtr(0) {}   // src: reasoned
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) {   // src: reasoned
        if (aRhs.pPtr)   // Q14: tests and counts through the source pointer, which leaves the copy in its stack slot as in the game
            ::BSTSmartPointerIntrusiveRefCount<BSResource::Stream>::Acquire(aRhs.pPtr);
    }
    ~BSTSmartPointer() {   // src: reasoned
        if (pPtr)
            ::BSTSmartPointerIntrusiveRefCount<BSResource::Stream>::Release(pPtr);
    }
    // @f4-second-body 0x140125260
    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs) {   // src: PC_PDB_2019 0x140125260 operator=(const BSTSmartPointer& aRhs)
        BSResource::Stream* pNew = aRhs.pPtr;   // src: reasoned
        BSResource::Stream* pOld = pPtr;   // src: reasoned
        if (pNew != pOld) {
            if (pNew) {
                ::BSTSmartPointerIntrusiveRefCount<BSResource::Stream>::Acquire(pNew);
            }
            pPtr = pNew;
            if (pOld) {
                ::BSTSmartPointerIntrusiveRefCount<BSResource::Stream>::Release(pOld);
            }
        }
        return *this;
    }
    BSResource::Stream* pPtr;   // 0x0
};


// src: PC_PDB_2019 BSResourceNiBinaryStream (base NiBinaryStream; fields up to spStream)
class BSResourceNiBinaryStream : public NiBinaryStream {
public:
    BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> spStream;   // 0x10
};

namespace BSStringPool { class Entry; }
// Q5: private copy of the layout-only shared BSFixedString (the shared header declares no members yet)
class BSFixedString {
public:
    BSFixedString();   // src: map (exe symbol name)
    BSFixedString(const char* apString);   // src: map (exe symbol name)
    ~BSFixedString();   // src: map (exe symbol name)
    BSFixedString& operator=(const BSFixedString& arString);   // src: map (exe symbol name)
    BSStringPool::Entry* pData;   // 0x0
};

// src: PC_PDB_2019 NiObject (base NiRefObject, 0x10 bytes)
namespace BSGraphics { class Texture; }

// src: PC_PDB_2019 NiTexture (size 0x48)
class NiTexture : public NiObject {
public:
    NiTexture() : uiFlags(0x400), pRendererTexture(0), DesiredDegradeLevel(0), SavedDegradeLevel(0) {   // src: reasoned
        m_bIsDDX = true;
        m_bIsSRGB = true;
        AddTextureToList();
    }
    virtual ~NiTexture();   // src: map (exe symbol ??1NiTexture@@UEAA@XZ)
    static NiTexture* Create(BSResourceNiBinaryStream* apStream, const char* apFileName, bool abIsDDXHint, bool abIsSRGB, bool aAllowDegrade);   // src: PC_PDB_2019 0x141ba4d20
    static NiTexture* Create(const BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>& arspStream, const char* apFileName, bool abIsDDXHint, bool abIsSRGB, bool aAllowDegrade);   // src: PC_PDB_2019 0x141ba4e70
protected:
    void AddTextureToList();   // src: map (exe symbol name)
public:
    BSFixedString m_kName;   // 0x10
    unsigned int uiFlags;   // 0x18
    NiTexture* m_pkPrev;   // 0x20
    NiTexture* m_pkNext;   // 0x28
    BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> spStream;   // 0x30
    BSGraphics::Texture* pRendererTexture;   // 0x38
    unsigned char DesiredDegradeLevel;   // 0x40
    unsigned char SavedDegradeLevel;   // 0x41
    bool m_bIsDDX : 1;   // 0x42
    bool m_bIsSRGB : 1;   // 0x42
};

class BSTriShape;
class BSSubIndexTriShape;
class BSDynamicTriShape;
class BSLines;
class BSDynamicLines;
class NiStream;
class NiNode;
class NiDefaultAVObjectPalette;
class NiAVObject;

// src: PC_PDB_2019 IRendererResourceManager (size 0x8, vtable only); slots in the order of the exe vftable of its
// implementation BSShaderResourceManager (0x1430a06a8), names and parameters from the PDB function facts of each slot
class IRendererResourceManager {
public:
    virtual ~IRendererResourceManager();   // slot 0  src: map (exe symbol ??1IRendererResourceManager@@UEAA@XZ)
    virtual BSTriShape* CreateTriShape(unsigned int auiNumTriangles, unsigned short* apIndices, unsigned int auiNumVertices, NiPoint3* apPositions, NiPoint2* apTexCoords0, NiColorA* apTexCoords1, NiPoint3* apNormals, NiPoint3* apBinormals, NiPoint3* apTangents, NiColorA* apColors, NiColorA* apSkinBoneWeights, unsigned char* apSkinBoneIndices, NiColorA* apLandscapeData1, NiColorA* apLandscapeData2, float* apEyeData, bool aGeneratePositionData) = 0;   // slot 1
    virtual BSTriShape* CreateTriShape(unsigned int auiNumTriangles, unsigned int auiNumVertices, NiPoint3* apPositions, NiPoint2* apTexCoords, NiColorA* apColors, unsigned short* apIndices) = 0;   // slot 2
    virtual void* CreateTriShape(NiStream& kStream, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiIndexCount, char*& apDynData) = 0;   // slot 3
    virtual void* CreateTriShapeRendererData(void* apVertexBuffer, unsigned __int64 auiVertexDesc, unsigned short* apIndices, unsigned int auiIndexCount) = 0;   // slot 4
    virtual BSSubIndexTriShape* CreateSubIndexTriShape(unsigned int auiNumTriangles, unsigned int auiNumSegments, unsigned short* apIndices, unsigned int auiNumVertices, NiPoint3* apPositions, NiPoint2* apTexCoords0, NiColorA* apTexCoords1, NiPoint3* apNormals, NiPoint3* apBinormals, NiPoint3* apTangents, NiColorA* apColors, NiColorA* apSkinBoneWeights, unsigned char* apSkinBoneIndices, NiColorA* apLandscapeData1, NiColorA* apLandscapeData2, float* apEyeData) = 0;   // slot 5
    virtual void IncRefTriShape(void* apRendererData) = 0;   // slot 6  src: reasoned (its body forwards to BSGraphics::Renderer::IncRef; the PDB facts give the pair one name)
    virtual void DecRefTriShape(void* apRendererData) = 0;   // slot 7
    virtual BSDynamicTriShape* CreateDynamicTriShape(unsigned int auiDynamicFlags, unsigned int auiNumTriangles, unsigned short* apIndices, unsigned int auiNumVertices, NiPoint3* apPositions, NiPoint2* apTexCoords0, NiColorA* apTexCoords1, NiPoint3* apNormals, NiPoint3* apBinormals, NiPoint3* apTangents, NiColorA* apColors, NiColorA* apSkinBoneWeights, unsigned char* apSkinBoneIndices, NiColorA* apLandscapeData1, NiColorA* apLandscapeData2, float* apEyeData) = 0;   // slot 8
    virtual BSDynamicTriShape* CreateDynamicTriShape(unsigned int auiDynamicFlags, unsigned int auiNumTriangles, unsigned int auiNumVertices, NiPoint3* apPositions, NiPoint2* apTexCoords, NiColorA* apColors, unsigned short* apIndices) = 0;   // slot 9
    virtual void IncRefDynamicTriShape(void* apRendererData) = 0;   // slot 10  src: reasoned (first of the IncRef/DecRef pair)
    virtual void DecRefDynamicTriShape(void* apRendererData) = 0;   // slot 11
    virtual void ConvertBSTriShapeToBSDynamicTriShape(NiNode* apRoot, NiDefaultAVObjectPalette* apObjectPal) = 0;   // slot 12
    virtual void ApplyMaterials(NiAVObject* apRoot) = 0;   // slot 13
    virtual void SetTriShapeStreamDynamicFlags(unsigned int auiFlags) = 0;   // slot 14
    virtual void* CreateParticleShape() = 0;   // slot 15  src: reasoned (a shared folded body that returns null)
    virtual void IncRefParticleShape(void* apRendererData) = 0;   // slot 16
    virtual void DecRefParticleShape(void* apRendererData) = 0;   // slot 17
    virtual BSLines* CreateLineShape(unsigned int auiNumLines, unsigned short* apIndices, unsigned int auiNumVertices, NiPoint3* apPositions, NiPoint2* apTexCoords0, NiColorA* apTexCoords1, NiPoint3* apNormals, NiPoint3* apBinormals, NiPoint3* apTangents, NiColorA* apColors, NiColorA* apSkinBoneWeights, unsigned char* apSkinBoneIndices, NiColorA* apLandscapeData1, NiColorA* apLandscapeData2, float* apEyeData) = 0;   // slot 18
    virtual BSDynamicLines* CreateDynamicLineShape(unsigned int auiDynamicFlags, unsigned int auiNumLines, unsigned int auiNumVertices, NiPoint3* apPositions, NiPoint2* apTexCoords, NiColorA* apColors, unsigned short* apIndices) = 0;   // slot 19
    virtual void* CreateDynamicLineShape(NiStream& kStream, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiIndexCount) = 0;   // slot 20
    virtual BSDynamicLines* CreateDynamicLineShape(unsigned int auiDynamicFlags, unsigned int auiNumLines, unsigned short* apIndices, unsigned int auiNumVertices, NiPoint3* apPositions, NiPoint2* apTexCoords0, NiColorA* apTexCoords1, NiPoint3* apNormals, NiPoint3* apBinormals, NiPoint3* apTangents, NiColorA* apColors, NiColorA* apSkinBoneWeights, unsigned char* apSkinBoneIndices, NiColorA* apLandscapeData1, NiColorA* apLandscapeData2, float* apEyeData) = 0;   // slot 21
    virtual void IncRefLines(void* apRendererData) = 0;   // slot 22  src: reasoned (first of the IncRef/DecRef pair)
    virtual void DecRefLines(void* apRendererData) = 0;   // slot 23
    virtual void IncRefDynamicLines(void* apRendererData) = 0;   // slot 24  src: reasoned (first of the IncRef/DecRef pair)
    virtual void DecRefDynamicLines(void* apRendererData) = 0;   // slot 25
    virtual void LoadTexture(NiTexture* apTexture) = 0;   // slot 26
};
// the renderer's resource manager (set to the static BSShaderResourceManager by BSShaderSDM::InitSDM); no name in the symbol map
extern IRendererResourceManager* IRendererResourceManager_pInstance;

// the thread's memory-context word (.tls offset 0x9c0); the symbol map has no name for it
extern __declspec(thread) uint32_t etMemContextS;
// a thread flag read before degrading a texture (.tls offset 0xae4); the symbol map has no name for it
extern __declspec(thread) bool NiTextureThreadData_AllowDegrade;

// sets the thread's memory context for a scope and puts the old one back at exit
struct MemoryContextScope {   // src: reasoned (save/set/restore of the context word)
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;   // src: reasoned
};

// @f4-second-body 0x141ba4e70
inline NiTexture* NiTexture::Create(const BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>& arspStream, const char* apFileName, bool abIsDDXHint, bool abIsSRGB, bool aAllowDegrade)   // Q14: a plain function of the same unit in the game, marked inline so the file defines only the target
{
    MemoryContextScope kContext(0x2a);   // src: reasoned
    NiTexture* pTexture = new NiTexture;   // src: reasoned (local name)
    if (arspStream.pPtr)
        pTexture->spStream = arspStream;
    pTexture->m_bIsSRGB = abIsSRGB;
    if (aAllowDegrade && NiTextureThreadData_AllowDegrade)
        pTexture->uiFlags |= 0x40;
    else
        pTexture->uiFlags &= ~0x40;
    if (apFileName) {
        BSFixedString kFileName(apFileName);   // src: PC_PDB_2019 local of 0x141ba4e70
        const char* pExt = 0;   // src: reasoned
        const char* pChar = apFileName;   // src: reasoned
        int iChar = *pChar;   // src: reasoned
        while (iChar) {
            ++pChar;
            if (iChar == '.')
                pExt = pChar;
            iChar = *pChar;
        }
        pTexture->m_bIsDDX = pExt && !_stricmp(pExt, "ddx");
        pTexture->m_kName = kFileName;
    } else if (abIsDDXHint) {
        pTexture->m_bIsDDX = abIsDDXHint;
    }
    IRendererResourceManager_pInstance->LoadTexture(pTexture);
    pTexture->uiFlags &= ~0x400;
    return pTexture;
}

NiTexture* NiTexture::Create(BSResourceNiBinaryStream* apStream, const char* apFileName, bool abIsDDXHint, bool abIsSRGB, bool aAllowDegrade) {
    MemoryContextScope kContext(0x2a);   // src: reasoned
    return Create(apStream ? apStream->spStream : BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>(), apFileName, abIsDDXHint, abIsSRGB, aAllowDegrade);
}
