// Functions of shared/tesforms/world/BGSCombinedCellGeometryDB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include <new>
#include "BSNonReentrantSpinLock.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "types/BSDynamicTriShape.h"

// @f4 0x14036cc50  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:1100
namespace ns_BGSCombinedCellGeometryDB_LoadTask_ProcessTriShape {
class BSFadeNode;

class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiAVObject;
class NiAlphaProperty;
class NiCloningProcess;
class NiControllerManager;
class NiCullingProcess;
class NiGeometry;
class NiLight;
class NiNode;
class NiObject;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;
class PerformOpFunc;

class NiExtraData;
class BSShaderProperty {
  public:
    char propertyState[0x30];
    unsigned __int64 ulFlags;
};
class NiObject : public NiRefObject {
  public:
    NiObject *Clone();
};
class NiObjectNET : public NiObject {
  public:
    NiExtraData *GetExtraData(const BSFixedString &) const;
};
template <class T, class Owner> class NiTFlags {
  public:
    T Flags;
    operator T() const { return Flags; }
    void operator|=(T mask) { Flags |= mask; }
    void operator&=(T mask) { Flags &= mask; }
};
class NiAVObject : public NiObjectNET {
  public:
    static void *operator new(size_t);
    char transformState[0xb0 - sizeof(NiObjectNET)];
    NiBound m_kWorldBound;
    char collisionState[0x108 - 0xc0];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    char sceneState[0x120 - 0x110];
    bool GetFlag(unsigned bit) const { return ((m_uFlags >> bit) & 1) != 0; }
};
class NiNode : public NiAVObject {
  public:
    virtual NiRTTI const *GetRTTI() const;
    virtual NiNode const *IsNode() const;
    virtual NiNode *IsNode();
    virtual NiSwitchNode *IsSwitchNode();
    virtual BSFadeNode *IsFadeNode();
    virtual BSMultiBoundNode *IsMultiBoundNode();
    virtual BSGeometry *IsGeometry();
    virtual NiTriStrips *IsTriStrips();
    virtual BSTriShape *IsTriShape();
    virtual BSDynamicTriShape *IsDynamicTriShape();
    virtual BSSegmentedTriShape *IsSegmentedTriShape();
    virtual BSSubIndexTriShape *IsSubIndexTriShape();
    virtual NiGeometry *IsNiGeometry();
    virtual NiTriBasedGeom *IsNiTriBasedGeom();
    virtual NiTriShape *IsNiTriShape();
    virtual NiParticles *IsParticlesGeom();
    virtual NiParticleSystem *IsParticleSystem();
    virtual BSLines *IsLinesGeom();
    virtual NiLight *IsLight();
    virtual bhkNiCollisionObject *IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject *IsBhkBlendCollisionObject();
    virtual bhkRigidBody *IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject *IsbhkNPCollisionObject();
    virtual NiObject *CreateClone(NiCloningProcess &__formal);
    virtual void LinkObject(NiStream &__formal);
    virtual void LoadBinary(NiStream &);
    virtual bool RegisterStreamables(NiStream &stream);
    virtual void SaveBinary(NiStream &__formal);
    virtual bool IsEqual(NiObject *pObject);
    virtual void ProcessClone(NiCloningProcess &kCloning);
    virtual unsigned int GetBlockAllocationSize() const;
    virtual void PostLinkObject(NiStream &__formal);
    virtual NiRTTI const *GetStreamableRTTI() const;
    virtual void SetGroup(NiObjectGroup *__formal);
    virtual NiObjectGroup *GetGroup() const;
    virtual NiControllerManager *IsNiControllerManager();
    virtual void Update(NiUpdateData &);
    virtual void UpdateControllers(NiUpdateData &arData);
    virtual void PerformOp(PerformOpFunc &arOperation);
    virtual void AttachProperty(NiAlphaProperty *__formal);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool __formal);
    virtual void UnusedSlot44();
    virtual void SetAppCulled(bool bAppCulled);
    virtual NiAVObject *GetObjectByName(BSFixedString const &kName);
    virtual void SetSelectiveUpdateFlags(bool &bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool &bRigid);
    virtual void UpdateDownwardPass(NiUpdateData &arData, unsigned int uFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData &arData, unsigned int uFlags);
    virtual void UpdateRigidDownwardPass(NiUpdateData &arData, unsigned int uFlags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData *apData);
    virtual void UpdateTransformAndBounds(NiUpdateData &arData);
    virtual void UpdateTransforms(NiUpdateData &arData);
    virtual void PreAttachUpdate(NiNode *pEventualParent, NiUpdateData &arData);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess &__formal);
    virtual void AttachChild(NiAVObject *pkChild, bool bFirstAvail);
};
enum ENUM_LOD_MULT { CombinedLOD = 6 };
class BSFadeNode : public NiNode {
  public:
    char fadeState[0x1c0 - sizeof(NiNode)];
    static void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 16, true); }
    BSFadeNode();
    void SetLODMultType(ENUM_LOD_MULT);
};
class BSLeafAnimNode : public BSFadeNode {
  public:
    char leafState[4];
    float fLeafAnimParams[2];
    char animationState[0x1e0 - 0x1cc];
    static void *operator new(size_t size) { return NiAVObject::operator new(size); }
    BSLeafAnimNode();
};
class BSGeometry : public NiAVObject {
  public:
    NiBound kModelBound;
    BSShaderProperty *spProperties[2];
    void *spSkinInstance;
    void *pRendererData;
    unsigned __int64 uiVertexDesc;
    unsigned char ucType;
};
class BSTriShape : public BSGeometry {
    unsigned TriangleCount, VertexCount;
};
class BSMergeInstancedTriShape : public BSTriShape {
  public:
    char instanceData[0x1b0 - sizeof(BSTriShape)];
    BSMergeInstancedTriShape(BSTriShape *);
};
class NiExtraData {};
class BSPackedCombinedGeomDataExtra : public NiExtraData {
  public:
    char geometryData[0xa0];
    float fExtraLeafAnimDatas[2];
    bool ShouldUseMergeInstancing() const;
    void BuildMergeInstancedTriShapeData(BSMergeInstancedTriShape &, BSFadeNode *) const;
    void BuildTriShapeData(BSTriShape &, BSFadeNode *) const;
};
template <class T> class NiPointer {
  public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T *p) : m_pObject(p) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer &other) : m_pObject(other.m_pObject) {
        T *p = other.m_pObject;
        if (p)
            p->IncRefCount();
        m_pObject = p;
    }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer &operator=(const NiPointer &other) { return *this = other.m_pObject; }
    NiPointer &operator=(T *p) {
        T *old = m_pObject;
        if (old != p) {
            if (p)
                p->IncRefCount();
            m_pObject = p;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    T *m_pObject;
};
extern __declspec(thread) unsigned etMemContextS;
class MemoryContext {
    unsigned previous;

  public:
    MemoryContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContext() { etMemContextS = previous; }
};
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}
struct CloneEntry {
    BSGeometry *key;
    NiPointer<BSFadeNode> value;
    CloneEntry *next;
    CloneEntry(CloneEntry *link, BSGeometry *const &geom, const NiPointer<BSFadeNode> &clone)
        : key(geom), value(clone), next(link) {}
};
struct CloneTable {
    unsigned traits, capacity, freeCount, lastFree;
    CloneEntry *sentinel;
    void *allocator;
    CloneEntry *entries;
};
// GetNewEntry takes the kernel and its current entry array.
extern CloneEntry *BSTScatterTableKernel_GetNewEntry_BSFadeNode(CloneTable *, CloneEntry *);
static inline unsigned Hash(BSGeometry *geom) {
    unsigned crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(geom), 0);
    return crc;
}
// GetNewEntry, Rehash and SetAt receive the table kernel as its first argument.
// @f4-second-body 0x140361bf0
bool BSTScatterTableKernel_SetAt_BSGeometry_NiPointer_BSFadeNode_NoOpPreviousValueFunctor(CloneTable *self, CloneEntry *apTable, unsigned auiHashValue, BSGeometry *const &aKey,
                   const NiPointer<BSFadeNode> &aValue, NoOpPreviousValueFunctor &arPreviousValueHandler) {
    bool inserted = false;
    if (apTable) {
        CloneEntry *target = &apTable[auiHashValue & size_t(self->capacity - 1)];
        if (!target->next) {
            new (target) CloneEntry(self->sentinel, aKey, aValue);
            --self->freeCount;
            inserted = true;
        } else {
            CloneEntry *iter = target;
            do {
                if (iter->key == aKey) {
                    iter->value = aValue;
                    inserted = true;
                    break;
                }
                iter = iter->next;
            } while (iter != self->sentinel);
            if (!inserted) {
                CloneEntry *fresh = BSTScatterTableKernel_GetNewEntry_BSFadeNode(self, apTable);
                if (fresh) {
                    CloneEntry *home = &apTable[Hash(target->key) & size_t(self->capacity - 1)];
                    if (target == home) {
                        new (fresh) CloneEntry(target->next, aKey, aValue);
                        target->next = fresh;
                    } else {
                        while (home->next != target)
                            home = home->next;
                        memcpy_s(fresh, sizeof(*fresh), target, sizeof(*target));
                        home->next = fresh;
                        new (target) CloneEntry(self->sentinel, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
// Rehash takes the same kernel on insertion failure.
extern void BSTScatterTableBase_Rehash_BSFadeNode(CloneTable *);
struct SpinWait {
    unsigned retries;
    SpinWait() : retries(0) {}
    void Wait() {
        if (retries < 10000) {
            ++retries;
            Sleep(0);
        } else
            Sleep(1);
    }
};
template <class T> struct NonReentrantLockPolicy {
    static void Lock(T &lock) {
        SpinWait spin;
        while (_InterlockedCompareExchange(reinterpret_cast<long *>(&lock.uiLock), 1, 0)) {
            spin.Wait();
        }
        _mm_mfence();
    }
    static void Unlock(T &lock) {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long *>(&lock.uiLock), 0);
    }
};
namespace BGSCombinedCellGeometryDB {
class LoadTask {
  public:
    char queueState[0x34];
    unsigned state;
    void ProcessTriShape(BSTriShape *);
    char handles[0xd0 - 0x38];
    struct {
        unsigned __int64 mapState;
        CloneTable kernel;
    } CloneMap;
    char keysAndResources[0x28];
    BSNonReentrantSpinLock CloneMapLock;
};
void PostBuildTriShape(BSTriShape *, BSGeometry *, BSFadeNode *);
} // namespace BGSCombinedCellGeometryDB
extern bool bUseCombinedObjects_uValue_str, bDataAvailableForPicking, bAllowMergeInstancing_uValue_str, bMergeInstancingOnAllCombinedMeshes_uValue_str;
extern unsigned uGridsToLoad_uValue_str;
extern const float HALF_CELL_WIDTH_FLOAT;
extern const BSFixedString BSPackedCombinedGeomDataExtra_TagS;
void ConfigureFadeNodeRange(BSFadeNode &, float, bool);

// StoreClone receives the load task as its first argument.
// @f4-second-body 0x1403710a0
void BGSCombinedCellGeometryDB_LoadTask_StoreClone(BGSCombinedCellGeometryDB::LoadTask *self, BSGeometry *apGeom,
                   const NiPointer<BSFadeNode> &arspClone) {
    BSAutoLock<BSNonReentrantSpinLock, NonReentrantLockPolicy> guard(self->CloneMapLock);
    CloneTable &table = self->CloneMap.kernel;
    const unsigned hash = Hash(apGeom);
    NoOpPreviousValueFunctor ignore;
    while (!BSTScatterTableKernel_SetAt_BSGeometry_NiPointer_BSFadeNode_NoOpPreviousValueFunctor(&table, table.entries, hash, apGeom, arspClone, ignore))
        BSTScatterTableBase_Rehash_BSFadeNode(&table);
}

// src: PC_PDB_2019 0x14036cc50
void BGSCombinedCellGeometryDB::LoadTask::ProcessTriShape(BSTriShape *apTriShape) {
    if (state == 6 || !bUseCombinedObjects_uValue_str)
        return;
    MemoryContext context(0x67);
    BSPackedCombinedGeomDataExtra *extra =
        static_cast<BSPackedCombinedGeomDataExtra *>(apTriShape->GetExtraData(BSPackedCombinedGeomDataExtra_TagS));
    NiPointer<BSFadeNode> fade;
    if (apTriShape->spProperties[1] && (apTriShape->spProperties[1]->ulFlags & (1ULL << 61)) > 0) {
        BSLeafAnimNode *node = new BSLeafAnimNode;
        fade = node;
        float leafAnimParams[2] = {0, 0};
        if (extra) {
            leafAnimParams[0] = extra->fExtraLeafAnimDatas[0];
            leafAnimParams[1] = extra->fExtraLeafAnimDatas[1];
        }
        BSLeafAnimNode *leaf = static_cast<BSLeafAnimNode *>(fade.m_pObject);
        leaf->fLeafAnimParams[0] = leafAnimParams[0];
        leaf->fLeafAnimParams[1] = leafAnimParams[1];
    } else {
        BSFadeNode *node = new BSFadeNode;
        fade = node;
    }
    if (!bDataAvailableForPicking)
        fade.m_pObject->m_uFlags |= 1ULL << 44;
    NiPointer<BSTriShape> spnewchild;
    if (extra) {
        if (bAllowMergeInstancing_uValue_str && (bMergeInstancingOnAllCombinedMeshes_uValue_str || extra->ShouldUseMergeInstancing())) {
            BSMergeInstancedTriShape *shape = new BSMergeInstancedTriShape(apTriShape);
            if (apTriShape->ucType == 5) {
                unsigned char *type = &shape->ucType;
                *type = 5;
                NiTFlags<unsigned __int64, NiAVObject> &flags = shape->m_uFlags;
                flags |= 0x1000;
            }
            spnewchild = shape;
            extra->BuildMergeInstancedTriShapeData(
                *static_cast<BSMergeInstancedTriShape *>(spnewchild.m_pObject), fade.m_pObject);
        } else {
            spnewchild = static_cast<BSTriShape *>(apTriShape->Clone());
            extra->BuildTriShapeData(*spnewchild.m_pObject, fade.m_pObject);
        }
    } else {
        spnewchild = static_cast<BSTriShape *>(apTriShape->Clone());
    }
    fade.m_pObject->AttachChild(spnewchild.m_pObject, true);
    if (spnewchild.m_pObject->GetFlag(12))
        fade.m_pObject->m_uFlags |= 0x1000;
    else
        fade.m_pObject->m_uFlags &= ~0x1000ULL;
    if (fade.m_pObject->m_kWorldBound.m_fRadius > HALF_CELL_WIDTH_FLOAT)
        fade.m_pObject->SetLODMultType(CombinedLOD);
    ConfigureFadeNodeRange(*fade.m_pObject, static_cast<float>(uGridsToLoad_uValue_str), false);
    BGSCombinedCellGeometryDB_LoadTask_StoreClone(this, apTriShape, fade);
    apTriShape->m_uFlags &= ~0x200ULL;
    PostBuildTriShape(spnewchild.m_pObject, apTriShape, fade.m_pObject);
}
}   // namespace ns_BGSCombinedCellGeometryDB_LoadTask_ProcessTriShape
