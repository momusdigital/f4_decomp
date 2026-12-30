// Functions of shared/ai/BGSProcedureRange in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <math.h>
#include "BSTArray.h"
#include <new>
#include "Actor.h"
#include "NiTransform.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/CFilter.h"
#include "shared/ActorHandle.h"
#include "types/BSNavmeshWaypoint.h"
#include "types/BSPathingCell.h"
#include "types/BSNavmeshInfo.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/NiNode.h"
#include "types/NiCamera.h"

// @f4 0x1400178d0  shared/ai/BGSProcedureRange.cpp:1434
namespace ns_BGSProcedureRange_UpdateSpeed {
class IMovementState {
public:
  virtual ~IMovementState() throw();
  virtual unsigned DoGetNumericID() const throw();
  virtual void DoGetPathingLocation(void *arLocation) const throw();
  virtual void DoGetLocation(NiPoint3 &arLocation) const throw();
};

class Actor {
public:
  char pad0[0x128];
  IMovementState movementState;
};
extern bool Actor_IsPathing(const Actor *self) throw();
extern float CalculateRangingSpeed(Actor &arActor, const Actor &arLeader,
                           float aDeltaTime, float afDistanceToRangeTarget,
                           bool aActorWasVisible) throw();

class BSPathingSolution {
public:
  bool IsValid() const throw();
  float ComputeTotalPathLength() const throw();
  char pad0[0xa0];
  unsigned uiPointCount;
};
extern void BSPathingSolution_FindClosestPointOnPath(BSPathingSolution *self, const NiPoint3 &arPoint,
                          float afMinParameter, float &arfReturnParameter,
                          NiPoint3 &arReturnPoint) throw();

class RangeSpeed {
public:
  virtual ~RangeSpeed() throw();
  long refCount;
  char padC[0x1c - 0xc];
  float fSpeed;
};

template <class T> class BSTSmartPointer {
public:
  T *pObject;
  BSTSmartPointer(const BSTSmartPointer &other) throw() : pObject(other.pObject) {
    if (pObject)
      _InterlockedIncrement(&pObject->refCount);
  }
  ~BSTSmartPointer() throw() {
    if (pObject && _InterlockedDecrement(&pObject->refCount) == 0)
      delete pObject;
  }
  BSTSmartPointer &operator=(const BSTSmartPointer &other) throw() {
    T *previous = pObject;
    if (other.pObject != previous) {
      if (other.pObject)
        _InterlockedIncrement(&other.pObject->refCount);
      pObject = other.pObject;
      if (previous && _InterlockedDecrement(&previous->refCount) == 0)
        delete previous;
    }
    return *this;
  }
  T *operator->() const throw() { return pObject; }
};

class BSPathingRequest {
public:
  char pad0[0x100];
  BSTSmartPointer<RangeSpeed> spSpeed;
};

class BGSProcedureRangeExecState {
public:
  char pad0[0xa0];
  BSPathingRequest *pMovement;
  BSTSmartPointer<RangeSpeed> spSpeed;
  char padB0[0xc8 - 0xb0];
  BSPathingSolution *pSolution;
};

class TESQuest;
struct BGSProcessParams {
  Actor *rProcessingActor;
  TESQuest* pQuest;
  void *PackageData;
  char pad18[0x28 - 0x18];
  float fSeconds;
};
class BGSProcessContext {
public:
  BGSProcessParams *package;
  BGSProcedureRangeExecState *state;
  float GetDeltaTime() const { return package->fSeconds; }
};

extern const float real_3f800000;

class BGSProcedureBase {
public:
  virtual ~BGSProcedureBase();
};

class BGSProcedureRange : public BGSProcedureBase {
public:
  void UpdateSpeed(BGSProcessContext &arContext, const Actor &arLeader,
                   float afdistToIdealLocSqr, bool aActorWasVisible) const;
};

// src: PC_PDB_2019 0x1400178d0
void BGSProcedureRange::UpdateSpeed(BGSProcessContext &arContext,
                                    const Actor &arLeader,
                                    float afdistToIdealLocSqr,
                                    bool aActorWasVisible) const {
  BGSProcedureRangeExecState *pState = arContext.state;
  Actor &actor = *arContext.package->rProcessingActor;
  if (pState->pMovement) {
    if (Actor_IsPathing(&actor)) {
      float fdist;
      if (pState->pSolution && pState->pSolution->IsValid() &&
          pState->pSolution->uiPointCount >= 2) {
        float fpathLength = pState->pSolution->ComputeTotalPathLength();
        NiPoint3 startP;
        actor.movementState.DoGetLocation(startP);
        NiPoint3 offsetP;
        float foffsetT;
        BSPathingSolution_FindClosestPointOnPath(pState->pSolution, startP, 0.0f, foffsetT, offsetP);
        fdist = (real_3f800000 - foffsetT / (float)(pState->pSolution->uiPointCount - 1)) * fpathLength;
      } else {
        fdist = sqrtf(afdistToIdealLocSqr);
      }
      pState->spSpeed->fSpeed =
          CalculateRangingSpeed(actor, arLeader, arContext.GetDeltaTime(), fdist,
                        aActorWasVisible);
    } else {
      pState->spSpeed->fSpeed = 0.0f;
    }
    BSTSmartPointer<RangeSpeed> spSpeed(pState->spSpeed);
    pState->pMovement->spSpeed = spSpeed;
  }
}
}   // namespace ns_BGSProcedureRange_UpdateSpeed

