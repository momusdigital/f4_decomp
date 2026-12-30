// Functions of shared/ai/BGSProcedureWander in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "BSIntrusiveRefCounted.h"
#include "Actor.h"
#include "AIProcess.h"
#include "BSPathingLocation.h"
#include "NiPoint3.h"
#include <math.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "Setting.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"
#include "shared/IAIWorldLocation.h"
#include "shared/BSPathingActorAttributes.h"
#include "types/BGSAIOperationsMeter.h"
#include "types/BSPathingGoal.h"

// @f4 0x140715270  shared/ai/BGSProcedureWander.cpp:531
namespace ns_BGSProcedureWanderExecState_Init_TESObjectREFR {
extern float AITimer_fTimer;





class BGSAIWorldLocationRefRadius : public IAIWorldLocation {
public:
    static BGSAIWorldLocationRefRadius* Allocate(const NiPointer<TESObjectREFR>& arRef, float afRadius);
};

struct AITimeStamp {
    float fTimeStamp;

    void SetTimeStamp() {
        fTimeStamp = AITimer_fTimer;
    }
};

class PathingRequest;
class BGSProcedureWanderExecState {
public:
    uint64_t unk00;
    const IAIWorldLocation* pLocation;
    AITimeStamp fDelayTimer;
    float fMinDist;
    int32_t FramesWaitedForSuccess;
    uint32_t pad1C;
    PathingRequest* spPathRequest;
    bool bPreferredOnly;

    void Init(TESObjectREFR* apRef, bool abPreferredOnly, float afMinDist, float afMaxDist);
};

// src: PC_PDB_2019 0x140715270
void BGSProcedureWanderExecState::Init(TESObjectREFR* apRef, bool abPreferredOnly, float afMinDist, float afMaxDist) {
    pLocation = BGSAIWorldLocationRefRadius::Allocate(NiPointer<TESObjectREFR>(apRef), afMaxDist);
    fDelayTimer.SetTimeStamp();
    fMinDist = afMinDist;
    bPreferredOnly = abPreferredOnly;
    FramesWaitedForSuccess = 0;
}
}   // namespace ns_BGSProcedureWanderExecState_Init_TESObjectREFR

// @f4 0x140715650  shared/ai/BGSProcedureWander.cpp:217
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("VF1")
namespace ns_BGSProcedureWanderExecState_ProcessHigh {
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

#define VF1(n) virtual void vf##n();

class TESWorldSpace;
class BSPathingAvoidNodeArray;

template <class T, template <class> class Policy> class BSTSmartPointer {
  public:
    T *pPtr;
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T *apObject) : pPtr(apObject) {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long *>(&pPtr->uiRefCount));
    }
    template <class U> BSTSmartPointer(const BSTSmartPointer<U, Policy> &other) : pPtr(other.pPtr) {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long *>(&pPtr->uiRefCount));
    }
    ~BSTSmartPointer() {
        T *old = pPtr;
        if (old && old->DecRef() == 0)
            delete old;
    }
    void Reset() {
        T *old = pPtr;
        if (old) {
            pPtr = 0;
            if (old->DecRef() == 0)
                delete old;
        }
    }
    template <class U> BSTSmartPointer &operator=(const BSTSmartPointer<U, Policy> &other) {
        T *old = pPtr;
        if (other.pPtr)
            _InterlockedIncrement(reinterpret_cast<long *>(&other.pPtr->uiRefCount));
        pPtr = other.pPtr;
        if (old && old->DecRef() == 0)
            delete old;
        return *this;
    }
    const BSTSmartPointer &operator=(T *apRhs);
    T *operator->() const { return pPtr; }
};

extern BSPathingLocation &BSPathingLocation_operator_assign(BSPathingLocation *self, const BSPathingLocation &arLoc);
extern void BSPathingLocation_dtor(BSPathingLocation *self);

struct BSPathingStart {
    BSPathingLocation Location;
    float Tangent;
    void SetLocation(const BSPathingLocation &arLocation) {
        unsigned char clientData = Location.uiClientData;
        BSPathingLocation_operator_assign(&Location, arLocation);
        Location.uiClientData = clientData;
    }
};
class BSPathingRequest : public BSIntrusiveRefCounted {
  public:
    virtual ~BSPathingRequest();
    virtual unsigned GetType() const;
    BSPathingStart Start;
    BSPathingGoal Goal;
    char pad98[0xc0 - 0x98];
    BSPathingActorAttributes ActorAttributes;
    char padE0[0x140 - 0xe0];
    void SetRadiusMode(bool soft) {
        unsigned char &flags = Goal.Location.uiClientData;
        if (soft) {
            flags &= 0xfd;
            flags |= 1;
        } else {
            flags &= 0xfe;
            flags |= 2;
        }
    }
};

