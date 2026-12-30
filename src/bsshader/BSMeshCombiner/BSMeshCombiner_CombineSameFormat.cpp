// BSMeshCombiner::CombineSameFormat: builds ONE tri shape out of all the shapes of a combiner entry (shapes that
// share a vertex format and a material), with up to three levels of detail.
//   1. A half-precision format is widened: the position becomes four floats, so the vertex grows by 8 bytes and
//      every other attribute moves up by 8.
//   2. Every distinct shape is counted once (a scrap set), and with the combiner's "generate extra" switch a
//      packed-geometry extra data object collects them.
//   3. The vertices of every distinct shape are copied once into a scrap buffer; the triangles of every entry are
//      copied behind each other with the shape's vertex offset added (a scrap tree maps a shape to its offset).
//   4. Positions, normals, tangents, bitangents and colours are unpacked to floats, moved into world space with
//      each shape's own transform, recentred on the bound of all positions and packed again.
//   5. The renderer makes the buffers; the result is a BSTriShape, or a mesh-LOD shape when a second or third
//      level has triangles. It gets clones of the first shape's shader and alpha properties.
//
// src: PC_PDB_2019 0x14283ba20 (function name)
// src: PDB 1.10.155 (class, member, parameter, local and helper names, layouts, virtual slots; the bodies of the
//      inline helpers are written from the game's own out-of-line copies of them)
// src: Microsoft DirectXMath (the SDK's own <DirectXPackedVector.h>: XMConvertHalfToFloatStream,
//      XMConvertFloatToHalfStream; <DirectXMath.h>: XMVECTOR)
#include "f4_common.h"
#include "BSTArray.h"
// The game is a release build: the SDK's inline asserts are compiled out.
#ifndef NDEBUG
#define NDEBUG
#endif
#include <intrin.h>
#include <utility>
#include <DirectXMath.h>
#include <DirectXPackedVector.h>
#include "shared/NiColorA.h"

// Private stand-ins until include/ has the types.

class NiRTTI;
class NiCamera;
class NiTransform;
class NiExtraData;
class BSGeometry;
class BSTriShape;
class BSShaderMaterial;
class ScrapHeap;

#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "MemoryManager.h"
extern "C" void* NiPoint3_TransformPoint(const NiPoint3* p, const NiTransform& t, NiPoint3& r);

// a point in a 16-byte slot
class NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(const NiPoint3& pt) { y = pt.y; x = pt.x; z = pt.z; }
    unsigned char pad_000c[0x4];
};


extern const NiColorA NiColorA_WHITE;  // NiColorA::WHITE (src: PDB 1.10.155)

// four floats that the game moves as one aligned vector
class NiPoint4
{
public:
    union
    {
        DirectX::XMVECTOR xmVector;
        float m_pt[4];
    };
};

class NiMatrix3
{
public:
    NiMatrix3() {}
    NiMatrix3(const NiMatrix3& arMatrix)
    {
        m_pEntry[0].xmVector = arMatrix.m_pEntry[0].xmVector;
        m_pEntry[1].xmVector = arMatrix.m_pEntry[1].xmVector;
        m_pEntry[2].xmVector = arMatrix.m_pEntry[2].xmVector;
    }
    float GetEntry(unsigned int r, unsigned int c) const { return m_pEntry[c].m_pt[r]; }
    NiPoint3 operator*(const NiPoint3A& arPoint) const
    {
        NiPoint3 kResult;
        kResult.x = GetEntry(0,0) * arPoint.x + GetEntry(0,1) * arPoint.y + GetEntry(0,2) * arPoint.z;
        kResult.y = GetEntry(1,0) * arPoint.x + GetEntry(1,1) * arPoint.y + GetEntry(1,2) * arPoint.z;
        kResult.z = GetEntry(2,0) * arPoint.x + GetEntry(2,1) * arPoint.y + GetEntry(2,2) * arPoint.z;
        return kResult;
    }

    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    // the copy takes the rotation, then the translation and the scale together as one vector
    NiTransform(const NiTransform& arTransform) : m_Rotate(arTransform.m_Rotate), m_fScale(1.0f)
    {
        SetTranslateScale(arTransform.QTranslateScale());
    }
    DirectX::XMVECTOR QTranslateScale() const
    {
        return DirectX::XMLoadFloat4A(reinterpret_cast<const DirectX::XMFLOAT4A*>(&m_Translate));
    }
    void SetTranslateScale(const DirectX::XMVECTOR& arValue)
    {
        DirectX::XMStoreFloat4A(reinterpret_cast<DirectX::XMFLOAT4A*>(&m_Translate), arValue);
    }

    NiMatrix3 m_Rotate;    // 00
    NiPoint3 m_Translate;  // 30
    float m_fScale;        // 3C
};

class NiBound
{
public:
    NiBound() : m_kCenter(NiPoint3::ZERO), m_fRadius(0.0f) {}
    const NiPoint3& GetCenter() const { return m_kCenter; }
    float GetRadius() const { return m_fRadius; }
    void SetRadius(float afRadius) { m_fRadius = afRadius; }
    void ComputeFromData(int aiQuantity, const NiPoint3* apData);

    NiPoint3 m_kCenter;  // 0
    float m_fRadius;     // C
};

class NiUpdateData
{
public:
    NiUpdateData(float afTime = 0.0f, unsigned int auiFlags = 0)
        : fTime(afTime), pCamera(nullptr), Flags(auiFlags), RenderObjects(0), FadeNodeDepth(0)
    {
    }

    float fTime;                 // 00
    NiCamera* pCamera;           // 08
    unsigned int Flags;          // 10
    unsigned int RenderObjects;  // 14
    unsigned int FadeNodeDepth;  // 18
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount))) == 0)
            DeleteThis();
    }

    unsigned int m_uiRefCount;  // 08
};

#include "NiPointer.h"

// the slots this function does not call are named by their vtable offset
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual void unknownVirtual018();
    virtual void unknownVirtual020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknownVirtual038();
    virtual void unknownVirtual040();
    virtual void unknownVirtual048();
    virtual void unknownVirtual050();
    virtual void unknownVirtual058();
    virtual void unknownVirtual060();
    virtual void unknownVirtual068();
    virtual void unknownVirtual070();
    virtual void unknownVirtual078();
    virtual void unknownVirtual080();
    virtual void unknownVirtual088();
    virtual void unknownVirtual090();
    virtual void unknownVirtual098();
    virtual void unknownVirtual0A0();
    virtual void unknownVirtual0A8();
    virtual void unknownVirtual0B0();
    virtual void unknownVirtual0B8();
    virtual void unknownVirtual0C0();
    virtual void unknownVirtual0C8();
    virtual void unknownVirtual0D0();
    virtual void unknownVirtual0D8();
    virtual void unknownVirtual0E0();
    virtual void unknownVirtual0E8();
    virtual void unknownVirtual0F0();
    virtual void unknownVirtual0F8();
    virtual void unknownVirtual100();
    virtual void unknownVirtual108();
    virtual void unknownVirtual110();
    virtual void unknownVirtual118();
    virtual void unknownVirtual120();
    virtual void unknownVirtual128();
    virtual void unknownVirtual130();
    virtual void unknownVirtual138();

    NiObject* Clone();
    static void* operator new(size_t astSize) { return MemoryManager::Instance().Allocate(astSize, 0, false); }
};

