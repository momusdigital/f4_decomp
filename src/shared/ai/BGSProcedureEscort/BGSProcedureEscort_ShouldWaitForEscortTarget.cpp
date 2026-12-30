#define NIPOINT3A_SPECIAL_MEMBERS
#include "Actor.h"
#include "ActorPackage.h"
#include "BSPathingLocation.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stdlib.h>
#include <float.h>
#include "shared/BSPathingSearchParameters.h"
#include "shared/BSPathingActorAttributes.h"
#include "types/TESObjectCELL.h"
#include "types/TESPackage.h"

extern const float fAIEscortWaitDistanceInterior_uValue_str, fAIEscortWaitDistanceExterior_uValue_str, fAIEscortHysteresisWidth_uValue_str;
extern Actor *pPlayer_2;
extern bool Actor_IsPathing(const Actor *);
extern float Actor_GetPathingRadius(const Actor *);
extern bool Actor_UsesLargeActorPathing(const Actor *);
extern unsigned char Actor_GetTraversalFlags(const Actor *);

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
// The actor passes the handle back in caller storage addressed by the second argument.
extern ActorHandle &Actor_GetActorHandle(Actor *, ActorHandle &);

extern BSPathingLocation &BSPathingLocation_operator_assign(BSPathingLocation *, const BSPathingLocation &);
extern void BSPathingLocation_dtor(BSPathingLocation *);
class Pathing {
public:
    // The caller supplies result storage after the object and destroys the location after use.
    BSPathingLocation &MakePathingLocation(BSPathingLocation &result, const Actor *);
};
extern Pathing *BSTSingletonSDMBase_pinstanceS_Pathing;

class BSPathingLockData {
public:
    virtual ~BSPathingLockData();
    volatile long uiRefCount;
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    void DecRef() { long count = _InterlockedDecrement(&uiRefCount); if (!count) delete this; }
};

