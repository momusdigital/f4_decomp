// Functions of shared/havok/LoadedAreaBound in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "NiTransform.h"
#include "BSIntrusiveRefCounted.h"
#include "TESObjectREFR.h"
#include "hkAabb16.h"
#include "BSTArray_inst.h"
#include "shared/hkaNpRagdollRaycastInterface.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpMaterialIdDiscriminant.h"
#include "NiPoint3A.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "types/hknpEventHandlerInput.h"
#include "types/bhkRagdollPenetrationUtil.h"
#include "types/CellHfCollision.h"
#include "types/ExtraDataList.h"
#include "types/hknpEventSignal.h"
#include "types/hknpEventType.h"

// @f4 0x1406372c0  shared/havok/LoadedAreaBound.cpp:449
namespace ns_LoadedAreaBound_KillSDM {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};


extern hkReferencedObject* spUnitBoxShapeS;   // spUnitBoxShapeS

class LoadedAreaBound
{
public:
    static void KillSDM();
};

// src: PC_PDB_2019 0x1406372c0
void LoadedAreaBound::KillSDM()
{
    ScopedMemoryContext context(0x32);
    if (spUnitBoxShapeS)
        spUnitBoxShapeS->removeReference();
    spUnitBoxShapeS = 0;
}
}   // namespace ns_LoadedAreaBound_KillSDM

// @f4 0x140637360  shared/havok/LoadedAreaBound.cpp:301
#pragma push_macro("g_vectorfConstants")
namespace ns_LoadedAreaBound_Create {
#define g_vectorfConstants g_vectorfConstants_2

extern __declspec(thread) unsigned etMemContextS;   // thread memory context
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;       // thread is inside a physics step

struct MemoryContextScope {
    unsigned previous;
    MemoryContextScope(unsigned current) : previous(etMemContextS) { etMemContextS = current; }
    ~MemoryContextScope() { etMemContextS = previous; }
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* apInstanceBuffer, unsigned int* apuiInitFence);

static inline void* AllocateFromManager(unsigned __int64 size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

class bhkWorld;
class hknpBSWorld {
public:
    char worldState[0x6d0];
    bhkWorld* pOwner;
};
class bhkWorld {
public:
    char worldState[0x60];
    hknpBSWorld* world;
};

extern void hknpBSWorld_markForWrite(hknpBSWorld const* self);
extern void hknpBSWorld_unmarkForRead(hknpBSWorld const* self);
extern void hknpBSWorld_unmarkForWrite(hknpBSWorld const* self);

struct WorldLock {
    enum Mode { Read, Write, None };
    hknpBSWorld* world;
    Mode mode;
    WorldLock(bhkWorld* owner) : mode(Write)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            world = owner ? owner->world : 0;
            if (world)
                hknpBSWorld_markForWrite(world);
        } else {
            mode = None;
            world = 0;
        }
    }
    ~WorldLock()
    {
        if (world) {
            if (mode == Read)
                hknpBSWorld_unmarkForRead(world);
            else
                hknpBSWorld_unmarkForWrite(world);
        }
    }
};

class hknpShape : public hkReferencedObject {
public:
    enum ScaleMode { SCALE_SURFACE, SCALE_VERTICES };
};
class hknpScaledConvexShape : public hknpShape {
public:
    hknpScaledConvexShape(const hknpConvexShape* childShape, const hkVector4f& scale, ScaleMode mode);
    char shapeState[0x60];
};

struct hknpBodyQualityIdDiscriminant;
struct hknpMotionIdDiscriminant;

enum hknpBodyFlags { HKNP_BODY_FLAG_BOUND = 0x10 };

struct hknpBodyCinfo {
    hknpBodyCinfo();

    const hknpShape* m_shape;
    hkUint32 m_reservedBodyId;
    hknpMotionId m_motionId;
    hknpBodyQualityId m_qualityId;
    hknpMaterialId m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkFlags<hknpBodyFlags, hkUint32> m_flags;
    hkReal m_collisionLookAheadDistance;
    const char* m_name;
    hkUlong m_userData;
    hkVector4f m_position;
    hkVector4f m_orientation;
    hkUlong m_spuFlags;
    hkReferencedObject* m_localFrame;
};

struct hknpMaterial {
    hknpMaterial();
    void synchronizeFlags();

    const char* m_name;
    hkUint32 m_isExclusive;
    hkInt32 m_flags;
    hkUint8 m_triggerType;
    char materialState[0x3f];
};

class hknpPhysicsSystemData : public hkReferencedObject {
public:
    hknpPhysicsSystemData();

    hkArray<hknpMaterial> m_materials;
    hkArray<char> m_motionProperties;
    hkArray<char> m_motionCinfos;
    hkArray<hknpBodyCinfo> m_bodyCinfos;
    hkArray<char> m_constraintCinfos;
    hkArray<hkRefPtr<const hkReferencedObject> > m_referencedObjects;
    const char* m_name;
};

class bhkPhysicsSystem {
public:
    void* operator new(size_t size) { return AllocateFromManager(size); }
    bhkPhysicsSystem(hknpPhysicsSystemData& data);
    char systemState[0x28];
};


class bhkNPCollisionObject {
public:
    struct VTable {
        void* methods[0x170 / 8];
        void (*SetWorld)(bhkNPCollisionObject*, bhkWorld*);
    };
    void* operator new(size_t size) { return AllocateFromManager(size); }
    bhkNPCollisionObject(unsigned int systemBodyIndex, bhkPhysicsSystem& system);
    hknpBodyId GetBodyId() const;

