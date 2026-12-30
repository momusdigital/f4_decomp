// Functions of shared/ai/BGSProcedureRange in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MagicTarget.h"
#include "Actor.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPathingLocation.h"
#include <float.h>
#include <intrin.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include <emmintrin.h>
#include <new>
#include "TESObjectREFR.h"
#include <math.h>
#include "MemoryManager.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSPathingSolution.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "BSTArray_inst.h"
#include "BSHandleRefObject.h"
#include "types/BSNavmesh.h"
#include "shared/BSTScatterTableEntry.h"
#include "types/BSNavmeshInfo.h"
#include "types/BGSProcedureRangeExecState.h"

// @f4 0x140015280  shared/ai/BGSProcedureRange.cpp:566
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BGSProcedureRange_DoGuidedRanging {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class BSPathingRequest;
class BSPathingAvoidNodeArray;

// The shared interfaces omit GetLinearVelocity and leave pathing slot 2 unnamed.
struct ReferenceMethods {
  void *beforeVelocity[172];
  void (*GetLinearVelocity)(const TESObjectREFR *, NiPoint3 &);
};
struct MovementMethods {
  void *beforePathingLocation[2];
  void (*GetPathingLocation)(const IMovementState *, BSPathingLocation &);
};

// The actor is the implicit first argument of these calls.
// The returned pointer is compared to the active request and released with it.
extern bool Actor_GetCurrentPathingRequest(const Actor *, void *);
extern bool Actor_DidPathingFail(const Actor *);
extern float Actor_GetNormalizedAcceleration(const Actor *);
extern float Actor_GetNormalizedDeceleration(const Actor *);
extern float Actor_GetNormalizedAngleAcceleration(const Actor *);
extern void Actor_BuildRequest_BSPathingLocation(Actor *, void *, BSPathingLocation &, float,
                          BSPathingAvoidNodeArray *, bool);
extern bool Actor_SetPathfindingGoal_BSTSmartPointer(Actor *, void *);

struct BSNavmeshWaypoint {
  NiPoint3 Position;
  unsigned short usTriangleIndex;
  unsigned int uiFlags;
};

// Both locations are constructed in place and destroyed in reverse order.
extern void BSPathingLocation_ctor(BSPathingLocation *);
extern void BSPathingLocation_ctor_NiPoint3(BSPathingLocation *, const NiPoint3 &, const BSPathingLocation &);
extern void BSPathingLocation_dtor(BSPathingLocation *);
struct PathLocation : BSPathingLocation {
  PathLocation() { BSPathingLocation_ctor(this); }
  PathLocation(const NiPoint3 &position, const BSPathingLocation &origin) {
    BSPathingLocation_ctor_NiPoint3(this, position, origin);
  }
  ~PathLocation() { BSPathingLocation_dtor(this); }
};

class IMovementParameters : public BSIntrusiveRefCounted {
public:
  virtual ~IMovementParameters();
  void IncRef() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRef() {
    if (_InterlockedExchangeAdd(reinterpret_cast<long *>(&uiRefCount), -1) - 1 == 0)
      delete this;
  }
};
class MovementParameters : public IMovementParameters {
public:
  NiPoint3 MaxRotationSpeedMult;
  float fMaxSpeed, fAcceleration, fDeceleration, fAngleAcceleration;
};
template <class T, template<class> class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *pObject;
  BSTSmartPointer() : pObject(0) {}
  BSTSmartPointer(T *p) : pObject(p) {
    if (p)
      p->IncRef();
  }
  ~BSTSmartPointer() {
    T *obj = pObject;
    if (obj)
      obj->DecRef();
  }
  BSTSmartPointer &operator=(const BSTSmartPointer &p) {
    T *old = pObject;
    if (p.pObject != old) {
      if (p.pObject)
        p.pObject->IncRef();
      pObject = p.pObject;
      if (old)
        old->DecRef();
    }
    return *this;
  }
  T *operator->() const { return pObject; }
};
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
  virtual ~BSPathingRequest();
  char pathingData[0x100 - 0xc];
  BSTSmartPointer<IMovementParameters> spDefaultParameters;
  char searchData[0x38];
  void DecRef() {
    if (_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) == 0)
      delete this;
  }
};
class PathingRequest : public BSPathingRequest {
public:
  PathingRequest();
  static void *operator new(size_t);
};
extern void *operator_new(size_t);
inline void *PathingRequest::operator new(size_t size) {
  return operator_new(size);
}

