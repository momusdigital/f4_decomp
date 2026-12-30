#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSReadWriteLock.h"
#include "BSFixedString.h"
#include "NiExtraData.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <string.h>
#include "NiPointer.h"
#include "shared/NiTFlags.h"

// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, I0, ...) are ours; bytes no
// member names are gaps named by their offset)
class BSCombinedTriShape;
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSGeometrySegmentData;
class BSLines;
class BSMergeInstancedTriShape;
class BSMultiBoundNode;
class BSMultiIndexTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiAVObject;
class NiAlphaProperty;
class NiCollisionObject;
class NiCloningProcess;
class NiControllerManager;
class NiCullingProcess;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiObjectNET;
class NiParticleSystem;
class NiParticles;
class NiProperty;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;
class PerformOpFunc;
class bhkBlendCollisionObject;   // no PDB type record: the class key is not known
class bhkLimitedHingeConstraint;   // no PDB type record: the class key is not known
class bhkNPCollisionObject;
class bhkNiCollisionObject;   // no PDB type record: the class key is not known
class bhkRigidBody;   // no PDB type record: the class key is not known
namespace BSGraphics
{
    class IndexBuffer;
}
namespace BSSkin
{
    class Instance;
}

// src: PDB 1.10.155 (base, the destructor, the constructors, the copy assignment, virtual slots 2 to 39 (overload groups in descending slot order), static members, the size, 0x10)
// src: PDB 1.10.155 (the scoped read-lock guard: takes the read lock, releases it at scope exit)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : lock(apLock) { lock->LockForRead(); }
    ~BSAutoReadLock() { if (lock) lock->UnlockRead(); }

private:
    BSReadWriteLock* lock;
};

// src: PDB 1.10.155 (the class, its members, GetSize and GetAt with their parameters; the size, 0x20)
class NiExtraDataContainer
{
public:
    unsigned int GetSize() const
    {
        BSAutoReadLock lock(&Lock);
        return ExtraA.size;
    }

    NiExtraData* GetAt(unsigned short auiIndex) const
    {
        BSAutoReadLock lock(&Lock);
        return static_cast<const NiPointer<NiExtraData>*>(ExtraA.QBuffer())[auiIndex];
    }

    BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator> ExtraA;
    mutable BSReadWriteLock Lock;
};



// src: PDB 1.10.155 (base, the destructor, the constructor, static members, the members, the size, 0x28)
namespace BSContainer
{
    enum ForEachResult : int
    {
        Stop = 0,
        Continue = 1
    };
}

class NiObjectNET : public NiObject
{
public:
    enum CopyType;

protected:
    NiObjectNET();

public:
    virtual ~NiObjectNET();

    // NiObjectNET::SetName (src: PDB 1.10.155): the shared map has no name at this address.
    void SetName(const BSFixedString& strName);
    bool AddExtraData(NiExtraData* pkExtra);

    unsigned short GetExtraDataSize() const
    {
        return pExtra ? static_cast<unsigned short>(pExtra->GetSize()) : 0;
    }

    NiExtraData* GetExtraDataAt(unsigned short usExtraDataIndex) const
    {
        return pExtra ? pExtra->GetAt(usExtraDataIndex) : 0;
    }

    // src: PC_PDB_2019 (NiObjectNET::ForEachExtraData)
    template <class TFunctor>
    BSContainer::ForEachResult ForEachExtraData(const TFunctor& aFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (unsigned short i = 0; eResult == BSContainer::Continue && i < GetExtraDataSize(); ++i)
        {
            NiExtraData* pkextra = GetExtraDataAt(i);
            if (pkextra)
                eResult = aFunctor(pkextra);
        }
        return eResult;
    }

    static const NiRTTI ms_RTTI;
    static NiObjectNET::CopyType ms_eCopyType;

    static char ms_cAppendCharacter;

    BSFixedString m_kName;              // 10
    uint64_t m_spControllers_m_pObject;
    NiExtraDataContainer* pExtra;       // 20
};

// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slots 40 to 57 (overload groups in descending slot order), parameter names, static members, the size, 0x120, gaps named by their offset)
class NiAVObject : public NiObjectNET
{
protected:
    NiAVObject();

public:
    virtual ~NiAVObject();
    virtual void UpdateControllers(NiUpdateData& arData);
    virtual void PerformOp(PerformOpFunc& arOperation);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool bAppCulled);
    virtual NiAVObject* GetObjectByName(const BSFixedString& kName);
    virtual void SetSelectiveUpdateFlags(bool& bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool& bRigid);
    virtual void UpdateDownwardPass(NiUpdateData& arData, unsigned int uFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData& arData, unsigned int uFlags);
    virtual void UpdateRigidDownwardPass(NiUpdateData& arData, unsigned int uFlags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData* apData);
    virtual void UpdateTransformAndBounds(NiUpdateData& arData);
    virtual void UpdateTransforms(NiUpdateData& arData);
    virtual void PreAttachUpdate(NiNode* pEventualParent, NiUpdateData& arData);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess&);

    void CopyTransforms(const NiAVObject* pkSrc);

    static void* operator new(unsigned __int64 blocksize)
    {
        return MemoryManager::Instance().Allocate(blocksize, 16, true);
    }
    static void operator delete(void* ptr);

    static const NiRTTI ms_RTTI;
    static const unsigned __int64 APP_CULLED_MASK;
    static const unsigned __int64 SELECTIVE_UPDATE_MASK;
    static const unsigned __int64 SELECTIVE_XFORMS_MASK;
    static const unsigned __int64 SELECTIVE_CONTROLLER_MASK;
    static const unsigned __int64 SELECTIVE_RIGID_MASK;
    static const unsigned __int64 DISPLAY_OBJECT_MASK;
    static const unsigned __int64 DISABLE_SORTING;
    static const unsigned __int64 SELECTIVE_XFORMS_OVERRIDE_MASK;
    static const unsigned __int64 SAVE_EXTERNAL_GEOMDATA;
    static const unsigned __int64 NO_DECALS;
    static const unsigned __int64 ALWAYS_DRAW;
    static const unsigned __int64 MESH_LOD;
    static const unsigned __int64 FIXED_BOUND;
    static const unsigned __int64 TOP_FADENODE;
    static const unsigned __int64 IGNORE_FADE;
    static const unsigned __int64 NO_ANIMSYNC_X;
    static const unsigned __int64 NO_ANIMSYNC_Y;
    static const unsigned __int64 NO_ANIMSYNC_Z;
    static const unsigned __int64 NO_ANIMSYNC_S;
    static const unsigned __int64 SAVE_FLAG_MASK;
    static const unsigned __int64 NO_DISMEMBER;
    static const unsigned __int64 NO_DISMEMBER_VALIDITY;
    static const unsigned __int64 MATERIALS_APPLIED;
    static const unsigned __int64 OLD_MESH_LOD;
    static const unsigned __int64 HIGH_DETAIL;
    static const unsigned __int64 FORCE_UPDATE;
    static const unsigned __int64 PREPROCESSED_NODE;
    static const unsigned __int64 OBJECT_PREPARED_MASK;
    static const unsigned __int64 MANDATORY_UPDATE;
    static const unsigned __int64 SCENEGRAPH_CHANGE;
    static const unsigned __int64 WORLD_BOUND_CHANGE;
    static const unsigned __int64 MESHLOD_LEVEL_CHANGE;
    static const unsigned __int64 MESHLOD_USE_BOUND_SCALE;
    static const unsigned __int64 NEEDS_LIGHTING_UPDATE;
    static const unsigned __int64 NEEDS_CUSTOM_RENDER;
    static const unsigned __int64 INSTANCED;
    static const unsigned __int64 LOD_FADING_OUT;
    static const unsigned __int64 FADED_IN;
    static const unsigned __int64 FORCE_FADEOUT;
    static const unsigned __int64 NOT_VISIBLE;
    static const unsigned __int64 NOT_SHADOW_CASTER;
    static const unsigned __int64 NEEDS_RENDERER_DATA;
    static const unsigned __int64 ACCUMULATED;
    static const unsigned __int64 ALREADY_TRAVERSED;
    static const unsigned __int64 PICK_OFF;
    static const unsigned __int64 TRANS_IS_IDENTITY;
    static const unsigned __int64 HAS_PROPERTY_CONTROLLER;
    static const unsigned __int64 LOCKED_CHILDREN;
    static const unsigned __int64 NO_OCCLUSION;
    static const unsigned __int64 HAS_MOVING_SOUND;
    static const unsigned __int64 FIRST_PERSON_HIRES;
    static const unsigned __int64 DEFERRED_ATTACHES;
    static const unsigned __int64 FORCE_NO_LIGHTING_UPDATE;
    static NiBound NullBoundS;

    uint64_t m_pkParent;

    uint64_t unk030;

    uint64_t unk038;

    uint64_t unk040;

    uint64_t unk048;

    uint64_t unk050;

    uint64_t unk058;

    uint64_t unk060;

    uint64_t unk068;

    uint64_t unk070;

    uint64_t unk078;

    uint64_t unk080;

    uint64_t unk088;

    uint64_t unk090;

    uint64_t unk098;

    uint64_t unk0a0;

    uint64_t unk0a8;

    uint64_t unk0b0;

    uint64_t unk0b8;

    uint64_t unk0c0;

    uint64_t unk0c8;

    uint64_t unk0d0;

    uint64_t unk0d8;

    uint64_t unk0e0;

    uint64_t unk0e8;

    uint64_t unk0f0;

    uint64_t unk0f8;
    NiPointer<NiCollisionObject> m_spCollisionObject;            // 100
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;             // 108
    uint64_t uiUserData;

    uint64_t unk118;
};


