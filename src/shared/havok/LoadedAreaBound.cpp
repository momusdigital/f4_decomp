// Functions of shared/havok/LoadedAreaBound in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"
#include <string.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "shared/Counts.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/HashMap.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/SetEntry.h"
#include "shared/SetTable.h"
#include "shared/SharedObject.h"
#include "havok_base.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "NiAVObject.h"
#include "shared/BSTSetKeyValuePolicy.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "fields/LoadedAreaBound.h"
#include "types/TESObjectCELL.h"
#include "types/hknpEventHandlerInput.h"
#include "types/hknpEvent.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hkCommand.h"
#include "types/bhkNPCollisionObject.h"
#include "enums/BSContainer.h"

// @f4 0x1406364b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_LoadedAreaBound_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool LoadedAreaBound_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_LoadedAreaBound_lambda_3917b636_operator_call

// @f4 0x140636500  bsmain/BSQueuedResourceCollection.h:251
namespace ns_LoadedAreaBound_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool LoadedAreaBound_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_LoadedAreaBound_lambda_4b841932_operator_call

// @f4 0x140636550  shared/havok/LoadedAreaBound.cpp:87
namespace ns_LoadedAreaBound_ctor {
// LoadedAreaBound default constructor.

// src: PDB 1.10.155
extern long NiRefObject_ms_uiObjects;
extern __m128 g_vectorfConstants_33_m128_f32_0;
extern uint64_t LoadedAreaBound_pBoundCollisionsAS;
extern uint64_t LoadedAreaBound_pBoundCollisionsAS_1;
extern uint64_t LoadedAreaBound_pBoundCollisionsAS_2;
extern uint64_t LoadedAreaBound_pBoundCollisionsAS_3;
extern uint64_t LoadedAreaBound_pBoundCollisionsAS_4;
extern uint64_t LoadedAreaBound_pBoundCollisionsAS_5;

class NiRefObject
{
public:
    NiRefObject() : refCount(0)
    {
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }
    virtual ~NiRefObject();

    uint32_t refCount;
};

class hknpBSWorld;
class LoadedAreaBound : public NiRefObject
{
public:
    LoadedAreaBound();
    virtual ~LoadedAreaBound();

private:
    __m128 m_bound;
    __m128 m_negatedBound;
    TESObjectCELL* m_unk30;
    hknpBSWorld* m_unk38;
    uint8_t m_unk40;
};

// src: PDB 1.10.155
LoadedAreaBound::LoadedAreaBound()
    : m_unk30(0)
    , m_unk38(0)
    , m_unk40(0)
{
    LoadedAreaBound_pBoundCollisionsAS = 0;
    LoadedAreaBound_pBoundCollisionsAS_1 = 0;
    LoadedAreaBound_pBoundCollisionsAS_2 = 0;
    LoadedAreaBound_pBoundCollisionsAS_3 = 0;
    LoadedAreaBound_pBoundCollisionsAS_4 = 0;
    LoadedAreaBound_pBoundCollisionsAS_5 = 0;

    m_bound = g_vectorfConstants_33_m128_f32_0;

    __m128i sign = _mm_setzero_si128();
    sign = _mm_insert_epi16(sign, 0x8000, 1);
    __m128 mask = _mm_castsi128_ps(_mm_shuffle_epi32(sign, 0));

    m_negatedBound = _mm_xor_ps(m_bound, mask);
}
}   // namespace ns_LoadedAreaBound_ctor

// @f4 0x1406365e0  shared/havok/LoadedAreaBound.cpp:95
namespace ns_LoadedAreaBound_dtor {
class LoadedAreaBound;
void LoadedAreaBound_dtor(uint8_t *self);
class LoadedAreaBound {
    friend void LoadedAreaBound_dtor(uint8_t *self);
protected:
    void ClearBound(unsigned int);
};

extern uint8_t NiRefObject_vftable;
extern uint8_t LoadedAreaBound_vftable;
extern uint64_t LoadedAreaBound_HitListS;
extern uint32_t LoadedAreaBound_HitListS_iSize;
extern uint8_t NiRefObject_ms_uiObjects;
extern __declspec(thread) uint32_t etMemContextS;

void BSTArrayHeapAllocator_Deallocate(uint8_t *);

void LoadedAreaBound_dtor(uint8_t *self)
{
    struct { uint32_t v; } w_v1;
    uint32_t index;

    *(uint8_t ***)self = (uint8_t **)(&LoadedAreaBound_vftable);
    w_v1.v = etMemContextS;
    index = 0;
    etMemContextS = 0x32;
    do {
        ((LoadedAreaBound *)(self))->ClearBound(index);
        index = index + 1;
    } while (index < 6);
    if (LoadedAreaBound_HitListS != 0) {
        BSTArrayHeapAllocator_Deallocate((uint8_t *)&LoadedAreaBound_HitListS);
        LoadedAreaBound_HitListS_iSize = 0;
    }
    etMemContextS = w_v1.v;
    *(uint8_t ***)self = (uint8_t **)(&NiRefObject_vftable);
    _InterlockedDecrement((long *)&NiRefObject_ms_uiObjects);
    return;
}
}   // namespace ns_LoadedAreaBound_dtor

// @f4 0x140637140  shared/havok/LoadedAreaBound.cpp:594
namespace ns_LoadedAreaBound_Clear {
extern uint64_t LoadedAreaBound_HitListS;
extern uint32_t LoadedAreaBound_HitListS_iSize;
extern float LoadedAreaBound_MaxExtent;
extern float LoadedAreaBound_MaxExtent_y;
extern float LoadedAreaBound_MaxExtent_z;
extern float LoadedAreaBound_MinExtent;
extern float LoadedAreaBound_MinExtent_y;
extern float LoadedAreaBound_MinExtent_z;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
void LoadedAreaBound_ClearBound(uint64_t, uint32_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);

void LoadedAreaBound_Clear(int64_t self)

{
  uint32_t index;

  *(uint64_t *)&((fields::LoadedAreaBound *)self)->pCurrentCell = 0;
  index = 0;
  do {
    LoadedAreaBound_ClearBound((uint64_t)(self),(uint32_t)(index));
    index = index + 1;
  } while (index < 6);
  LoadedAreaBound_MaxExtent = NiPoint3_ZERO;
  LoadedAreaBound_MaxExtent_y = NiPoint3_ZERO_y;
  LoadedAreaBound_MaxExtent_z = NiPoint3_ZERO_z;
  LoadedAreaBound_MinExtent = NiPoint3_ZERO;
  LoadedAreaBound_MinExtent_y = NiPoint3_ZERO_y;
  LoadedAreaBound_MinExtent_z = NiPoint3_ZERO_z;
  if (LoadedAreaBound_HitListS != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(&LoadedAreaBound_HitListS)));
    LoadedAreaBound_HitListS_iSize = 0;
  }
  return;
}
}   // namespace ns_LoadedAreaBound_Clear

// @f4 0x1406371f0  shared/havok/LoadedAreaBound.cpp:435
namespace ns_LoadedAreaBound_InitSDM {
// addr: 0x1406371f0
// src: reasoned, PC_PDB_2019 0x1406371f0 (LoadedAreaBound::InitSDM, local shapeBuildConfig)

extern __declspec(thread) int etMemContextS;

struct MemContextScope
{
    int saved;
    MemContextScope(int ctx) throw() : saved(etMemContextS) { etMemContextS = ctx; }
    ~MemContextScope() throw() { etMemContextS = saved; }
};



struct LocalHknpConvexShape : hkReferencedObject
{
};

struct LocalBuildConfig
{
    char pad00[0xc];
    bool m_buildFaces;
    bool m_buildMassProperties;
    char pad0e[0x32];
};

// hknpConvexShape::BuildConfig constructor
LocalBuildConfig* hknpConvexShape_BuildConfig_ctor(LocalBuildConfig* config) throw();
// hknpConvexShape::createFromHalfExtents
LocalHknpConvexShape* hknpConvexShape_createFromHalfExtents(const hkVector4f& halfExtents, float radius, const LocalBuildConfig& config) throw();

struct hkRefPtr
{
    LocalHknpConvexShape* m_pntr;

    void operator=(LocalHknpConvexShape* e) throw()
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
};

extern const float real_3c23d70a;
extern hkVector4f g_vectorfConstants_3_m128_f32_0;
extern hkRefPtr spUnitBoxShapeS;

struct LocalLoadedAreaBound
{
    static void LoadedAreaBound_InitSDM();
};

void LocalLoadedAreaBound::LoadedAreaBound_InitSDM()
{
    MemContextScope scope(0x32);
    LocalBuildConfig shapeBuildConfig;
    hknpConvexShape_BuildConfig_ctor(&shapeBuildConfig);
    shapeBuildConfig.m_buildFaces = true;
    shapeBuildConfig.m_buildMassProperties = false;
    spUnitBoxShapeS = hknpConvexShape_createFromHalfExtents(g_vectorfConstants_3_m128_f32_0, real_3c23d70a, shapeBuildConfig);
}
}   // namespace ns_LoadedAreaBound_InitSDM