class IProcedureTreeExecState {};
class BSActorPathingMessageQueue;
class BGSProcedureRangeExecState : public IProcedureTreeExecState {
public:
  char execState[0x18];
  BSPathingLocation CurrentTargetLocation;
  char ValidWaypoints[0x18];
  char InvalidWaypoints[0x18];
  BSNavmeshWaypoint CurrentWaypoint;
  char WarpUtil[0xc];
  float fLastWaypointEvalTime;
  unsigned hActor;
  BSTSmartPointer<BSPathingRequest> spRequest;
  BSTSmartPointer<MovementParameters> spParameters;
  BSActorPathingMessageQueue* spMessageQueue;
  BSPathingRequest *spRequestFromLeaderToLocation;
  enum RANGE_STATE { Unset, Guided = 4 } eState;
  unsigned eDestination;
  BSPathingSolution *spSolution;
  int iSpliceStartIndex, iSpliceEndIndex;
  float MovementTimer, GoToLeaderCooldown, SideSwitchCooldown;
  NiPoint3 IdleWanderPoint;
  bool bDoSplice, bPreferRightSide, RequiresDirectPathFromLeader, IsVisible;
  TESObjectREFR *spLeaderRef;
};

class BGSProcessParams {
public:
  Actor &rProcessingActor;
};
class BGSProcessContext {
public:
  BGSProcessParams &rParams;
  IProcedureTreeExecState &rExecState;
};
class BGSProcedureRange {
public:
  bool DoGuidedRanging(BGSProcessContext &arContext) const;
};

extern Actor *pPlayer_2;
extern float fAIRangeWaypointVelocityFactor_uValue_str, appTimer_fDelta, fRangingSearchDistanceSC_uValue_str, fRangingRetainCurrentWaypointTimeoutSC_uValue_str,
    fRangingGoalRadiusSC_uValue_str;
extern float real_3c23d70a;
extern uint64_t appTimer_uiLastTime;
extern NiPoint3 DefaultRotationSpeedMultS_BGSProcedureRange;

// Member calls pass the state or location first.
extern bool BGSProcedureRangeExecState_ShouldIdle(BGSProcedureRangeExecState const *);
extern bool IsPlayerInDialogue();
extern void BGSProcedureRangeExecState_UpdateInvalidWaypoints(BGSProcedureRangeExecState *, float);
extern void BGSProcedureRangeExecState_AddInvalidWaypoint(BGSProcedureRangeExecState *,
                          BSNavmeshWaypoint const &, float);
extern bool BGSProcedureRangeExecState_SelectBestWaypointForActor(BGSProcedureRangeExecState *, Actor const *,
                          BSNavmeshWaypoint &);
extern bool BSPathingLocation_ResolveNavMeshInfo(BSPathingLocation *);
extern BSPathingLocation &BSPathingLocation_operator_assign(BSPathingLocation *,
                                        BSPathingLocation const &);
// These assignments receive the smart pointer by address and discard its returned reference.
extern void *BSTSmartPointer_operator_assign_BSPathingRequest_BSTSmartPointerIntrusiveRefCount_BGSDeferredPathHelper_2(void *, BSPathingRequest *);
extern void *BSTSmartPointer_operator_assign_BSPathingSolution_BGSProcedureRange(void *, BSPathingSolution *);

static inline float LengthSquared(const NiPoint3 &p) {
  return p.Dot(p);
}