// src: PDB 1.10.155 (base, the destructor, the constructors, virtual slots 58 to 65 (overload groups in descending slot order), parameter names, members at their offsets, static members, the size, 0x160)
class BSGeometry : public NiAVObject
{
protected:
    BSGeometry(void* apRendererData, unsigned __int64 auiVertexDesc);
public:
    BSGeometry();

    virtual ~BSGeometry();
    virtual void UpdatePropertyControllers(NiUpdateData& UpdateData);
    virtual BSGeometrySegmentData* GetSegmentData() const;
    virtual void SetSegmentData(BSGeometrySegmentData*);
    virtual BSGraphics::IndexBuffer* GetCustomIndexBuffer() const;
    virtual BSCombinedTriShape* IsBSCombinedTriShape();
    virtual BSMergeInstancedTriShape* IsBSMergeInstancedTriShape();
    virtual BSMultiIndexTriShape* IsMultiIndexTriShape();
    virtual unsigned int GetRenderableTris(unsigned int auiLODMode);

    unsigned __int64 GetVertexDesc() const;
    void SetSkinInstance(BSSkin::Instance* apSkinInstance);
    // BSGeometry::SetRendererData (src: PDB 1.10.155): the shared map has no name at this address.
    void SetRendererData(void* apRendererData);
    // BSGeometry::SetVertexDesc (src: PDB 1.10.155): the shared map has no name at this address.
    void SetVertexDesc(unsigned __int64 auiVertexDesc);

    static const NiRTTI ms_RTTI;

    NiBound kModelBound;
    NiPointer<NiProperty> spProperties[2];
    NiPointer<BSSkin::Instance> spSkinInstance;
    void* pRendererData;
    unsigned __int64 uiVertexDesc;
    unsigned char ucType;
    bool Registered;
};

// src: PDB 1.10.155 (base, the constructor and its parameters, the members, the size, 0x170)
class BSTriShape : public BSGeometry
{
public:
    BSTriShape(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount,
               unsigned int auiTriangleCount);

    unsigned int GetTriangleCount() const { return TriangleCount; }
    unsigned int GetVertexCount() const { return VertexCount; }
    unsigned int TriangleCount;     // 160
    unsigned short VertexCount;     // 164
    uint16_t unk166;