class NiObjectNET : public NiObject
{
public:
    bool AddExtraData(NiExtraData* apExtra);

    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
};

class NiExtraData : public NiObject
{
public:
    virtual void unknownVirtual140();
    virtual void unknownVirtual148();

    uint64_t m_kName_pData;
};

class BSPackedCombinedGeomDataExtra : public NiExtraData
{
public:
    BSPackedCombinedGeomDataExtra();
    void AddShape(BSTriShape* apShape);
    void SetLeafAnimParams(float afFrequency, float afAmplitude)
    {
        fExtraLeafAnimDatas[0] = afFrequency;
        fExtraLeafAnimDatas[1] = afAmplitude;
    }
    void SetVertexDesc(unsigned __int64 auiDesc) { uiVertexDesc = auiDesc; }

    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t DataMap_pTerminator;
    uint64_t unk38;
    uint64_t DataMap_pTable;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t SrcDataMap_pTerminator;
    uint64_t unk68;
    uint64_t SrcDataMap_pTable;
    uint64_t ShapeDataA_pBuffer;
    uint64_t unk80;
    uint64_t unk88;
    unsigned __int64 uiVertexDesc;  // 90
    unsigned int uiTotalVerts;      // 98
    unsigned int uiTotalPrims;      // 9C
    float fExtraLeafAnimDatas[2];   // A0
    bool bOwnShapeData;             // A8
};

class BSPackedCombinedSharedGeomDataExtra : public BSPackedCombinedGeomDataExtra
{
public:
    BSPackedCombinedSharedGeomDataExtra();

    void* pGeomDataIDA;  // B0
};

class BSPackedSharedGeometryBuilder
{
public:
    void Build(BSPackedCombinedSharedGeomDataExtra& aExtra);
};

class NiProperty : public NiObjectNET
{
public:
    virtual void unknownVirtual140();
    virtual void unknownVirtual148();
};

class NiShadeProperty : public NiProperty
{
};

class NiAlphaProperty : public NiProperty
{
};

class BSShaderMaterial
{
public:
    virtual ~BSShaderMaterial();
    virtual BSShaderMaterial* Create() const;
    virtual void CopyMembers(const BSShaderMaterial* apSource);
    virtual void unknownVirtual018();
    virtual void unknownVirtual020();
    virtual void unknownVirtual028();
    virtual int GetType() const;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

class BSLightingShaderMaterialBase : public BSShaderMaterial
{
public:
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spDiffuseTexture_m_pObject;
    uint64_t spNormalTexture_m_pObject;
    uint64_t spRimSoftLightingTexture_m_pObject;
    uint64_t spSmoothnessSpecMaskTexture_m_pObject;
    uint64_t spLookupTexture_m_pObject;
    uint64_t unk70;
    uint64_t spTextureSet_m_pObject;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    float fLookupScale;  // B8
    uint32_t LoadTextureSetLock_uiLock;
    uint32_t unkC0;
};

class BSShaderProperty : public NiShadeProperty
{
public:
    virtual bool SetupGeometry(BSGeometry* apGeometry);

    bool GetFlag(unsigned int aiFlag) const { return (ulFlags & (1ui64 << aiFlag)) > 0; }
    void SetFlag(unsigned int aiFlag, bool abSetFlag);
    void SetMaterial(BSShaderMaterial* apMaterial, bool abUnique);

    float fAlpha;                 // 28
    uint32_t iLastRenderPassState;
    unsigned __int64 ulFlags;     // 30
    uint64_t kRenderPassList_pPassList;
    uint64_t kDebugRenderPassList_pPassList;
    uint64_t pFadeNode;
    uint64_t pEffectData;
    BSShaderMaterial* pMaterial;  // 58
};

extern const NiRTTI BSLightingShaderProperty_ms_RTTI;  // BSLightingShaderProperty::ms_RTTI (src: PDB 1.10.155)

template <class T, class OwnerT>
class NiTFlags
{
public:
    void SetBit(bool abValue, T aMask)
    {
        if (abValue)
            m_Flags |= aMask;
        else
            m_Flags &= ~aMask;
    }

    T m_Flags;
};

class NiAVObject : public NiObjectNET
{
public:
    virtual void unknownVirtual140();
    virtual void unknownVirtual148();
    virtual void AttachProperty(NiAlphaProperty* apProperty);

    const NiTransform& GetWorldTransform() const { return m_kWorld; }
    void SetTranslate(const NiPoint3& arTranslate) { m_kLocal.m_Translate = arTranslate; }
    void Update(NiUpdateData& arData);
    static void* operator new(size_t astSize) { return MemoryManager::Instance().Allocate(astSize, 16, true); }

    uint64_t m_pkParent;
    NiTransform m_kLocal;        // 030
    NiTransform m_kWorld;        // 070
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t m_spCollisionObject_m_pObject;
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;  // 108
    uint64_t uiUserData;
    uint32_t fFadeAmount;
    uint16_t unk11C;
    uint8_t ucCurrentMeshLODLevel;
};

class BSGeometry : public NiAVObject
{
public:
    // The helpers of the packed vertex description: its low four bits are the vertex size in units of four bytes,
    // every attribute has a four-bit offset in the same unit, and two flag bits per attribute from bit 44 on.
    static bool HasVertexAttribute(unsigned __int64 auiDesc, int aiAttribute)
    {
        return (auiDesc & (0x40100000000000ui64 << aiAttribute)) != 0;
    }
    static unsigned int CalculateVertexAttributeOffset(unsigned __int64 auiDesc, int aiAttribute)
    {
        return (auiDesc >> (aiAttribute * 4 + 2)) & 0x3C;
    }
    static unsigned int CalculateVertexSize(unsigned __int64 auiDesc) { return (auiDesc & 0xF) << 2; }
    static unsigned int CalculateVertexSize1(unsigned __int64 auiDesc) { return (auiDesc >> 2) & 0x3C; }
    static void SetVertexAttributeOffset(unsigned __int64& aruiDesc, int aiAttribute, unsigned int auiOffset)
    {
        if (aiAttribute != 0)
        {
            aruiDesc = (aruiDesc & ~(0xFui64 << (aiAttribute * 4 + 4))) |
                       (static_cast<unsigned __int64>(auiOffset) << (aiAttribute * 4 + 2));
        }
    }
    static void SetVertexSize(unsigned __int64& aruiDesc, unsigned int auiSize)
    {
        aruiDesc &= ~0xFui64;
        aruiDesc |= static_cast<unsigned __int64>(auiSize) >> 2;
    }
    static void SetVertexAttributeStream(unsigned __int64& aruiDesc, int aiAttribute, unsigned int auiStream)
    {
        aruiDesc |= 0x100000000000ui64 << (aiAttribute + auiStream * 10);
    }
    unsigned int GetVertexAttributeOffset(int aiAttribute)
    {
        return (uiVertexDesc >> (aiAttribute * 4 + 2)) & 0x3C;
    }
    BSShaderProperty* QShaderProperty() const { return static_cast<BSShaderProperty*>(static_cast<NiProperty*>(spProperties[1])); }
    void* QRendererData() const { return pRendererData; }