// @f4 0x140637b80  shared/havok/LoadedAreaBound.cpp:553
namespace ns_LoadedAreaBound_CheckForDynamicBodiesOutsideBound {
class hknpBSWorld;
struct bhkWorld {
    char pad0[0x60];
    hknpBSWorld* target;
};

struct LoadedAreaBound {
    char pad0[0x10];
    char payload[0x20];
    void* sourceKey;
    void* target;
    void CheckForDynamicBodiesOutsideBound();
};

bhkWorld* TESObjectCELL_GetbhkWorld(void* key);
void LoadedAreaBound_WarpBodiesNotOverlappingBound(LoadedAreaBound* link, void* payload);

// Resolves the target on first use and applies the payload to it
// src: reasoned name
void LoadedAreaBound::CheckForDynamicBodiesOutsideBound()
{
    if (!target) {
        bhkWorld* source = TESObjectCELL_GetbhkWorld(sourceKey);
        target = source ? source->target : 0;
    }
    if (target) {
        LoadedAreaBound_WarpBodiesNotOverlappingBound(this, payload);
    }
}
}   // namespace ns_LoadedAreaBound_CheckForDynamicBodiesOutsideBound

// @f4 0x140637bd0  shared/havok/LoadedAreaBound.cpp:571
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_LoadedAreaBound_WarpBodiesNotOverlappingBound {
#define HK_DISABLE_MATH_CONSTRUCTORS


struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags;
  char collisionAndShape[0x28];
  unsigned m_broadPhaseId;
  char properties[0x20];
};
class bhkWorld;
class hknpWorld {
public:
  char header[0x10];
  struct BodyManager {
    void *m_world;
    void *m_motionManager;
    hkArray<hknpBody> m_bodies;
    char tables[0x40];
    int m_peakBodyIndex;
    struct BodyIterator {
      const hknpWorld &world;
      int index;
      BodyIterator(const hknpWorld &w) : world(w), index(0) { next(); }
      void next() {
        while (++index <= world.m_bodyManager.m_peakBodyIndex) {
          if (world.m_bodyManager.m_bodies[index].m_flags & 3)
            return;
        }
        index = -1;
      }
    };
  } m_bodyManager;
  char simulationState[0x690 - 0x78];
  hknpThreadSafetyCheck m_threadSafetyCheck;
  BodyManager::BodyIterator getBodyIterator() {
    struct ReadAccess {
      hknpThreadSafetyCheck &check;
      ReadAccess(hknpThreadSafetyCheck &c) : check(c) {
        check.acquireReadAccess();
      }
      ~ReadAccess() { check.releaseReadAccess(); }
    } guard(m_threadSafetyCheck);
    return BodyManager::BodyIterator(*this);
  }
  void getBodyAabb(hknpBodyId, hkAabb &) const;
};
class hknpBSWorld : public hknpWorld {
public:
  char worldState[0x6d0 - 0x698];
  bhkWorld *m_userData;
};
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
class bhkWorld {
public:
  char worldState[0x60];
  hknpBSWorld *world;
};

extern void hknpBSWorld_markForWrite(hknpBSWorld const *self);
extern void hknpBSWorld_unmarkForRead(hknpBSWorld const *self);
extern void hknpBSWorld_unmarkForWrite(hknpBSWorld const *self);

struct WorldLock {
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;
  WorldLock(bhkWorld *owner) : mode(Write) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      world = owner ? owner->world : 0;
      if (world)
        hknpBSWorld_markForWrite(world);
    } else {
      mode = None;
      world = 0;
    }
  }
  ~WorldLock() {
    if (world) {
      if (mode == Read)
        hknpBSWorld_unmarkForRead(world);
      else
        hknpBSWorld_unmarkForWrite(world);
    }
  }
};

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

namespace bhkUtilFunctions {
NiAVObject *GetAVObjectFromBodyID(const hknpBSWorld &, hknpBodyId);
}
class LoadedAreaBound : public NiRefObject {
protected:
  hkAabb LoadedBounds;
  TESObjectCELL *pCurrentCell;
  hknpBSWorld *pWorld;
  bool bRecomputeBounds;
  bool WarpPhysicsBody(const hknpBSWorld &, hknpBodyId,
                       hkLocalArray<hknpBodyId> &);
  void WarpBodiesNotOverlappingBound(const hkAabb &boundAABB) throw();
};
// src: PC_PDB_2019 0x140637bd0
void LoadedAreaBound::WarpBodiesNotOverlappingBound(
    const hkAabb &boundAABB) throw() {
  WorldLock lock(pWorld ? pWorld->m_userData : 0);
  hkLocalArray<hknpBodyId> warpedBodiesA(50);
  for (hknpWorld::BodyManager::BodyIterator it = pWorld->getBodyIterator();
       it.index != -1; it.next()) {
    const int index = it.index;
    hknpBodyId id;
    id.m_value = index;
    if (it.world.m_bodyManager.m_bodies[index].m_broadPhaseId + 1u != 0 &&
        warpedBodiesA.indexOf(id) == -1) {
      hkAabb bodyAabb;
      pWorld->getBodyAabb(id, bodyAabb);
      if (!boundAABB.contains(bodyAabb) && !boundAABB.overlaps(bodyAabb) &&
          bhkUtilFunctions::GetAVObjectFromBodyID(*pWorld, id))
        WarpPhysicsBody(*pWorld, id, warpedBodiesA);
    }
  }
}
}   // namespace ns_LoadedAreaBound_WarpBodiesNotOverlappingBound
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1406388a0  shared/havok/LoadedAreaBound.cpp:724
namespace ns_LoadedAreaBound_WarpActor {
class LoadedAreaBound;
struct Actor {
    void** vtbl;
};
void LoadedAreaBound_FindWarpLocation(void* self, Actor* target, void* field, void* output, void* value);
void* Actor_GetCharController(Actor* target);
void LoadedAreaBound_WarpActor(LoadedAreaBound* self, Actor* apActor, void* arBodyAabb)
{
    void* warpLoc[2];
    LoadedAreaBound_FindWarpLocation(self, apActor, reinterpret_cast<char*>(apActor) + 0xd0, warpLoc, arBodyAabb);
    typedef void (__fastcall *Function)(Actor*, void*, bool);
    reinterpret_cast<Function>(apActor->vtbl[202])(apActor, warpLoc, true);
    void* result = Actor_GetCharController(apActor);
    if (result)
        *reinterpret_cast<int*>(reinterpret_cast<char*>(Actor_GetCharController(apActor)) + 0x300) &= ~0x20;
}
}   // namespace ns_LoadedAreaBound_WarpActor

// @f4 0x140639000  shared/havok/LoadedAreaBound.cpp:854
namespace ns_LoadedAreaBound_ClearBound {



struct hkSignal
{
    hkBool unsubscribeInternal(void* object, const void* f, int size);

    template <typename F>
    hkBool unsubscribe(void* object, F f)
    {
        return unsubscribeInternal(object, &f, sizeof(f));
    }
};

struct hknpEventSignal : public hkSignal {};

struct hknpEventType
{
    enum Enum { TYPE_0 = 0, TYPE_12 = 12 };
};

class hknpWorld
{
public:
    hknpEventSignal& getEventSignal(hknpEventType::Enum type);
    hknpEventSignal& getEventSignal(hknpEventType::Enum type, hknpBodyId id);
};


class hknpBSWorld : public hknpWorld {};

extern bhkNPCollisionObject* LoadedAreaBound_pBoundCollisionsAS[6];
void LoadedAreaBound_BroadphaseExit(const hknpEventHandlerInput&, const hknpEvent&);

class LoadedAreaBound : public NiRefObject
{
public:
protected:
    void ClearBound(unsigned int aiIndex);
    static void ContactEvent(const hknpEventHandlerInput&, const hknpEvent&);

public:
    char pad[0x20];
    TESObjectCELL* pCurrentCell;
    hknpBSWorld* pWorld;
    bool bRecomputeBounds;
};

// src: PC_PDB_2019 0x140639000
void LoadedAreaBound::ClearBound(unsigned int aiIndex)
{
    if (aiIndex >= 6)
        return;
    bhkNPCollisionObject*& slot = LoadedAreaBound_pBoundCollisionsAS[aiIndex];
    if (slot)
    {
        hknpEventSignal& contact = pWorld->getEventSignal(hknpEventType::TYPE_0, slot->GetBodyId());
        contact.unsubscribe(0, &LoadedAreaBound::ContactEvent);
        hknpEventSignal& other = pWorld->getEventSignal(hknpEventType::TYPE_12);
        other.unsubscribe(0, &LoadedAreaBound_BroadphaseExit);
        slot->RemoveFromWorld();
        delete slot;
        slot = 0;
    }
}
}   // namespace ns_LoadedAreaBound_ClearBound

