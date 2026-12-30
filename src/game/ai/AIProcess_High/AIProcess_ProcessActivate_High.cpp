#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include <xmmintrin.h>
#include <float.h>
#include <intrin.h>
#include <math.h>
#include "TESObjectREFR.h"
#include "ActorPackage.h"
#include "shared/HandleManager.h"
#include "types/PackageLocation.h"
#include "types/DoorTeleportData.h"
#include "enums/SIT_SLEEP_STATE.h"

struct TESPackage;
struct TESWorldSpace;

#include "NiPoint3.h"

#include "Actor.h"
struct ReferenceQueries
{
    void *precedingMethods[0x600 / sizeof(void *)];
    bool (*IsDead)(TESObjectREFR *, bool);
    void *actorPackageMethods[56];
    void (*InitiateGetUpPackage)(Actor *);
    void *actorMethodsAfterGetUp[4];
    bool (*QueryCombatController)(const Actor *); // src: inferred 0x140dff280
};

static const ReferenceQueries *Queries(const TESObjectREFR *reference)
{
    return *reinterpret_cast<const ReferenceQueries *const *>(reference);
}
template <class T> class NiPointer
{
  public:
    T *ptr;
    NiPointer() : ptr(nullptr)
    {
    }
    void Swap(NiPointer &other)
    {
        T *old = ptr;
        ptr = other.ptr;
        other.ptr = old;
    }
    T *operator->() const { return ptr; }
    operator T *() const { return ptr; }
    NiPointer &operator=(const NiPointer &other)
    {
        if (ptr != other.ptr)
        {
            T *previous = ptr;
            if (other.ptr)
                other.ptr->IncRefCount();
            ptr = other.ptr;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    NiPointer &operator=(T *incoming)
    {
        T *previous = ptr;
        if (previous != incoming)
        {
            if (incoming)
                incoming->IncRefCount();
            ptr = incoming;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    ~NiPointer()
    {
        if (ptr)
            ptr->DecRefCount();
    }

  private:
    NiPointer(const NiPointer &);
};
typedef NiPointer<TESObjectREFR> RefHandlePtr;

template <class T, class Manager> class BSPointerHandleManagerInterface
{
  public:
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> Handle;
    static bool GetSmartPointer(Handle &handle, NiPointer<T> &reference);
};
// src: inferred from the handle lookup at 0x14000ab60.
struct HandleTableEntry
{
    unsigned int state;
    BSHandleRefObject *object;
};
static_assert(sizeof(HandleTableEntry) == 16, "handle entry size");
extern HandleTableEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(Handle &handle, NiPointer<T> &reference)
{
    const unsigned int bits = handle.iBits;
    if (bits)
    {
        const unsigned int index = bits & 0x1fffff;
        const unsigned int generation = bits & 0x3e00000;
        const HandleTableEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        reference = static_cast<T *>(entry.object);
        if (!(entry.state & (1u << 26)) ||
            (entry.state & 0x3e00000) != generation ||
            (reference.ptr->BSHandleRefObject::m_uiRefCount >> 11) != index)
        {
            handle.iBits = 0;
            reference = nullptr;
        }
    }
    else
    {
        reference = nullptr;
    }
    return reference.ptr != nullptr;
}

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ReferenceHandles;
typedef ReferenceHandles::Handle ObjectRefHandle;

struct MiddleHighProcessData
{
    char initialFields[0xdc];
    NiPoint3 furniturePosition;
    NiPoint3 lastSeenPosition;
    char trackingFields[0x3a4 - 0xf4];
    ObjectRefHandle hCurrentFurniture;
    char movementFields[0x418 - 0x3a8];
    float moveSpeed;
    char markerFields[0x478 - 0x41c];
    unsigned int markerIndex;
    char markerTail[0x494 - 0x47c];
    unsigned short furnitureAnimation;
};
static_assert(offsetof(MiddleHighProcessData, markerIndex) == 0x478, "marker index");
struct HighProcessData // src: reasoned from field accesses in ProcessActivate_High
{
    unsigned char pad0[0x368];
    float hourToProcess;
    unsigned char pad1[0x78];
    float idleTimer;
    unsigned char pad2[0x189];
    unsigned char greetingState;
    unsigned char pad3[2];
    unsigned char b574;
    unsigned char pad4[3];
    unsigned char b578;
    unsigned char pad5[3];
    unsigned char b57c;
    bool BeginIdle()
    {
        if (b578)
            return false;
        b578 = true;
        return true;
    }

};

struct ObjectstoAcquire
{
    ObjectRefHandle reference;
    TESBoundObject *object;
    int count;
};
#include "AIProcess.h"

extern const float real_00800000;
extern const __m128 DirectX_g_XMInfinity;
extern const float real_40a00000;
extern const float real_41a00000;
extern const float real_48afc800;
extern const float real_491c4000;
extern float fAIMoveDistanceToRecalcFollowPath_uValue_str;
extern float fAIDistanceRadiusMinLocation_uValue_str;
extern float fFurnitureMarkerAngleTolerance_uValue_str;
extern float fHeadingMarkerAngleTolerance_uValue_str;
extern float DEG_TO_RAD_AIProcess_High;
extern const int *Procedure_Action[];
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_Calendar;
extern unsigned __int64 pXMarker;
extern Actor *pPlayer_2;
extern float appTimer_fDelta;

template <class T> struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T *object)
    {
        if (object)
            object->IncRef();
    }
    static void Release(T *object)
    {
        if (object && object->DecRef() == 0)
            delete object;
    }
};

template <class T, template <class> class RefPolicy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
  public:
    T *pPtr;
    BSTSmartPointer() : pPtr(nullptr)
    {
    }
    explicit BSTSmartPointer(T *object) : pPtr(object)
    {
        RefPolicy<T>::Acquire(pPtr);
    }
    BSTSmartPointer(const BSTSmartPointer &other) : pPtr(other.pPtr)
    {
        RefPolicy<T>::Acquire(pPtr);
    }
    template <class U> BSTSmartPointer(const BSTSmartPointer<U, RefPolicy> &other) : pPtr(other.pPtr)
    {
        RefPolicy<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        RefPolicy<T>::Release(pPtr);
    }
    BSTSmartPointer &operator=(const BSTSmartPointer &other)
    {
        if (other.pPtr != pPtr)
        {
            T *previous = pPtr;
            RefPolicy<T>::Acquire(other.pPtr);
            pPtr = other.pPtr;
            RefPolicy<T>::Release(previous);
        }
        return *this;
    }
};

// src: reasoned from the intrusive reference count at request offset 8.
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : refCount(0)
    {
    }
    mutable volatile long refCount;
    unsigned IncRef() const
    {
        return _InterlockedIncrement(&refCount);
    }
    unsigned DecRef() const
    {
        return _InterlockedDecrement(&refCount);
    }
};