    uint64_t unk168;
};

// src: PDB 1.10.155 (base, the constructor and its parameters, the members, the size, 0x190)
class BSSubIndexTriShape : public BSTriShape
{
public:
    BSSubIndexTriShape(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount,
                       unsigned int auiTriangleCount, unsigned int auiSegmentCount);

    NiPointer<BSGeometrySegmentData> spSegmentData;   // 170
    BSGraphics::IndexBuffer* pCustomIndexBuffer;      // 178
    unsigned int uiNumCustomIndices;                  // 180
    uint32_t unk184;

    uint64_t unk188;
};

// src: PDB 1.10.155 (base, the members, the size, 0x1b0)
class BSDynamicTriShape : public BSTriShape
{
public:
    // BSDynamicTriShape::LockDynamicDataForRead (src: PDB 1.10.155): the shared map has no name at this address.
    const void* LockDynamicDataForRead();
    void UnlockDynamicData();

    uint64_t unk170;

    uint64_t unk178;

    uint64_t pDynamicData;

    uint64_t spSegments_m_pObject;

    uint64_t DynamicData_pVB;

    uint64_t unk198;

    uint64_t DynamicDrawData_pBuffer;

    uint64_t unk1a8;
};

// src: PDB 1.10.155 (base, the members, the size, 0x40)
class BSGeometrySegmentData : public NiObject
{
public:
    uint64_t spSharedData_pPtr;

    uint64_t pSegments;

    uint64_t pSegmentDrawData;

    uint64_t unk028;

    uint64_t unk030;

    uint64_t unk038;
};

// src: PDB 1.10.155 (base, virtual slots 40 and 41, the size, 0x28)
class NiProperty : public NiObjectNET
{
public:
    virtual ~NiProperty();
    virtual int Type() const = 0;
    virtual void Update(NiUpdateData&);
};

// src: PDB 1.10.155 (base, the size, 0x30)
class NiAlphaProperty : public NiProperty
{
public:
    uint64_t unk028;
};

// src: PDB 1.10.155 (base, virtual slot 42, the size, 0x28)
class NiShadeProperty : public NiProperty
{
public:
    virtual bool SetupGeometry(BSGeometry*);
};

// src: PDB 1.10.155 (base, virtual slots 40 to 43, the member, the size, 0x18)
class NiCollisionObject : public NiObject
{
public:
    virtual ~NiCollisionObject();
    virtual void SetSceneGraphObject(NiAVObject* pkSceneObject);
    virtual void UpdateWorldData(NiUpdateData&) = 0;
    virtual void Initialize(void*);
    virtual void Convert(unsigned int, void*);

    NiAVObject* m_pkSceneObject;   // 10
};

// src: PDB 1.10.155 (the members, Allocate and Deallocate with their parameters)
class ScrapHeap
{
public:
    void* Allocate(unsigned __int64 aSize, unsigned __int64 aAlignment);
    void Deallocate(void* apMem);
};

namespace BSGraphics
{
    // src: PDB 1.10.155 (the members, the size, 0x20)
    class TriShape
    {
    public:
        unsigned __int64 uiVertexDesc;   // 00
        uint64_t unk008;

        uint64_t spSharedData_pPtr;

        uint64_t unk018;
    };

    // src: PDB 1.10.155 (base, the size, 0x28)
    class DynamicTriShape : public TriShape
    {
    public:
        uint64_t pSegmentDrawData;
    };

    // src: PDB 1.10.155 (the members, the size, 0x38)
    class TriShapeDataAccess
    {
    public:
        uint64_t unk000;

        uint64_t unk008;

        uint64_t spSharedData_pPtr;

        uint64_t unk018;
        unsigned int uiVBSize;                 // 20
        uint32_t unk024;
        void* pData;                           // 28
        unsigned short* pIndices;              // 30
    };

    // src: PDB 1.10.155 (the size, 0x50)
    class VertexBuffer
    {
    public:
        uint64_t unk000;

        uint64_t unk008;

        uint64_t spSharedData_pPtr;