    VTable* vtable;
    char objectState[0x28];
};

struct hknpEvent;
typedef void (*hknpEventHandler)(const hknpEventHandlerInput&, const hknpEvent&);

extern hknpEventSignal& hknpWorld_getEventSignal_hknpBodyId(hknpBSWorld* self, int eventType, hknpBodyId id);
extern hknpEventSignal& hknpWorld_getEventSignal(hknpBSWorld* self, int eventType);
extern bool hkSignal2_hasSubscription(hknpEventSignal* self, void* object, hknpEventHandler method);
extern void* hkSignal2_subscribe_hknpEventHandlerInput_hknpEvent(hknpEventSignal* self, hknpEventHandler method, char const* name);
extern void LoadedAreaBound_BroadphaseExit(const hknpEventHandlerInput&, const hknpEvent&);

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
    bool IsInterior() const { return (cellFlags & 1) != 0; }

    char formState[0x40];
    unsigned char cellFlags;
};

extern bhkNPCollisionObject* LoadedAreaBound_pBoundCollisionsAS[6];
extern const hknpConvexShape* spUnitBoxShapeS;

class LoadedAreaBound {
public:
    void* vtable;
    unsigned refCount;
    hkAabb LoadedBounds;
    TESObjectCELL* pCurrentCell;
    hknpBSWorld* pWorld;
    bool bRecomputeBounds;

protected:
    void Create(TESObjectCELL& arCell, const hkAabb& arboundAABB);
    void ClearBound(unsigned int aiIndex);
    static void ContactEvent(const hknpEventHandlerInput&, const hknpEvent&);
};

static const float fBoundScale = 1.0f;
static const float fBoundThickness = 0.5f;
static const float fExteriorExtraHeight = 5.0f;

// src: PC_PDB_2019 0x140637360
void LoadedAreaBound::Create(TESObjectCELL& arCell, const hkAabb& arboundAABB)
{
    MemoryContextScope memoryContext(0x32);

    LoadedBounds.setEmpty();

    hkVector4f maxExtent;
    hkVector4f minExtent;
    const float boundScale = fBoundScale;
    maxExtent.set(arboundAABB.m_max(0) + boundScale, arboundAABB.m_max(1) + boundScale,
                  arboundAABB.m_max(2) + boundScale, 0.0f);
    minExtent.set(arboundAABB.m_min(0) - boundScale, arboundAABB.m_min(1) - boundScale,
                  arboundAABB.m_min(2) - boundScale, 0.0f);
    LoadedBounds.m_max = maxExtent;
    LoadedBounds.m_min = minExtent;

    bhkWorld* cellWorld = arCell.GetHavokWorld();
    if (!pWorld)
        pWorld = cellWorld ? cellWorld->world : 0;

    if (pWorld) {
        WorldLock lock(pWorld->pOwner);

        for (unsigned int i = 0; i < 6; ++i) {
            ClearBound(i);

            float extraHeight = arCell.IsInterior() ? 0.0f : fExteriorExtraHeight;
            hkVector4f wallMax;
            hkVector4f wallMin;
            switch (i) {
            case 0:
                wallMax.set(arboundAABB.m_max(0) + fBoundThickness, arboundAABB.m_max(1) + fBoundThickness,
                            arboundAABB.m_min(2) - fBoundScale, 0.0f);
                wallMin.set(arboundAABB.m_min(0) - fBoundThickness, arboundAABB.m_min(1) - fBoundThickness,
                            arboundAABB.m_min(2) - fBoundScale - fBoundThickness, 0.0f);
                break;
            case 1:
                wallMax.set(arboundAABB.m_max(0) + fBoundThickness, arboundAABB.m_max(1) + fBoundThickness,
                            arboundAABB.m_max(2) + fBoundScale + fBoundThickness + extraHeight, 0.0f);
                wallMin.set(arboundAABB.m_min(0) - fBoundThickness, arboundAABB.m_min(1) - fBoundThickness,
                            arboundAABB.m_max(2) + extraHeight + fBoundScale, 0.0f);
                break;
            case 2:
                wallMax.set(arboundAABB.m_max(0) + fBoundScale, arboundAABB.m_min(1) - fBoundScale,
                            arboundAABB.m_max(2) + extraHeight + fBoundScale, 0.0f);
                wallMin.set(arboundAABB.m_min(0) - fBoundScale, arboundAABB.m_min(1) - fBoundScale - fBoundThickness,
                            arboundAABB.m_min(2) - fBoundScale, 0.0f);
                break;
            case 3:
                wallMax.set(arboundAABB.m_min(0) - fBoundScale, arboundAABB.m_max(1) + fBoundThickness,
                            arboundAABB.m_max(2) + extraHeight + fBoundScale, 0.0f);
                wallMin.set(arboundAABB.m_min(0) - fBoundScale - fBoundThickness, arboundAABB.m_min(1) - fBoundThickness,
                            arboundAABB.m_min(2) - fBoundScale, 0.0f);
                break;
            case 4:
                wallMax.set(arboundAABB.m_max(0) + fBoundScale + fBoundThickness, arboundAABB.m_max(1) + fBoundThickness,
                            arboundAABB.m_max(2) + extraHeight + fBoundScale, 0.0f);
                wallMin.set(arboundAABB.m_max(0) + fBoundScale, arboundAABB.m_min(1) - fBoundThickness,
                            arboundAABB.m_min(2) - fBoundScale, 0.0f);
                break;
            case 5:
                wallMax.set(arboundAABB.m_max(0) + fBoundScale, arboundAABB.m_max(1) + fBoundScale + fBoundThickness,
                            arboundAABB.m_max(2) + extraHeight + fBoundScale, 0.0f);
                wallMin.set(arboundAABB.m_min(0) - fBoundScale, arboundAABB.m_max(1) + fBoundScale,
                            arboundAABB.m_min(2) - fBoundScale, 0.0f);
                break;
            }

            hknpPhysicsSystemData* data = new hknpPhysicsSystemData();

            hkVector4f halfExtents;
            halfExtents.setSub(wallMax, wallMin);
            halfExtents.mul(hkVector4f::getConstant<HK_QUADREAL_INV_2>());
            hkVector4f center;
            center.setAdd(wallMin, wallMax);
            center.mul(hkVector4f::getConstant<HK_QUADREAL_INV_2>());

            hknpScaledConvexShape* shape =
                new hknpScaledConvexShape(spUnitBoxShapeS, halfExtents, hknpShape::SCALE_SURFACE);

            hknpBodyCinfo& bodyCinfo = data->m_bodyCinfos.expandOne();
            bodyCinfo.m_qualityId = hknpBodyQualityId(0);
            bodyCinfo.m_collisionFilterInfo = 0;
            bodyCinfo.m_shape = shape;
            bodyCinfo.m_position = center;
            bodyCinfo.m_flags.orWith(HKNP_BODY_FLAG_BOUND);
            bodyCinfo.m_motionId = hknpMotionId::invalid();
            bodyCinfo.m_materialId = hknpMaterialId(data->m_materials.getSize());

            hknpMaterial& material = data->m_materials.expandOne();
            material.m_triggerType = 1;
            material.synchronizeFlags();

            data->m_referencedObjects.pushBack(shape);
            shape->removeReference();

            bhkPhysicsSystem* system = new bhkPhysicsSystem(*data);
            data->removeReference();

            bhkNPCollisionObject* collisionObject = new bhkNPCollisionObject(0, *system);
            if (arCell.GetHavokWorld())
                collisionObject->vtable->SetWorld(collisionObject, arCell.GetHavokWorld());
            LoadedAreaBound_pBoundCollisionsAS[i] = collisionObject;

            hknpEventSignal& contactSignal = hknpWorld_getEventSignal_hknpBodyId(pWorld, 0, collisionObject->GetBodyId());
            if (!hkSignal2_hasSubscription(&contactSignal, 0, &LoadedAreaBound::ContactEvent))
                hkSignal2_subscribe_hknpEventHandlerInput_hknpEvent(&contactSignal, &LoadedAreaBound::ContactEvent, "BoundListener");

            hknpEventSignal& exitSignal = hknpWorld_getEventSignal(pWorld, hknpEventType::BODY_EXITED_BROAD_PHASE);
            if (!hkSignal2_hasSubscription(&exitSignal, 0, &LoadedAreaBound_BroadphaseExit))
                hkSignal2_subscribe_hknpEventHandlerInput_hknpEvent(&exitSignal, &LoadedAreaBound_BroadphaseExit, "LoadedAreaBound::BroadphaseExit");
        }
    }
}
}   // namespace ns_LoadedAreaBound_Create
#pragma pop_macro("g_vectorfConstants")