// @f4 0x140018920  shared/ai/BGSProcedureRange.cpp:1907
extern float real_3c23d70a;

struct Element {
    uint32_t f0;
    uint32_t f4;
    float x;
    float y;
    float z;
    uint16_t key;
    uint16_t pad;
    uint32_t f18;
};

struct Query {
    float x;
    float y;
    float z;
    uint16_t key;
};

struct Container {
    char pad[0x60];
    Element* items;
    uint64_t pad68;
    uint32_t count;
};

struct KeyView {
    float f0;
    float f1;
    uint16_t key;
};

bool BGSProcedureRangeExecState_IsWaypointInvalid(Container* self, Query* q)
{
    Element* begin;
    if (self->count == 0)
        begin = 0;
    else
        begin = self->items;
    Element* end;
    if (self->count == 0)
        end = 0;
    else
        end = self->items + self->count;
    if (begin == end)
        return false;

    uint16_t wanted = q->key;
    float limit = real_3c23d70a;
    float* f = &begin->y;
    do {
        KeyView* kv = reinterpret_cast<KeyView*>(f);
        if (kv->key == wanted) {
            float dx = f[-1] - q->x;
            float dy = f[0] - q->y;
            float dz = f[1] - q->z;
            float d2 = dy * dy + dx * dx + dz * dz;
            if (d2 < limit)
                return true;
        }
        f += 7;
    } while (reinterpret_cast<Element*>(f - 3) != end);
    return false;
}

// @f4 0x140018da0  shared/ai/BGSProcedureRange.cpp:1859
namespace ns_BGSProcedureRangeExecState_EnumerateWaypointsWithinCylinderForActor {



// A BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>.
class Unknown_WaypointArray {
public:
    const BSNavmeshWaypoint* begin() const
    {
        const BSNavmeshWaypoint* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<const BSNavmeshWaypoint*>(allocator.data);
        }
        return first;
    }
    const BSNavmeshWaypoint* end() const
    {
        const BSNavmeshWaypoint* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const BSNavmeshWaypoint*>(allocator.data) + base.size;
        }
        return last;
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A navmesh; only its waypoints are used here.  src: PC_PDB_2019 BSNavmesh (WaypointsA at 0x1f0)
class BSNavmesh {
public:
    const void* const* vtable;
    uint64_t unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068,
        unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8, unk0c0, unk0c8, unk0d0,
        unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138,
        unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188, unk190, unk198, unk1a0,
        unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8;
    BSPathingCell* spParentCell;
    BSNavmeshInfo* pNavmeshInfo;
    Unknown_WaypointArray WaypointsA;
};

// BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>.  src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* get() const { return pObject; }

    T* pObject;
};




// Objects kept in pages of PageSize.  src: PC_PDB_2019 BSTObjectArena
template <class T, class Allocator, uint32_t PageSize>
class BSTObjectArena : public Allocator {
public:
    // src: PC_PDB_2019 BSTObjectArena<...>::Page
    struct Page {
        char cBuffer[PageSize * sizeof(T)];
        Page* pNext;
    };

    // A position in the arena: the item and its page.
    class const_iterator {
    public:
        const_iterator(char* apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}