        uint64_t unk018;

        uint64_t pSegmentDrawData;

        uint64_t unk028;

        uint64_t unk030;

        uint64_t unk038;

        uint64_t unk040;

        uint64_t unk048;
    };

    // src: PDB 1.10.155 (the members the code uses; the size, 0x25d0)
    class Renderer
    {
    public:
        // BSGraphics::Renderer::GetTriShapeDataAccess (src: PDB 1.10.155): the shared map has no name at this address.
        TriShapeDataAccess* GetTriShapeDataAccess(TriShape* apTriShape, bool abWaitUntilReady);
        // BSGraphics::Renderer::GetDynamicTriShapeStaticDataAccess (src: PDB 1.10.155): the shared map has no name here.
        TriShapeDataAccess* GetDynamicTriShapeStaticDataAccess(DynamicTriShape* apTriShape, bool abWaitUntilReady);
        void ReleaseTriShapeDataAccess(TriShapeDataAccess* apTSDA);
        VertexBuffer* CreateVertexBuffer(unsigned int& auiDataSize, void* apData, unsigned int auiStride,
                                         unsigned __int64);
        void SetVertexBuffer(TriShape* apTriShape, VertexBuffer* apVB);

        // bytes 0x0 to 0x25d0: members not used by this function are not declared
    };
}

// src: PDB 1.10.155 (virtual slots 0 to 41; the code uses slot 41)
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
    virtual void unknownVirtual0a0();
    virtual void unknownVirtual0a8();
    virtual void unknownVirtual0b0();
    virtual void unknownVirtual0b8();
    virtual void unknownVirtual0c0();
    virtual void unknownVirtual0c8();
    virtual void unknownVirtual0d0();
    virtual void unknownVirtual0d8();
    virtual void unknownVirtual0e0();
    virtual void unknownVirtual0e8();
    virtual void unknownVirtual0f0();
    virtual void unknownVirtual0f8();
    virtual void unknownVirtual100();
    virtual void unknownVirtual108();
    virtual void unknownVirtual110();
    virtual void unknownVirtual118();
    virtual void unknownVirtual120();
    virtual void unknownVirtual128();
    virtual void unknownVirtual130();
    virtual void unknownVirtual138();
    virtual void unknownVirtual140();
    virtual void DecRefVertexBuffer(void*);
};

extern BSGraphics::Renderer BSGraphics_gRenderer;               // BSGraphics::gRenderer (src: PDB 1.10.155)
extern IRendererResourceManager* IRendererResourceManager_pInstance;          // IRendererResourceManager::pInstance (src: PDB 1.10.155)