// src: PC_PDB_2019 0x140015280
bool BGSProcedureRange::DoGuidedRanging(BGSProcessContext &arContext) const
    {
  BGSProcedureRangeExecState &state =
      static_cast<BGSProcedureRangeExecState &>(arContext.rExecState);
  bool guided = false;
  TESObjectREFR *ref = state.spLeaderRef;
  Actor *leader =
      ref ? (ref->cFormType == 65 ? static_cast<Actor *>(ref) : 0) : 0;
  if (leader) {
    Actor *actor = &arContext.rParams.rProcessingActor;
    if (BGSProcedureRangeExecState_ShouldIdle(&state) &&
        (leader != pPlayer_2 || !IsPlayerInDialogue())) {
      guided = false;
    } else {
      NiPoint3 actorPos = actor->data.Location;
      NiPoint3 leaderPos = leader->data.Location;
      NiPoint3 leaderVel;
      const ReferenceMethods *methods = *reinterpret_cast<const ReferenceMethods *const *>(leader);
      methods->GetLinearVelocity(leader, leaderVel);
      float speedSquared = LengthSquared(leaderVel);

      leaderPos += leaderVel * (appTimer_fDelta * fAIRangeWaypointVelocityFactor_uValue_str);
      leaderPos -= actorPos;
      if (LengthSquared(leaderPos) <
          4.f * fRangingSearchDistanceSC_uValue_str * fRangingSearchDistanceSC_uValue_str) {
        float currentTime = static_cast<float>(appTimer_uiLastTime) * 0.001f;
        BGSProcedureRangeExecState_UpdateInvalidWaypoints(&state, currentTime);
        BSTSmartPointer<BSPathingRequest> spcurrentRequest;
        Actor_GetCurrentPathingRequest(actor, &spcurrentRequest);
        if (spcurrentRequest.pObject &&
            state.spRequest.pObject == spcurrentRequest.pObject &&
            Actor_DidPathingFail(actor) &&
            state.CurrentWaypoint.usTriangleIndex != 0xffff)
          BGSProcedureRangeExecState_AddInvalidWaypoint(&state, state.CurrentWaypoint, currentTime);
        if (state.CurrentWaypoint.usTriangleIndex != 0xffff &&
            state.spRequest.pObject &&
            !(speedSquared > real_3c23d70a &&
              currentTime - state.fLastWaypointEvalTime > fRangingRetainCurrentWaypointTimeoutSC_uValue_str) &&
            currentTime - state.fLastWaypointEvalTime < 3.f) {
          guided = true;
        } else {
          BSNavmeshWaypoint targetWaypoint;
          if (BGSProcedureRangeExecState_SelectBestWaypointForActor(&state, actor, targetWaypoint)) {
            if (!state.spRequest.pObject ||
                targetWaypoint.usTriangleIndex !=
                    state.CurrentWaypoint.usTriangleIndex ||
                !(LengthSquared(targetWaypoint.Position -
                                state.CurrentWaypoint.Position) <
                  real_3c23d70a) ||
                state.eState != state.Guided) {
              state.CurrentWaypoint = targetWaypoint;
              NiPoint3 newTargetPos(targetWaypoint.Position);
              PathLocation currentLoc;
              const IMovementState *movement = actor;
              const MovementMethods *movementMethods =
                  *reinterpret_cast<const MovementMethods *const *>(movement);
              movementMethods->GetPathingLocation(movement, currentLoc);
              PathLocation targetLocation(newTargetPos, currentLoc);
              BSPathingLocation_ResolveNavMeshInfo(&targetLocation);
              BSPathingLocation_operator_assign(&state.CurrentTargetLocation, targetLocation);
              BSTSmartPointer_operator_assign_BSPathingRequest_BSTSmartPointerIntrusiveRefCount_BGSDeferredPathHelper_2(&state.spRequest, new PathingRequest);
              state.spParameters->fMaxSpeed = 2.5f;
              state.spParameters->MaxRotationSpeedMult = DefaultRotationSpeedMultS_BGSProcedureRange;
              state.spParameters->fAcceleration = Actor_GetNormalizedAcceleration(actor);
              state.spParameters->fDeceleration = Actor_GetNormalizedDeceleration(actor);
              state.spParameters->fAngleAcceleration = Actor_GetNormalizedAngleAcceleration(actor);
              state.bDoSplice = false;
              BSTSmartPointer_operator_assign_BSPathingSolution_BGSProcedureRange(&state.spSolution, 0);
              Actor_BuildRequest_BSPathingLocation(actor, &state.spRequest, state.CurrentTargetLocation,
                            fRangingGoalRadiusSC_uValue_str, 0, false);
              state.spRequest->spDefaultParameters = state.spParameters.pObject;
              Actor_SetPathfindingGoal_BSTSmartPointer(actor, &state.spRequest);
              state.eState = state.Guided;
            }
            guided = true;
          } else {
            state.CurrentWaypoint.usTriangleIndex = 0xffff;
          }
        }
      }
    }
  }
  if (!guided && state.eState == state.Guided) {
    state.eState = state.Unset;
    state.eDestination = ::BGSProcedureRangeExecState::DESTINATION_MODE_OUT_AHEAD;
    state.RequiresDirectPathFromLeader = false;
    state.IsVisible = (arContext.rParams.rProcessingActor.nVisFlags & 1) != 0;
    state.fLastWaypointEvalTime = -FLT_MAX;
  }
  return guided;
}
}   // namespace ns_BGSProcedureRange_DoGuidedRanging
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140019a80  shared/ai/BGSProcedureRange.cpp:2118
namespace ns_RangeLeaderInfo_Regroup {
// src: PC_PDB_2019 0x140019a80 (function, parameter and local names; RangeLeaderInfo's members). The other types are
// private stand-ins with the members this function uses; the handle type has the engine's copy constructor, which
// is why handles passed by value travel through a pointer here.

class Actor;
class BSHandleRefObject;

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
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
    uint32_t QHandleIndex() const { return static_cast<uint32_t>(refCount) >> 11; }