// @f4 0x140637ef0  shared/havok/LoadedAreaBound.cpp:112
#pragma push_macro("FOUR_SLOTS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("SIXTEEN_SLOTS")
namespace ns_LoadedAreaBound_WarpPhysicsBody {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  char shapeAndMotion[0x48];
};
class hknpThreadSafetyCheck {
public:
  template <int Mode> struct Accessor;
  void acquireReadAccess();
  void releaseReadAccess();
};
template <int Mode> struct hknpThreadSafetyCheck::Accessor {
  hknpThreadSafetyCheck &owner;
  Accessor(hknpThreadSafetyCheck &check) : owner(check) {
    owner.acquireReadAccess();
  }
  ~Accessor() { owner.releaseReadAccess(); }
};
class hknpMotionManager;
struct hknpBodyManager {
  hknpWorld* m_world;
  hknpMotionManager* m_motionManager;
  hkArray<hknpBody> m_bodies;
  char managerState[0xa8];
  const hknpBody &getBody(hknpBodyId id) const {
    return m_bodies[int(id.value())];
  }
};
class hknpWorld {
public:
  const hknpBody &getBody(hknpBodyId id) const {
    hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
    const hknpBody &body = m_bodyManager.getBody(id);
    return body;
  }
  void getBodyAabb(hknpBodyId, hkAabb &) const;
  char worldHeader[16];
  hknpBodyManager m_bodyManager;
  char worldState[0x5b8];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};
class hknpBSWorld : public hknpWorld {};

template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline explicit hkLocalArray(int capacity)
      : m_initialCapacity(capacity) {
    this->m_data = hkAllocateStack<T>(capacity);
    m_localMemory = this->m_data;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
  T *m_localMemory;
  int m_initialCapacity;
};