    NiBound kModelBound;                    // 120
    NiPointer<NiProperty> spProperties[2];  // 130
    uint64_t spSkinInstance_m_pObject;
    void* pRendererData;                    // 148
    unsigned __int64 uiVertexDesc;          // 150
    unsigned char ucType;                   // 158
    ~BSGeometry() throw() {}
};

class BSTriShape : public BSGeometry
{
public:
    BSTriShape(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount,
               unsigned int auiTriangleCount);

    unsigned int TriangleCount;  // 160
    unsigned short VertexCount;  // 164
};

class BSMeshLODTriShape : public BSTriShape
{
};

namespace BSGraphics
{
    class Buffer
    {
    };

    class VertexBuffer : public Buffer
    {
    };

    class IndexBuffer : public Buffer
    {
    };

    class TriShape
    {
    public:
        unsigned __int64 uiVertexDesc;  // 00
        VertexBuffer* pVB;              // 08
        IndexBuffer* pIB;               // 10
    };

    class TriShapeDataAccess
    {
    public:
        void* pQuery;               // 00
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        unsigned int uiVBSize;      // 20
        void* pData;                // 28
        unsigned short* pIndices;   // 30
    };

    class Renderer
    {
    public:
        void ReleaseTriShapeDataAccess(TriShapeDataAccess* apTSDA);
        TriShape* CreateTriShape(unsigned int& arDataSize, void* apVertexData, unsigned __int64 auiVertexDesc,
                                 unsigned short* apIndices, unsigned int auiIndexCount);
    };

    void WaitBufferUntilReady(const Buffer* apBuffer, bool aShouldEscalateRequest);

    namespace Utility
    {
        void ConvertUByteToFloatStream(float* apDestBuffer, unsigned int auiDestStride,
                                       const unsigned char* apSourceBuffer, unsigned int auiSourceStride,
                                       unsigned int auiCount, float afMin, float afMax, unsigned short* apVertexMap);
        void ConvertFloatToUByteStream(unsigned char* apDestBuffer, unsigned int auiDestStride, float* apSourceBuffer,
                                       unsigned int auiSourceStride, unsigned int auiCount, float afMin, float afMax,
                                       unsigned short* apVertexMap);

        unsigned __int64 InsertVertexColors(const unsigned char* apSource, unsigned __int64 aDesc,
                                            unsigned int aNumVerts, const NiColorA* apColors, unsigned char* apDest);
    }
}

extern BSGraphics::Renderer BSGraphics_gRenderer;  // BSGraphics::gRenderer (src: PDB 1.10.155)

// BSGraphics::Renderer::GetTriShapeDataAccess for a tri shape (src: PDB 1.10.155)
extern "C" BSGraphics::TriShapeDataAccess* BSGraphics_Renderer_GetTriShapeDataAccess_TriShape(BSGraphics::Renderer* apRenderer, void* apRendererData, bool abLock);

class IRendererResourceManager
{
public:
    virtual ~IRendererResourceManager();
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
    virtual void unknownVirtual058();
    virtual void unknownVirtual060();
    virtual void unknownVirtual068();
    virtual void unknownVirtual070();
    virtual void unknownVirtual078();
    virtual void unknownVirtual080();
    virtual void unknownVirtual088();
    virtual void unknownVirtual090();
    virtual void unknownVirtual098();
    virtual void unknownVirtual0A0();
    virtual void unknownVirtual0A8();
    virtual void unknownVirtual0B0();
    virtual void unknownVirtual0B8();
    virtual void unknownVirtual0C0();
    virtual void unknownVirtual0C8();
    virtual void unknownVirtual0D0();
    virtual void unknownVirtual0D8();
    virtual void unknownVirtual0E0();
    virtual void unknownVirtual0E8();
    virtual void unknownVirtual0F0();
    virtual void unknownVirtual0F8();
    virtual void unknownVirtual100();
    virtual void unknownVirtual108();
    virtual void unknownVirtual110();
    virtual void unknownVirtual118();
    virtual void unknownVirtual120();
    virtual void unknownVirtual128();
    virtual void unknownVirtual130();
    virtual void unknownVirtual138();
    virtual void unknownVirtual140();
    virtual void unknownVirtual148();
    virtual void unknownVirtual150();
    virtual BSMeshLODTriShape* CreateMeshLODTriShape(unsigned int* apLODLevels, unsigned int auiLODCount,
                                                     unsigned __int64 auiVertexDesc, unsigned int auiVertexCount,
                                                     unsigned int auiTriangleCount, void* apRendererData) = 0;
};

extern IRendererResourceManager* IRendererResourceManager_pInstance;  // IRendererResourceManager::pInstance (src: PDB 1.10.155)

extern __declspec(thread) BSPackedSharedGeometryBuilder* BSMeshCombinerUtility_pBuilder;  // BSMeshCombinerUtility::pBuilder (src: PDB 1.10.155)

// the key of the tree that maps a shape to the offset of its vertices
struct MeshOffsetsEntry
{
    MeshOffsetsEntry() : pKey(nullptr), usValue(0) {}
    MeshOffsetsEntry(const MeshOffsetsEntry& arEntry) : pKey(arEntry.pKey), usValue(arEntry.usValue) {}
    void Set(const void* apKey, unsigned short ausValue)
    {
        pKey = apKey;
        usValue = ausValue;
    }
    void SetKey(const void* apKey) { pKey = apKey; }
    void SetValue(unsigned short ausValue) { usValue = ausValue; }
    const void* QKey() const { return pKey; }
    unsigned short QValue() const { return usValue; }

    const void* pKey;        // 0
    unsigned short usValue;  // 8
};

class BSMeshCombinerUtility
{
public:
    // a scrap buffer that frees itself
    struct AutoBuffer
    {
        AutoBuffer(unsigned int auiSize) { pBuffer = TryScrapAlloc(auiSize); }
        ~AutoBuffer()
        {
            if (pBuffer)
                TryScrapFree(pBuffer);
        }
        AutoBuffer& operator=(AutoBuffer&& arOther)
        {
            std::swap(pBuffer, arOther.pBuffer);
            return *this;
        }
        void* QPtr() { return pBuffer; }