    long refCount;
};

class TESFormBase {
public:
    virtual ~TESFormBase();

    char unk08[0x18];
};

class Actor : public TESFormBase, public BSHandleRefObject {
public:
    const NiPoint3& GetLocationOnActor() const;
};



template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& smartPointer);
};

// The table of live handles.
struct HandleEntry {
    uint32_t bits;
    BSHandleRefObject* object;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 0x140023740 (name and parameters). Body reasoned from that function. It is defined here, not only
// declared, because the caller below is compiled differently when the compiler can see what it does with the two
// references it is handed.
// @f4-second-body 0x140023740
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& smartPointer)
{
    uint32_t bits = handle.handle;
    if (bits) {
        uint32_t index = bits & 0x1fffff;
        uint32_t age = bits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        smartPointer = static_cast<T*>(entry.object);
        uint32_t entryBits = entry.bits;
        if (!(entryBits & 0x4000000) || (entryBits & 0x3e00000) != age || smartPointer->QHandleIndex() != index) {
            handle.handle = 0;
            smartPointer = 0;
        }
    } else {
        smartPointer = 0;
    }
    return smartPointer != 0;
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t i) { return static_cast<T*>(this->data)[i]; }
};

extern float AITimer_fTimer;   // the AI clock's current time

class AITimeStamp {
public:
    void SetFromNow(float afDelay) { fTime = AITimer_fTimer + afDelay; }

    float fTime;
};

// src: PC_PDB_2019 (name). Members reasoned from 0x140019a80: the group, the row spacing relative to the follower
// in front, the spacing summed from the leader, and the side offset (-1, 0 or 1).
class RangeFollowerInfo {
public:
    AITimeStamp fExpiration;
    int iGroup;
    float fRelativeRowSpacing;
    float fAbsoluteRowSpacing;
    float fNormalizedSideOffset;
};

// A file-static constant: defined here, as in the game, so that each use reads it straight from memory.
union InfinityVector
{
    unsigned int ui[4];
    __m128 v;
};
__declspec(align(16)) static const InfinityVector DirectX_g_XMInfinity = { { 0x7f800000, 0x7f800000, 0x7f800000, 0x7f800000 } };   // +infinity in every lane