class TESObjectCELL : public TESForm {
public:
  bool TestFlag(unsigned bit) const { return ((iFormFlags >> bit) & 1) != 0; }
};
#define FOUR_SLOTS(n) virtual void n##A(); virtual void n##B(); virtual void n##C(); virtual void n##D();
#define SIXTEEN_SLOTS(n) FOUR_SLOTS(n##A) FOUR_SLOTS(n##B) FOUR_SLOTS(n##C) FOUR_SLOTS(n##D)
class TESObjectREFR : public TESForm {
public:
  SIXTEEN_SLOTS(slot74)
  SIXTEEN_SLOTS(slot90) SIXTEEN_SLOTS(slot106) SIXTEEN_SLOTS(slot122)
      SIXTEEN_SLOTS(slot138) SIXTEEN_SLOTS(slot154) SIXTEEN_SLOTS(slot170)
          SIXTEEN_SLOTS(slot186) virtual void SetPosition(const NiPoint3 &,
                                                          bool);

  char handleAndEvents[0x98];
  TESObjectCELL *pParentCell;
  NiPoint3A angle, location;
};
class bhkCharacterController {
public:
  char controllerState[0x300];
  unsigned iFlags;
};
class Actor : public TESObjectREFR {
public:
  bhkCharacterController *GetCharController() const;
};
namespace TESHavokUtilities {
TESObjectREFR *FindBodyIdRef(const hknpBSWorld &, hknpBodyId);
}
class LoadedAreaBound : public NiRefObject {
protected:
  bool WarpPhysicsBody(const hknpBSWorld &, hknpBodyId,
                       hkLocalArray<hknpBodyId> &);
  void FindWarpLocation(TESObjectREFR *, const NiPoint3 &, NiPoint3 &,
                        const hkAabb &);
  void WarpBody(hknpBodyId &, hkArray<hknpBodyId> &);
};

// src: PC_PDB_2019 0x140637ef0
bool LoadedAreaBound::WarpPhysicsBody(
    const hknpBSWorld &arWorld, hknpBodyId aBodyId,
    hkLocalArray<hknpBodyId> &arWarpedBodiesA) {
  bool warped = false;
  const hknpBody &body = arWorld.getBody(aBodyId);
  if ((body.m_collisionFilterInfo & 0x7f) == 30) {
    TESObjectREFR *ref = TESHavokUtilities::FindBodyIdRef(arWorld, aBodyId);
    if (ref) {
      Actor *actor = ref->cFormType == 65 ? static_cast<Actor *>(ref) : 0;
      if (actor && (!actor->pParentCell || !actor->pParentCell->TestFlag(13))) {
        hkAabb bodyAabb;
        arWorld.getBodyAabb(aBodyId, bodyAabb);
        NiPoint3 warpLocation;
        FindWarpLocation(actor, actor->location, warpLocation, bodyAabb);
        actor->SetPosition(warpLocation, true);
        if (actor->GetCharController())
          actor->GetCharController()->iFlags &= ~32u;
        arWarpedBodiesA.pushBack(aBodyId);
        warped = true;
      }
    }
  } else if (!(body.m_flags & 5)) {
    hkLocalArray<hknpBodyId> warpedBodyIDs(50);
    WarpBody(aBodyId, warpedBodyIDs);
    arWarpedBodiesA.append(warpedBodyIDs.begin(), warpedBodyIDs.getSize());
    warped = true;
  }
  return warped;
}
}   // namespace ns_LoadedAreaBound_WarpPhysicsBody
#pragma pop_macro("FOUR_SLOTS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("SIXTEEN_SLOTS")

// @f4 0x140638170  shared/havok/LoadedAreaBound.cpp:614
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_LoadedAreaBound_WarpBody {
// src: PC_PDB_2019 0x140638170
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
namespace DirectX {
    struct __declspec(align(16)) XMVECTORI32 { __m128 v; };
    extern const XMVECTORI32 g_XMMask3,g_XMMaskW;
}


typedef hkArray<hknpBodyId, hkContainerHeapAllocator> BodyIds;

template<class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator> {
    T* m_localMemory;
    int m_initialCapacity;
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity) {
        T* mem = hkAllocateStack<T>(capacity);
        this->m_data = mem;
        m_localMemory = mem;
        this->m_capacityAndFlags = capacity | this->DONT_DEALLOCATE_FLAG;
    }
    __forceinline ~hkLocalArray() {
        if (m_localMemory == this->begin()) {
            this->clear();
        }
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }
};



class hknpBody {
public:
    hkTransformf m_transform;
    unsigned int m_flags;
    unsigned int m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned int m_broadPhaseId;
    unsigned char m_remaining[32];
};


class hknpThreadSafetyCheck {
    unsigned char m_state[56];
public:
    void acquireReadAccess();
    void acquireWriteAccess();
    void releaseReadAccess();
    void releaseWriteAccess();
};

struct hknpActivationBehavior {
    enum Enum { ACTIVATE = 1 };
};

class ReadAccess {
    hknpThreadSafetyCheck* m_check;
public:
    __forceinline explicit ReadAccess(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireReadAccess(); }
    __forceinline ~ReadAccess() { m_check->releaseReadAccess(); }
};

class WriteAccess {
    hknpThreadSafetyCheck* m_check;
public:
    __forceinline explicit WriteAccess(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireWriteAccess(); }
    __forceinline ~WriteAccess() { m_check->releaseWriteAccess(); }
};

class hknpWorld {
public:
    unsigned char m_header[32];
    hknpBody* m_bodies;
    int m_numBodies;
    unsigned char m_gap[180];
    hknpMotion* m_motions;
    unsigned char m_managers[1448];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
    unsigned char m_tail[8];

    void getBodyAabb(hknpBodyId, hkAabb&) const;
    const hkVector4f& getBodyLinearVelocity(hknpBodyId) const;