        const T& operator*() const { return *reinterpret_cast<const T*>(pPos); }
        const_iterator& operator++()
        {
            char* pEnd = pPage->cBuffer + PageSize * sizeof(T);
            pPos += sizeof(T);
            if (pPos >= pEnd) {
                pPage = pPage->pNext;
                if (pPage) {
                    pPos = pPage->cBuffer;
                }
            }
            return *this;
        }
        bool operator!=(const const_iterator& other) const { return pPos != other.pPos; }

        char* pPos;
        Page* pPage;
    };

    BSTObjectArena() : pHead(nullptr), ppTail(&pHead), pCurr(nullptr), pAvail(nullptr), pCurrAddPos(nullptr), pCurrHeadPos(nullptr), Size(0) {}

    const_iterator end() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->cBuffer + PageSize * sizeof(T)) {
            Page* pNext = pCurr->pNext;
            if (pNext) {
                pPos = pNext->cBuffer;
            }
        }
        return const_iterator(pPos, nullptr);
    }
    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? pCurrHeadPos : nullptr, pHead);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};

typedef BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> Unknown_NavmeshArena;

// The holder of the loaded navmeshes.
class Pathing {
public:
    virtual void Unk00();
    virtual void GetPotentialNavMeshInfoForLocation();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void GetLoadedNavmeshes(Unknown_NavmeshArena& arNavmeshes);
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;

// The navmesh arena's destructor.  src: f4decomp_symbols.json (BSTObjectArena<BSTSmartPointer<BSNavmesh>,...>::~BSTObjectArena)
void BSTObjectArena_dtor_BSNavmesh(Unknown_NavmeshArena* apArena) throw();
extern uint64_t appTimer_uiLastTime;

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};


// The running state of a range procedure.  src: PC_PDB_2019 BGSProcedureRangeExecState
class BGSProcedureRangeExecState {
public:
    // A waypoint with its score.  src: PC_PDB_2019 BGSProcedureRangeExecState::WaypointRecord
    struct WaypointRecord {
        float fHeuristicScore;
        float fTime;
        BSNavmeshWaypoint Waypoint;
    };

    // A BSTArray<WaypointRecord, BSTArrayHeapAllocator>.
    struct WaypointRecordArray {
        void Clear()
        {
            if (allocator.data) {
                allocator.Deallocate();
                base.size = 0;
            }
        }
        void Add(const WaypointRecord& arRecord)
        {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = &allocator;
            uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(WaypointRecord));
            functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
            if (index != (uint32_t)-1) {
                new (static_cast<WaypointRecord*>(allocator.data) + index) WaypointRecord(arRecord);
            }
        }

        BSTArrayHeapAllocator allocator;
        BSTArrayBase base;
    };

    bool IsWaypointInvalid(const BSNavmeshWaypoint& arWaypoint) const;

protected:
    float EvalWaypointForActor(const Actor* const apActor, const BSNavmeshWaypoint& arWaypoint) const;
    void EnumerateWaypointsWithinCylinderForActor(const Actor* const apActor, const NiPoint3& arCylinderCenter, float afCylinderRadius, float afCylinderHeight);

public:
    const void* const* vtable;
    const void* const* sinkVtable;
    NiNode* spWaypointGeometry;
    uint64_t CurrentTargetLocation00;
    uint64_t CurrentTargetLocation08;
    uint64_t CurrentTargetLocation10;
    uint64_t CurrentTargetLocation18;
    uint64_t CurrentTargetLocation20;
    uint64_t CurrentTargetLocation28;
    WaypointRecordArray ValidWaypoints;
};