void *AllocateDefaultAlignedBytes(size_t size);

static_assert(offsetof(BSPathingRequest, Start) == 0x10, "start");
static_assert(offsetof(BSPathingRequest, Goal) == 0x48, "goal");
class PathingRequest : public BSPathingRequest {
  public:
    PathingRequest();
    virtual ~PathingRequest();
    static void *operator new(size_t bytes) { return AllocateDefaultAlignedBytes(bytes); }
};
static_assert(sizeof(PathingRequest) == 0x140, "request size");
class PathingRequestClosePoint : public PathingRequest {
  public:
    PathingRequestClosePoint();
    char pad140[8];
    BSPathingLocation MinDistLoc;
    float fMinDistance;
    float fMaxDistance;
    bool bPreferredTrisOnly;
    bool NonPreferredTrisOnly;
    bool bStochastic;
    bool bSucceeded;
    char pad184[4];
};
static_assert(sizeof(PathingRequestClosePoint) == 0x188, "close point size");
extern unsigned PathingRequestClosePoint_GetClassType();
extern bool Actor_IsPathing(const Actor *self);
// The returned pointer is compared with the current request and released through its virtual destructor.
extern bool Actor_GetCurrentPathingRequest(const Actor *self,
                          BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> &aspRetPathingRequest);

class IAIWorldLocation {
  public:
    virtual ~IAIWorldLocation();
    VF1(1) VF1(2) virtual bool IsWithin(Actor *apActor) const;
    VF1(4) VF1(5) VF1(6) virtual const NiPoint3 &GetLocation() const;
    virtual TESObjectCELL *GetCell() const;
    virtual TESWorldSpace *GetWorldSpace() const;
    virtual float GetMaxRadius() const;
    virtual float GetRadius() const;
    VF1(12) VF1(13) VF1(14) VF1(15) VF1(16) VF1(17) VF1(18) virtual bool IsValid() const;
};

// The sitting branch calls the primary virtual slot at 0x7c8.
struct ActorDispatch {
    void (*other[249])();
    void (*onSitting)(Actor *);
};
extern bool Actor_IsInSittingSleepingState(Actor *self, bool abIncludeMount);
// The request argument points to the converted smart pointer in the caller.
extern void Actor_BuildRequest_TESObjectCELL(Actor *self,
                          const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &aspRequest,
                          class NiPoint3 const &aGoalLocation, class TESObjectCELL *apCell,
                          class TESWorldSpace *apWorldSpace, float afTargetRadius,
                          class BSPathingAvoidNodeArray *apAvoidNodes, bool bWalkingExitsOnly);
// The goal call likewise takes the address of a temporary smart pointer.
extern bool
Actor_SetPathfindingGoal_BSTSmartPointer(Actor *self,
              const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &aspPathingRequest);
extern int Actor_GetActorBaseEnergyLevel(Actor *self);
extern float TESObjectREFR_GetRelevantWaterHeight(TESObjectREFR const *self);
extern bool Actor_SwimsOnly(Actor const *self);
extern class TESWorldSpace *TESObjectREFR_GetWorldSpace(TESObjectREFR const *self);
extern unsigned char Actor_GetTraversalFlags(Actor const *self);
extern bool Actor_AvoidsRoads(Actor const *self);
extern void AIProcess_SetActorsAnimation(AIProcess *self, class Actor *apActor, int emovemode, bool abCheckAlwaysRun);

class AiFormulas {
  public:
    static float ComputeTimeTillNextWander(int aiEngergyLevel);
};
namespace BSRandom {
float Float(float aMin, float aMax);
float FloatNeg1To1();
float Float0To1();
} // namespace BSRandom
class TES {
  public:
    float GetWaterHeight(const NiPoint3 &arPos);
};
class Pathing;
// Both calls pass the return buffer after the object. The location assignment consumes its returned address.
extern BSPathingLocation *Pathing_MakePathingLocation_NiPoint3_TESObjectREFR(Pathing *self, BSPathingLocation *result, const NiPoint3 &arLocation,
                                        TESObjectREFR *apRef);
// This overload also forwards the address returned in the result register.
extern BSPathingLocation *Pathing_MakePathingLocation_Actor(Pathing *self, BSPathingLocation *result, const Actor *apActor);

struct BGSProcessParams {
    Actor &rProcessingActor;
};
class BGSProcessContext {
  public:
    BGSProcessParams &rParams;
};

class BGSProcedureBase {
  public:
    static bool MountOrDismountHorse(BGSProcessContext &arContext, bool abMount);
};

class BGSProcedureWanderExecState {
  protected:
    virtual ~BGSProcedureWanderExecState();
    void ProcessHigh(BGSProcessContext &arContext, bool abRideHorse);
    const IAIWorldLocation *pLocation;
    AITimeStamp fDelayTimer;
    float fMinDist;
    int FramesWaitedForSuccess;
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spPathRequest;
    bool bPreferredOnly;
};