    __forceinline hknpBody& accessBody(hknpBodyId id) {
        WriteAccess scope(m_threadSafetyCheck);
        hknpBody& body = m_bodies[static_cast<int>(id.value())];
        return body;
    }

    __forceinline const hknpBody& getBody(const hknpBodyId& id) const {
        ReadAccess scope(m_threadSafetyCheck);
        const hknpBody& body = m_bodies[static_cast<int>(id.value())];
        return body;
    }

    __forceinline const hknpMotion& getMotion(hknpMotionId id) const {
        ReadAccess scope(m_threadSafetyCheck);
        const hknpMotion& motion = m_motions[static_cast<int>(id.value())];
        return motion;
    }

    __forceinline const hkVector4f& getBodyPosition(hknpBodyId id) const {
        m_threadSafetyCheck.acquireReadAccess();
        const hkVector4f& p = getBody(id).m_transform.getTranslation();
        m_threadSafetyCheck.releaseReadAccess();
        return p;
    }
};

class hknpBSWorld : public hknpWorld {
    unsigned char m_extra[96];
public:
    void setBodyPosition(hknpBodyId, const hkVector4f&, hknpActivationBehavior::Enum);
    void setBodyVelocity(hknpBodyId, const hkVector4f&, const hkVector4f&);
    void activateBody(hknpBodyId);
    void setBodyLinearVelocity(hknpBodyId, const hkVector4f&);
};

class bhkNPCollisionObject {
public:
    static bhkNPCollisionObject* Getbhk(const hknpBody&);
    bool IsBodyConstrained() const;
    bool IsCompoundBody() const;
    hknpBodyId GetBodyId() const;
};

class TESObjectCELL;

class LoadedAreaBound : public NiRefObject {
public:
    hkAabb LoadedBounds;
    TESObjectCELL* pCurrentCell;
    hknpBSWorld* pWorld;
    bool bRecomputeBounds;
protected:
    void FindWarpLocation(TESObjectREFR*, const NiPoint3&, NiPoint3&, const hkAabb&);
    void WarpBody(hknpBodyId& arBodyId, hkArray<hknpBodyId, hkContainerHeapAllocator>& arWarpedBodyIds);
};

namespace bhkUtilFunctions {
    void GatherAttachedAndConstrainedSystemBodies(const hknpBSWorld&, hknpBodyId, BodyIds&);
}

namespace TESHavokUtilities {
    TESObjectREFR* FindBodyIdRef(const hknpBSWorld&, hknpBodyId);
}

extern const __m128 vHk2BSScaleSC_LoadedAreaBound;
extern const hkVector4f activateVelC;
extern const float fBS2HkScaleSC_LoadedAreaBound;
extern const float xmm_7fffffff7fffffff7fffffff7fffffff;


template<>
class BSTSmartPointer<bhkRagdollPenetrationUtil, BSTSmartPointerIntrusiveRefCount> {
public:
    bhkRagdollPenetrationUtil* pPtr;
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() {
        bhkRagdollPenetrationUtil* p = pPtr;
        if (p && !p->DecRef()) {
            delete p;
        }
    }
};

typedef BSTSmartPointer<bhkRagdollPenetrationUtil, BSTSmartPointerIntrusiveRefCount> PenetrationPtr;

class Actor : public TESObjectREFR {
public:
    bool GetRagdollPenetrationUtil(PenetrationPtr&) const;
};

static_assert(sizeof(LoadedAreaBound) == 80 && sizeof(hknpBody) == 144 && sizeof(hknpMotion) == 128 && sizeof(hknpBSWorld) == 1840 && sizeof(hkLocalArray<hknpBodyId>) == 32 && sizeof(bhkRagdollPenetrationUtil) == 80, "PDB layout");

static __forceinline __m128 magnitudeZ(const float& upper, const float& lower, __m128 signMask) {
    const __m128 vertical = _mm_sub_ss(_mm_load_ss(&upper), _mm_set_ss(lower));
    return _mm_and_ps(vertical, signMask);
}

static __forceinline float heightAbs(const hkAabb& a, __m128 mask) {
    return _mm_cvtss_f32(_mm_and_ps(_mm_sub_ss(_mm_load_ss(&a.m_max.m_quad.m128_f32[2]), _mm_load_ss(&a.m_min.m_quad.m128_f32[2])), mask));
}

static __forceinline NiTransform ToNiTransform(const hkTransformf& t) {
    NiTransform out;
    out.m_fScale = 1.0f;
    const __m128 mask = DirectX::g_XMMask3.v;
    _mm_store_ps(out.m_Rotate.m_pEntry[0].m_pt, _mm_and_ps(t.getRotation().getColumn<0>().m_quad, mask));
    _mm_store_ps(out.m_Rotate.m_pEntry[1].m_pt, _mm_and_ps(t.getRotation().getColumn<1>().m_quad, mask));
    _mm_store_ps(out.m_Rotate.m_pEntry[2].m_pt, _mm_and_ps(t.getRotation().getColumn<2>().m_quad, mask));
    // The translation and scale share the final 16 bytes. Preserve scale in W.
    __m128 scale = _mm_and_ps(_mm_load_ps(&out.m_Translate.x), DirectX::g_XMMaskW.v);
    __m128 pos = _mm_mul_ps(t.getTranslation().m_quad, vHk2BSScaleSC_LoadedAreaBound);
    __m128i temp;
    _mm_store_si128(&temp, _mm_or_si128(_mm_castps_si128(scale), _mm_castps_si128(pos)));
    _mm_store_ps(&out.m_Translate.x, _mm_castsi128_ps(temp));
    return out;
}