// src: PC_PDB_2019 0x140018da0
void BGSProcedureRangeExecState::EnumerateWaypointsWithinCylinderForActor(const Actor* const apActor, const NiPoint3& arCylinderCenter, float afCylinderRadius, float afCylinderHeight)
{
    ValidWaypoints.Clear();
    Unknown_NavmeshArena loadedNavmeshes;
    BSTSingletonSDMBase_pinstanceS_Pathing->GetLoadedNavmeshes(loadedNavmeshes);
    float fTime = static_cast<float>(appTimer_uiLastTime) * 0.001f;
    for (Unknown_NavmeshArena::const_iterator it = loadedNavmeshes.begin(), last = loadedNavmeshes.end(); it != last; ++it) {
        BSNavmesh* navmesh = (*it).get();
        if (navmesh) {
            for (const BSNavmeshWaypoint* waypoint = navmesh->WaypointsA.begin(), *wend = navmesh->WaypointsA.end(); waypoint != wend; ++waypoint) {
                float dx = waypoint->Position.x - arCylinderCenter.x;
                float dy = waypoint->Position.y - arCylinderCenter.y;
                if (fabsf(waypoint->Position.z - arCylinderCenter.z) <= afCylinderHeight && dy * dy + dx * dx <= afCylinderRadius * afCylinderRadius && !IsWaypointInvalid(*waypoint)) {
                    float fScore = EvalWaypointForActor(apActor, *waypoint);
                    if (fScore > 0.0f) {
                        WaypointRecord record = { fScore, fTime, *waypoint };
                        ValidWaypoints.Add(record);
                    }
                }
            }
        }
    }
    BSTObjectArena_dtor_BSNavmesh(&loadedNavmeshes);
}
}   // namespace ns_BGSProcedureRangeExecState_EnumerateWaypointsWithinCylinderForActor