class __declspec(align(16)) NiPoint3A {
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
    }
    NiPoint3A(float fX, float fY, float fZ)
    {
        x = fX;
        y = fY;
        z = fZ;
    }
    NiPoint3A(__m128 value) { _mm_store_ps(&x, value); }

    __m128 Load() const { return _mm_load_ps(&x); }
    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(Load(), pt.Load())); }
    void Unitize()
    {
        __m128 value = Load();
        __m128 zero = _mm_setzero_ps();
        __m128 sq = _mm_mul_ps(value, value);
        __m128 sh = _mm_shuffle_ps(sq, sq, 0x99);
        sq = _mm_add_ss(sq, sh);
        sh = _mm_shuffle_ps(sh, sh, 0x55);
        sq = _mm_add_ss(sq, sh);
        __m128 len = _mm_sqrt_ps(_mm_shuffle_ps(sq, sq, 0));
        value = _mm_div_ps(value, len);
        value = _mm_and_ps(value, _mm_cmpneq_ps(zero, len));
        value = _mm_and_ps(value, _mm_cmpneq_ps(len, DirectX_g_XMInfinity.v));
        _mm_store_ps(&x, value);
    }
    NiPoint3A GetPerpendicular() const
    {
        __m128 value = Load();
        NiPoint3A result;
        result.z = 0.0f;
        const float fY = _mm_cvtss_f32(_mm_shuffle_ps(value, value, 0x55));
        const float fX = _mm_cvtss_f32(value);
        result.y = -fX;
        result.x = fY;
        return result;
    }
    float Dot(const NiPoint3A& pt) const
    {
        __m128 prod = _mm_mul_ps(Load(), pt.Load());
        __m128 sh = _mm_shuffle_ps(prod, prod, 0x99);
        prod = _mm_add_ss(prod, sh);
        sh = _mm_shuffle_ps(sh, sh, 0x55);
        prod = _mm_add_ss(prod, sh);
        return _mm_cvtss_f32(prod);
    }

    float x;
    float y;
    float z;
    float w;
};

class BGSRangeFormationsSingleton {
public:
    RangeFollowerInfo* QFollowerInfo(BSPointerHandle<Actor> ahFollower);
};

extern BGSRangeFormationsSingleton* BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;   // the singleton instance

// The sort order's closure; it captures nothing. src: PC_PDB_2019 (the sort functions' template arguments).
struct lambda_544a6126265dafbe2921c1d1080fed71 {
};
typedef lambda_544a6126265dafbe2921c1d1080fed71 SortPredicate;

class RangeLeaderInfo {
public:
    void Regroup(BSPointerHandle<Actor> ahLeader);

    AITimeStamp fExpiration;
    BSTArray<BSPointerHandle<Actor> > FollowersA;
};

// src: PC_PDB_2019 0x14001c000 (ArrayPartitionRecursive) and 0x14001c170 (ArrayQuickSortRecursive) for this closure
unsigned int ArrayPartitionRecursive_lambda_544a6126(BSTArray<BSPointerHandle<Actor> >* array, const SortPredicate* predicate, unsigned int low, unsigned int high);
void ArrayQuickSortRecursive_lambda_544a6126(BSTArray<BSPointerHandle<Actor> >* array, const SortPredicate* predicate, unsigned int low, unsigned int high);


// The engine's quick sort, as far as it is inlined into 0x140019a80. src: reasoned from that function.
template <class T, class Predicate>
inline void ArrayQuickSortRecursive(BSTArray<T>& arArray, const Predicate& arPredicate, unsigned int auiLow, unsigned int auiHigh)
{
    if (auiLow < auiHigh) {
        unsigned int uiPivot = ArrayPartitionRecursive_lambda_544a6126(&arArray, &arPredicate, auiLow, auiHigh);
        if (uiPivot > 0)
            ArrayQuickSortRecursive_lambda_544a6126(&arArray, &arPredicate, auiLow, uiPivot - 1);
        if (uiPivot < arArray.size - 1)
            ArrayQuickSortRecursive_lambda_544a6126(&arArray, &arPredicate, uiPivot + 1, auiHigh);
    }
}