// src: PC_PDB_2019 0x140638170
void LoadedAreaBound::WarpBody(hknpBodyId& arBodyId, hkArray<hknpBodyId, hkContainerHeapAllocator>& arWarpedBodyIds) {
    if (!pWorld || !arBodyId.isValid()) {
        return;
    }

    hkAabb bodyAabb;
    pWorld->getBodyAabb(arBodyId, bodyAabb);
    __m128 extents = _mm_sub_ps(bodyAabb.m_max.m_quad, bodyAabb.m_min.m_quad);
    if ((_mm_movemask_ps(_mm_cmplt_ps(_mm_setzero_ps(), extents)) & 7) != 7) {
        return;
    }

    hknpBSWorld& bodyWorld = *pWorld;
    const hknpBody& body = bodyWorld.accessBody(arBodyId);
    TESObjectREFR* const ref = TESHavokUtilities::FindBodyIdRef(*pWorld, arBodyId);
    const NiTransform& nitransf = ToNiTransform(body.m_transform);
    // This local transform is the only source of the original position.
    const NiPoint3* __restrict origin = &nitransf.m_Translate;
    NiPoint3 warpLoc;
    bhkNPCollisionObject* collision = bhkNPCollisionObject::Getbhk(body);
    const __m128 mask = _mm_load_ss(&xmm_7fffffff7fffffff7fffffff7fffffff);
    bool handled = false;

    if (collision && (collision->IsBodyConstrained() || collision->IsCompoundBody())) {
        hkLocalArray<hknpBodyId> constrainedBodyIdA(50);
        bhkUtilFunctions::GatherAttachedAndConstrainedSystemBodies(*pWorld, arBodyId, constrainedBodyIdA);
        if (constrainedBodyIdA.getSize()) {
            constrainedBodyIdA.pushBack(arBodyId);
            handled = true;
            hkAabb constrainedSystemAabb;
            constrainedSystemAabb.setEmpty();
            hkVector4f lo = constrainedSystemAabb.m_min;
            hkVector4f hi = constrainedSystemAabb.m_max;
            bool fixed = false;
            for (hkInt32 i = 0; i < constrainedBodyIdA.getSize() && fixed == false; ++i) {
                hkAabb aabb;
                pWorld->getBodyAabb(constrainedBodyIdA[i], aabb);
                lo.m_quad = _mm_min_ps(lo.m_quad, aabb.m_min.m_quad);
                hi.m_quad = _mm_max_ps(hi.m_quad, aabb.m_max.m_quad);
                const hknpBodyId curId = constrainedBodyIdA.begin()[i];
                hknpBSWorld& world = *pWorld;
                constrainedSystemAabb.m_min = lo;
                constrainedSystemAabb.m_max = hi;
                const hknpBody& curBody = world.getBody(curId);
                if (curBody.m_flags & 1) {
                    fixed = true;
                }
            }
            if (!fixed) {
                FindWarpLocation(ref, *origin, warpLoc, constrainedSystemAabb);
                hkVector4f warpOffset;
                const NiPoint3 delta = warpLoc - *origin;
                const float dy = fBS2HkScaleSC_LoadedAreaBound * delta.y;
                const float dx = delta.x * fBS2HkScaleSC_LoadedAreaBound;
                warpOffset.m_quad.m128_f32[0] = dx;
                warpOffset.m_quad.m128_f32[2] = fBS2HkScaleSC_LoadedAreaBound * delta.z;
                warpOffset.m_quad.m128_f32[1] = dy;
                warpOffset.m_quad.m128_f32[3] = 0.0f;
                warpOffset(2) += _mm_cvtss_f32(magnitudeZ(constrainedSystemAabb.m_max(2), constrainedSystemAabb.m_min(2), mask));

                for (hknpBodyId* it = constrainedBodyIdA.begin(), *end = constrainedBodyIdA.end(); it != end; ++it) {
                    hknpBodyId current = *it;
                    const hknpMotionId& motionId = pWorld->getBody(current).m_motionId;
                    if (pWorld->getMotion(motionId).m_firstAttachedBodyId == current) {
                        hkVector4f bodyPosition = pWorld->getBodyPosition(current);
                        bodyPosition.add(warpOffset);
                        pWorld->setBodyPosition(current, bodyPosition, hknpActivationBehavior::ACTIVATE);
                        pWorld->setBodyVelocity(current, hkVector4f::getZero(), hkVector4f::getZero());
                        pWorld->activateBody(current);
                    }
                    arWarpedBodyIds.pushBack(current);
                }

                Actor* actor = ref ? (ref->cFormType == 0x41 ? static_cast<Actor*>(ref) : 0) : 0;
                PenetrationPtr spragdollPenUtil;
                if (actor && actor->GetRagdollPenetrationUtil(spragdollPenUtil)) {
                    spragdollPenUtil.pPtr->bAttemptToInitializeNextUpdate = true;
                }
            }
        }
    }

    if (!handled) {
        FindWarpLocation(ref, *origin, warpLoc, bodyAabb);
        hkVector4f bodyWarpPosition;
        const float& zComponent = warpLoc.z;
        const float scaledZ = fBS2HkScaleSC_LoadedAreaBound * zComponent;
        const float& xComponent = warpLoc.x;
        const float scaledX = fBS2HkScaleSC_LoadedAreaBound * xComponent;
        const float& yComponent = warpLoc.y;
        const float scaledY = fBS2HkScaleSC_LoadedAreaBound * yComponent;
        bodyWarpPosition.m_quad.m128_f32[0] = scaledX;
        bodyWarpPosition.m_quad.m128_f32[2] = scaledZ;
        bodyWarpPosition.m_quad.m128_f32[1] = scaledY;
        bodyWarpPosition.m_quad.m128_f32[3] = 0.0f;
        bodyWarpPosition.m_quad.m128_f32[2] += heightAbs(bodyAabb, mask);
        pWorld->setBodyPosition(arBodyId, bodyWarpPosition, hknpActivationBehavior::ACTIVATE);
        pWorld->setBodyLinearVelocity(arBodyId, activateVelC);
        arWarpedBodyIds.pushBack(arBodyId);
    }
}
}   // namespace ns_LoadedAreaBound_WarpBody
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x140638cf0  shared/havok/LoadedAreaBound.cpp:462
namespace ns_LoadedAreaBound_GetBoundFromCell {
class hknpBSWorld;
class bhkWorld {
  public:
    char worldState[0x60];
    hknpBSWorld *spWorldNP;
};
class TESObjectCELL {
  public:
    char formAndLocks[0x40];
    unsigned short sCellFlags, sCellGameFlags;
    unsigned char cCellState;
    ExtraDataList *spExtraList;
    bhkWorld *GetbhkWorld() const;
    bool GetMaxHeight(float &) const;
};
struct GridCell {
    bool IsAttached() const { return pCell && pCell->cCellState == 8; }
    TESObjectCELL *pCell;
};
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}
class GridCellArray {
  public:
    char gridOrigin[0x10];
    unsigned int size;
    char gridAndAttachQueue[0x2c];
    class QueuedDetach {
      public:
        TESObjectCELL *pCell;
        unsigned long long detachData;
    };
    BSTArray<QueuedDetach, BSTArrayHeapAllocator> QueuedDetachA;
    GridCell *Get(unsigned int, unsigned int) const;
};