class PathingLockData : public BSPathingLockData {
    char lockData[0x38];
public:
    static void *operator new(size_t size) {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
    // The constructor receives the address of the handle returned by the actor.
    PathingLockData(const unsigned *, bool);
};

template<class T> class PathingPtr {
public:
    T *pPtr;
    explicit PathingPtr(T *p) : pPtr(p) { if (p) p->IncRef(); }
    PathingPtr(const PathingPtr &rhs) : pPtr(rhs.pPtr) { if (pPtr) pPtr->IncRef(); }
    __forceinline ~PathingPtr() { T *old = pPtr; if (old) old->DecRef(); }
    T *operator->() const { return pPtr; }
    __forceinline void Clear() {
        T *old = pPtr;
        if (old) {
            pPtr = 0;
            old->DecRef();
        }
    }
    __forceinline PathingPtr &operator=(T *next) {
        T *old = pPtr;
        if (next != old) {
            if (next) next->IncRef();
            pPtr = next;
            if (old) old->DecRef();
        }
        return *this;
    }
};

class BSPathingStart {
public:
    BSPathingLocation Location;
    float Tangent;
    __forceinline void SetLocation(const BSPathingLocation &loc) {
        unsigned char clientData = Location.uiClientData;
        BSPathingLocation_operator_assign(&Location, loc);
        Location.uiClientData = clientData;
    }
};
class BSPathingGoal {
public:
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
    __forceinline void SetLocation(const BSPathingLocation &loc) {
        unsigned char clientData = Location.uiClientData;
        BSPathingLocation_operator_assign(&Location, loc);
        Location.uiClientData = clientData;
    }
};
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    volatile long uiRefCount;
    BSPathingStart Start;
    BSPathingGoal Goal;
    char Restrictions[0x18];
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    char movementData[0x60];

    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    void DecRef() { long count = _InterlockedDecrement(&uiRefCount); if (!count) delete this; }
};
class PathingRequest : public BSPathingRequest {
public:
    static void *operator new(size_t size) {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
    PathingRequest();
};
extern void BSPathingRequest_SetActorLockData(BSPathingRequest *, const PathingPtr<BSPathingLockData> &);
class BSPathingSolution;
extern void BSPathingSolution_dtor(BSPathingSolution *);
class BSPathingSolution {
public:
    volatile long refCount;
    bool IsValid() const;
    float ComputeTotalPathLength() const;
    __forceinline void IncRef() { _InterlockedIncrement(&refCount); }
    __forceinline void DecRef() {
        long count = _InterlockedDecrement(&refCount); if (!count) {
            BSPathingSolution_dtor(this);
            MemoryManager::Instance().Deallocate(this, false);
        }
    }
};

class BSActorPathingMessage {
public:
    int msgType;
    PathingPtr<BSPathingRequest> spRequest;
    PathingPtr<BSPathingSolution> spSolution;
    BSActorPathingMessage();
};
extern void *BSActorPathingMessageQueue_scalar_deleting_dtor(class BSActorPathingMessageQueue*, unsigned);
extern void BSTArrayBase_ctor(BSTArrayBase*);

class BSActorPathingMessageQueue {
public:
    static void* operator new(size_t size) {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
    bool TryPop(BSActorPathingMessage &);
    bool Push(const BSActorPathingMessage &);
    void IncRef() { _InterlockedIncrement(&refs); }
    void DecRef() {
        long count = _InterlockedDecrement(&refs);
        if (count == 0)
            BSActorPathingMessageQueue_scalar_deleting_dtor(this, 1);
    }
    struct Messages {
        unsigned capacity;
        __declspec(align(8)) char localMessages[24];
        BSTArrayBase count;
        Messages() : capacity(0x80000000) { BSTArrayBase_ctor(&count); }
    };
    struct QueueLock : BSSpinLock {
        QueueLock() {
            owningThread = 0;
            lockCount = 0;
        }
    };
    BSActorPathingMessageQueue() : refs(0), MessagesALock() {}

    long refs;
    Messages MessagesA;
    QueueLock MessagesALock;
};

class BSPathManager;
extern BSPathManager BSPathManager_QInstance_instance;
extern unsigned BSPathManager_QInstance_local_static_guard;
extern void atexit_BSPathManager_QInstance_instance();
extern BSPathManager *BSPathManager_ctor(BSPathManager *);
extern bool BSPathManager_BuildPath(BSPathManager *, const PathingPtr<BSPathingRequest> &,
                           const PathingPtr<BSActorPathingMessageQueue> &, bool);
class BSPathManager {
public:
    static __forceinline BSPathManager *Instance() {
        if (!(BSPathManager_QInstance_local_static_guard & 1)) {
            BSPathManager_QInstance_local_static_guard |= 1;
            BSPathManager_ctor(&BSPathManager_QInstance_instance);
            atexit(atexit_BSPathManager_QInstance_instance);
        }
        return &BSPathManager_QInstance_instance;
    }
};

class BGSProcedureEscortExecState {
public:
    char escortData[0x48];
    PathingPtr<BSPathingRequest> spEscortRequest, spEscortedRequest;
    PathingPtr<BSActorPathingMessageQueue> spEscortQueue, spEscortedQueue;
};
class BGSProcessParams {
public:
    char processData[0x18];
    ActorPackage *pActorPackage;
};
class BGSProcessContext {
public:
    BGSProcessParams &rParams;
    BGSProcedureEscortExecState &rExecState;
};

static __forceinline void BuildEscortPath(Actor *actor, const BSPathingLocation &goal,
    float radius, BSPathingLockData *lock, bool large, float goalRadius,
    PathingPtr<BSPathingRequest> &request, PathingPtr<BSActorPathingMessageQueue> &queue) {
    request = new PathingRequest;
    request->ActorAttributes.ucTraversalFlags = Actor_GetTraversalFlags(actor);
    BSPathingLocation start;
    request->Start.SetLocation(BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(start, actor));
    BSPathingLocation_dtor(&start);
    request->Goal.SetLocation(goal);
    request->ActorAttributes.fRadius = radius;
    BSPathingRequest_SetActorLockData(request.pPtr, PathingPtr<BSPathingLockData>(lock));
    if (large)
        request->ActorAttributes.ucTraversalFlags |= 0x10;
    else
        request->ActorAttributes.ucTraversalFlags &= ~0x10;
    BSPathingRequest *path = request.pPtr;
    path->Goal.fGoalRadius = goalRadius <= 0.0f ? FLT_MAX : goalRadius;
    request->SearchParameters.uiFlags |= 4;
    queue = new BSActorPathingMessageQueue;
    BSPathManager_BuildPath(BSPathManager::Instance(), request, queue, true);
}

class BGSProcedureEscort {
protected:
    bool ShouldWaitForEscortTarget(BGSProcessContext &, Actor *, Actor *, BSPathingLocation &,
                                   float, float, bool *, bool *, float *, float *) const;
};

// src: PC_PDB_2019 0x1406cf600
bool BGSProcedureEscort::ShouldWaitForEscortTarget(BGSProcessContext &arContext,
    Actor *apActor, Actor *apEscortedActor, BSPathingLocation &goalLoc,
    float afGoalRadius, float afWaitDistance, bool *abSlowDownOut, bool *apbResultAvailable,
    float *apfDistEscorterToGoal, float *apfDistEscortedToGoal) const {
    BGSProcedureEscortExecState &state = arContext.rExecState;
    __declspec(align(16)) NiPoint3A delta = apActor->data.Location - apEscortedActor->data.Location;
    bool available = false;
    bool wait = false;
    TESPackage *package = arContext.rParams.pActorPackage->pPackage;
    BSPathingLocation myLoc, escortedActorLoc;
    BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(myLoc, apActor);
    BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(escortedActorLoc, apEscortedActor);
    PathingPtr<BSPathingRequest> &escortedRequest = state.spEscortedRequest;
    if (state.spEscortRequest.pPtr && escortedRequest.pPtr) {
        BSActorPathingMessage meMsg, escortedMsg;
        if (state.spEscortQueue->TryPop(meMsg)) {
            if (state.spEscortedQueue->TryPop(escortedMsg)) {
                available = true;
                state.spEscortRequest.Clear();
                escortedRequest.Clear();
                state.spEscortQueue.Clear();
                state.spEscortedQueue.Clear();
                PathingPtr<BSPathingSolution> escortPath = meMsg.spSolution;
                PathingPtr<BSPathingSolution> escortedPath = escortedMsg.spSolution;
                if (escortPath.pPtr && escortedPath.pPtr) {
                    if (!escortPath->IsValid()) {
                        available = false;
                        wait = true;
                    } else if (!escortedPath->IsValid()) {
                        wait = true;
                    } else {
                        float distance = meMsg.spSolution->ComputeTotalPathLength();
                        float targetDistance = escortedMsg.spSolution->ComputeTotalPathLength();
                        if (apfDistEscortedToGoal) *apfDistEscortedToGoal = targetDistance;
                        if (apfDistEscorterToGoal) *apfDistEscorterToGoal = distance;
                        if (distance < targetDistance) {
                            float limit;
                            if (afWaitDistance != 0.0f)
                                limit = afWaitDistance;
                            else {
                                int follow = package->GetEscortFollowDistance();
                                int minimum = follow <= 200 ? 200 : follow;
                                if (apEscortedActor == pPlayer_2)
                                    limit = float(minimum);
                                else if (apActor->pParentCell->sCellFlags & 1)
                                    limit = fAIEscortWaitDistanceInterior_uValue_str;
                                else
                                    limit = float(minimum) * fAIEscortWaitDistanceExterior_uValue_str;
                            }
                            if (Actor_IsPathing(apActor)) limit += fAIEscortHysteresisWidth_uValue_str;
                            float squared = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
                            limit *= limit;
                            if (abSlowDownOut) *abSlowDownOut = squared > limit * 0.44444f;
                            if (squared > limit) {
                                if (abSlowDownOut) *abSlowDownOut = false;
                                wait = true;
                            }
                        }
                    }
                }
            } else {
                state.spEscortQueue->Push(meMsg);
            }
        }
    } else {
        ActorHandle handle;
        PathingPtr<BSPathingLockData> lock(new PathingLockData(&Actor_GetActorHandle(apActor, handle).iBits, true));
        float escortedRadius = Actor_GetPathingRadius(apEscortedActor);
        float actorRadius = Actor_GetPathingRadius(apActor);
        float radius = actorRadius > escortedRadius ? actorRadius : escortedRadius;
        bool large = Actor_UsesLargeActorPathing(apActor) || Actor_UsesLargeActorPathing(apEscortedActor);
        BuildEscortPath(apActor, goalLoc, radius, lock.pPtr, large, afGoalRadius,
                        state.spEscortRequest, state.spEscortQueue);
        BuildEscortPath(apEscortedActor, goalLoc, radius, lock.pPtr, large, afGoalRadius,
                        escortedRequest, state.spEscortedQueue);
    }
    if (!available) wait = !Actor_IsPathing(apActor);
    if (apbResultAvailable) *apbResultAvailable = available;
    BSPathingLocation_dtor(&escortedActorLoc);
    BSPathingLocation_dtor(&myLoc);
    return wait;
}