// @f4 0x1406390e0  shared/havok/LoadedAreaBound.cpp:876
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_LoadedAreaBound_ContactEvent {
#define BSTARRAY_SPECIAL_MEMBERS

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Add(const T& aItem) throw()
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        new (static_cast<T*>(this->data) + uiIndex) T(aItem);
    }
};




class hknpBody
{
public:
    hkTransformf m_transform;
    hkUint32 m_flags;                       // bit 0/1: static/dynamic (body in use), bit 3: active (guess)
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkUint64 uiAabb50;                      // hkAabb16 m_aabb (16 bytes), not used here
    hkUint64 uiAabb58;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hkUint32 m_motionId;
    hkUint32 m_broadPhaseId;
    hkUint16 m_materialId;
    hkUint8 m_qualityId;
    hkUint8 m_timAngle;
    hkUint16 m_maxTimDistance;
    hkUint16 m_maxContactDistance;
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    hkUint8 m_spuFlags;
    hkUint8 m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUint64 m_userData;

    hkBool32 isAddedToWorld() const { return m_broadPhaseId != 0xffffffff; }
};

class hknpMotionManager;
class hknpBodyManager
{
public:
    class hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    // other body manager members, not used here
    uint64_t uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48;
    uint64_t uiUnknown50, uiUnknown58, uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78;
    uint64_t uiUnknown80, uiUnknown88, uiUnknown90, uiUnknown98, uiUnknownA0, uiUnknownA8;
    uint64_t uiUnknownB0, uiUnknownB8, uiUnknownC0;
};


struct hknpReadAccessScope
{
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck& check) throw() : m_check(check) { m_check.acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() throw() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};

class hknpWorld : public hkReferencedObject
{
public:
    // the caller tests bodyId.isValid() first
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const throw()
    {
        hknpReadAccessScope readScope(m_threadSafetyCheck);
        return bodyId.value() < (hkUint32)m_bodyManager.m_bodies.getCapacity()
            && (m_bodyManager.m_bodies[bodyId.value()].m_flags & 3) != 0;
    }

    hknpBodyManager m_bodyManager;
    // other world members, not used here
    uint64_t uiUnknownD8, uiUnknownE0, uiUnknownE8, uiUnknownF0, uiUnknownF8, uiUnknown100;
    uint64_t uiUnknown108, uiUnknown110, uiUnknown118, uiUnknown120, uiUnknown128, uiUnknown130;
    uint64_t uiUnknown138, uiUnknown140, uiUnknown148, uiUnknown150, uiUnknown158, uiUnknown160;
    uint64_t uiUnknown168, uiUnknown170, uiUnknown178, uiUnknown180, uiUnknown188, uiUnknown190;
    uint64_t uiUnknown198, uiUnknown1A0, uiUnknown1A8, uiUnknown1B0, uiUnknown1B8, uiUnknown1C0;
    uint64_t uiUnknown1C8, uiUnknown1D0, uiUnknown1D8, uiUnknown1E0, uiUnknown1E8, uiUnknown1F0;
    uint64_t uiUnknown1F8, uiUnknown200, uiUnknown208, uiUnknown210, uiUnknown218, uiUnknown220;
    uint64_t uiUnknown228, uiUnknown230, uiUnknown238, uiUnknown240, uiUnknown248, uiUnknown250;
    uint64_t uiUnknown258, uiUnknown260, uiUnknown268, uiUnknown270, uiUnknown278, uiUnknown280;
    uint64_t uiUnknown288, uiUnknown290, uiUnknown298, uiUnknown2A0, uiUnknown2A8, uiUnknown2B0;
    uint64_t uiUnknown2B8, uiUnknown2C0, uiUnknown2C8, uiUnknown2D0, uiUnknown2D8, uiUnknown2E0;
    uint64_t uiUnknown2E8, uiUnknown2F0, uiUnknown2F8, uiUnknown300, uiUnknown308, uiUnknown310;
    uint64_t uiUnknown318, uiUnknown320, uiUnknown328, uiUnknown330, uiUnknown338, uiUnknown340;
    uint64_t uiUnknown348, uiUnknown350, uiUnknown358, uiUnknown360, uiUnknown368, uiUnknown370;
    uint64_t uiUnknown378, uiUnknown380, uiUnknown388, uiUnknown390, uiUnknown398, uiUnknown3A0;
    uint64_t uiUnknown3A8, uiUnknown3B0, uiUnknown3B8, uiUnknown3C0, uiUnknown3C8, uiUnknown3D0;
    uint64_t uiUnknown3D8, uiUnknown3E0, uiUnknown3E8, uiUnknown3F0, uiUnknown3F8, uiUnknown400;
    uint64_t uiUnknown408, uiUnknown410, uiUnknown418, uiUnknown420, uiUnknown428, uiUnknown430;
    uint64_t uiUnknown438, uiUnknown440, uiUnknown448, uiUnknown450, uiUnknown458, uiUnknown460;
    uint64_t uiUnknown468, uiUnknown470, uiUnknown478, uiUnknown480, uiUnknown488, uiUnknown490;
    uint64_t uiUnknown498, uiUnknown4A0, uiUnknown4A8, uiUnknown4B0, uiUnknown4B8, uiUnknown4C0;
    uint64_t uiUnknown4C8, uiUnknown4D0, uiUnknown4D8, uiUnknown4E0, uiUnknown4E8, uiUnknown4F0;
    uint64_t uiUnknown4F8, uiUnknown500, uiUnknown508, uiUnknown510, uiUnknown518, uiUnknown520;
    uint64_t uiUnknown528, uiUnknown530, uiUnknown538, uiUnknown540, uiUnknown548, uiUnknown550;
    uint64_t uiUnknown558, uiUnknown560, uiUnknown568, uiUnknown570, uiUnknown578, uiUnknown580;
    uint64_t uiUnknown588, uiUnknown590, uiUnknown598, uiUnknown5A0, uiUnknown5A8, uiUnknown5B0;
    uint64_t uiUnknown5B8, uiUnknown5C0, uiUnknown5C8, uiUnknown5D0, uiUnknown5D8, uiUnknown5E0;
    uint64_t uiUnknown5E8, uiUnknown5F0, uiUnknown5F8, uiUnknown600, uiUnknown608, uiUnknown610;
    uint64_t uiUnknown618, uiUnknown620, uiUnknown628, uiUnknown630, uiUnknown638, uiUnknown640;
    uint64_t uiUnknown648, uiUnknown650, uiUnknown658, uiUnknown660, uiUnknown668, uiUnknown670;
    uint64_t uiUnknown678, uiUnknown680, uiUnknown688;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

struct hknpSolverData;

struct hknpEventHandlerInput
{
    hknpWorld* m_world;
    hknpSolverData* m_solverData;
    void* m_commandWriter;                  // hkBlockStream<hkCommand>::Writer*
    hknpSimulationThreadContext* m_simulationThreadContext;
    unsigned int m_bodiesAreReversed;
};


// The contact event the handler receives (type and field names guessed).
struct hknpBodyPairEvent : public hknpEvent
{
    hknpBodyId bodyIds[2];
    hkUint8 uiUnknown10;                    // meaning unknown
    bool bIgnore;                           // name guessed: set, the contact is skipped
};

// One recorded contact: the other body, then the reported body (names guessed).
struct BodyContact
{
    BodyContact(hknpBodyId aOtherBody, hknpBodyId aBody) throw() : otherBody(aOtherBody), body(aBody) {}
    BodyContact(const BodyContact& aOther) throw() : otherBody(aOther.otherBody), body(aOther.body) {}

    hknpBodyId otherBody;
    hknpBodyId body;
};

// Contacts collected for later processing (real name unknown).
extern BSTArray<BodyContact> LoadedAreaBound_HitListS;

class LoadedAreaBound
{
protected:
    static void ContactEvent(hknpEventHandlerInput const& arInput, hknpEvent const& arEvent) throw();
};

// src: PC_PDB_2019 0x1406390e0
void LoadedAreaBound::ContactEvent(hknpEventHandlerInput const& arInput, hknpEvent const& arEvent) throw()
{
    const hknpBodyPairEvent& rEvent = static_cast<const hknpBodyPairEvent&>(arEvent);
    hknpBodyId bodyId = rEvent.bodyIds[arInput.m_bodiesAreReversed];
    hknpBodyId otherId = rEvent.bodyIds[1 - arInput.m_bodiesAreReversed];
    if (!rEvent.bIgnore
        && bodyId.isValid() && arInput.m_world->isBodyValid(bodyId)
        && otherId.isValid() && arInput.m_world->isBodyValid(otherId)) {
        LoadedAreaBound_HitListS.Add(BodyContact(otherId, bodyId));
    }
}
}   // namespace ns_LoadedAreaBound_ContactEvent
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140639230  shared/havok/LoadedAreaBound.cpp:894
namespace ns_LoadedAreaBound_BroadphaseExit {


struct hknpUnaryBodyEvent : public hknpEvent
{
    hknpBodyId bodyId;   // 0x08
};

template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class KeyValuePolicy, class HashPolicy, class Allocator, unsigned int MinimumSize> struct BSTScatterTableTraits;

template <class Traits>
class BSTScatterTableBase
{
protected:
    bool SetAtImpl(const hknpBodyId& key, const hknpBodyId& value);
};

class BodyIdSet :
    public BSTScatterTableBase<
        BSTScatterTableTraits<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>,
            BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy> >, 8> >
{
public:
    bool Insert(const hknpBodyId& bodyId) { return SetAtImpl(bodyId, bodyId); }
};

extern BodyIdSet LoadedAreaBound_BroadphaseExitSet_at_8;   // the bodies that left the loaded area

class LoadedAreaBound
{
protected:
    static void BroadphaseExit(const hknpEventHandlerInput& input, const hknpEvent& event);
};

// src: STRING "LoadedAreaBound::BroadphaseExit" (the name under which LoadedAreaBound::Create subscribes it to the physics event)
// Remembers a body that has left the bounds of the loaded area.
void LoadedAreaBound::BroadphaseExit(const hknpEventHandlerInput& input, const hknpEvent& arEvent)
{
    LoadedAreaBound_BroadphaseExitSet_at_8.Insert(static_cast<const hknpUnaryBodyEvent&>(arEvent).bodyId);
}
}   // namespace ns_LoadedAreaBound_BroadphaseExit