// @f4 0x140019170  shared/ai/BGSProcedureRange.cpp:1761
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BGSProcedureRangeExecState_EvalWaypointForActor {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

class __declspec(align(16)) NiBound {
public:
  NiPoint3 m_kCenter;
  union {
    float m_fRadius;
    int m_iRadiusAsInt;
  };
  NiBound(const NiPoint3 &center, float radius)
      : m_kCenter(center), m_fRadius(radius) {}
};

// The two virtual calls use the actor as their first argument.
struct ActorMethods {
  void *prior[0xac];
  void (*getLinearVelocity)(const Actor *, NiPoint3 &);
  void *beforeEye[0xdd - 0xad];
  float (*getCurrentEyeLevel)(const Actor *);
};
static inline const ActorMethods *methods(const Actor *actor) {
  return *reinterpret_cast<const ActorMethods *const *>(actor);
}
// The member call passes the result buffer after the actor and returns it for the visibility test.
extern CFilter *Actor_GetCollisionFilter(const Actor *self, CFilter *result);

class BSSceneGraph {
public:
  char sceneData[0x140];
  NiCamera *spCamera;
};
extern BSSceneGraph *Main_spWorldRoot;
extern float fRangingComfortZoneFalloffDistanceSC_uValue_str, fRangingComfortZoneStartSC_uValue_str, fRangingComfortZoneEndSC_uValue_str, fRangingComfortZoneFarHScaleSC_uValue_str,
    fRangingComfortZoneNearHScaleSC_uValue_str, fRangingStickyHScaleSC_uValue_str, fRangingLeaderLOSHScaleSC_uValue_str, fRangingTargetInCameraFrustumHScaleSC_uValue_str, fRangingTargetDirDoesNotCrossLeaderHScaleSC_uValue_str;
extern bool IsStraightPathToPointClearForActor(const Actor *, const NiPoint3 &);
extern bool TestLOS(const NiPoint3 &, const NiPoint3 &, const CFilter &);
extern bool BoundInFrustum_NiBound_NiCamera(const NiBound &, NiCamera *);
// The transform call takes the leader's movement state subobject.
extern void IMovementState_GetTransform(const IMovementState *, NiTransform &);

static inline float squaredLength(const NiPoint3 &v) {
  return v.Dot(v);
}
static inline float ClampUnit(float value) {
  if (value > 1.f)
    return 1.f;
  if (value < 0.f)
    return 0.f;
  return value;
}

class BGSProcedureRangeExecState {
  char pathingState[0x78];
  BSNavmeshWaypoint CurrentWaypoint;
  char rangeState[0x6c];
  TESObjectREFR *spLeaderRef;

protected:
  float EvalWaypointForActor(const Actor *const apActor,
                             const BSNavmeshWaypoint &arWaypoint) const;
};

// src: PC_PDB_2019 0x140019170
float BGSProcedureRangeExecState::EvalWaypointForActor(
    const Actor *const apActor, const BSNavmeshWaypoint &arWaypoint) const {
  Actor *leader =
      spLeaderRef->cFormType == 0x41 ? static_cast<Actor *>(spLeaderRef) : 0;
  float score = 0.f;
  if (leader) {
    NiPoint3 leaderPos = leader->data.Location, actorPos = apActor->data.Location,
             targetPos = arWaypoint.Position;
    if (IsStraightPathToPointClearForActor(leader, NiPoint3(targetPos))) {
      NiPoint3 leaderVel;
      methods(leader)->getLinearVelocity(leader, leaderVel);
      NiPoint3 targetOffset = targetPos - leaderPos;
      float distance = targetOffset.Length();
      float scale = 1.0f / fRangingComfortZoneFalloffDistanceSC_uValue_str;
      float nearScore = 1.0f - ClampUnit((fRangingComfortZoneStartSC_uValue_str - distance) * scale);
      float farScore = 1.0f - ClampUnit((distance - fRangingComfortZoneEndSC_uValue_str) * scale);

      bool clear;
      {
        NiPoint3 pickStart;
        pickStart.x = leaderPos.x;
        pickStart.y = leaderPos.y;
        pickStart.z = leaderPos.z + methods(leader)->getCurrentEyeLevel(leader);
        NiPoint3 pickEnd;
        pickEnd.x = targetPos.x;
        pickEnd.y = targetPos.y;
        pickEnd.z = targetPos.z + methods(apActor)->getCurrentEyeLevel(apActor);
        CFilter filter;
        clear =
            TestLOS(pickStart, pickEnd, *Actor_GetCollisionFilter(leader, &filter));
      }
      bool visible;
      {
        NiCamera *camera = Main_spWorldRoot->spCamera;
        NiBound bound(arWaypoint.Position, 1.0f);
        visible = BoundInFrustum_NiBound_NiCamera(bound, camera);
      }

      bool sameSide = false;
      NiPoint3 right;
      if (leaderVel.y * leaderVel.y + leaderVel.x * leaderVel.x +
              leaderVel.z * leaderVel.z > 1.f) {
        leaderVel.z = 0;
        leaderVel.Unitize();
        right = NiPoint3(leaderVel.y, -leaderVel.x, 0);
      } else {
        NiTransform leaderXF;
        leaderXF.m_fScale = 1.f;
        IMovementState_GetTransform(leader, leaderXF);
        right = NiPoint3(leaderXF.m_Rotate.m_pEntry[0].v.x,
                         leaderXF.m_Rotate.m_pEntry[0].v.y, 0);
        right.Unitize();
      }

      NiPoint3 actorOffset(actorPos);
      actorOffset -= leaderPos;
      NiPoint3 waypointOffset = targetPos - leaderPos;
      int waypointSide = waypointOffset.Dot(right) >= 0;
      int actorSide = actorOffset.Dot(right) >= 0;
      if (actorSide == waypointSide)
        sameSide = true;

      const BSNavmeshWaypoint &currentWaypoint = CurrentWaypoint;
      bool current =
          arWaypoint.usTriangleIndex == currentWaypoint.usTriangleIndex &&
          squaredLength(arWaypoint.Position - currentWaypoint.Position) <
              0.01f;

      score = nearScore * fRangingComfortZoneNearHScaleSC_uValue_str;
      score += farScore * fRangingComfortZoneFarHScaleSC_uValue_str;
      if (current)
        score += fRangingStickyHScaleSC_uValue_str;
      if (clear)
        score += fRangingLeaderLOSHScaleSC_uValue_str;
      if (visible)
        score += fRangingTargetInCameraFrustumHScaleSC_uValue_str;
      if (sameSide)
        score += fRangingTargetDirDoesNotCrossLeaderHScaleSC_uValue_str;
    }
  }
  return score;
}
}   // namespace ns_BGSProcedureRangeExecState_EvalWaypointForActor
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1400197e0  shared/ai/BGSProcedureRange.cpp:2088
namespace ns_RangeLeaderInfo_AddFollower {

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
    bool operator==(const BSPointerHandle& other) const { return this->handle == other.handle; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t i) { return static_cast<T*>(this->data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(this->data)[i]; }

    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (index != 0xffffffff)
            new (&(*this)[index]) T(item);
        return index;
    }

    uint32_t Find(const T& item) const
    {
        uint32_t count = size;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < count && index == 0xffffffff; ++i) {
            if ((*this)[i] == item)
                index = i;
        }
        return index;
    }
};

extern float AITimer_fTimer;   // the AI clock's current time