struct hknpBody {
    hkTransformf m_transform;
    unsigned m_flags;
    char bodyData[0x4c];
};
struct hknpBodyId {
    unsigned value;
};
class hknpThreadSafetyCheck {
  public:
    void acquireReadAccess();
    void releaseReadAccess();
};
class hknpMotionManager;
struct hknpBodyManager {
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody> m_bodies;
    char bodyState[0x40];
    unsigned m_peakBodyIndex;
    struct BodyIterator {
        const hknpBodyManager &manager;
        int index;
        BodyIterator(const hknpBodyManager &m) : manager(m), index(0) { next(); }
        void next() {
            while (++index <= static_cast<int>(manager.m_peakBodyIndex)) {
                if (manager.m_bodies[index].m_flags & 3)
                    return;
            }
            index = -1;
        }
        const hknpBody &getBody() const { return manager.m_bodies[index]; }
    };
};
class hknpWorld : public hkReferencedObject {
  public:
    hknpBodyManager m_bodyManager;
    char worldState[0x690 - 0x10 - sizeof(hknpBodyManager)];
    hknpThreadSafetyCheck m_threadSafetyCheck;
    void getBodyAabb(hknpBodyId, hkAabb &) const;
    hknpBodyManager::BodyIterator getBodyIterator() {
        struct ReadAccess {
            hknpThreadSafetyCheck &check;
            ReadAccess(hknpThreadSafetyCheck &c) : check(c) { check.acquireReadAccess(); }
            ~ReadAccess() { check.releaseReadAccess(); }
        } access(m_threadSafetyCheck);
        return hknpBodyManager::BodyIterator(m_bodyManager);
    }
};
class hknpBSWorld : public hknpWorld {
  public:
    char worldTail[0x6d0 - sizeof(hknpWorld)];
    bhkWorld *m_userData;
};
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern void hknpBSWorld_markForRead(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld *);
class bhkWorldReadLock {
    hknpBSWorld *world;
    int mode;

  public:
    bhkWorldReadLock(bhkWorld *owner) : mode(0) {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            world = owner ? owner->spWorldNP : 0;
            if (world)
                hknpBSWorld_markForRead(world);
        } else {
            world = 0;
            mode = 2;
        }
    }
    ~bhkWorldReadLock() {
        if (world) {
            if (mode == 0)
                hknpBSWorld_unmarkForRead(world);
            else
                hknpBSWorld_unmarkForWrite(world);
        }
    }
};
extern const float real_43480000, real_c1f00000;
extern float fBS2HkScaleSC_LoadedAreaBound;
struct CellBoundUpdate {
    hkAabb &worldAabb;
    CellBoundUpdate(hkAabb &aabb) : worldAabb(aabb) {}
    __forceinline void operator()(TESObjectCELL *cell) const {
        CellHfCollision *collision = cell->spExtraList->GetCellHfCollision();
        if (collision)
            collision->CalcAabb(worldAabb);
        float height = 0;
        if (cell->GetMaxHeight(height)) {
            const float converted = height * fBS2HkScaleSC_LoadedAreaBound;
            worldAabb.m_max(2) = converted > worldAabb.m_max(2) ? converted : worldAabb.m_max(2);
        }
    }
};
// The queued detach visitor receives the same bound by reference as the grid walk.
extern BSContainer::ForEachResult BSTArray_ForEach_GridCellArray(BSTArray<GridCellArray::QueuedDetach, BSTArrayHeapAllocator> *,
                                                const CellBoundUpdate &);