        void* pBuffer;
    };

    static void* TryScrapAlloc(unsigned int auiSize);
    static void TryScrapFree(void* apBuffer);
    static BSPackedSharedGeometryBuilder* GetSharedExtraBuilder() { return BSMeshCombinerUtility_pBuilder; }
};

struct BSTObjectArenaScrapAllocBase
{
    BSTObjectArenaScrapAllocBase();
    ~BSTObjectArenaScrapAllocBase();

    ScrapHeap* pScrapHeap;
};

struct BSTObjectArenaScrapAlloc : private BSTObjectArenaScrapAllocBase
{
    void* Allocate(unsigned int auiSize) const;
    void Deallocate(void* apBlock) const;
};

// A B-tree of entries, in nodes of NodeBytes bytes from the allocator; cleared nodes wait in a free list.
template <class KeyT, class ValueT, class EntryT, class AllocT, unsigned int NodeBytes, bool abFreeMemoryOnClear>
class BSTBTreePolicy : protected AllocT
{
public:
    enum
    {
        // the entries of one node: an even count that fits beside one more child pointer and the used count
        EntryCount = ((NodeBytes - 2 * sizeof(void*)) / (sizeof(EntryT) + sizeof(void*))) & ~1
    };

    struct EntryAccum;

    struct Node
    {
        void SetLeftEntryNode(unsigned int auiIndex, Node* apNode) { pNodes[auiIndex] = apNode; }
        void SetRightEntryNode(unsigned int auiIndex, Node* apNode) { pNodes[auiIndex + 1] = apNode; }
        void SetFromAccum(unsigned int auiIndex, const EntryAccum& arAccum)
        {
            Entries[auiIndex].SetKey(arAccum.Entry.QKey());
            Entries[auiIndex].SetValue(arAccum.Entry.QValue());
            SetRightEntryNode(auiIndex, arAccum.pNode);
        }

        EntryT Entries[EntryCount];
        Node* pNodes[EntryCount + 1];
        unsigned int uiUsedEntries;
    };

    // the entry (and the node to its right) that a split hands up to the parent
    struct EntryAccum
    {
        EntryAccum() : pNode(nullptr) {}

        EntryT Entry;
        Node* pNode;
    };

    struct NoOpFunctor
    {
    };

    // remembers the value an existing key had; uiUniqueKey stays 1 when the key was new
    template <class HandlerT>
    struct PreviousValueInvokedDetect
    {
        PreviousValueInvokedDetect(HandlerT& arHandler) : rHandler(arHandler), uiUniqueKey(1) {}

        HandlerT& rHandler;
        unsigned int uiUniqueKey;
    };

    BSTBTreePolicy() : uiActiveEntry(0), uiAllocatedSize(EntryCount), pRoot(nullptr), pAvailNodes(nullptr)
    {
        Node* pnode = static_cast<Node*>(AllocT::Allocate(NodeBytes));
        pnode->uiUsedEntries = 0;
        pnode->SetLeftEntryNode(0, nullptr);
        pRoot = pnode;
    }
    ~BSTBTreePolicy() { ClearImpl(true); }

    bool SetAtIfNotPresentImpl(const KeyT& arKey, const ValueT& arValue);
    template <class HandlerT>
    bool SetAtIfNotPresentImpl(const KeyT& arKey, const ValueT& arValue, HandlerT& arPrevious)
    {
        return InsertEntryAtRoot(arKey, arValue, arPrevious, true);
    }
    void ClearImpl(bool abFreeMemory)
    {
        NoOpFunctor functor;
        ClearNode(&pRoot, functor, abFreeMemory);
        if (abFreeMemory)
        {
            Node* pnode = pAvailNodes;
            while (pnode)
            {
                Node* pfree = pnode;
                pnode = pnode->pNodes[0];
                AllocT::Deallocate(pfree);
            }
        }
        uiActiveEntry = 0;
    }

private:
    template <class FunctorT>
    bool InsertEntry(Node* apNode, unsigned int& aruiSplit, EntryAccum& arAccum, const KeyT& arKey,
                     const ValueT& arValue, FunctorT& arFunctor, bool abOnlyIfNotPresent);

    template <class HandlerT>
    bool InsertEntry(Node*& arpRoot, const KeyT& arKey, const ValueT& arValue, HandlerT& arPrevious,
                     bool abOnlyIfNotPresent)
    {
        Node* proot = arpRoot;
        EntryAccum accum;
        unsigned int uisplit = 0;
        PreviousValueInvokedDetect<HandlerT> functor(arPrevious);
        const bool bresult = InsertEntry(proot, uisplit, accum, arKey, arValue, functor, abOnlyIfNotPresent);
        if (uisplit)
        {
            Node* pnewRoot = NewNode();
            pnewRoot->uiUsedEntries = 1;
            pnewRoot->pNodes[0] = proot;
            pnewRoot->SetFromAccum(0, accum);
            arpRoot = pnewRoot;
        }
        uiActiveEntry += functor.uiUniqueKey;
        return bresult;
    }

    template <class HandlerT>
    bool InsertEntryAtRoot(const KeyT& arKey, const ValueT& arValue, HandlerT& arPrevious, bool abOnlyIfNotPresent)
    {
        if (!pRoot)
        {
            pRoot = NewNode();
            pRoot->SetLeftEntryNode(0, nullptr);
        }
        return InsertEntry(pRoot, arKey, arValue, arPrevious, abOnlyIfNotPresent);
    }

    template <class FunctorT>
    void ClearNode(Node** appNode, FunctorT& arFunctor, bool abFreeMemory)
    {
        Node* pnode = *appNode;
        if (pnode)
        {
            const unsigned int uiused = pnode->uiUsedEntries;
            if (uiused)
            {
                // the child to the left of every entry, then the rightmost one
                Node** ppchild = pnode->pNodes;
                for (unsigned int i = uiused; i; i--)
                    ClearNode(ppchild++, arFunctor, abFreeMemory);
                ClearNode(ppchild, arFunctor, abFreeMemory);

            }
            DeleteNode(pnode, abFreeMemory);
        }
        *appNode = nullptr;
    }

    Node* NewNode()
    {
        Node* pnode = pAvailNodes;
        if (pnode)
        {
            pAvailNodes = pnode->pNodes[0];
        }
        else
        {
            pnode = static_cast<Node*>(AllocT::Allocate(NodeBytes));
            uiAllocatedSize += EntryCount;
        }
        pnode->pNodes[0] = nullptr;
        pnode->uiUsedEntries = 0;
        return pnode;
    }