void *AllocateDefaultAlignedBytes(size_t size);

class BSPathingRequest : public BSIntrusiveRefCounted
{
  public:
    virtual ~BSPathingRequest();
    char firstFields[0x48 - 0xc];
    float speed;
    char fields4c[8];
    float turnRadius;
    char fields58[0x83 - 0x58];
    unsigned char goalFlags;
    char fields84[0xba - 0x84];
    unsigned short requestFlags;
    char tail[0x140 - 0xbc];

};
class PathingRequest : public BSPathingRequest
{
  public:
    static void *operator new(size_t size) throw()
    {
        return AllocateDefaultAlignedBytes(size);
    }
    PathingRequest();
    virtual ~PathingRequest();
};
static_assert(offsetof(BSPathingRequest, refCount) == 8, "intrusive reference count");
static_assert(offsetof(BSPathingRequest, speed) == 0x48, "pathing speed");
static_assert(sizeof(PathingRequest) == 0x140, "allocated pathing request");

extern "C"
{
    TESPackage *ExtraDataList_GetPackageExtra(const ExtraDataList *);
    bool TESObjectREFR_ActivateRef(TESObjectREFR *, TESObjectREFR *, TESBoundObject *, int, bool, bool, bool);
    TESWorldSpace *TESObjectREFR_GetWorldSpace(TESObjectREFR *);
    float TESObjectREFR_GetDistanceSqFromPoint(const TESObjectREFR *, const NiPoint3 &);
    float TESObjectREFR_GetDistanceSqFromReference(const TESObjectREFR *, const TESObjectREFR *, bool, bool, bool);
    bool TESObjectREFR_GetMarkerUsed(TESObjectREFR *, unsigned int, bool);
    bool TESObjectREFR_IsFurniture(const TESObjectREFR *);
    DoorTeleportData *TESObjectREFR_GetTeleport(const TESObjectREFR *);
    NiPoint3 *TESObjectREFR_GetLinkedDoorTeleportPosition(TESObjectREFR *);
    char Calendar_GetDay(void *);
    float Calendar_GetHour(void *);
    bool Actor_IsInSittingSleepingState(Actor *, bool);
    void Actor_EndInterruptPackage(Actor *, bool);
    void Actor_SetRunOnceExtraPackage(Actor *, TESPackage *, char);
    bool Actor_IsTryingToEnterFurniture(const Actor *);
    TESPackage *Actor_GetCurrentPackage(const Actor *);
    bool Actor_SetPathfindingGoal_BSTSmartPointer(Actor *, const BSTSmartPointer<BSPathingRequest> &);
    bool Actor_SetPathfindingGoal_NiPoint3(Actor *, const NiPoint3 &, TESObjectCELL *, TESWorldSpace *, float, void *);
    bool Actor_RequestRotate_NiPoint3(Actor *, NiPoint3, float);
    bool Actor_RequestRotate(Actor *, float, float);
    void Actor_BuildRequest_TESObjectCELL(Actor *, const BSTSmartPointer<BSPathingRequest> &, const NiPoint3 &, TESObjectCELL *,
                       TESWorldSpace *, float, void *, bool);
    bool Actor_IsPathingComplete(Actor *);
    bool Actor_IsPathing(Actor *);
    bool Actor_DidPathingFail(Actor *);
    bool Actor_GetMoving(const Actor *);
    bool Actor_GetTurning(const Actor *);
    bool ActorState_DoSetMoveMode(ActorState *, unsigned short);
    void AIProcess_SetCurrentActionComplete(AIProcess *, bool);
    void AIProcess_SetTarget(AIProcess *, Actor *, const ObjectRefHandle &);
    void AIProcess_ClearTarget(AIProcess *);
    int AIProcess_GetCurrentProcedureIndex(const AIProcess *);
    TESPackage *AIProcess_GetPackageThatIsRunning_2(AIProcess *);
    void AIProcess_SetProcedureIndexRunning(AIProcess *, int);
    void AIProcess_AddToProcedureIndexRunning(AIProcess *, Actor *, int);
    bool AIProcess_FindSpecialIdletoPlay(AIProcess *, Actor &, unsigned int, TESBoundObject *, TESObjectREFR *);
    bool AIProcess_CanForceGreet(const AIProcess *, Actor *);
    void AIProcess_SetActionHeadTrackTarget(AIProcess *, Actor *, TESObjectREFR *);
    void AIProcess_ClearActionHeadTrackTarget(AIProcess *, Actor *, bool);
    void AIProcess_ClearFurniture(AIProcess *, Actor &, unsigned int);
    bool AIProcess_SetTargetForPackage(AIProcess *, Actor *);
    TESPackage *AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(AIProcess *);
    ActorPackage *AIProcess_GetActorPackageThatIsRunning(AIProcess *);
    void AIProcess_ProcessGetUpOneHour(AIProcess *, Actor *);
    void AIProcess_AlignToFurnitureAndAddPostAnimSitSleep(AIProcess *, Actor &);
    bool AIProcess_CalculateFurnitureEntryPointandAnimation(AIProcess *, Actor &, bool);
    int Procedure_GetProcedureCount(int);
}