// @f4 0x140639250  shared/havok/LoadedAreaBound.cpp:905
// src: PC_PDB_2019 0x140639250
// LoadedAreaBound::ComputeSpeedReflector: speed scale to apply to a body hitting one of the bound walls.




class LoadedAreaBound
{
protected:
	hkVector4f ComputeSpeedReflector(const hknpBodyId& arBoundId) const;
};

extern __m128 xmm_3f8000003f8000003f8000003f800000;                       // (1,1,1,1)
extern bhkNPCollisionObject* LoadedAreaBound_pBoundCollisionsAS[6];     // the six bound walls

hkVector4f LoadedAreaBound::ComputeSpeedReflector(const hknpBodyId& arBoundId) const
{
	hkVector4f reflector;
	reflector.m_quad = xmm_3f8000003f8000003f8000003f800000;
	hknpBodyId id = arBoundId;
	bhkNPCollisionObject** ppWall = LoadedAreaBound_pBoundCollisionsAS;
	for (; ppWall != LoadedAreaBound_pBoundCollisionsAS + 6; ++ppWall)
	{
		if (*ppWall && (*ppWall)->AccessBody()->m_id == id)
			break;
	}
	switch (ppWall - LoadedAreaBound_pBoundCollisionsAS)
	{
	case 0:
	case 1:
		reflector.m_quad.m128_f32[2] = -0.3f;
		break;
	case 2:
	case 5:
		reflector.m_quad.m128_f32[1] = -0.3f;
		break;
	case 3:
	case 4:
		reflector.m_quad.m128_f32[0] = -0.3f;
		break;
	}
	return reflector;
}

// @f4 0x140639350  shared/havok/LoadedAreaBound.cpp:282
namespace ns_LoadedAreaBound_lambda_74d2640f_operator_call {
struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;


// A physics body.
class hknpBody {
public:
    enum FlagsEnum {
        IS_STATIC = 1,
        IS_DYNAMIC = 2
    };

    __forceinline hkBool32 isValid() const { return m_flags.anyIsSet(IS_STATIC | IS_DYNAMIC); }

    char unk00[0x40];
    hkFlags<FlagsEnum, hkUint32> m_flags;
    char unk44[0x4C];
};

class hknpWorld;
class hknpMotionManager;

// Owns the bodies of a physics world.
class hknpBodyManager {
public:
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody> m_bodies;
};

// A physics world.
class hknpWorld : public hkReferencedObject {
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.isValid() && bodyId.value() < static_cast<hkUint32>(m_bodyManager.m_bodies.getCapacity())
            && m_bodyManager.m_bodies[bodyId.value()].isValid();
    }

    hknpBodyManager m_bodyManager;
};


// The game's physics world.
class hknpBSWorld : public hknpWorld {
public:
    // Holds read access to a world for the length of a scope.
    struct ReadAccessScope {
        ReadAccessScope(hknpThreadSafetyCheck& arCheck) : rCheck(arCheck) { rCheck.acquireReadAccess(); }
        ~ReadAccessScope() { rCheck.releaseReadAccess(); }
        hknpThreadSafetyCheck& rCheck;
    };

    // True when the id names a body that is in the world; the test is made with read access held.
    __forceinline hkBool32 IsBodyValid(hknpBodyId aBodyId) const
    {
        ReadAccessScope lock(worldLock);
        return isBodyValid(aBodyId);
    }

    char unk30[0x660];
    mutable hknpThreadSafetyCheck worldLock;
};

template <class T>
class hkLocalArray : public hkArray<T> {
};

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

// The invisible walls around the loaded area.
class LoadedAreaBound {
public:
    struct WarpBodyFunctor;

protected:
    bool WarpPhysicsBody(const hknpBSWorld& arWorld, hknpBodyId aBodyId, hkLocalArray<hknpBodyId>& arWarpedBodies);

    char unk00[0x38];
    hknpBSWorld* pWorld;
};

// Warps one body, unless it was warped already or is no longer in the world.
struct LoadedAreaBound::WarpBodyFunctor {
    BSContainer::ForEachResult operator()(hknpBodyId aBodyId) const;

    hkLocalArray<hknpBodyId>& rWarpedBodies;
    LoadedAreaBound* pBound;
};