    void DeleteNode(Node* apNode, bool abFreeMemory)
    {
        if (abFreeMemory)
        {
            AllocT::Deallocate(apNode);
            uiAllocatedSize -= EntryCount;
        }
        else
        {
            apNode->pNodes[0] = pAvailNodes;
            apNode->uiUsedEntries = 0;
            pAvailNodes = apNode;
        }
    }

    unsigned int uiActiveEntry;    // 08
    unsigned int uiAllocatedSize;  // 0C
    Node* pRoot;                   // 10
    Node* pAvailNodes;             // 18
};

template <class KeyT, class ValueT, class TableT>
struct BSTHashMapTraits
{
    typedef KeyT key_type;
    typedef ValueT mapped_type;
    typedef TableT TableType;
};

template <class TraitsT>
class BSTHashMapBase : public TraitsT, private TraitsT::TableType
{
public:
    typedef typename TraitsT::key_type key_type;
    typedef typename TraitsT::mapped_type mapped_type;

    bool SetAtIfNotPresent(const key_type& arKey, const mapped_type& arValue, mapped_type& arPrevious)
    {
        return this->SetAtIfNotPresentImpl(arKey, arValue, arPrevious);
    }
    bool SetAtIfNotPresent(const key_type& arKey, const mapped_type& arValue)
    {
        return this->SetAtIfNotPresentImpl(arKey, arValue);
    }
    void Clear(bool abFreeMemory) { this->ClearImpl(abFreeMemory); }
};

template <class KeyT, class ValueT, class EntryT, class AllocT, unsigned int NodeBytes, bool abFreeMemoryOnClear>
class BSTBTree
    : public BSTHashMapBase<
          BSTHashMapTraits<KeyT, ValueT, BSTBTreePolicy<KeyT, ValueT, EntryT, AllocT, NodeBytes, abFreeMemoryOnClear> > >
{
};

template <class T>
class BSTScrapSet
{
public:
    struct Entry
    {
        T Elem;
    };

    bool AddElementUnique(const T& arElement) { return Map.SetAtIfNotPresent(arElement, arElement); }
    void Clear(bool abFreeMemory) { Map.Clear(abFreeMemory); }

    BSTBTree<T, T, Entry, BSTObjectArenaScrapAlloc, 128, false> Map;
};

template <class T, class AllocatorT = BSTArrayHeapAllocator>
class BSTArray : public AllocatorT, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return data[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }
    unsigned int QSize() const { return size; }
};

class BSMeshCombiner
{
public:
    struct ShapeEntry
    {
        NiPointer<BSTriShape> spShape;  // 0
        unsigned short uiOffset;        // 8
        unsigned int uiPrimCount;       // C
    };

    struct DescEntry
    {
        unsigned __int64 uldesc;          // 00
        BSTArray<ShapeEntry> shapes[3];   // 08
        unsigned int uiNumVerts;          // 50
        float fExtraLeafAnimData[2];      // 54
        bool bHasExtraLeafAnimData;       // 5C
    };

    BSTriShape* CombineSameFormat(const DescEntry& Entry);

private:
    BSTArray<DescEntry> entries;                // 00
    BSTArray<NiPointer<BSTriShape> > markers;   // 18
    bool bGenerateExtra;                        // 30
};