struct Owner;
Owner *ReleaseOwner(Owner *, unsigned);
void SetByteBitAtDEMask1(unsigned char *, bool);

static_assert(offsetof(HighProcessData, idleTimer) == 0x3e4, "activation timer");
static_assert(offsetof(HighProcessData, b574) == 0x574, "high process flag");

// src: inferred from PackageSchedule::Copy and the default constructor.
struct PackageSchedule
{
    unsigned char calendar[5];
    unsigned char padding[3];
    unsigned int duration;
};
static_assert(offsetof(PackageSchedule, duration) == 8, "package schedule duration");

struct TESPackage : TESForm // src: PC_PDB_2019
{
    const NiPoint3 GetLocationCoord(Actor *);
    TESObjectREFR *GetLocationReference(Actor *);
    float GetPackageRadiusActorToRefTarget(Actor *, bool);
    const PackageSchedule *GetSchedule() const { return &schedule; }

    bool UsesLocationGoal() const
    {
        return ((flags >> 2) & 1u) != 0;
    }
    bool GetOncePerDay();
    bool GetIsCreated();
    void SetNeverRun(TESObjectREFR *, bool);

    virtual bool IsActorAtLocation(Actor *, bool, float, bool);
    virtual bool IsActorAtSecondLocation(Actor *, Actor *, bool, float, bool);
    virtual bool IsActorAtRefTarget(Actor *, int);

    unsigned int flags;
    unsigned char type;
    unsigned char pad1[0x13];
    PackageLocation *location;
    unsigned char locationFields[0x50 - 0x40];
    PackageSchedule schedule;
    unsigned char scheduleEnd[0xc0 - 0x5c];
    int procedureType;
};

static_assert(offsetof(TESPackage, schedule) == 0x50, "package schedule");
static_assert(offsetof(TESPackage, flags) == 0x20, "package flags");
static_assert(offsetof(TESPackage, procedureType) == 0xc0, "package procedure type");

static inline bool PackageForcesRun(const ActorPackage &package)
{
    return ((package.iModifiedPackageFlag >> 13) & 1u) != 0;
}


static __forceinline void ReleaseAcquire(AIProcess *process)
{
    if (process->pAcquireObject)
        ReleaseOwner(reinterpret_cast<Owner *>(process->pAcquireObject), 1);
    process->pAcquireObject = nullptr;
}
static __forceinline void FinishAcquisition(AIProcess *process, TESPackage *package)
{
    if (process->pAcquireObject && process->iNumberItemsActivate <= 0)
        AIProcess_SetProcedureIndexRunning(process, Procedure_GetProcedureCount(package->procedureType) - 1);
    else if (process->pAcquireObject)
    {
        AIProcess_ClearTarget(process);
        ReleaseAcquire(process);
    }
}
static __forceinline void EndProcedureAction(AIProcess *process, TESPackage *package)
{
    SetByteBitAtDEMask1(reinterpret_cast<unsigned char *>(process), true);
    const int type = package->procedureType;
    if (Procedure_Action[type][AIProcess_GetCurrentProcedureIndex(process)] == 0x37)
        AIProcess_SetCurrentActionComplete(process, true);
}
static inline Actor *AsActor(TESObjectREFR *reference)
{
    return reference->cFormType == 0x41 ? static_cast<Actor *>(reference) : nullptr;
}