template <class T, class Predicate>
inline void ArrayQuickSort(BSTArray<T>& arArray, const Predicate& arPredicate)
{
    if (arArray.size > 1)
        ArrayQuickSortRecursive(arArray, arPredicate, 0, arArray.size - 1);
}
// src: PC_PDB_2019 0x140019a80
void RangeLeaderInfo::Regroup(BSPointerHandle<Actor> ahLeader)
{
    if (FollowersA.size > 1) {
        ArrayQuickSort(FollowersA, SortPredicate());

        NiPointer<Actor> spleader;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahLeader, spleader);
        float fTotalSpacing = 0.0f;
        for (uint32_t i = 0, uiCount = FollowersA.size; i < uiCount; ++i) {
            BSPointerHandle<Actor> hactor = FollowersA[i];
            RangeFollowerInfo* pInfo = BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton->QFollowerInfo(hactor);
            NiPointer<Actor> spactor;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);
            if (spactor && pInfo) {
                fTotalSpacing += pInfo->fRelativeRowSpacing;
                NiPointer<Actor> spotherActor;
                bool bPaired = false;
                if (i + 1 < uiCount) {
                    BSPointerHandle<Actor> hotherActor = FollowersA[i + 1];
                    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hotherActor, spotherActor);
                    if (spotherActor) {
                        RangeFollowerInfo* pOtherInfo = BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton->QFollowerInfo(hotherActor);
                        if (pOtherInfo && pInfo->iGroup == pOtherInfo->iGroup) {
                            float fSide = 1.0f;
                            if (spleader) {
                                NiPoint3A sppoint(spactor->GetLocationOnActor());
                                NiPoint3A spotherPoint(spotherActor->GetLocationOnActor());
                                // The game takes this point from the follower too, not from the leader.
                                NiPoint3A spleaderPoint(spactor->GetLocationOnActor());
                                NiPoint3A toLeader = spleaderPoint - sppoint;
                                NiPoint3A toOther = spotherPoint - sppoint;
                                NiPoint3A toRight = toLeader.GetPerpendicular();
                                toRight.Unitize();
                                toOther.Unitize();
                                if (toRight.Dot(toOther) < 0.0f)
                                    fSide = -1.0f;
                            }
                            pInfo->fNormalizedSideOffset = fSide;
                            pInfo->fAbsoluteRowSpacing = fTotalSpacing;
                            pOtherInfo->fNormalizedSideOffset = -fSide;
                            pOtherInfo->fAbsoluteRowSpacing = fTotalSpacing;
                            ++i;
                            bPaired = true;
                        }
                    }
                }
                if (!bPaired) {
                    pInfo->fAbsoluteRowSpacing = fTotalSpacing;
                    pInfo->fNormalizedSideOffset = 0.0f;
                }
            }
        }
    } else if (FollowersA.size == 1) {
        BSPointerHandle<Actor> hfirst = FollowersA[0];
        RangeFollowerInfo* pInfo = BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton->QFollowerInfo(hfirst);
        if (pInfo) {
            // Q14: the clock is read into a local before the two stores; written after them, the read moves behind
            // the stores and the bytes differ.
            const float fNow = AITimer_fTimer;
            pInfo->fNormalizedSideOffset = 1.0f;
            pInfo->fAbsoluteRowSpacing = 0.0f;
            pInfo->fExpiration.fTime = fNow + 2.0f;
        }
    }
}
}   // namespace ns_RangeLeaderInfo_Regroup