BSTriShape* BSMeshCombiner::CombineSameFormat(const DescEntry& Entry)
{
    BSTriShape* pfirstShape = nullptr;
    for (unsigned int i = 0; i < 3; i++)
    {
        if (Entry.shapes[i].QSize() > 0)
        {
            pfirstShape = Entry.shapes[i][0].spShape;
            break;
        }
    }


    unsigned int uitotalPrims = 0;
    unsigned int uitotalVerts = 0;
    unsigned int uipositionOffset = 0;
    const unsigned __int64 uldesc = Entry.uldesc;
    unsigned __int64 ulnewdesc = uldesc;
    const bool bwiden = BSGeometry::CalculateVertexSize1(uldesc) == 0;
    if (bwiden)
    {
        // the position grows from four halves to four floats; every attribute behind it moves up
        uipositionOffset = 8;
        BSGeometry::SetVertexSize(ulnewdesc, BSGeometry::CalculateVertexSize(uldesc) + 8);
        BSGeometry::SetVertexAttributeStream(ulnewdesc, 0, 1);
        if (BSGeometry::HasVertexAttribute(uldesc, 1))
            BSGeometry::SetVertexAttributeOffset(ulnewdesc, 1, BSGeometry::CalculateVertexAttributeOffset(uldesc, 1) + 8);
        if (BSGeometry::HasVertexAttribute(uldesc, 2))
            BSGeometry::SetVertexAttributeOffset(ulnewdesc, 2, BSGeometry::CalculateVertexAttributeOffset(uldesc, 2) + 8);
        if (BSGeometry::HasVertexAttribute(uldesc, 3))
            BSGeometry::SetVertexAttributeOffset(ulnewdesc, 3, BSGeometry::CalculateVertexAttributeOffset(uldesc, 3) + 8);
        if (BSGeometry::HasVertexAttribute(uldesc, 4))
            BSGeometry::SetVertexAttributeOffset(ulnewdesc, 4, BSGeometry::CalculateVertexAttributeOffset(uldesc, 4) + 8);
        if (BSGeometry::HasVertexAttribute(uldesc, 5))
            BSGeometry::SetVertexAttributeOffset(ulnewdesc, 5, BSGeometry::CalculateVertexAttributeOffset(uldesc, 5) + 8);
        if (BSGeometry::HasVertexAttribute(uldesc, 6))
            BSGeometry::SetVertexAttributeOffset(ulnewdesc, 6, BSGeometry::CalculateVertexAttributeOffset(uldesc, 6) + 8);
        if (BSGeometry::HasVertexAttribute(uldesc, 7))
            BSGeometry::SetVertexAttributeOffset(ulnewdesc, 7, BSGeometry::CalculateVertexAttributeOffset(uldesc, 7) + 8);
        if (BSGeometry::HasVertexAttribute(uldesc, 8))
            BSGeometry::SetVertexAttributeOffset(ulnewdesc, 8, BSGeometry::CalculateVertexAttributeOffset(uldesc, 8) + 8);
        if (BSGeometry::HasVertexAttribute(uldesc, 9))
            BSGeometry::SetVertexAttributeOffset(ulnewdesc, 9, BSGeometry::CalculateVertexAttributeOffset(uldesc, 9) + 8);
    }

    BSPackedCombinedGeomDataExtra* pextra = nullptr;
    BSPackedCombinedSharedGeomDataExtra* psharedExtra = nullptr;
    if (bGenerateExtra)
    {
        if (BSMeshCombinerUtility::GetSharedExtraBuilder())
        {
            psharedExtra = new BSPackedCombinedSharedGeomDataExtra;
            pextra = psharedExtra;
        }
        else
        {
            pextra = new BSPackedCombinedGeomDataExtra;
        }
        if (Entry.bHasExtraLeafAnimData)
            pextra->SetLeafAnimParams(Entry.fExtraLeafAnimData[0], Entry.fExtraLeafAnimData[1]);
    }

    // count every distinct shape once
    BSTScrapSet<const BSTriShape*> added;
    for (unsigned int i = 0; i < 3; i++)
    {
        for (unsigned int j = 0; j < Entry.shapes[i].QSize(); j++)
        {
            BSTriShape* pshape = Entry.shapes[i][j].spShape;
            uitotalPrims += Entry.shapes[i][j].uiPrimCount;
            if (added.AddElementUnique(pshape))
            {
                uitotalVerts += pshape->VertexCount;
                if (pextra)
                    pextra->AddShape(pshape);
            }
        }
    }
    if (psharedExtra)
        BSMeshCombinerUtility::GetSharedExtraBuilder()->Build(*psharedExtra);

    const unsigned int uioldVertexSize = BSGeometry::CalculateVertexSize(uldesc);
    const unsigned int uinewVertexSize = BSGeometry::CalculateVertexSize(ulnewdesc);
    unsigned int uidataSize = uinewVertexSize * uitotalVerts;
    BSMeshCombinerUtility::AutoBuffer vbab(uidataSize);
    unsigned char* pvertexWrite = static_cast<unsigned char*>(vbab.QPtr());
    void* pvertexData = vbab.QPtr();
    BSMeshCombinerUtility::AutoBuffer ibab(uitotalPrims * 3 * sizeof(short));
    unsigned int plodLevels[3] = { 0 };
    unsigned short usindexOffset = 0;
    unsigned int uitotalIndices = 0;
    unsigned short* pindexWrite = static_cast<unsigned short*>(ibab.QPtr());
    {
        BSTBTree<const void*, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, false> mesh_offsets;


        for (unsigned int i = 0; i < 3; i++)
        {
            const BSTArray<ShapeEntry>& rshapes = Entry.shapes[i];
            for (unsigned int j = 0; j < rshapes.QSize(); j++)
            {
                BSTriShape* pshape = rshapes[j].spShape;
                BSGraphics::TriShapeDataAccess* paccess = BSGraphics_Renderer_GetTriShapeDataAccess_TriShape(&BSGraphics_gRenderer, pshape->QRendererData(), true);
                const unsigned char* psourceVerts = static_cast<const unsigned char*>(paccess->pData);
                const unsigned short* psourceIndices =
                    paccess->pQuery ? reinterpret_cast<const unsigned short*>(psourceVerts + paccess->uiVBSize)
                                    : paccess->pIndices;
                unsigned short uicurrentIndexOffset = 0;
                if (mesh_offsets.SetAtIfNotPresent(pshape, usindexOffset, uicurrentIndexOffset))
                {
                    const unsigned int uinumVerts = pshape->VertexCount;
                    const unsigned int uioldBytes = uinumVerts * uioldVertexSize;
                    const unsigned int uinewBytes = uinewVertexSize * uinumVerts;
                    if (bwiden)
                    {
                        for (unsigned int k = 0; k < uinumVerts; k++)
                        {
                            memcpy_s(pvertexWrite + ((size_t)(k * uinewVertexSize) + uipositionOffset), uioldVertexSize,
                                     psourceVerts + k * uioldVertexSize, uioldVertexSize);
                        }
                    }
                    else
                    {
                        memcpy_s(pvertexWrite, uioldBytes, psourceVerts, uioldBytes);
                    }
                    pvertexWrite += uinewBytes;
                    uicurrentIndexOffset = usindexOffset;
                    usindexOffset += uinumVerts;
                }

                const unsigned int uinumIndices = rshapes[j].uiPrimCount * 3;
                uitotalIndices += uinumIndices;
                const unsigned int uiindexBytes = uinumIndices * 2;
                memcpy_s(pindexWrite, uiindexBytes, psourceIndices + rshapes[j].uiOffset, uiindexBytes);
                for (unsigned int k = 0; k < uinumIndices; k++)
                    pindexWrite[k] += uicurrentIndexOffset;
                pindexWrite += uinumIndices;
                BSGraphics_gRenderer.ReleaseTriShapeDataAccess(paccess);
                plodLevels[i] += rshapes[j].uiPrimCount;
            }
        }
    }

    // unpack positions (and the bitangent's x that rides with them), normals, tangents and colours to floats
    BSMeshCombinerUtility::AutoBuffer positionab(uitotalVerts * sizeof(NiPoint3));
    BSMeshCombinerUtility::AutoBuffer normalab(uitotalVerts * 3 * sizeof(NiPoint3));
    NiPoint3* ppositions = static_cast<NiPoint3*>(positionab.QPtr());
    const unsigned char* ppositionData = static_cast<const unsigned char*>(vbab.QPtr()) + uipositionOffset;
    NiPoint3* pnormals = static_cast<NiPoint3*>(normalab.QPtr());
    DirectX::PackedVector::XMConvertHalfToFloatStream(
        &ppositions->x, sizeof(NiPoint3), reinterpret_cast<const DirectX::PackedVector::HALF*>(ppositionData),
        uinewVertexSize, uitotalVerts);
    DirectX::PackedVector::XMConvertHalfToFloatStream(
        &ppositions->y, sizeof(NiPoint3), reinterpret_cast<const DirectX::PackedVector::HALF*>(ppositionData + 2),
        uinewVertexSize, uitotalVerts);
    DirectX::PackedVector::XMConvertHalfToFloatStream(
        &ppositions->z, sizeof(NiPoint3), reinterpret_cast<const DirectX::PackedVector::HALF*>(ppositionData + 4),
        uinewVertexSize, uitotalVerts);
    NiPoint3* pbitangents = &pnormals[uitotalVerts * 2];
    DirectX::PackedVector::XMConvertHalfToFloatStream(
        &pbitangents->x, sizeof(NiPoint3), reinterpret_cast<const DirectX::PackedVector::HALF*>(ppositionData + 6),
        uinewVertexSize, uitotalVerts);

    if (BSGeometry::HasVertexAttribute(ulnewdesc, 3))
    {
        const unsigned int uioff = pfirstShape->GetVertexAttributeOffset(3);
        BSGraphics::Utility::ConvertUByteToFloatStream(&pnormals->x, 3, ppositionData + uioff, uinewVertexSize, uitotalVerts,
                                                       -1.0f, 1.0f, nullptr);
        BSGraphics::Utility::ConvertUByteToFloatStream(&pnormals->y, 3, ppositionData + uioff + 1, uinewVertexSize,
                                                       uitotalVerts, -1.0f, 1.0f, nullptr);
        BSGraphics::Utility::ConvertUByteToFloatStream(&pnormals->z, 3, ppositionData + uioff + 2, uinewVertexSize,
                                                       uitotalVerts, -1.0f, 1.0f, nullptr);
        BSGraphics::Utility::ConvertUByteToFloatStream(&pbitangents->y, 3, ppositionData + uioff + 3, uinewVertexSize,
                                                       uitotalVerts, -1.0f, 1.0f, nullptr);
    }
    if (BSGeometry::HasVertexAttribute(ulnewdesc, 4))
    {
        const unsigned int uioff = pfirstShape->GetVertexAttributeOffset(4);
        BSGraphics::Utility::ConvertUByteToFloatStream(&pnormals[uitotalVerts].x, 3, ppositionData + uioff, uinewVertexSize, uitotalVerts,
                                                       -1.0f, 1.0f, nullptr);
        BSGraphics::Utility::ConvertUByteToFloatStream(&pnormals[uitotalVerts].y, 3, ppositionData + uioff + 1, uinewVertexSize,
                                                       uitotalVerts, -1.0f, 1.0f, nullptr);
        BSGraphics::Utility::ConvertUByteToFloatStream(&pnormals[uitotalVerts].z, 3, ppositionData + uioff + 2, uinewVertexSize,
                                                       uitotalVerts, -1.0f, 1.0f, nullptr);
        BSGraphics::Utility::ConvertUByteToFloatStream(&pbitangents->z, 3, ppositionData + uioff + 3, uinewVertexSize,
                                                       uitotalVerts, -1.0f, 1.0f, nullptr);
    }

    BSShaderProperty* pshaderProperty = pfirstShape->QShaderProperty();
    BSMeshCombinerUtility::AutoBuffer colorab(uitotalVerts * sizeof(NiColorA));

    NiColorA* pcolors = static_cast<NiColorA*>(colorab.QPtr());
    // vertex colours are baked only for a lighting shader whose property has them switched on (flag 4)
    const bool bvertexColors =
        pshaderProperty->GetFlag(4) && !bGenerateExtra && pshaderProperty->GetRTTI() == &BSLightingShaderProperty_ms_RTTI;
    if (bvertexColors)
    {
        if (BSGeometry::HasVertexAttribute(ulnewdesc, 5))
        {
            const unsigned int uioff = pfirstShape->GetVertexAttributeOffset(5);
            BSGraphics::Utility::ConvertUByteToFloatStream(&pcolors->r, 4, ppositionData + uioff, uinewVertexSize, uitotalVerts,
                                                           0.0f, 1.0f, nullptr);
            BSGraphics::Utility::ConvertUByteToFloatStream(&pcolors->g, 4, ppositionData + uioff + 1, uinewVertexSize,
                                                           uitotalVerts, 0.0f, 1.0f, nullptr);
            BSGraphics::Utility::ConvertUByteToFloatStream(&pcolors->b, 4, ppositionData + uioff + 2, uinewVertexSize,
                                                           uitotalVerts, 0.0f, 1.0f, nullptr);
            BSGraphics::Utility::ConvertUByteToFloatStream(&pcolors->a, 4, ppositionData + uioff + 3, uinewVertexSize,
                                                           uitotalVerts, 0.0f, 1.0f, nullptr);
        }
        else
        {
            for (unsigned int k = 0; k < uitotalVerts; k++)
                pcolors[k] = NiColorA_WHITE;
        }
    }

    // move every distinct shape's vertices into world space with its own transform
    unsigned int uivertexIndex = 0;
    added.Clear(false);
    for (unsigned int i = 0; i < 3; i++)
    {
        const BSTArray<ShapeEntry>& rshapes = Entry.shapes[i];
        for (unsigned int j = 0; j < rshapes.QSize(); j++)
        {
            BSTriShape* pshape = rshapes[j].spShape;
            if (added.AddElementUnique(pshape))
            {
                const unsigned int uinumVerts = pshape->VertexCount;
                NiTransform trans(rshapes[j].spShape->GetWorldTransform());
                BSShaderMaterial* pmaterial = rshapes[j].spShape->QShaderProperty()->pMaterial;
                BSLightingShaderMaterialBase* plightingMaterial = nullptr;
                if (bvertexColors)
                {
                    if (pmaterial->GetType() == 2)
                        plightingMaterial = static_cast<BSLightingShaderMaterialBase*>(pmaterial);
                }
                for (unsigned int k = 0; k < uinumVerts; k++)
                {
                    NiPoint3 newPos;
                    NiPoint3_TransformPoint(&ppositions[uivertexIndex + k], trans, newPos);
                    ppositions[uivertexIndex + k] = newPos;
                    pnormals[uivertexIndex + k] = trans.m_Rotate * pnormals[uivertexIndex + k];
                    pnormals[uivertexIndex + k + uitotalVerts] = trans.m_Rotate * pnormals[uivertexIndex + k + uitotalVerts];
                    pnormals[uivertexIndex + k + uitotalVerts * 2] = trans.m_Rotate * pnormals[uivertexIndex + k + uitotalVerts * 2];
                    if (plightingMaterial)
                    {
                        pcolors[uivertexIndex + k].r *= plightingMaterial->fLookupScale;
                        pcolors[uivertexIndex + k].g *= plightingMaterial->fLookupScale;
                        pcolors[uivertexIndex + k].b *= plightingMaterial->fLookupScale;
                    }
                }
                uivertexIndex += uinumVerts;
            }
        }
    }

    // recentre the positions on their bound
    NiBound b;
    b.ComputeFromData(uitotalVerts, ppositions);
    for (unsigned int k = 0; k < uitotalVerts; k++)
        ppositions[k] -= b.GetCenter();

    // pack everything again
    if (bwiden)
    {
        float* pdest = static_cast<float*>(vbab.QPtr());
        for (unsigned int k = 0; k < uitotalVerts; k++)
        {
            *reinterpret_cast<NiPoint3*>(pdest) = ppositions[k];
            pdest[3] = pbitangents[k].x;

            pdest = reinterpret_cast<float*>(reinterpret_cast<unsigned char*>(pdest) + uinewVertexSize);
        }
    }
    else
    {
        DirectX::PackedVector::HALF* pdest = static_cast<DirectX::PackedVector::HALF*>(vbab.QPtr());
        DirectX::PackedVector::XMConvertFloatToHalfStream(pdest, uioldVertexSize, &ppositions->x, sizeof(NiPoint3),
                                                          uitotalVerts);
        DirectX::PackedVector::XMConvertFloatToHalfStream(pdest + 1, uioldVertexSize, &ppositions->y,
                                                          sizeof(NiPoint3), uitotalVerts);
        DirectX::PackedVector::XMConvertFloatToHalfStream(pdest + 2, uioldVertexSize, &ppositions->z,
                                                          sizeof(NiPoint3), uitotalVerts);
        DirectX::PackedVector::XMConvertFloatToHalfStream(pdest + 3, uioldVertexSize, &pbitangents->x,
                                                          sizeof(NiPoint3), uitotalVerts);
    }
    if (BSGeometry::HasVertexAttribute(ulnewdesc, 3))
    {
        unsigned char* pdest =
            static_cast<unsigned char*>(vbab.QPtr()) + BSGeometry::CalculateVertexAttributeOffset(ulnewdesc, 3);
        BSGraphics::Utility::ConvertFloatToUByteStream(pdest, uinewVertexSize, &pnormals->x, sizeof(NiPoint3),
                                                       uitotalVerts, -1.0f, 1.0f, nullptr);
        BSGraphics::Utility::ConvertFloatToUByteStream(pdest + 1, uinewVertexSize, &pnormals->y, sizeof(NiPoint3),
                                                       uitotalVerts, -1.0f, 1.0f, nullptr);
        BSGraphics::Utility::ConvertFloatToUByteStream(pdest + 2, uinewVertexSize, &pnormals->z, sizeof(NiPoint3),
                                                       uitotalVerts, -1.0f, 1.0f, nullptr);
        BSGraphics::Utility::ConvertFloatToUByteStream(pdest + 3, uinewVertexSize, &pbitangents->y, sizeof(NiPoint3),
                                                       uitotalVerts, -1.0f, 1.0f, nullptr);
    }
    if (BSGeometry::HasVertexAttribute(ulnewdesc, 4))
    {
        NiPoint3* ptangents = &pnormals[uitotalVerts];
        unsigned char* pdest =
            static_cast<unsigned char*>(vbab.QPtr()) + BSGeometry::CalculateVertexAttributeOffset(ulnewdesc, 4);
        BSGraphics::Utility::ConvertFloatToUByteStream(pdest, uinewVertexSize, &ptangents->x, sizeof(NiPoint3),
                                                       uitotalVerts, -1.0f, 1.0f, nullptr);
        BSGraphics::Utility::ConvertFloatToUByteStream(pdest + 1, uinewVertexSize, &ptangents->y, sizeof(NiPoint3),
                                                       uitotalVerts, -1.0f, 1.0f, nullptr);
        BSGraphics::Utility::ConvertFloatToUByteStream(pdest + 2, uinewVertexSize, &ptangents->z, sizeof(NiPoint3),
                                                       uitotalVerts, -1.0f, 1.0f, nullptr);
        BSGraphics::Utility::ConvertFloatToUByteStream(pdest + 3, uinewVertexSize, &pbitangents->z, sizeof(NiPoint3),
                                                       uitotalVerts, -1.0f, 1.0f, nullptr);
    }
    if (bvertexColors)
    {
        if (BSGeometry::HasVertexAttribute(ulnewdesc, 5))
        {
            const unsigned int uioff = BSGeometry::CalculateVertexAttributeOffset(ulnewdesc, 5);
            BSGraphics::Utility::ConvertFloatToUByteStream(static_cast<unsigned char*>(vbab.QPtr()) + uioff, uinewVertexSize, &pcolors->r, sizeof(NiColorA),
                                                           uitotalVerts, 0.0f, 1.0f, nullptr);
            BSGraphics::Utility::ConvertFloatToUByteStream(static_cast<unsigned char*>(vbab.QPtr()) + uioff + 1, uinewVertexSize, &pcolors->g, sizeof(NiColorA),
                                                           uitotalVerts, 0.0f, 1.0f, nullptr);
            BSGraphics::Utility::ConvertFloatToUByteStream(static_cast<unsigned char*>(vbab.QPtr()) + uioff + 2, uinewVertexSize, &pcolors->b, sizeof(NiColorA),
                                                           uitotalVerts, 0.0f, 1.0f, nullptr);
            BSGraphics::Utility::ConvertFloatToUByteStream(static_cast<unsigned char*>(vbab.QPtr()) + uioff + 3, uinewVertexSize, &pcolors->a, sizeof(NiColorA),
                                                           uitotalVerts, 0.0f, 1.0f, nullptr);
        }
        else
        {
            // the format had no colours: a new buffer with four more bytes per vertex takes them
            uidataSize = (uinewVertexSize + 4) * uitotalVerts;
            BSMeshCombinerUtility::AutoBuffer newvbab(uidataSize);
            pvertexData = newvbab.QPtr();
            ulnewdesc = BSGraphics::Utility::InsertVertexColors(static_cast<const unsigned char*>(vbab.QPtr()),
                                                                ulnewdesc, uitotalVerts, pcolors,
                                                                static_cast<unsigned char*>(newvbab.QPtr()));
            vbab = std::move(newvbab);
            pshaderProperty->SetFlag(37, true);
        }
    }

    unsigned int uitotalSize = uidataSize;
    BSGraphics::TriShape* ptriShape = BSGraphics_gRenderer.CreateTriShape(
        uitotalSize, pvertexData, ulnewdesc, static_cast<unsigned short*>(ibab.QPtr()), uitotalIndices);

    BSTriShape* pnewShape;
    if (plodLevels[1] == 0 && plodLevels[2] == 0)
        pnewShape = new BSTriShape(ptriShape, ulnewdesc, uitotalVerts, uitotalPrims);
    else
        pnewShape = IRendererResourceManager_pInstance->CreateMeshLODTriShape(plodLevels, 3, ulnewdesc, uitotalVerts, uitotalPrims, ptriShape);

    pnewShape->kModelBound.SetRadius(b.GetRadius());
    pnewShape->SetTranslate(b.GetCenter());
    if (bvertexColors)
    {
        BSShaderMaterial* pmaterial = pshaderProperty->pMaterial->Create();
        pmaterial->CopyMembers(pshaderProperty->pMaterial);
        static_cast<BSLightingShaderMaterialBase*>(pmaterial)->fLookupScale = 1.0f;
        pshaderProperty->SetMaterial(pmaterial, false);
        delete pmaterial;
    }
    BSShaderProperty* pnewProperty = static_cast<BSShaderProperty*>(pshaderProperty->Clone());
    if (pnewProperty)
        pnewProperty->SetupGeometry(pnewShape);
    pnewShape->spProperties[1] = pnewProperty;
    if (pfirstShape->spProperties[0])
        pnewShape->AttachProperty(static_cast<NiAlphaProperty*>(pfirstShape->spProperties[0]->Clone()));

    BSGraphics::WaitBufferUntilReady(ptriShape->pVB, false);
    BSGraphics::WaitBufferUntilReady(ptriShape->pIB, false);
    if (pextra)
    {
        pextra->SetVertexDesc(ulnewdesc);
        pnewShape->AddExtraData(pextra);
        pnewShape->m_uFlags.SetBit(true, 0x200);
    }
    NiUpdateData u;
    pnewShape->Update(u);
    return pnewShape;
}