// ActorState.h supplies an unresolved declaration for DoGetSitSleepState at slot 36.
static inline const ActorState &GetActorState(const Actor &actor)
{
    const size_t stateOffset = sizeof(TESObjectREFR) + sizeof(MagicTarget);
    static_assert(sizeof(TESObjectREFR) + sizeof(MagicTarget) == 0x128, "ActorState subobject");
    const unsigned char *object = reinterpret_cast<const unsigned char *>(&actor);
    return *reinterpret_cast<const ActorState *>(object + stateOffset);
}

static inline unsigned int GetSitSleepState(const ActorState &state)
{
    struct StateQueries
    {
        void *precedingMethods[36];
        unsigned int (*DoGetSitSleepState)(const ActorState &);
    };
    const StateQueries *queries = *reinterpret_cast<const StateQueries *const *>(&state);
    return queries->DoGetSitSleepState(state);
}

static __forceinline void ConfigureFurnitureGoal(const BSTSmartPointer<PathingRequest> &request, AIProcess *process,
                                                 Actor *actor, TESObjectREFR *target, TESObjectCELL *const &targetCell, bool useEntryMarker, float minimumRotation)
{
    {
        BSTSmartPointer<BSPathingRequest> base(request);
        TESObjectCELL *cell = targetCell;
        TESWorldSpace *world = TESObjectREFR_GetWorldSpace(target);
        Actor_BuildRequest_TESObjectCELL(actor, base, process->pMiddleHigh->furniturePosition, cell, world,
                      useEntryMarker ? real_41a00000 : real_40a00000, nullptr, false);
    }
    float turn = fFurnitureMarkerAngleTolerance_uValue_str * DEG_TO_RAD_AIProcess_High;
    const float movementSpeed = process->pMiddleHigh->moveSpeed;
    request.pPtr->goalFlags &= ~8;
    request.pPtr->goalFlags |= 4;
    request.pPtr->speed = movementSpeed;
    if (turn != minimumRotation)
        request.pPtr->turnRadius = turn;
    if (useEntryMarker)
        request.pPtr->requestFlags &= ~1;
    else
        request.pPtr->goalFlags = (request.pPtr->goalFlags & ~2) | 1;
}

static __forceinline bool HasEntryPosition(const NiPoint3 &position)
{
    return NiPoint3::ZERO != position;
}

// src: inferred from the ordered comparisons of the squared door distance and radius.
static inline int CompareSquaredDistance(float distanceSquared, float radiusSquared)
{
    if (distanceSquared < radiusSquared)
        return -1;
    if (distanceSquared > radiusSquared)
        return 1;
    return 0;
}

static inline bool IsDeletedReference(const TESObjectREFR &reference)
{
    return ((reference.iFormFlags >> 5) & 1u) != 0;
}

static inline bool IsDisabledReference(const TESObjectREFR &reference)
{
    return ((reference.iFormFlags >> 11) & 1u) != 0;
}