// @f4 0x14001b620  shared/ai/BGSProcedureRange.cpp:259
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_IsStraightPathToPointClearForActor {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class BSPathingCell;


class BSPathingLocation {
public:
    BSPathingLocation();
    ~BSPathingLocation();

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class FindTriangleForLocationFilter {
public:
    virtual ~FindTriangleForLocationFilter() {}
    virtual bool IsValidTri(const NiPoint3& arLocation, const BSNavmesh& arNavmesh, unsigned short ausTriangle, const NiPoint3& arTriLocation) = 0;
};

class FindTriangleForLocationTraversableFilter : public FindTriangleForLocationFilter {
public:
    FindTriangleForLocationTraversableFilter(unsigned char aucTraversalFlags, float afMinZ, float afMaxZ);
    virtual bool IsValidTri(const NiPoint3& arLocation, const BSNavmesh& arNavmesh, unsigned short ausTriangle, const NiPoint3& arTriLocation);

    unsigned char ucTraversalFlags;
    float fMinZ;
    float fMaxZ;
};

class CombatUtilities {
public:
    static bool CheckNavmeshLineOfSight(BSPathingLocation& arStartLocation, const NiPoint3& arEndPosition);
};


class IMovementState {
public:
    virtual ~IMovementState();
    virtual void DoGetNumericID() const;
    virtual void GetPathingCurrentLocation(BSPathingLocation& arLocation) const = 0;
};

class ActorState : public IMovementState {
public:
    char unk08[0x10 - 0x8];
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
    unsigned char GetTraversalFlags() const;
    float GetForwardLength() const;   // the forward length
};

// src: PC_PDB_2019 0x14001b620
// Whether the navmesh is clear on a straight line from the actor's pathing location to a point a little beyond the
// target position (extended along the flat direction by the actor's forward length).
bool IsStraightPathToPointClearForActor(const Actor* const apActor, const NiPoint3& arTargetPosition)
{
    bool bClear = false;
    BSPathingLocation startLocation;
    apActor->GetPathingCurrentLocation(startLocation);
    NiPoint3 kDirection(arTargetPosition.x - startLocation.Location.x, arTargetPosition.y - startLocation.Location.y, 0.0f);
    float fLength = sqrtf(kDirection.y * kDirection.y + kDirection.x * kDirection.x + kDirection.z * kDirection.z);
    if (fLength > 1e-06f) {
        float fInvLength = 1.0f / fLength;
        kDirection.x *= fInvLength;
        kDirection.y *= fInvLength;
        kDirection.z *= fInvLength;
    } else {
        kDirection.x = 0.0f;
        kDirection.y = 0.0f;
        kDirection.z = 0.0f;
    }
    float fForwardLength = apActor->GetForwardLength();
    kDirection.x *= fForwardLength;
    kDirection.y *= fForwardLength;
    NiPoint3 extendedEndPosition(arTargetPosition.x + kDirection.x, arTargetPosition.y + kDirection.y, arTargetPosition.z + kDirection.z * fForwardLength);
    FindTriangleForLocationTraversableFilter filter(apActor->GetTraversalFlags(), 0.0f, 64.0f);
    if (CombatUtilities::CheckNavmeshLineOfSight(startLocation, extendedEndPosition))
        bClear = true;
    return bClear;
}
}   // namespace ns_IsStraightPathToPointClearForActor
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14001bab0  shared/ai/BGSProcedureRange.cpp:2354
namespace ns_BGSProcedureRange_lambda_53988c36_operator_call {
class RangeFollowerInfo;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // Q14: the copy is written out, so the handle passed by value to QFollowerInfo goes through a stack copy;
    // the implicit copy passes it differently and the function comes out 11 bytes shorter.
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};


// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();         // 00

    // src: modding-community name (bit 11 of the form flags marks a disabled reference)
    // Q14: the bit is shifted down and tested in a byte; testing the mask in place gives one test instruction.
    bool IsDisabled() const { return (uint8_t)(formFlags >> 11) & 1; }
    // src: modding-community name (bit 5 of the form flags marks a deleted form)
    bool IsDeleted() const { return (uint8_t)(formFlags >> 5) & 1; }

    TESFileArray* sourceFiles;          // 08
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; none of its own members is used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (Actor; none of its own members is used here)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(BSPointerHandle<Actor>& arHandle)
{
    NiPointer<Actor> spref;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arHandle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b107a0
    void GenerateCRC(unsigned int& aCRC, unsigned int aValue, unsigned int aStart);
}

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor> >)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};


// src: PC_PDB_2019 (BSTScatterTableTraits<...>)
template <class Key, class T, class Storage, class Hash, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef BSTScatterTableEntry<Key, T, Storage> entry_type;
};