class AITimeStamp {
public:
    void SetFromNow(float afDelay) { fTime = AITimer_fTimer + afDelay; }

    float fTime;
};

class RangeFollowerInfo {
public:
    AITimeStamp fExpiration;
    int iGroup;
    float fRelativeRowSpacing;
    float fAbsoluteRowSpacing;
    float fNormalizedSideOffset;
};

class RangeLeaderInfo {
public:
    void AddFollower(BSPointerHandle<Actor> ahFollower, BSPointerHandle<Actor> ahLeader, int aiGroup, float afRowSpacing);

private:
    void Regroup(BSPointerHandle<Actor> ahLeader);

    AITimeStamp fExpiration;
    BSTArray<BSPointerHandle<Actor> > FollowersA;
};

class BGSRangeFormationsSingleton {
    friend class RangeLeaderInfo;

private:
    RangeFollowerInfo& GetOrCreateFollowerInfo(BSPointerHandle<Actor> ahFollower);
};

extern BGSRangeFormationsSingleton* BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;   // the singleton instance

// src: PC_PDB_2019 0x1400197e0
// Puts a follower in this leader's formation; the formation is rebuilt when the follower is new or its group or row
// spacing changed. Both the follower's and the leader's data are kept alive for two more seconds.
void RangeLeaderInfo::AddFollower(BSPointerHandle<Actor> ahFollower, BSPointerHandle<Actor> ahLeader, int aiGroup, float afRowSpacing)
{
    static const float fLifetime = 2.0f;
    RangeFollowerInfo& rInfo = BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton->GetOrCreateFollowerInfo(ahFollower);
    rInfo.fExpiration.SetFromNow(fLifetime);
    bool bRegroup = true;
    if (FollowersA.Find(ahFollower) == 0xffffffff)
        FollowersA.Add(ahFollower);
    else if (rInfo.iGroup == aiGroup && rInfo.fRelativeRowSpacing == afRowSpacing)
        bRegroup = false;
    if (bRegroup) {
        rInfo.fRelativeRowSpacing = afRowSpacing;
        rInfo.iGroup = aiGroup;
        Regroup(ahLeader);
    }
    fExpiration.SetFromNow(fLifetime);
}
}   // namespace ns_RangeLeaderInfo_AddFollower