// src: PC_PDB_2019 0x140639350
BSContainer::ForEachResult LoadedAreaBound::WarpBodyFunctor::operator()(hknpBodyId aBodyId) const
{
    if (rWarpedBodies.indexOf(aBodyId) == -1) {
        if (pBound->pWorld->IsBodyValid(aBodyId)) {
            pBound->WarpPhysicsBody(*pBound->pWorld, aBodyId, rWarpedBodies);
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_LoadedAreaBound_lambda_74d2640f_operator_call

// @f4 0x140639430  shared/havok/LoadedAreaBound.cpp:496
namespace ns_LoadedAreaBound_lambda_218a6d93_operator_call {
struct Target;

struct Item;

// The state the visitor fills in: the largest scaled value seen so far is kept at +0x18.
struct VisitState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    float maxValue;
};

Target* ExtraDataList_GetCellHfCollision(void* handle);
void CellHfCollision_CalcAabb(Target* target, VisitState* state);
bool TESObjectCELL_GetMaxHeight(Item* item, float* value);

extern float fBS2HkScaleSC_LoadedAreaBound;

struct ItemVisitor {
    VisitState* state;

    int LoadedAreaBound_lambda_218a6d93_operator_call(Item* const& entry);
};

// Visits one item: passes its target to the state, then raises the state's maximum to the item's scaled value.
int ItemVisitor::LoadedAreaBound_lambda_218a6d93_operator_call(Item* const& entry)
{
    Item* item = entry;
    if (item) {
        void* handle = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(item) + 0x48);
        Target* target = ExtraDataList_GetCellHfCollision(handle);
        if (target)
            CellHfCollision_CalcAabb(target, state);
        float value = 0.0f;
        if (TESObjectCELL_GetMaxHeight(item, &value)) {
            float scaled = fBS2HkScaleSC_LoadedAreaBound * value;
            state->maxValue = (scaled > state->maxValue) ? scaled : state->maxValue;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_LoadedAreaBound_lambda_218a6d93_operator_call

// @f4 0x1406394d0  shared/havok/LoadedAreaBound.cpp:909
namespace ns_LoadedAreaBound_lambda_87f288ee_operator_call {
struct Object;
struct Result0;

struct Object
{
	unsigned int u0;
};

struct Result0
{
	char pad00[0x60];
	unsigned int u60;
};

Result0* bhkNPCollisionObject_AccessBody(unsigned __int64);

unsigned char LoadedAreaBound_lambda_87f288ee_operator_call(Object* apThis, unsigned __int64 boundObject)
{
	if (boundObject)
	{
	unsigned int v0 = apThis->u0;
	Result0* accessBody = bhkNPCollisionObject_AccessBody(boundObject);
	Result0* v1 = accessBody;
	if (accessBody->u60 == v0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_LoadedAreaBound_lambda_87f288ee_operator_call

// @f4 0x140639520  bsmain/BSQueuedResourceCollection.h:216
namespace ns_LoadedAreaBound_lambda_84b57a48_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool LoadedAreaBound_lambda_84b57a48_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_LoadedAreaBound_lambda_84b57a48_operator_call

// @f4 0x1406395a0  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool LoadedAreaBound_lambda_726b8d50_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x140639670  bsmain/BSQueuedResourceCollection.h:251
namespace ns_LoadedAreaBound_lambda_bd01d0ca_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool LoadedAreaBound_lambda_bd01d0ca_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_LoadedAreaBound_lambda_bd01d0ca_operator_call

// @f4 0x1406396c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_LoadedAreaBound_lambda_bd01d0ca_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool LoadedAreaBound_lambda_bd01d0ca_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_LoadedAreaBound_lambda_bd01d0ca_helper_func_cdecl

// @f4 0x140639740  bsmain/BSQueuedResourceCollection.h:251
namespace ns_LoadedAreaBound_lambda_130d5f11_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool LoadedAreaBound_lambda_130d5f11_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_LoadedAreaBound_lambda_130d5f11_operator_call

// @f4 0x140639760  bsmain/BSQueuedResourceCollection.h:251
namespace ns_LoadedAreaBound_lambda_130d5f11_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool LoadedAreaBound_lambda_130d5f11_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_LoadedAreaBound_lambda_130d5f11_helper_func_cdecl

// @f4 0x140639790  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_GridCellArray {
extern "C" void* ExtraDataList_GetCellHfCollision(void* value);
extern "C" void CellHfCollision_CalcAabb(void* component, void* state);
extern "C" bool TESObjectCELL_GetMaxHeight(void* object, float* value);

extern "C" float fBS2HkScaleSC_LoadedAreaBound;

// A reference-counted object in the array.  src: reasoned name
struct ElementObject
{
    uint8_t m_auGap00[0x48];
    void* m_pField48;  // 0x48
};

// One 16-byte array element.  src: reasoned name
#pragma pack(push, 1)
union Element
{
    struct Fields
    {
        ElementObject* m_pObject;  // 0x00
        uint64_t m_uField08;       // 0x08
    } m_kFields;
    __m128 m_v;
};
#pragma pack(pop)

// The shared state the values are written to.  src: reasoned name
struct hkAabb
{
    uint8_t m_auGap00[0x18];
    float m_fField18;  // 0x18
};

// The holder of the shared state.  src: reasoned name
struct StateHolder
{
    hkAabb* m_pState;  // 0x00
};

// The array of elements.  src: reasoned name
struct ElementArray
{
    Element* m_pData;     // 0x00
    uint32_t m_uCapacity; // 0x08
    uint32_t m_uPad0c;    // 0x0c
    uint32_t m_uCount;    // 0x10
};

// src: reasoned name — updates the shared state from the array elements.
int32_t BSTArray_ForEach_GridCellArray(ElementArray* self, StateHolder* functor)
{
    Element* end = NULL;
    Element* begin = end;
    if (self->m_uCount)
        begin = self->m_pData;
    if (self->m_uCount)
        end = self->m_pData + self->m_uCount;

    if (begin == end)
        return BSContainer::Continue;

    for (Element* position = begin; position != end; ++position)
    {
        __m128 raw = _mm_loadu_ps((const float*)position);
        ElementObject* object = (ElementObject*)(uintptr_t)_mm_cvtsi128_si64(_mm_castps_si128(raw));
        if (object)
        {
            void* component = ExtraDataList_GetCellHfCollision(object->m_pField48);
            if (component)
                CellHfCollision_CalcAabb(component, functor->m_pState);

            float value = 0.0f;
            if (TESObjectCELL_GetMaxHeight(object, &value))
            {
                hkAabb* state = functor->m_pState;
                float scaled = value * fBS2HkScaleSC_LoadedAreaBound;
                float current = state->m_fField18;
                state->m_fField18 = (scaled > current) ? scaled : current;
            }
        }
    }

    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_GridCellArray

// @f4 0x140639860  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_74d2640f {
extern "C" uint32_t LoadedAreaBound_lambda_74d2640f_operator_call(void* visitor, uint32_t key);

struct Entry {
    uint32_t key;
    uint32_t padKey;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until visitor returns 0.
// src: reasoned name
void TraverseEntries(Table* table, void* arFunctor) {
    Iter it = table->Begin();
    Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = LoadedAreaBound_lambda_74d2640f_operator_call(arFunctor, it.cur->key);
        it.Advance();
    }
}
}   // namespace ns_BSTSetBase_ForEach_lambda_74d2640f

// @f4 0x140639900  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_74d2640f {
extern "C" uint32_t LoadedAreaBound_lambda_74d2640f_operator_call(void* visitor, uint32_t key);

struct Entry {
    uint32_t key;
    uint32_t padKey;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until indirect visitor returns 0.
// src: reasoned name
void TraverseEntries(Table* table, void** aFunctor) {
    Iter it = table->Begin();
    Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = LoadedAreaBound_lambda_74d2640f_operator_call(*aFunctor, it.cur->key);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_74d2640f

// @f4 0x1406399b0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_hknpBodyId_BSTSetKeyValuePolicy {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t EntryPages_Root_pVoidPrev;
    uint64_t EntryPages_Root_pVoidNext;
    Entry* entries;
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_hknpBodyId_BSTSetKeyValuePolicy(EntryTable* table, void (*aFunctor)(Entry*, Entry*), bool abFreeMemory)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    aFunctor(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_hknpBodyId_BSTSetKeyValuePolicy

// @f4 0x140639a70  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_hknpBodyId_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor {
struct ScatterEntry {
    uint32_t key;
    ScatterEntry* next;

    ScatterEntry(const uint32_t& newKey, ScatterEntry* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_hknpBodyId_BSTSetKeyValuePolicy(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const uint32_t* unusedVal);
};

// src: PC_PDB_2019 0x140639a70
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uint32_t* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_hknpBodyId_BSTSetKeyValuePolicy(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_hknpBodyId_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor

// @f4 0x140639ba0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_hknpBodyId_BSTSetKeyValuePolicy_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_hknpBodyId_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_hknpBodyId_BSTSetKeyValuePolicy(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_hknpBodyId_BSTSetKeyValuePolicy_BSTScatterTableKernel(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_hknpBodyId_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_hknpBodyId_BSTSetKeyValuePolicy(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_hknpBodyId_BSTSetKeyValuePolicy_BSTScatterTableKernel

// @f4 0x140639c30  VC/algorithm:42
namespace ns_std_Find_if_bhkNPCollisionObject_lambda_87f288ee {
struct Info {
    char pad[0x60];
    uint32_t id;
};

struct Elem;
Info* bhkNPCollisionObject_AccessBody(Elem* e);

struct Pred {
    uint32_t key;
    bool operator()(Elem* e) const
    {
        return e && bhkNPCollisionObject_AccessBody(e)->id == key;
    }
};

static inline bool Test(Pred p, Elem* e) { return p(e); }
Elem** std_Find_if_bhkNPCollisionObject_lambda_87f288ee(Elem** _First, Elem** _Last, Pred _Pred)
{
    for (; _First != _Last; ++_First) {
        if (Test(_Pred, *_First))
            break;
    }
    return _First;
}
}   // namespace ns_std_Find_if_bhkNPCollisionObject_lambda_87f288ee

// @f4 0x140639d00  VC/algorithm:52
namespace ns_std_find_if_bhkNPCollisionObject_lambda_87f288ee {
struct Object
{
    char pad00[0x60];
    uint32_t id;    // 0x60
};

Object* bhkNPCollisionObject_AccessBody(void* item);

struct MatchId
{
    uint32_t id;
    bool operator()(void* item) const { return item && bhkNPCollisionObject_AccessBody(item)->id == id; }
};

// std::find_if-style search.
template <class It, class Pred>
It FindIf(It first, It last, Pred pred)
{
    for (; first != last; ++first)
        if (pred(*first))
            break;
    return first;
}

void** std_find_if_bhkNPCollisionObject_lambda_87f288ee(void** _First, void** _Last, MatchId _Pred)
{
    return FindIf(_First, _Last, _Pred);
}
}   // namespace ns_std_find_if_bhkNPCollisionObject_lambda_87f288ee

// @f4 0x140639f00  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_hknpBodyId_hknpBodyId_BSTArrayHeapAllocator_dtor {
struct BSTTupleHknpBodyIdHknpBodyId;  // BSTTuple<hknpBodyId,hknpBodyId>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<hknpBodyId,hknpBodyId>, BSTArrayHeapAllocator>
struct BSTTupleHknpBodyIdHknpBodyIdArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTTuple_hknpBodyId_hknpBodyId_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleHknpBodyIdHknpBodyIdArray::BSTArray_BSTTuple_hknpBodyId_hknpBodyId_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTTuple_hknpBodyId_hknpBodyId_BSTArrayHeapAllocator_dtor

// @f4 0x140639f50  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_hknpBodyId_BSTSetKeyValuePolicy {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_hknpBodyId_BSTSetKeyValuePolicy(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_hknpBodyId_BSTSetKeyValuePolicy(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_hknpBodyId_BSTSetKeyValuePolicy(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_hknpBodyId_BSTSetKeyValuePolicy

// @f4 0x14063a070  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hknpConvexShape_dtor_LoadedAreaBound {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hknpConvexShape_dtor_LoadedAreaBound

// @f4 0x14063a0e0  Havok/physics/physics/collide/shape/decorator/scaled/hknpScaledConvexShape.h:147
namespace ns_hknpScaledConvexShape_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpScaledConvexShape_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hknpScaledConvexShape_operator_new

// @f4 0x14063a110  shared/havok/LoadedAreaBound.h:55
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void LoadedAreaBound_operator_delete(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, true);
}

// @f4 0x14063a150  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hknpConvexShape_operator_assign_LoadedAreaBound {
void hkRefPtr_hknpConvexShape_operator_assign_LoadedAreaBound(SharedObject** slot, SharedObject* e)
{
    if (e && e->owners) {
        long old;
        long updated;
        do {
            old = e->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&e->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = e;
}
}   // namespace ns_hkRefPtr_hknpConvexShape_operator_assign_LoadedAreaBound

// @f4 0x14063a280
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_hknpBodyId_BSTSetKeyValuePolicy {
// MemoryManager globals // src: PDB 1.10.155
struct MemoryManagerBuffer; // src: PDB 1.10.155

extern unsigned char MemoryManager_Instance_cbuffer[]; // MemoryManager::Instance::`2'::cbuffer // src: PDB 1.10.155
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager::Instance::`2'::uiinitFence // src: PDB 1.10.155

void MemoryManager_UpdateInitState(unsigned char* pInitialized, unsigned int* puiinitFence); // MemoryManager::UpdateInitState // src: PDB 1.10.155
void MemoryManager_Deallocate(void* pBuffer, void* pObject, bool bUnknown); // MemoryManager::Deallocate // src: PDB 1.10.155

struct BSTScatterTableEntry // src: PDB 1.10.155
{
    void* pPrev;       // offset 0
    void* pNext;       // offset 8
};

BSTScatterTableEntry* BSTScatterTableEntry_scalar_deleting_dtor_hknpBodyId_BSTSetKeyValuePolicy(BSTScatterTableEntry* thisptr, char a2) // src: PDB 1.10.155
{
    thisptr->pNext = nullptr;
    if (a2 & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, thisptr, false);
    }
    return thisptr;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_hknpBodyId_BSTSetKeyValuePolicy

// @f4 0x14063a2d0
namespace ns_LoadedAreaBound_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void LoadedAreaBound_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);

void* LoadedAreaBound_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    LoadedAreaBound_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_LoadedAreaBound_scalar_deleting_dtor

// @f4 0x14063a3e0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_hknpBodyId_BSTSetKeyValuePolicy {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_hknpBodyId_BSTSetKeyValuePolicy(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_hknpBodyId_BSTSetKeyValuePolicy

// @f4 0x14063a470  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTTuple_hknpBodyId_hknpBodyId_BSTArrayHeapAllocator_Clear {
struct BSTTupleHknpBodyIdHknpBodyId;  // BSTTuple<hknpBodyId,hknpBodyId>

// BSTArray<BSTTuple<hknpBodyId,hknpBodyId>, BSTArrayHeapAllocator>
struct BSTTupleHknpBodyIdHknpBodyIdArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleHknpBodyIdHknpBodyIdArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_hknpBodyId_hknpBodyId_BSTArrayHeapAllocator_Clear

// @f4 0x14063a4f0  bscore/BSTScatterTable.h:1666
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_hknpBodyId_BSTSetKeyValuePolicy(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x14063a540  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_hknpBodyId {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_hknpBodyId()
{
}
}   // namespace ns_BSTArray_DestructItems_hknpBodyId

// @f4 0x14063a550  bscore/BSTScatterTable.h:1340
namespace ns_BSTScatterTableBase_EndImpl_hknpBodyId {
struct Item
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[0x4];
    uint32_t index;
    uint8_t unknown008[0x18];
    Item* items;
};

struct OutputRange
{
    void* begin;
    void* end;
};

OutputRange* BSTScatterTableBase_EndImpl_hknpBodyId(Object* object, OutputRange* result)
{
    if (object->items != nullptr)
    {
        Item* item = &object->items[object->index];
        result->begin = item;
        result->end = item;
        return result;
    }
    result->begin = nullptr;
    result->end = nullptr;
    return result;
}
}   // namespace ns_BSTScatterTableBase_EndImpl_hknpBodyId

// @f4 0x14063a580  game/ai/Actor.h:846
namespace ns_Actor_GetEditorLocationCoord {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x2d8];
	unsigned int u2d8;
	unsigned int u2dc;
	unsigned int u2e0;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

Arg1* Actor_GetEditorLocationCoord(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = apThis->u2d8;
	apArg1->u4 = apThis->u2dc;
	apArg1->u8 = apThis->u2e0;
	return apArg1;
}
}   // namespace ns_Actor_GetEditorLocationCoord

// @f4 0x14063a5a0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_hknpBodyId_BSTSetKeyValuePolicy {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_hknpBodyId_BSTSetKeyValuePolicy(HashTable* table, HashEntry* apTable)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &apTable[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_hknpBodyId_BSTSetKeyValuePolicy

// @f4 0x14063a5f0  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_hknpBodyId {
// One entry of the array.  src: reasoned name
struct Entry
{
    uint8_t m_auGap00[8];
    void* m_pField08;    // 0x08
};

// src: reasoned name — skips the entries whose 0x08 field is set.
Entry* BSTScatterTableKernel_GetOccupied_hknpBodyId(Entry* apStart, Entry* apEnd)
{
    for (;;)
    {
        bool stop = apStart >= apEnd || apStart->m_pField08 != NULL;
        if (stop)
            break;

        ++apStart;
    }

    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_hknpBodyId

// @f4 0x14063a610  bscore/BSTScatterTable.h:217
namespace ns_BSTScatterTableKernel_HashToEntry_hknpBodyId {
uint64_t BSTScatterTableKernel_HashToEntry_hknpBodyId(uint64_t self, uint64_t apTable, uint64_t auiHashValue)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x4);
    return (((static_cast<uint64_t>((value1 - 1)) & static_cast<uint64_t>(static_cast<uint32_t>(auiHashValue))) << 4) + apTable);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_hknpBodyId

// @f4 0x14063a630  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_hknpBodyId(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x14063a6a0  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_hknpBodyId_BSTSetKeyValuePolicy()
{
}

// @f4 0x14063a6b0  bscore/BSTScatterTable.h:77
namespace ns_BSTScatterTableEntry_hknpBodyId_hknpBodyId_BSTSetKeyValuePolicy_QKey {
// Returns the object itself.
void* BSTScatterTableEntry_hknpBodyId_hknpBodyId_BSTSetKeyValuePolicy_QKey(void* self) { return self; }
}   // namespace ns_BSTScatterTableEntry_hknpBodyId_hknpBodyId_BSTSetKeyValuePolicy_QKey

// @f4 0x14063a6c0  bscore/bstset.h:32
namespace ns_BSTSetKeyValuePolicy_hknpBodyId_hknpBodyId_QKey {
// Returns the object itself.
void* BSTSetKeyValuePolicy_hknpBodyId_hknpBodyId_QKey(void* self) { return self; }
}   // namespace ns_BSTSetKeyValuePolicy_hknpBodyId_hknpBodyId_QKey

// @f4 0x14063a6d0  bscore/bstset.h:91
namespace ns_BSTSetBase_QSize_hknpBodyId {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTSetBase_QSize_hknpBodyId(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace ns_BSTSetBase_QSize_hknpBodyId

// @f4 0x14063a6e0  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_hknpBodyId {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_hknpBodyId(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_hknpBodyId

// @f4 0x14063a6f0  bscore/BSTScatterTable.h:163
extern void* BSTScatterTableKernel_deadbeef_hknpBodyId_BSTSetKeyValuePolicy;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437187b8.
void* BSTScatterTableKernel_QTerminatorAddr_hknpBodyId_BSTSetKeyValuePolicy()
{
    return &BSTScatterTableKernel_deadbeef_hknpBodyId_BSTSetKeyValuePolicy;
}

// @f4 0x14063a700  bscore/BSTScatterTable.h:78
// Returns the object itself.
void* BSTScatterTableEntry_hknpBodyId_hknpBodyId_BSTSetKeyValuePolicy_QValue(void* self) { return self; }

// @f4 0x14063a710  bscore/bstset.h:33
namespace ns_BSTSetKeyValuePolicy_hknpBodyId_hknpBodyId_QValue {
// Returns the object itself.
void* BSTSetKeyValuePolicy_hknpBodyId_hknpBodyId_QValue(void* self) { return self; }
}   // namespace ns_BSTSetKeyValuePolicy_hknpBodyId_hknpBodyId_QValue

// @f4 0x14063a720  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_hknpBodyId_BSTSetKeyValuePolicy {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_hknpBodyId_BSTSetKeyValuePolicy
{
    unsigned int key;
    unsigned int pad04;
    Entry_BSTScatterTableBase_Rehash_hknpBodyId_BSTSetKeyValuePolicy* next;
};

struct Table_BSTScatterTableBase_Rehash_hknpBodyId_BSTSetKeyValuePolicy
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_hknpBodyId_BSTSetKeyValuePolicy* entries;
};

void BSTScatterTableKernel_SetAt_hknpBodyId_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_hknpBodyId_BSTSetKeyValuePolicy* table, Entry_BSTScatterTableBase_Rehash_hknpBodyId_BSTSetKeyValuePolicy* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_hknpBodyId_BSTSetKeyValuePolicy* source);

void BSTScatterTableBase_Rehash_hknpBodyId_BSTSetKeyValuePolicy(Table_BSTScatterTableBase_Rehash_hknpBodyId_BSTSetKeyValuePolicy* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_hknpBodyId_BSTSetKeyValuePolicy* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_hknpBodyId_BSTSetKeyValuePolicy* entries = (Entry_BSTScatterTableBase_Rehash_hknpBodyId_BSTSetKeyValuePolicy*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_hknpBodyId_BSTSetKeyValuePolicy), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_hknpBodyId_BSTSetKeyValuePolicy* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_hknpBodyId_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_hknpBodyId_BSTSetKeyValuePolicy

// @f4 0x14063a840  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_hknpBodyId_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_hknpBodyId_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_hknpBodyId_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x14063a9d0  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_hknpBodyId_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_hknpBodyId_BSTSetKeyValuePolicy(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_hknpBodyId_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_hknpBodyId_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_hknpBodyId_BSTSetKeyValuePolicy(map);
    }
}

// @f4 0x14063aa90  Havok/common/base/container/array/hkarray.inl:406
namespace ns_hkArrayBase_hknpBodyId_append {
// src: PDB 1.10.155





template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    __forceinline void _reserve(hkMemoryAllocator& alloc, int n) {
        int cap = getCapacity();
        if (cap < n) {
            int cap2 = 2 * cap;
            int req = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, req, sizeof(T));
        }
    }
    void append(hkMemoryAllocator& alloc, const T* t, int numtoinsert);
};

template <>
void hkArrayBase<hknpBodyId>::append(hkMemoryAllocator& alloc, const hknpBodyId* a, int numtoinsert) {
    int newSize = m_size + numtoinsert;
    if (newSize > getCapacity()) {
        _reserve(alloc, newSize);
    }
    hknpBodyId* dst = m_data + m_size;
    for (int i = 0; i < numtoinsert; ++i) {
        ::new (dst + i) hknpBodyId(a[i]);
    }
    m_size = newSize;
}
}   // namespace ns_hkArrayBase_hknpBodyId_append

// @f4 0x14063ab30  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hknpBodyId_reserve {
struct ArrayAllocator;

struct ReserveResult
{
    int32_t code;
};

struct IndexArray
{
    int32_t* entries;
    int32_t count;
    uint32_t capacityAndFlags;
};

ReserveResult* hkArrayUtil_reserve(ReserveResult* result, ArrayAllocator* allocator,
                           IndexArray* array, int32_t capacity, int32_t elementSize);

ReserveResult* hkArrayBase_hknpBodyId_reserve(IndexArray* array, ReserveResult* result,
                            ArrayAllocator* alloc, int32_t n)
{
    const int32_t capacity = array->capacityAndFlags & 0x3fffffffu;
    if (capacity < n)
    {
        const int32_t doubled = capacity * 2;
        const int32_t grown = n < doubled ? doubled : n;
        hkArrayUtil_reserve(result, alloc, array, grown, sizeof(*array->entries));
    }
    else
    {
        result->code = 0;
    }
    return result;
}
}   // namespace ns_hkArrayBase_hknpBodyId_reserve

// @f4 0x14063ab90  Havok/physics/physics/dynamics/world/hknpWorld.inl:137
namespace ns_hknpWorld_accessBody {
// addr: 0x14005b500
// src: PC_PDB_2019 0x14005b500
// src: public symbol name, PC_PDB_2019 0x14005b500
// hknpWorld::getBodyUnchecked(bodyId): read-locked body lookup by body id


struct hknpBodyId {
    int32_t value;
};


extern "C" {
// acquireReadAccess
void hknpThreadSafetyCheck_acquireWriteAccess(hknpThreadSafetyCheck* check) throw();
// releaseReadAccess
void hknpThreadSafetyCheck_releaseWriteAccess(hknpThreadSafetyCheck* check) throw();
}

struct ReadAccessGuard {
    hknpThreadSafetyCheck& check;

    ReadAccessGuard(hknpThreadSafetyCheck& c) : check(c)
    {
        hknpThreadSafetyCheck_acquireWriteAccess(&check);
    }

    ~ReadAccessGuard()
    {
        hknpThreadSafetyCheck_releaseWriteAccess(&check);
    }

private:
    ReadAccessGuard& operator=(const ReadAccessGuard&);
};

struct hknpWorld {
    char pad000[0x20];
    hknpBody* m_bodyManager_m_bodies_m_data;
    char pad028[0x690 - 0x28];
    mutable hknpThreadSafetyCheck safetyCheck;

    const hknpBody& hknpWorld_accessBody(hknpBodyId bodyId) const;
};

const hknpBody& hknpWorld::hknpWorld_accessBody(hknpBodyId bodyId) const
{
    ReadAccessGuard guard(safetyCheck);
    return m_bodyManager_m_bodies_m_data[bodyId.value];
}
}   // namespace ns_hknpWorld_accessBody

// @f4 0x14063ae80  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hknpConvexShape_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class hknpConvexShape
{
public:
    virtual ~hknpConvexShape();
    virtual void Unk_08();
    virtual void getClassType();
    virtual void DeleteThis();

    union
    {
        long m_memSizeAndRefCount;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hknpConvexShape_setAndDontIncrementRefCount(hknpConvexShape** slot, hknpConvexShape* e)
{
    hknpConvexShape* old = *slot;
    if (old && old != e && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->m_memSizeAndRefCount;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->m_memSizeAndRefCount, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = e;
}
}   // namespace ns_hkRefPtr_hknpConvexShape_setAndDontIncrementRefCount

// @f4 0x1429d9770  shared/havok/LoadedAreaBound.cpp:78
namespace ns_init_LoadedAreaBound_BroadphaseExitSet {
extern uint8_t atexit_LoadedAreaBound_BroadphaseExitSet;
void* atexit_atonexit(void*);

void* init_LoadedAreaBound_BroadphaseExitSet(void) {
    return atexit_atonexit(&atexit_LoadedAreaBound_BroadphaseExitSet);
}
}   // namespace ns_init_LoadedAreaBound_BroadphaseExitSet

// @f4 0x1429d9780  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LoadedAreaBound {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LoadedAreaBound();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LoadedAreaBound() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LoadedAreaBound);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LoadedAreaBound

// @f4 0x1429d97b0  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_LoadedAreaBound(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429d97c0  shared/havok/LoadedAreaBound.cpp:77
namespace ns_init_LoadedAreaBound_HitListS {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char LoadedAreaBound_HitListS[];
extern unsigned char LoadedAreaBound_HitListS_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_LoadedAreaBound_HitListS();

void init_LoadedAreaBound_HitListS()
{
    BSTArrayHeapAllocator_ctor(LoadedAreaBound_HitListS);
    BSTArrayBase_ctor(LoadedAreaBound_HitListS_iSize);
    {
        StackObj20 tmp;
        tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        tmp.m8 = LoadedAreaBound_HitListS;
        BSTArrayBase_InitialReserve(LoadedAreaBound_HitListS_iSize, &tmp, 8 + 2, 8);
    }
    atexit_atonexit(atexit_LoadedAreaBound_HitListS);
}
}   // namespace ns_init_LoadedAreaBound_HitListS

// @f4 0x1429d9820  shared/havok/LoadedAreaBound.cpp:80
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float LoadedAreaBound_MaxExtent;
extern float LoadedAreaBound_MaxExtent_y;
extern float LoadedAreaBound_MaxExtent_z;

void init_LoadedAreaBound_MaxExtent()
{
    LoadedAreaBound_MaxExtent = NiPoint3_ZERO;
    LoadedAreaBound_MaxExtent_y = NiPoint3_ZERO_y;
    LoadedAreaBound_MaxExtent_z = NiPoint3_ZERO_z;
}

// @f4 0x1429d9860  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LoadedAreaBound {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LoadedAreaBound;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LoadedAreaBound(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LoadedAreaBound);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LoadedAreaBound

// @f4 0x1429d9870  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_LoadedAreaBound {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_LoadedAreaBound;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_LoadedAreaBound(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_LoadedAreaBound);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_LoadedAreaBound

// @f4 0x1429d9880  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LoadedAreaBound {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LoadedAreaBound;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LoadedAreaBound(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LoadedAreaBound);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LoadedAreaBound

// @f4 0x1429d9890  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_LoadedAreaBound;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_LoadedAreaBound(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_LoadedAreaBound);
}

// @f4 0x1429d98a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_LoadedAreaBound {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_LoadedAreaBound;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_LoadedAreaBound(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_LoadedAreaBound);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_LoadedAreaBound

// @f4 0x1429d98b0  shared/havok/LoadedAreaBound.cpp:81
namespace ns_init_LoadedAreaBound_MinExtent {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float LoadedAreaBound_MinExtent;
extern float LoadedAreaBound_MinExtent_y;
extern float LoadedAreaBound_MinExtent_z;

void init_LoadedAreaBound_MinExtent()
{
    LoadedAreaBound_MinExtent = NiPoint3_ZERO;
    LoadedAreaBound_MinExtent_y = NiPoint3_ZERO_y;
    LoadedAreaBound_MinExtent_z = NiPoint3_ZERO_z;
}
}   // namespace ns_init_LoadedAreaBound_MinExtent

// @f4 0x1429d98f0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_LoadedAreaBound {
extern float DEG_1_LoadedAreaBound;
extern float real_41700000;
extern float DEG_15_LoadedAreaBound;

void init_DEG_15_LoadedAreaBound()
{
	DEG_15_LoadedAreaBound = real_41700000 * DEG_1_LoadedAreaBound;
}
}   // namespace ns_init_DEG_15_LoadedAreaBound

// @f4 0x1429d9910  bscore/bscoremath.h:44
extern float DEG_TO_RAD_LoadedAreaBound;
extern float DEG_1_LoadedAreaBound;

void init_DEG_1_LoadedAreaBound()
{
    DEG_1_LoadedAreaBound = DEG_TO_RAD_LoadedAreaBound;
}

// @f4 0x1429d9930  bsanimation/BSSubGraphDataTypes.h:71
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_LoadedAreaBound {
extern unsigned char EmptyIdentifierSC_LoadedAreaBound[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_LoadedAreaBound()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_LoadedAreaBound, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_LoadedAreaBound

// @f4 0x1429d9940  shared/havok/LoadedAreaBound.cpp:52
namespace ns_init_activateVelC {
extern __m128 xmm_000000003c23d70a0000000000000000;
extern __m128 activateVelC;

// src: REASONED; Copies the static scalar value.
void init_activateVelC() {
    activateVelC = xmm_000000003c23d70a0000000000000000;
}
}   // namespace ns_init_activateVelC

// @f4 0x1429d9950  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_LoadedAreaBound {
extern float fHk2BSScaleSC_LoadedAreaBound;
extern float fBS2HkScaleSC_LoadedAreaBound;

float init_bhkConvert_fBS2HkScaleSC_LoadedAreaBound()
{
    fBS2HkScaleSC_LoadedAreaBound = 1.0f / fHk2BSScaleSC_LoadedAreaBound;
    return 1.0f / fHk2BSScaleSC_LoadedAreaBound;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_LoadedAreaBound

// @f4 0x1429d9970  bspathfinding/MovementDefines.h:247
extern float DEG_15_LoadedAreaBound;
extern float fMaxAngleToConsiderForwardC_LoadedAreaBound;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_LoadedAreaBound()
{
    fMaxAngleToConsiderForwardC_LoadedAreaBound = DEG_15_LoadedAreaBound;
}

// @f4 0x1429d9990  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_LoadedAreaBound {
extern float DEG_1_LoadedAreaBound;
extern float fSmallAngleS_LoadedAreaBound;

void init_Movement_Constants_fSmallAngleS_LoadedAreaBound()
{
    fSmallAngleS_LoadedAreaBound = DEG_1_LoadedAreaBound;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_LoadedAreaBound

// @f4 0x1429d99b0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_LoadedAreaBound {
extern float DEG_1_LoadedAreaBound;
extern float fSmallAngleSpeedS_LoadedAreaBound;

void init_Movement_Constants_fSmallAngleSpeedS_LoadedAreaBound()
{
    fSmallAngleSpeedS_LoadedAreaBound = DEG_1_LoadedAreaBound;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_LoadedAreaBound

// @f4 0x1429d99d0  shared/havok/LoadedAreaBound.cpp:73
namespace ns_init_spUnitBoxShapeS {
void atexit_spUnitBoxShapeS();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_spUnitBoxShapeS()
{
    atexit_atonexit(atexit_spUnitBoxShapeS);
}
}   // namespace ns_init_spUnitBoxShapeS

// @f4 0x1429d99e0  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_LoadedAreaBound;
extern float vBS2HkScaleSC_LoadedAreaBound;
extern float vBS2HkScaleSC_m128_f32_1_LoadedAreaBound;
extern float vBS2HkScaleSC_m128_f32_2_LoadedAreaBound;

void init_bhkConvert_vBS2HkScaleSC_LoadedAreaBound()
{
	vBS2HkScaleSC_LoadedAreaBound = fBS2HkScaleSC_LoadedAreaBound;
	vBS2HkScaleSC_m128_f32_1_LoadedAreaBound = fBS2HkScaleSC_LoadedAreaBound;
	vBS2HkScaleSC_m128_f32_2_LoadedAreaBound = fBS2HkScaleSC_LoadedAreaBound;
}

// @f4 0x1429d9a10  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_LoadedAreaBound {
extern float fHk2BSScaleSC_LoadedAreaBound;
extern float vHk2BSScaleSC_LoadedAreaBound;
extern float vHk2BSScaleSC_m128_f32_1_LoadedAreaBound;
extern float vHk2BSScaleSC_m128_f32_2_LoadedAreaBound;

void init_bhkConvert_vHk2BSScaleSC_LoadedAreaBound()
{
	vHk2BSScaleSC_LoadedAreaBound = fHk2BSScaleSC_LoadedAreaBound;
	vHk2BSScaleSC_m128_f32_1_LoadedAreaBound = fHk2BSScaleSC_LoadedAreaBound;
	vHk2BSScaleSC_m128_f32_2_LoadedAreaBound = fHk2BSScaleSC_LoadedAreaBound;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_LoadedAreaBound

// @f4 0x142b703f0
namespace ns_atexit_LoadedAreaBound_BroadphaseExitSet {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LoadedAreaBound_BroadphaseExitSet_at_8;
void BSTScatterTableBase_dtor_hknpBodyId_BSTSetKeyValuePolicy(void *object);

void atexit_LoadedAreaBound_BroadphaseExitSet() { BSTScatterTableBase_dtor_hknpBodyId_BSTSetKeyValuePolicy(&LoadedAreaBound_BroadphaseExitSet_at_8); }
}   // namespace ns_atexit_LoadedAreaBound_BroadphaseExitSet

// @f4 0x142b70400
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LoadedAreaBound {
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LoadedAreaBound

// @f4 0x142b70460
namespace ns_atexit_LoadedAreaBound_HitListS {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray LoadedAreaBound_HitListS;
void BSTArray_DestructItems_hknpBodyId(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_LoadedAreaBound_HitListS()
{
    if (LoadedAreaBound_HitListS.heap.data) {
        BSTArray_DestructItems_hknpBodyId(&LoadedAreaBound_HitListS, 0, LoadedAreaBound_HitListS.base.size);
        LoadedAreaBound_HitListS.heap.Deallocate();
        LoadedAreaBound_HitListS.base.size = 0;
    }
    BSTArrayBase_dtor(&LoadedAreaBound_HitListS.base);
    BSTArrayHeapAllocator_dtor(&LoadedAreaBound_HitListS.heap);
}
}   // namespace ns_atexit_LoadedAreaBound_HitListS

// @f4 0x142b704c0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LoadedAreaBound()
{
}

// @f4 0x142b704d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_LoadedAreaBound {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_LoadedAreaBound()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_LoadedAreaBound

// @f4 0x142b704e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LoadedAreaBound {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LoadedAreaBound()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LoadedAreaBound

// @f4 0x142b704f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_LoadedAreaBound {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_LoadedAreaBound()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_LoadedAreaBound

// @f4 0x142b70500
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_LoadedAreaBound()
{
}

// @f4 0x142b70510
namespace ns_atexit_spUnitBoxShapeS {
class hkReferencedObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void getClassType();
    virtual void DeleteThis();  // slot 3

    // Drops one reference (the low 16 bits at +8), deleting the object on the last one; nothing when its size is 0.
    void RemoveReference()
    {
        if (size != 0) {
            long* word = reinterpret_cast<long*>(&references);
            uint32_t old;
            uint32_t next;
            do {
                old = *word;
                next = (((old - 1) ^ old) & 0xFFFF) ^ old;
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(word, next, old)) != old);
            if (!static_cast<uint16_t>(next)) {
                DeleteThis();
            }
        }
    }

    uint16_t references;  // 08
    uint16_t size;        // 0A
};
extern hkReferencedObject* spUnitBoxShapeS;

// Releases the reference held at 0x1459db760 and clears it.
void atexit_spUnitBoxShapeS()
{
    if (spUnitBoxShapeS) {
        spUnitBoxShapeS->RemoveReference();
    }
    spUnitBoxShapeS = 0;
}
}   // namespace ns_atexit_spUnitBoxShapeS