// src: PC_PDB_2019 (BSTScatterTableKernel<Traits>)
// src: reasoned layout (the counts first, the entry array at 20, where the removal reads it)
template <class Traits>
struct BSTScatterTableKernel
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

    // src: PC_PDB_2019 (BSTScatterTableKernel<...>::AlwaysMatchFunctor)
    struct AlwaysMatchFunctor
    {
    };

    // src: PC_PDB_2019 0x14001ca10
    template <class Functor>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, Functor& arFunctor);

    // src: reasoned name (removes the entry of a key, whatever its value)
    bool Remove(const key_type& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey.m_handle.m_handle, 0);
        AlwaysMatchFunctor functor;
        return ConditionalRemoveAt(pEntries, uiHash, arKey, functor);
    }

    uint32_t unk00;             // 00
    uint32_t uiSize;            // 04
    uint32_t uiFree;            // 08
    uint32_t uiCapacity;        // 0c
    void* pEntriesEnd;          // 10
    uint64_t unk18;             // 18
    entry_type* pEntries;       // 20
};

typedef BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor>, RangeFollowerInfo*,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor> >,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor>, RangeFollowerInfo*,
    BSTScatterTableDefaultKVStorage> >, 8> > FollowerInfoKernel;

// src: PC_PDB_2019 (RangeFollowerInfo)
// src: reasoned name (the member: the time until which the follower is kept)
class RangeFollowerInfo
{
public:
    float fExpireTime;          // 00
};

// src: PC_PDB_2019 (BGSRangeFormationsSingleton)
// src: reasoned layout (the follower table at 18; the members before it are not used here)
class BGSRangeFormationsSingleton
{
public:
    // src: PC_PDB_2019 0x14001a300
    RangeFollowerInfo* QFollowerInfo(BSPointerHandle<Actor> ahfollower);

    uint64_t unk00;                         // 00
    uint64_t unk08;                         // 08
    uint64_t unk10;                         // 10
    FollowerInfoKernel followerInfoMap;     // 18
};

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

extern "C" char MemoryManager_Instance_cbuffer[];            // cbuffer: the storage of the heap
extern "C" unsigned int MemoryManager_Instance_uiinitFence;      // uiinitFence: 2 once the heap is set up
extern "C" float AITimer_fTimer;             // the time the follower times are compared with

// src: PC_PDB_2019 0x141b0f450 (MemoryManager::UpdateInitState)
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);

// src: reasoned name (the heap, set up on first use)
inline MemoryManager& GetHeapManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

// src: PC_PDB_2019 (the closure of a lambda in Shared/AI/BGSProcedureRange.cpp)
// src: reasoned name (the captures: the singleton, a flag that drops every follower, a flag set once one is dropped)
struct lambda_53988c36a183fc66f0cb842d2b07498d
{
    BGSRangeFormationsSingleton* pThis;     // 00
    bool& bClearAll;                        // 08
    bool& bRemovedAny;                      // 10

    BSContainer::ForEachResult operator()(BSPointerHandle<Actor>& ahfollower, bool& abremoveFollower) const;
};

// src: PC_PDB_2019 0x14001bab0
BSContainer::ForEachResult lambda_53988c36a183fc66f0cb842d2b07498d::operator()(
    BSPointerHandle<Actor>& ahfollower, bool& abremoveFollower) const
{
    // Look the follower up; the reference is dropped at the end.
    // Q14: the lookup goes through an inline helper that returns the pointer; filling a plain pointer here and
    // handing it to the holder loads the pointer right after the lookup instead of after QFollowerInfo.
    BSScopedHandleRef<Actor> spfollower(LookupActorByHandle(ahfollower));
    RangeFollowerInfo* pInfo = pThis->QFollowerInfo(ahfollower);

    // A follower leaves when all are dropped, when it or its info is gone, when it is disabled or deleted, or
    // when its time is up.
    abremoveFollower = bClearAll || !spfollower || !pInfo || spfollower->IsDisabled() || spfollower->IsDeleted()
        || pInfo->fExpireTime - AITimer_fTimer <= 0.0f;

    if (abremoveFollower)
    {
        // Free its info and take it out of the table.
        GetHeapManager().Deallocate(pInfo, false);
        pThis->followerInfoMap.Remove(ahfollower);
        bRemovedAny = true;
    }
    // Go on with the next follower.
    return BSContainer::kContinue;
}
}   // namespace ns_BGSProcedureRange_lambda_53988c36_operator_call