bool AIProcess::ProcessActivate_High(Actor *apActor, bool abInterateindex) // src: PC_PDB_2019 0x140e55980
{
    bool result;
    const unsigned int advanceWhenInvalid = abInterateindex;
    bool pathingFailed;
    bool stationary;
    unsigned int sitSleepState = GetSitSleepState(GetActorState(*apActor));
    if (sitSleepState != 3 && sitSleepState != 0)
        return false;

    TESPackage *package = AIProcess_GetPackageThatIsRunning_2(this);
    TESPackage *packageExtra = ExtraDataList_GetPackageExtra(apActor->spExtraList.pPtr);
    float minimumRotation;
    RefHandlePtr sptarget;
    ReferenceHandles::GetSmartPointer(hTarget, sptarget);
    if (!sptarget || IsDeletedReference(*sptarget))
    {
        AIProcess_SetTargetForPackage(this, apActor);
        ReferenceHandles::GetSmartPointer(hTarget, sptarget);
    }
    TESObjectREFR *target = sptarget;
    if (!target || IsDeletedReference(*target) || IsDisabledReference(*target))
    {
        if (target && IsDeletedReference(*target))
            package->SetNeverRun(target, true);
        if (static_cast<unsigned char>(advanceWhenInvalid))
            AIProcess_AddToProcedureIndexRunning(this, apActor, 1);
        return false;
    }
    if (Queries(target)->IsDead(target, true) && pAcquireObject == nullptr)
    {
        TESPackage *runOnce = AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(this);
        if (package == runOnce)
            Actor_EndInterruptPackage(apActor, false);
        else
            package->SetNeverRun(target, true);
        return false;
    }

    ObjectRefHandle originalTarget = hTarget;
    if (package->type == 0x1c)
    {
        if (target == pPlayer_2 && pHigh != nullptr && pHigh->b574 != 0)
        {
            if (TESObjectREFR_GetDistanceSqFromReference(pPlayer_2, apActor, false, false, true) >
                    real_491c4000 &&
                Actor_IsPathingComplete(pPlayer_2) && packageExtra != nullptr)
            {
                if (TESObjectREFR_GetDistanceSqFromPoint(apActor, packageExtra->GetLocationCoord(apActor)) > real_48afc800)
                {
                    Actor_EndInterruptPackage(apActor, false);
                    return false;
                }
            }
        }
    }

    TESObjectREFR *locationRef = package->GetLocationReference(apActor);
    if ((locationRef && TESObjectREFR_IsFurniture(locationRef)) || sitSleepState == 3)
    {
        const TESForm *object = reinterpret_cast<const TESForm *>(target->data.pObjectReference);
        if (object->IsHeadingMarker() || target->data.pObjectReference == reinterpret_cast<void *>(pXMarker))
        {
            AIProcess_SetActionHeadTrackTarget(this, apActor, locationRef);
            return true;
        }
    }
    {
        DoorTeleportData *teleport = TESObjectREFR_GetTeleport(target);
        bool moveMode = false;
        float packageRadius = package->GetPackageRadiusActorToRefTarget(apActor, false);
        bool isFurniture = TESObjectREFR_IsFurniture(target);
        minimumRotation = real_00800000;

        if (isFurniture)
        {
            RefHandlePtr spfurn;
            ReferenceHandles::GetSmartPointer(pMiddleHigh->hCurrentFurniture, spfurn);
            if (spfurn && spfurn != target && (sitSleepState == 3 || sitSleepState == 7))
                Queries(apActor)->InitiateGetUpPackage(apActor);
            else
                spfurn = sptarget;
            if (sitSleepState != 0)
                moveMode = true;
            if (spfurn != nullptr && sitSleepState == 0)
            {
                if (TESObjectREFR_GetMarkerUsed(target, pMiddleHigh->markerIndex, true) && !Actor_IsPathingComplete(apActor))
                {
                    AIProcess_ClearFurniture(this, *apActor, SIT_SLEEP_COUNT);
                    AIProcess_ClearTarget(this);
                    return false;
                }
            }
            if (pMiddleHigh->markerIndex == 0xffffffffu)
            {
                TESObjectCELL *const &targetCell = sptarget->pParentCell;
                if (apActor->pParentCell == targetCell)
                {
                    pMiddleHigh->hCurrentFurniture = hTarget;
                    if (AIProcess_CalculateFurnitureEntryPointandAnimation(this, *apActor, false))
                    {
                        if (HasEntryPosition(pMiddleHigh->furniturePosition))
                        {
                            spfurn = sptarget;
                            BSTSmartPointer<PathingRequest> request(new PathingRequest());
                            ConfigureFurnitureGoal(request, this, apActor, target, targetCell, true, minimumRotation);
                            if (!Actor_SetPathfindingGoal_BSTSmartPointer(apActor, request))
                                return false;
                        }
                    }
                    else
                    {
                        AIProcess_ClearFurniture(this, *apActor, SIT_SLEEP_COUNT);
                        if (abInterateindex)
                            if (package->procedureType == 2)
                                AIProcess_AddToProcedureIndexRunning(this, apActor, -1);
                            else
                                AIProcess_AddToProcedureIndexRunning(this, apActor, 1);
                        return false;
                    }
                }
            }
        }
        if (teleport != nullptr)
        {
            NiPoint3 *door = TESObjectREFR_GetLinkedDoorTeleportPosition(target);
            const NiPoint3 delta = *door - apActor->data.Location;
            float distSq = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
            float limit = fAIDistanceRadiusMinLocation_uValue_str * fAIDistanceRadiusMinLocation_uValue_str;
            if (CompareSquaredDistance(distSq, limit) <= 0)
                moveMode = true;
        }
        else if (!moveMode)
        {
            moveMode = package->IsActorAtRefTarget(apActor, 0);
        }
        pathingFailed = Actor_DidPathingFail(apActor);
        if (!moveMode && !pathingFailed)
        {
            TESPackage *runOnce = AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(this);
            if ((!runOnce || AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(this)->type != 0x1c) && Actor_IsInSittingSleepingState(apActor, false))
            {
                if (package->type == 0x1c && package->location && package->location->GetLocReference() &&
                    TESObjectREFR_IsFurniture(package->location->GetLocReference()))
                    return false;
                Queries(apActor)->InitiateGetUpPackage(apActor);
                return false;
            }
            const NiPoint3 &goal = target->data.Location;
            const NiPoint3 &last = pMiddleHigh->lastSeenPosition;
            __declspec(align(16)) NiPoint3A delta;
            delta.x = last.x - goal.x;
            delta.y = last.y - goal.y;
            delta.z = last.z - goal.z;
            const __m128 xyz = _mm_load_ps(&delta.x);
            __m128 sum = _mm_mul_ps(xyz, xyz);
            __m128 yz = _mm_shuffle_ps(sum, sum, 0x66);
            sum = _mm_add_ss(sum, yz);
            yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));
            sum = _mm_add_ss(sum, yz);
            __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(sum, sum, 0));
            float distance = _mm_cvtss_f32(_mm_and_ps(length, _mm_cmpneq_ps(length, DirectX_g_XMInfinity)));
            if (Actor_IsPathingComplete(apActor) ||
                distance > (fAIMoveDistanceToRecalcFollowPath_uValue_str < packageRadius * 0.75f ? fAIMoveDistanceToRecalcFollowPath_uValue_str : packageRadius * 0.75f))
            {
                if (teleport)
                {
                    TESObjectCELL *cell = target->pParentCell;
                    TESWorldSpace *world = TESObjectREFR_GetWorldSpace(target);
                    if (!Actor_SetPathfindingGoal_NiPoint3(apActor, *TESObjectREFR_GetLinkedDoorTeleportPosition(target), cell, world, packageRadius, nullptr))
                        return false;
                }
                else if (TESObjectREFR_IsFurniture(target))
                {
                    pMiddleHigh->hCurrentFurniture = hTarget;
                    if (AIProcess_CalculateFurnitureEntryPointandAnimation(this, *apActor, false))
                    {
                        if (HasEntryPosition(pMiddleHigh->furniturePosition))
                        {
                            BSTSmartPointer<PathingRequest> request(new PathingRequest());
                            ConfigureFurnitureGoal(request, this, apActor, target, target->pParentCell, false, minimumRotation);
                            if (!Actor_SetPathfindingGoal_BSTSmartPointer(apActor, request))
                                return false;
                        }
                    }
                    else
                    {
                        AIProcess_ClearFurniture(this, *apActor, SIT_SLEEP_COUNT);
                        AIProcess_ClearTarget(this);
                        if (abInterateindex)
                            AIProcess_AddToProcedureIndexRunning(this, apActor, 1);
                        return false;
                    }
                }
                else
                {
                    if (AsActor(target) != nullptr)
                        GetSitSleepState(GetActorState(*AsActor(sptarget)));
                    TESObjectCELL *cell = target->pParentCell;
                    TESWorldSpace *world = TESObjectREFR_GetWorldSpace(target);
                    const bool reached = Actor_SetPathfindingGoal_NiPoint3(apActor, goal, cell, world, packageRadius, nullptr);
                    if (!reached)
                    {
                        result = reached;
                        goto doneActivate;
                    }
                }
                pMiddleHigh->lastSeenPosition = goal;
            }
            if (Actor_IsPathingComplete(apActor))
                return false;
            ActorPackage *actorPackage = AIProcess_GetActorPackageThatIsRunning(this);
            const unsigned char forceRun = apActor->bForceRun;
            if (forceRun || PackageForcesRun(*actorPackage) ||
                Queries(apActor)->QueryCombatController(apActor) || package->type == 0x15)
                ActorState_DoSetMoveMode(&(*apActor), 0x80);
            return false;
        }
    }

    AIProcess_SetTarget(this, apActor, ObjectRefHandle(originalTarget));
    if (!Actor_DidPathingFail(apActor))
    {
        const TESForm *object = reinterpret_cast<const TESForm *>(target->data.pObjectReference);
        if (object->IsHeadingMarker() && !Actor_DidPathingFail(apActor))
            Actor_RequestRotate(apActor, target->data.Angle.z, DEG_TO_RAD_AIProcess_High * fHeadingMarkerAngleTolerance_uValue_str);
        else if (target != apActor && AsActor(target) != nullptr && sitSleepState != 3)
        {
            if (sitSleepState == 7)
            {
                Queries(apActor)->InitiateGetUpPackage(apActor);
                return true;
            }
            Actor_RequestRotate_NiPoint3(apActor, sptarget->data.Location, minimumRotation);
        }
    }
    if (abInterateindex)
    {
        if (target == pPlayer_2 && !pathingFailed && !AIProcess_CanForceGreet(AsActor(target)->pCurrentProcess, apActor))
            return false;
        if (!pathingFailed && Actor_IsPathingComplete(apActor))
        {
            if (pAcquireObject && !TESObjectREFR_IsFurniture(target) && AsActor(target) == nullptr)
            {
                RefHandlePtr spref;
                ReferenceHandles::GetSmartPointer(pAcquireObject->reference, spref);
                AIProcess_SetActionHeadTrackTarget(this, apActor, spref);
                stationary = !Actor_GetMoving(apActor) && !Actor_GetTurning(apActor);
                if (stationary)
                {
                    if (!pHigh->b578)
                    {
                        pHigh->b578 = true;
                        AIProcess_SetActionHeadTrackTarget(this, apActor, target);
                        if (AIProcess_FindSpecialIdletoPlay(this, *apActor, 0x2b, target->data.pObjectReference, target))
                        {
                            pHigh->idleTimer = 1.0f;
                            return false;
                        }
                        pHigh->idleTimer = 0.0f;
                    }
                    if (!(pHigh->idleTimer > 0.0f))
                    {
                        if (spref)
                            TESObjectREFR_ActivateRef(spref, apActor, pAcquireObject->object,
                                          pAcquireObject->count, false, false, false);
                        --iNumberItemsActivate;
                        pHigh->b578 = false;
                        AIProcess_ClearActionHeadTrackTarget(this, apActor, true);
                        if (iNumberItemsActivate <= 0)
                        {
                            AIProcess_AddToProcedureIndexRunning(this, apActor, 1);
                            SetByteBitAtDEMask1(reinterpret_cast<unsigned char *>(this), true);
                            AIProcess_SetCurrentActionComplete(this, true);
                            pHigh->b578 = false;
                        }
                    }
                    else
                        pHigh->idleTimer -= appTimer_fDelta;
                }
                goto cleanupAcquire;
            }
            if (AsActor(target) == nullptr && !TESObjectREFR_IsFurniture(target))
            {
                if (!pHigh->b578)
                {
                    pHigh->b578 = true;
                    AIProcess_SetActionHeadTrackTarget(this, apActor, target);
                    AIProcess_FindSpecialIdletoPlay(this, *apActor, 0x2b, target->data.pObjectReference, target);
                    return false;
                }
                AIProcess_AddToProcedureIndexRunning(this, apActor, 1);
                ObjectstoAcquire *item = pAcquireObject;
                if (item)
                    TESObjectREFR_ActivateRef(target, apActor, item->object, item->count, false, false, false);
                else
                    TESObjectREFR_ActivateRef(target, apActor, nullptr, 1, false, false, false);
                EndProcedureAction(this, package);
                AIProcess_ClearActionHeadTrackTarget(this, apActor, true);
                pHigh->b578 = false;
                goto completedAcquire;
            }
            if (TESObjectREFR_IsFurniture(target))
            {
                if (sitSleepState == 3 || sitSleepState == 7)
                {
                    AIProcess_AddToProcedureIndexRunning(this, apActor, 1);
                    EndProcedureAction(this, package);
                    return true;
                }
                if (!pMiddleHigh->furnitureAnimation)
                {
                    AIProcess_AddToProcedureIndexRunning(this, apActor, 1);
                    {
                        ObjectRefHandle &locationHandle = hGenericLocation;
                        locationHandle.iBits = 0;
                    }
                    pMiddleHigh->furnitureAnimation = 1;
                    return true;
                }
                AIProcess_AlignToFurnitureAndAddPostAnimSitSleep(this, *apActor);
                goto completedAcquire;
            }
            pHigh->hourToProcess = Calendar_GetHour(reinterpret_cast<void *>(BSTSingletonSDMBase_pinstanceS_Calendar));
            Actor *enteringActor = AsActor(target);
            if (enteringActor && Actor_IsTryingToEnterFurniture(enteringActor))
            {
                AIProcess_ProcessGetUpOneHour(enteringActor->pCurrentProcess, enteringActor);
                return false;
            }
            if (package->procedureType == 0x14 && package->GetOncePerDay() &&
                package->GetSchedule() && package->GetSchedule()->duration == 0)
            {
                AIProcess_AddToProcedureIndexRunning(this, apActor, 2);
                Actor_SetRunOnceExtraPackage(apActor, package, Calendar_GetDay(reinterpret_cast<void *>(BSTSingletonSDMBase_pinstanceS_Calendar)));
            }
            if (!package->GetIsCreated() && Queries(target)->IsDead(target, true) && !pAcquireObject)
                package->SetNeverRun(target, true);
            TESObjectREFR_ActivateRef(target, apActor, nullptr, 1, false, false, false);
            return true;
        }
        if (!package->UsesLocationGoal())
        {
            if (package->type == 2)
            {
                if (Actor *targetActor = AsActor(target))
                {
                    AIProcess_AddToProcedureIndexRunning(targetActor->pCurrentProcess, targetActor, 1);
                }
                return true;
            }
            if (!pathingFailed)
            {
                if (pHigh->BeginIdle())
                {
                    AIProcess_FindSpecialIdletoPlay(this, *apActor, 0x2b, target->data.pObjectReference, target);
                    AIProcess_SetActionHeadTrackTarget(this, apActor, target);
                    return false;
                }
                if (pAcquireObject)
                {
                    if (TESObjectREFR_ActivateRef(target, apActor, pAcquireObject->object, pAcquireObject->count,
                                      false, false, false))
                    {
                        if (pAcquireObject)
                        {
                            if (iNumberItemsActivate <= pAcquireObject->count)
                                AIProcess_AddToProcedureIndexRunning(this, apActor, 1);
                            if (pAcquireObject)
                                ReleaseOwner(reinterpret_cast<Owner *>(pAcquireObject), 1);
                        }
                        else
                            --iNumberItemsActivate;
                        pAcquireObject = nullptr;
                    }
                    AIProcess_ClearTarget(this);
                    pHigh->b578 = false;
                    AIProcess_ClearActionHeadTrackTarget(this, apActor, true);
                    FinishAcquisition(this, package);
                }
                goto acquireSucceeded;
            }
            pHigh->b578 = false;
            AIProcess_ClearActionHeadTrackTarget(this, apActor, true);
            if (TESObjectREFR_IsFurniture(target))
            {
                {
                    TESObjectCELL *cell = target->pParentCell;
                    float radius = 0.0f;
                    TESWorldSpace *world = TESObjectREFR_GetWorldSpace(target);
                    Actor_SetPathfindingGoal_NiPoint3(apActor, pMiddleHigh->furniturePosition, cell, world, radius, nullptr);
                }
                return true;
            }
            FinishAcquisition(this, package);
            {
                TESObjectCELL *cell = target->pParentCell;
                float radius = 0.0f;
                TESWorldSpace *world = TESObjectREFR_GetWorldSpace(target);
                Actor_SetPathfindingGoal_NiPoint3(apActor, target->data.Location, cell, world, radius, nullptr);
            }
            return false;
        }
        const bool furnitureGoal = TESObjectREFR_IsFurniture(target);
        TESObjectCELL *cell = target->pParentCell;
        if (furnitureGoal)
        {
            Actor_SetPathfindingGoal_NiPoint3(apActor, pMiddleHigh->furniturePosition, cell, TESObjectREFR_GetWorldSpace(target), 0.0f, nullptr);
        }
        else
        {
            Actor_SetPathfindingGoal_NiPoint3(apActor, target->data.Location, cell, TESObjectREFR_GetWorldSpace(target),
                          package->GetPackageRadiusActorToRefTarget(apActor, false), nullptr);
        }
        return false;
    }
    else
    {
        if (!pathingFailed)
        {
            if (TESObjectREFR_IsFurniture(target))
            {
                if (sitSleepState == 3 || sitSleepState == 7)
                {
                    SetByteBitAtDEMask1(reinterpret_cast<unsigned char *>(this), true);
                    return true;
                }
                if (!pMiddleHigh->furnitureAnimation)
                {
                    AIProcess_AddToProcedureIndexRunning(this, apActor, 1);
                    {
                        ObjectRefHandle &locationHandle = hGenericLocation;
                        locationHandle.iBits = 0;
                    }
                    pMiddleHigh->furnitureAnimation = 1;
                    return true;
                }
                AIProcess_AlignToFurnitureAndAddPostAnimSitSleep(this, *apActor);
                goto completedAcquire;
            }
            if (pAcquireObject)
            {
                if (pHigh->BeginIdle())
                {
                    AIProcess_FindSpecialIdletoPlay(this, *apActor, 0x2b, target->data.pObjectReference, target);
                    AIProcess_SetActionHeadTrackTarget(this, apActor, target);
                    return false;
                }
                if (TESObjectREFR_ActivateRef(target, apActor, pAcquireObject->object, pAcquireObject->count, false,
                                  false, false))
                {
                    if (pAcquireObject && iNumberItemsActivate <= pAcquireObject->count)
                        AIProcess_AddToProcedureIndexRunning(this, apActor, 1);
                    ReleaseAcquire(this);
                }
                AIProcess_ClearTarget(this);
                pHigh->b578 = false;
                AIProcess_ClearActionHeadTrackTarget(this, apActor, true);
                goto completedAcquire;
            }
            if (package->type == 7)
            {
                AIProcess_AddToProcedureIndexRunning(this, apActor, 1);
                return true;
            }
            if (AsActor(target) != nullptr)
            {
                unsigned int state = GetSitSleepState(GetActorState(*AsActor(sptarget)));
                if (state == 0 || state == 3 || state == 7)
                    TESObjectREFR_ActivateRef(target, apActor, nullptr, 1, false, false, false);
                goto completedAcquire;
            }
            if (pHigh->BeginIdle())
            {
                AIProcess_FindSpecialIdletoPlay(this, *apActor, 0x2b, target->data.pObjectReference, target);
                AIProcess_SetActionHeadTrackTarget(this, apActor, target);
                return false;
            }
            if ((pHigh && pHigh->greetingState) || (pHigh && pHigh->b57c))
            {
                AIProcess_ClearActionHeadTrackTarget(this, apActor, true);
                TESObjectREFR_ActivateRef(target, apActor, nullptr, 1, false, false, false);
                pHigh->b578 = false;
                AIProcess_AddToProcedureIndexRunning(this, apActor, 3);
                if (pHigh)
                    pHigh->b57c = false;
            acquireSucceeded:
                return true;
            }
            goto completedAcquire;
        }
        if (package->UsesLocationGoal())
        {
            {
                TESObjectCELL *cell = target->pParentCell;
                Actor_SetPathfindingGoal_NiPoint3(apActor, target->data.Location, cell, TESObjectREFR_GetWorldSpace(target),
                              package->GetPackageRadiusActorToRefTarget(apActor, false), nullptr);
            }
            return false;
        }
        if (package->type == 2)
        {
            if (Actor *targetActor = AsActor(target))
            {
                if (Actor_GetCurrentPackage(targetActor) && Actor_GetCurrentPackage(targetActor)->procedureType == 6)
                    AIProcess_AddToProcedureIndexRunning(targetActor->pCurrentProcess, targetActor, 1);
                else
                {
                    AIProcess_AddToProcedureIndexRunning(this, targetActor, -1);
                    return false;
                }
            }
        }
        goto completedAcquire;
    }
completedAcquire:
    stationary = true;
cleanupAcquire:
    if (pAcquireObject && !TESObjectREFR_IsFurniture(target) && (stationary || !Actor_IsPathing(apActor)))
    {
        ReleaseAcquire(this);
        AIProcess_ClearTarget(this);
        pSavedAcquireObject = nullptr;
        return true;
    }
    return false;
doneActivate:
    return result;
}