extern __declspec(thread) unsigned etMemContextS;
struct ScopedMemoryTag {
    unsigned saved;
    ScopedMemoryTag() : saved(etMemContextS) { etMemContextS = 0x4a; }
    ~ScopedMemoryTag() { etMemContextS = saved; }
};
static inline float NiMax(float afA, float afB) {
    return afA > afB ? afA : afB;
}
extern float fAIDistanceRadiusMinLocation_uValue_str;
extern float AITimer_fTimer;
extern int iFramesBetweenClosePointRequests_uValue_str;
extern BGSAIOperationsMeter *BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter;
extern TES *tes_2;
extern Pathing *BSTSingletonSDMBase_pinstanceS_Pathing;

// src: PC_PDB_2019 0x140715650
void BGSProcedureWanderExecState::ProcessHigh(BGSProcessContext &arContext, bool abRideHorse) {
    Actor *pActor = &arContext.rParams.rProcessingActor;
    AIProcess *pProcess = pActor->pCurrentProcess;
    if (!pProcess || !pLocation || !pLocation->IsValid())
        return;
    float fRadius = NiMax(pLocation->GetRadius(), fAIDistanceRadiusMinLocation_uValue_str);
    const NiPoint3 &center = pLocation->GetLocation();
    bool bSitting = Actor_IsInSittingSleepingState(pActor, false);
    bool bClosePoint = spPathRequest.pPtr && spPathRequest->GetType() == PathingRequestClosePoint_GetClassType();
    bool bPathing = !bClosePoint && Actor_IsPathing(pActor);
    if (bPathing) {
        BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spactorCurrentRequest;
        Actor_GetCurrentPathingRequest(pActor, spactorCurrentRequest);
        if (spPathRequest.pPtr != spactorCurrentRequest.pPtr) {
            spPathRequest.Reset();
            bPathing = false;
            bClosePoint = false;
        }
    }
    if (bSitting) {
        (*reinterpret_cast<const ActorDispatch *const *>(pActor))->onSitting(pActor);
        return;
    }
    if (!bPathing) {
        if (!pLocation->IsWithin(pActor)) {
            if (BGSProcedureBase::MountOrDismountHorse(arContext, abRideHorse))
                return;
            ScopedMemoryTag tag;
            spPathRequest = new PathingRequest;
            {
                BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> request(spPathRequest);
                Actor_BuildRequest_TESObjectCELL(pActor, request, pLocation->GetLocation(), pLocation->GetCell(),
                              pLocation->GetWorldSpace(), pLocation->GetRadius(), 0, false);
            }
            spPathRequest->SetRadiusMode(false);
            if (Actor_SetPathfindingGoal_BSTSmartPointer(pActor, spPathRequest))
                fDelayTimer.fTimeStamp =
                    AiFormulas::ComputeTimeTillNextWander(Actor_GetActorBaseEnergyLevel(pActor)) + AITimer_fTimer;
            return;
        }
        if (bClosePoint) {
            PathingRequestClosePoint *pClosePoint = static_cast<PathingRequestClosePoint *>(spPathRequest.pPtr);
            if (pClosePoint->bSucceeded) {
                FramesWaitedForSuccess = 0;
                NiPoint3 pointB(pClosePoint->Goal.Location.Location);
                bool bSwim = TESObjectREFR_GetRelevantWaterHeight(pActor) > pActor->data.Location.z && Actor_SwimsOnly(pActor);
                if (BGSProcedureBase::MountOrDismountHorse(arContext, abRideHorse))
                    return;
                if (fDelayTimer.fTimeStamp - AITimer_fTimer > 0.0f)
                    return;
                if (!BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter->CheckAndLogPermissionForPathing())
                    return;
                if (bSwim)
                    pointB.z = BSRandom::Float(tes_2->GetWaterHeight(pointB), pointB.z);
                ScopedMemoryTag tag;
                spPathRequest = new PathingRequest;
                {
                    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> request(spPathRequest);
                    TESObjectCELL *pCell = pActor->pParentCell;
                    TESWorldSpace *pWorldSpace = TESObjectREFR_GetWorldSpace(pActor);
                    Actor_BuildRequest_TESObjectCELL(pActor, request, pointB, pCell, pWorldSpace, fAIDistanceRadiusMinLocation_uValue_str, 0, false);
                }
                spPathRequest->SetRadiusMode(true);
                NiPoint3 flatUnitToCenter = center - pointB;
                flatUnitToCenter.z = 0.0f;
                flatUnitToCenter.Unitize();
                NiPoint3 right(flatUnitToCenter.y, -flatUnitToCenter.x, 0.0f);
                float fAngle = BSRandom::FloatNeg1To1() * 0.25f * 3.1415927f;
                NiPoint3 rotated = flatUnitToCenter * cosf(fAngle) + right * sinf(fAngle);
                NiPoint3 goalPointToFace = rotated * BSRandom::Float0To1() * fRadius + center;
                spPathRequest->Goal.SetPointToFace(goalPointToFace, 1.17549435e-38f);
                if (Actor_SetPathfindingGoal_BSTSmartPointer(pActor, spPathRequest))
                    fDelayTimer.fTimeStamp =
                        (bSwim ? 1.0f : AiFormulas::ComputeTimeTillNextWander(Actor_GetActorBaseEnergyLevel(pActor))) +
                        AITimer_fTimer;
                return;
            }
            if (++FramesWaitedForSuccess <= iFramesBetweenClosePointRequests_uValue_str)
                return;
            PathingRequest *old = spPathRequest.pPtr;
            if (old) {
                spPathRequest.pPtr = 0;
                if (old->DecRef() == 0)
                    delete old;
            }
        }
        BSTSmartPointer<PathingRequestClosePoint, BSTSmartPointerIntrusiveRefCount> spRequest(
            new PathingRequestClosePoint);
        spRequest->ActorAttributes.ucTraversalFlags = Actor_GetTraversalFlags(pActor);
        {
            BSPathingLocation start;
            spRequest->Start.SetLocation(*Pathing_MakePathingLocation_NiPoint3_TESObjectREFR(BSTSingletonSDMBase_pinstanceS_Pathing, &start, center, pActor));
            BSPathingLocation_dtor(&start);
        }
        spRequest->Goal.Location.uiFlags |= 2;
        spRequest->fMinDistance = BSRandom::Float(fMinDist, fRadius * 2.0f);
        {
            BSPathingLocation location;
            BSPathingLocation_operator_assign(&spRequest->MinDistLoc, *Pathing_MakePathingLocation_Actor(BSTSingletonSDMBase_pinstanceS_Pathing, &location, pActor));
            BSPathingLocation_dtor(&location);
        }
        spRequest->fMaxDistance = pLocation->GetMaxRadius();
        if (FramesWaitedForSuccess > iFramesBetweenClosePointRequests_uValue_str) {
            if (Actor_AvoidsRoads(pActor)) {
                spRequest->bPreferredTrisOnly = false;
                spRequest->NonPreferredTrisOnly = true;
            } else {
                spRequest->bPreferredTrisOnly = bPreferredOnly;
                if (spRequest->bPreferredTrisOnly)
                    spRequest->NonPreferredTrisOnly = false;
            }
        }
        spRequest->bStochastic = true;
        Actor_SetPathfindingGoal_BSTSmartPointer(pActor, spRequest);
        spPathRequest = spRequest;
        FramesWaitedForSuccess = 0;
    } else {
        AIProcess_SetActorsAnimation(pProcess, pActor, 0x41, true);
    }
}
}   // namespace ns_BGSProcedureWanderExecState_ProcessHigh
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("VF1")