// @f4 0x14001b110  shared/ai/BGSProcedureRange.cpp:185
namespace ns_CalculateRangingSpeed {
struct ActorState {
  void *methods;
  unsigned movementFlags, stance;
  float readSpeed() const {
    struct StateMethods {
      void *other[5];
      float (*speed)(const ActorState *);
    };
    return static_cast<const StateMethods *>(methods)->speed(this);
  }
  bool DoGetMoveModeBits(unsigned short mask) const;
  float IMovementState_NormalizeSpeed(float speed) const;
};
struct RangeActor {
  char reference[0x128];
  ActorState state;
  char actorData[0x34c];
  unsigned flags;
  ActorHandle Actor_GetActorHandle() const;
};
extern bool PowerArmor_QActorInPowerArmor(RangeActor *), Actor_IsOnMount(RangeActor *);
struct RangeProfile {
  float maximum, nearMinimum, farMinimum, farMaximum, playerMinimum;
  float nearDistance, middleDistance, farDistance, response, damping;
};
extern RangeProfile NormalRangingSettingsSC, SneakRangingSettingsSC;
extern RangeActor *TESObjectREFR_pPlayerRefr;
struct RangeOverride {
  char handleState[12];
  float offset, scale;
};
struct RangeOverrides;
extern RangeOverrides *BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;
extern RangeOverride *BGSRangeFormationsSingleton_QFollowerInfo(RangeOverrides *, const ActorHandle &);
inline float larger(float lhs, float rhs) { return lhs > rhs ? lhs : rhs; }
inline float smaller(float lhs, float rhs) { return lhs < rhs ? lhs : rhs; }
inline float interpolate(float from, float to, float factor) {
  return from + (to - from) * factor;
}
inline float clampFraction(float v) {
  if (v > 1.0f)
    return 1.0f;
  if (v < 0.0f)
    return 0.0f;
  return v;
}
float CalculateRangingSpeed(RangeActor *arActor, RangeActor *arLeader, float aDeltaTime,
                    float afDistanceToRangeTarget, bool aActorWasVisible) {
  unsigned kind =
      ((arLeader->state.stance & 0x3800) == 0x800) &&
              (!arLeader->state.DoGetMoveModeBits(0x400) || PowerArmor_QActorInPowerArmor(arLeader)) &&
              (!Actor_IsOnMount(arLeader))
          ? true
          : false;
  RangeProfile profile = kind ? SneakRangingSettingsSC : NormalRangingSettingsSC;
  float current = arActor->state.IMovementState_NormalizeSpeed(arActor->state.readSpeed());
  float target = arActor->state.IMovementState_NormalizeSpeed(arLeader->state.readSpeed());
  float desired;
  if (afDistanceToRangeTarget > profile.middleDistance) {
    float lowerBound =
        target > 0 ? larger(target, profile.farMinimum) : profile.farMinimum;
    float upperBound = larger(target, lowerBound);
    float t = clampFraction((afDistanceToRangeTarget - profile.middleDistance) /
                            (profile.farDistance - profile.nearDistance));
    desired = interpolate(upperBound, profile.farMaximum, t);
  } else {
    RangeOverrides *overrides = BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;
    RangeOverride *adjust = BGSRangeFormationsSingleton_QFollowerInfo(overrides, arActor->Actor_GetActorHandle());
    float start =
        target > 0.0f
            ? (target > profile.nearMinimum ? target : profile.nearMinimum)
            : 1.0f;
    float end =
        (adjust && (adjust->offset != 0.0f || adjust->scale != 1.0f) ? 3.0f
                                                                     : 1.0f) *
        target;
    end = larger(end, start);
    float t = clampFraction((afDistanceToRangeTarget - profile.nearDistance) /
                            (profile.farDistance - profile.nearDistance));
    desired = interpolate(start, end, t);
  }
  float result = current + ((desired - current) * profile.response -
                            profile.damping * current) *
                               aDeltaTime;
  float bounded = 0.0f;
  if (result >= 0.0f)
    bounded = result;
  result = bounded;
  if (arLeader != TESObjectREFR_pPlayerRefr) {
    result = smaller(result, profile.maximum);
  } else if ((arActor->flags & 1)) {
    if (!aActorWasVisible) {
      result = desired;
    } else {
      result = smaller(result, profile.maximum);
    }
  } else {
    result = larger(desired, profile.playerMinimum);
  }
  return result > 1.0f ? result : 1.0f;
}
}   // namespace ns_CalculateRangingSpeed

// @f4 0x140024de0  bspathfinding/MovementParameters.h:157
class MovementParameterStream
{
public:
    virtual ~MovementParameterStream();
    virtual void Serialize(float& parameter);
};

struct RefCountedHeader
{
    const void* vtable;
    int32_t refCount;
};

struct MovementParameters
{
    RefCountedHeader header;
    float blendWeights[3];
    float movementRates[3];
    float turnRate;

    void Read(MovementParameterStream& stream);
};

inline void ClampBlendWeight(float& weight)
{
    if (weight > 1.0f)
    {
        weight = 1.0f;
    }
    else if (weight < 0.0f)
    {
        weight = 0.0f;
    }
}

void MovementParameters::Read(MovementParameterStream& stream)
{
    stream.Serialize(movementRates[0]);
    stream.Serialize(movementRates[1]);
    stream.Serialize(movementRates[2]);
    stream.Serialize(blendWeights[0]);
    stream.Serialize(blendWeights[1]);
    stream.Serialize(blendWeights[2]);

    ClampBlendWeight(blendWeights[0]);
    ClampBlendWeight(blendWeights[1]);
    ClampBlendWeight(blendWeights[2]);
    return stream.Serialize(turnRate);
}

// @f4 0x1400269b0  gamebryo/corelibs/nimain/NiPoint3.h:515
namespace ns_NiPoint3_Unitize {
extern const float real_358637bd;
extern const float real_3f800000;

class NiPoint3
{
public:
    float x;
    float y;
    float z;

    void Unitize();
};

// src: PC_PDB_2019 0x1400269b0
void NiPoint3::Unitize()
{
    float length = sqrtf(x * x + y * y + z * z);
    if (length > real_358637bd) {
        float inverse = real_3f800000 / length;
        x *= inverse;
        y *= inverse;
        z *= inverse;
    } else {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }
}
}   // namespace ns_NiPoint3_Unitize