namespace BSGraphics
{
    namespace Utility
    {
        // src: PC_PDB_2019 0x141d2d580
        BSTriShape* ConvertBSDynamicTriShapeToBSTriShape(BSDynamicTriShape* apTriShape)
        {
            BSTriShape* pgeom = 0;
            NiPointer<BSGeometrySegmentData> spsegments = apTriShape->GetSegmentData();
            if ((static_cast<TriShape*>(apTriShape->pRendererData)->uiVertexDesc & (1ULL << 44)) == 0)
            {
                unsigned __int64 uidesc = apTriShape->GetVertexDesc();
                unsigned int uivertstride = (apTriShape->uiVertexDesc << 2) & 0x3C;
                unsigned int uiposstride = (apTriShape->uiVertexDesc >> 2) & 0x3C;
                unsigned int uivertdatasize = apTriShape->VertexCount * uivertstride;
                unsigned int uiposdatasize = apTriShape->VertexCount * 8;
                unsigned int uitotalsize = uivertdatasize + uiposdatasize;

                void* pvertices = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(uitotalsize * 2, 8);

                TriShapeDataAccess* ptridata = apTriShape->ucType != 4
                    ? BSGraphics_gRenderer.GetTriShapeDataAccess(static_cast<TriShape*>(apTriShape->pRendererData), true)
                    : BSGraphics_gRenderer.GetDynamicTriShapeStaticDataAccess(static_cast<DynamicTriShape*>(apTriShape->pRendererData), true);

                uidesc &= 0xbfbfffffffffffffULL;
                uidesc |= 1ULL << 44;
                uidesc = ((static_cast<unsigned __int64>(static_cast<unsigned int>((uidesc << 2) & 0x3C) + 8) >> 2) & 0x3fffffffffffff0fULL) | (uidesc & 0xffffffffffffff00ULL);
                for (unsigned int i = 0; i < 9; ++i)
                {
                    unsigned int uioffset = static_cast<unsigned int>(uidesc >> (6 + i * 4)) & 0x3C;
                    if (uidesc & ((1ULL << (45 + i)) | (1ULL << (55 + i))))
                    {
                        uidesc = (static_cast<unsigned __int64>(uioffset + 8) << (6 + i * 4)) | (uidesc & ~(0xFULL << (8 + i * 4)));
                    }
                }
                if (!spsegments)
                {
                    pgeom = new BSTriShape(0, uidesc, apTriShape->GetVertexCount(), apTriShape->GetTriangleCount());
                }
                else
                {
                    BSSubIndexTriShape* psubindex = new BSSubIndexTriShape(0, uidesc, apTriShape->GetVertexCount(), apTriShape->GetTriangleCount(), 0);
                    psubindex->SetSegmentData(spsegments);
                    pgeom = psubindex;
                }

                const unsigned char* pstatic = static_cast<const unsigned char*>(ptridata->pData);
                const unsigned char* pdyn = static_cast<const unsigned char*>(apTriShape->LockDynamicDataForRead());
                unsigned char* pdest = static_cast<unsigned char*>(pvertices);
                for (unsigned int i = 0; i < apTriShape->VertexCount; ++i)
                {
                    memcpy_s(pdest, 8, pdyn, 8);
                    pdest += 8;
                    pdyn += uiposstride;
                    memcpy_s(pdest, uivertstride, pstatic, uivertstride);
                    pdest += uivertstride;
                    pstatic += uivertstride;
                }
                apTriShape->UnlockDynamicData();
                BSGraphics_gRenderer.ReleaseTriShapeDataAccess(ptridata);

                VertexBuffer* pvertexbuffer = BSGraphics_gRenderer.CreateVertexBuffer(uitotalsize, pvertices, 0, uidesc);
                MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pvertices);

                pgeom->SetSkinInstance(apTriShape->spSkinInstance);
                pgeom->AttachProperty(static_cast<NiAlphaProperty*>(static_cast<NiProperty*>(apTriShape->spProperties[0])));
                NiProperty* pkproperty = apTriShape->spProperties[1];
                if (pkproperty)
                    static_cast<NiShadeProperty*>(pkproperty)->SetupGeometry(pgeom);
                pgeom->spProperties[1] = pkproperty;
                pgeom->CopyTransforms(apTriShape);
                pgeom->SetName(apTriShape->m_kName);

                NiCollisionObject* pcol = apTriShape->m_spCollisionObject;
                pgeom->m_spCollisionObject = pcol;
                if (pgeom->m_spCollisionObject && pgeom->m_spCollisionObject->m_pkSceneObject != pgeom)
                    pgeom->m_spCollisionObject->SetSceneGraphObject(pgeom);

                pgeom->m_uFlags = apTriShape->m_uFlags;
                pgeom->SetSegmentData(apTriShape->GetSegmentData());

                apTriShape->ForEachExtraData([&pgeom](NiExtraData* pkextra) -> BSContainer::ForEachResult { pgeom->AddExtraData(pkextra); return BSContainer::Continue; });

                void* prendererdata = apTriShape->pRendererData;
                pgeom->SetRendererData(prendererdata);
                apTriShape->SetRendererData(0);
                pgeom->SetVertexDesc(uidesc);
                BSGraphics_gRenderer.SetVertexBuffer(static_cast<TriShape*>(prendererdata), pvertexbuffer);
                IRendererResourceManager_pInstance->DecRefVertexBuffer(pvertexbuffer);
            }
            return pgeom;
        }
    }
}