// @f4 0x140716a80  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BGSProcedureWander_IProcedure_Create {
extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);

struct UnkArray
{
    UnkArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ParameterArray
{
    ParameterArray() { bPointerMode = false; }

    UnkArray ParametersA;
    bool bPointerMode;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : uiFlags(0), pFlagOverrides(0) {}
    virtual ~BGSProcedureBase();

    ParameterArray unk08;
    uint32_t uiFlags;
    uint64_t pFlagOverrides;
};

class BGSProcedureWander : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureWander();
};

BGSProcedureBase* BSTDerivedCreator_BGSProcedureWander_IProcedure_Create()
{
    return new BGSProcedureWander();
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureWander_IProcedure_Create

// @f4 0x142a62330  shared/ai/BGSProcedureWander.cpp:47
namespace ns_init_iFramesBetweenClosePointRequests {
// src: PC_PDB_2019 0x142a62330: iFramesBetweenClosePointRequests. One definition, two functions: its dynamic initializer 0x142a62330 and its atexit
// destructor 0x142bbc6e0.
SettingT<INISettingCollection> iFramesBetweenClosePointRequests("iFramesBetweenClosePointRequests:AI", 10);
}   // namespace ns_init_iFramesBetweenClosePointRequests

// @f4 0x142bbc6e0
// src: PC_PDB_2019 0x142a62330: iFramesBetweenClosePointRequests. One definition, two functions: its dynamic initializer 0x142a62330 and its atexit
// destructor 0x142bbc6e0.
SettingT<INISettingCollection> iFramesBetweenClosePointRequests("iFramesBetweenClosePointRequests:AI", 10);