class LoadedAreaBound : public NiRefObject {
    hkAabb LoadedBounds;
    TESObjectCELL *pCurrentCell;
    hknpBSWorld *pWorld;
    bool bRecomputeBounds;

  protected:
    bool GetBoundFromCell(TESObjectCELL *, GridCellArray *, hkAabb &);
};

// src: PC_PDB_2019 0x140638cf0
bool LoadedAreaBound::GetBoundFromCell(TESObjectCELL *apCell, GridCellArray *apCellGrid, hkAabb &arBound) {
    bhkWorld *world = apCell->GetbhkWorld();
    pWorld = world ? world->spWorldNP : 0;
    if (pWorld) {
        hkAabb worldAabb;
        worldAabb.setEmpty();
        if (apCell->sCellFlags & 1) {
            bhkWorldReadLock lock(pWorld->m_userData);
            hknpBodyManager::BodyIterator it = pWorld->getBodyIterator();
            for (; it.index != -1; it.next()) {
                unsigned flags = it.getBody().m_flags;
                if ((flags & 1) && !(flags & 16)) {
                    hkAabb bodyAabb;
                    hknpBodyId id = {static_cast<unsigned>(it.index)};
                    pWorld->getBodyAabb(id, bodyAabb);
                    worldAabb.includeAabb(bodyAabb);
                }
            }
        } else if (apCellGrid) {

            CellBoundUpdate cellBoundUpdate(worldAabb);
            CellBoundUpdate queuedUpdate = cellBoundUpdate;
            unsigned size = apCellGrid->size;
            for (unsigned x = 0; x < size; ++x) {
                for (unsigned y = 0; y < size; ++y) {
                    const GridCell &gridCell = *apCellGrid->Get(x, y);
                    TESObjectCELL *cell = gridCell.pCell;
                    if (gridCell.IsAttached()) {
                        cellBoundUpdate(cell);
                    }
                }
            }
            BSTArray_ForEach_GridCellArray(&apCellGrid->QueuedDetachA, queuedUpdate);
            worldAabb.m_max(2) += real_43480000;
            worldAabb.m_min(2) += real_c1f00000;
        }
        arBound = worldAabb;
        return arBound.isValid();
    }
    return false;
}
}   // namespace ns_LoadedAreaBound_GetBoundFromCell

// @f4 0x14063acc0  Havok/physics/physics/dynamics/world/hknpWorld.inl:238
namespace ns_hknpWorld_getBodyTransform {
struct hknpBodyId
{
    int m_value;
};






struct hknpReadAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpReadAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireReadAccess();
    }

    ~hknpReadAccessGuard()
    {
        m_check.releaseReadAccess();
    }
};

class hknpBodyManager
{
public:
    unsigned char m_padding00_10[0x10];
    hknpBody* m_bodies;
};

class hknpWorld
{
public:
    unsigned char m_base[0x10];
    hknpBodyManager m_bodyManager;
    unsigned char m_mid[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    hkTransformf const& getBodyTransform(hknpBodyId bodyId) const;
};

// src: PC_PDB_2019 0x14063acc0
hkTransformf const& hknpWorld::getBodyTransform(hknpBodyId bodyId) const
{
    hknpReadAccessGuard guard1(m_threadSafetyCheck);
    hknpReadAccessGuard guard2(m_threadSafetyCheck);
    return m_bodyManager.m_bodies[bodyId.m_value].m_transform;
}
}   // namespace ns_hknpWorld_getBodyTransform

// @f4 0x14063ad70  Havok/physics/physics/dynamics/world/hknpWorld.inl:97
namespace ns_hknpWorld_isBodyAdded {
// src: PC_PDB_2019 0x14063ad70  hknpWorld::isBodyAdded (Havok 2014.1, hknpWorld.inl)


class hknpBody
{
public:
    enum FlagsEnum { IS_STATIC = 1 << 0, IS_DYNAMIC = 1 << 1 };
    __forceinline hkBool32 isValid() const { return m_flags.anyIsSet(IS_STATIC | IS_DYNAMIC); }
    __forceinline hkBool32 isAddedToWorld() const { return m_broadPhaseId + 1 != 0; }

    hkUint8 m_pad0[0x40];
    hkFlags<FlagsEnum, hkUint32> m_flags;
    hkUint8 m_pad44[0x6c - 0x44];
    hkUint32 m_broadPhaseId;
    hkUint8 m_pad70[0x90 - 0x70];
};


struct hknpReadScope
{
    __forceinline hknpReadScope(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpBodyManager
{
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId id) const
    {
        return id.isValid() && (hkUint32)id.value() < (hkUint32)m_bodies.getCapacity() && m_bodies[id.value()].isValid();
    }
    __forceinline const hknpBody& getBody(hknpBodyId id) const { return m_bodies[id.value()]; }

    hkUint8 m_pad0[0x10];
    hkArray<hknpBody> m_bodies;
};

class hknpWorld
{
public:
    hkBool32 isBodyAdded(hknpBodyId bodyId) const;

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpBodyId id = bodyId;
        hknpReadScope scope(m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(id);
    }

    hkUint8 m_pad0[0x10];
    hknpBodyManager m_bodyManager;
    hkUint8 m_pad1[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

hkBool32 hknpWorld::isBodyAdded(hknpBodyId bodyId) const
{
    hknpReadScope scope(m_threadSafetyCheck);
    return isBodyValid(bodyId) && m_bodyManager.getBody(bodyId).isAddedToWorld();
}
}   // namespace ns_hknpWorld_isBodyAdded
