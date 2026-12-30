// src: PC_PDB_2019 0x14087ff20
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "AITimer.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "BSPathingLocation.h"
#include "BSIntrusiveRefCounted.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <float.h>
#include "shared/HandleManager.h"
#include "types/BSPathingAvoidNode.h"
#include "types/BSVirtualPathingNode.h"
#include "shared/BSPathingLockData.h"
#include "types/IMovementParameters.h"

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
// Q14: The by-value actor handles have nontrivial copies at these call sites.
class ActorHandleCopy : public ActorHandle {
public:
    ActorHandleCopy(const ActorHandle& source) { iBits = source.iBits; }
    ActorHandleCopy(const ActorHandleCopy& source) { iBits = source.iBits; }
};

class Pathing;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;
extern float fCombatSharedPathPartnerFollowDistance_uValue_str, fCombatSharedPathMeetPartnerFollowPathMinimumLength_uValue_str, fCombatSharedPathStartPartnerPathDistance_uValue_str, fCombatSharedPathPartnerFollowSearchDistanceMult_uValue_str;
extern const float CombatPath_DEFAULT_RADIUS;

class CombatController {
public:
    bool CheckMovement(const class BSPathingSolution&) const;
    virtual ~CombatController();
    ActorHandle owner, target;
    void* combatGroup;
    void* combatStyle;
    void* behavior;
    void* movement;
    BSSpinLock lock;
};

template<class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(ActorHandle&, NiPointer<T>&);
};

struct ActorHandleEntry {
    unsigned bits;
    BSHandleRefObject* object;
};
extern ActorHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 0x140023740
// @f4-second-body 0x140023740
template<> bool BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
    ActorHandle& handle, NiPointer<Actor>& result)
{
    if (handle.iBits) {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned generation = handle.iBits & 0x3e00000;
        ActorHandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        result = static_cast<Actor*>(entry.object);
        if (!(entry.bits & 0x4000000) || (entry.bits & 0x3e00000) != generation ||
            (result->m_uiRefCount >> 11) != index) {
            handle.iBits = 0;
            result = 0;
        }
    } else {
        result = 0;
    }
    return result != 0;
}

struct ActorAccess {
    NiPointer<Actor> spActor;
    Actor* actor;

    ActorAccess(ActorHandleCopy handle) {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spActor);
        actor = spActor;
    }

    void Clear() {
        actor = 0;
        spActor = 0;
    }
};

struct PartnerLocks {
    BSSpinLock* original;
    BSSpinLock* partner;

    PartnerLocks() : original(0), partner(0) {}
    void Unlock() {
        if (original && partner) {
            partner->Unlock();
            original->Lock();
            original = 0;
            partner = 0;
        }
    }
    ~PartnerLocks() { Unlock(); }
};

class AcquirePartnerLock : public PartnerLocks {
public:
    ActorAccess self, other;

    AcquirePartnerLock(ActorHandleCopy owner, ActorHandleCopy candidate) : self(owner), other(candidate) {}
    // @f4-second-body 0x1408631e0
    ~AcquirePartnerLock() {}

    bool CanFollow(const BSPathingSolution& path) const {
        return self.actor && other.actor && other.actor->pCombatController->CheckMovement(path);
    }
    bool Lock();
};


class BSPathingNode : public BSPathingLocation {
public:
    NiPoint3 direction;
    float distance, cost;
    unsigned flags;
};

class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > virtualNodes;
    int firstIndex, lastIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> nodes;
    float distance;
    bool partial, trimmed;

    BSPathingSolution(const BSPathingSolution&);
    ~BSPathingSolution();
    static void* operator new(size_t size) {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
    static void operator delete(void* memory) {
        MemoryManager::Instance().Deallocate(memory, false);
    }
    void ComputeApproxLocationForDistance(float, float, float&, NiPoint3&) const;
    void TrimPath(const NiPoint3&);
    const BSPathingNode* GetFirstNode() const;
    BSPathingNode* GetLastNode();
};

// src: PC_PDB_2019 BSPathingSolution
// @f4-second-body 0x1424a3700
const BSPathingNode* BSPathingSolution::GetFirstNode() const {
    if (!nodes.size)
        return 0;
    return static_cast<BSPathingNode*>(nodes.data);
}

// @f4-second-body 0x1406c7e10
BSPathingNode* BSPathingSolution::GetLastNode() {
    if (!nodes.size)
        return 0;
    return static_cast<BSPathingNode*>(nodes.data) + (nodes.size - 1);
}

template<> class BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> {
public:
    BSPathingSolution* pPtr;
    BSTSmartPointer(BSPathingSolution* path) : pPtr(path) {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));
    }
    BSTSmartPointer(const BSTSmartPointer& path) : pPtr(path.pPtr) {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));
    }
    // @f4-second-body 0x14000d540
    ~BSTSmartPointer() {
        BSPathingSolution* path = pPtr;
        if (path && path->DecRef() == 0)
            delete path;
    }
    BSPathingSolution* operator->() const { return pPtr; }
    BSPathingSolution& operator*() const { return *pPtr; }
};

typedef BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> SolutionPtr;
class CombatPathingSolution {
public:
    SolutionPtr path;
    float parameter;

    CombatPathingSolution(const SolutionPtr& solution) : path(solution), parameter(0.0f) {}
};

extern void BSPathingLocation_ctor_2(BSPathingLocation*, const BSPathingLocation&);
extern void BSPathingLocation_dtor(BSPathingLocation*);
extern BSPathingLocation& BSPathingLocation_operator_assign(BSPathingLocation*, const BSPathingLocation&);
extern float Actor_GetPathingRadius(const Actor*);

// Q14: Own the returned location and destroy the separate mutable copy after the proximity test.
class ScopedLocation : public BSPathingLocation {
public:
    ScopedLocation(const BSPathingLocation& location) { BSPathingLocation_ctor_2(this, location); }
    ~ScopedLocation() { BSPathingLocation_dtor(this); }
};

class Pathing {
public:
    static Pathing* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_Pathing; }
    ScopedLocation MakePathingLocation(const Actor*);
};

class BSPathingStart : public BSPathingLocation {
public:
    void SetLocation(const BSPathingLocation& location) {
        unsigned char clientData = uiClientData;
        BSPathingLocation_operator_assign(this, location);
        uiClientData = clientData;
    }
};

class BSPathingAvoidNodeArray;
class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();
    unsigned refCount;
    BSPathingStart start;
    float startRadius;
    unsigned startFlags;
    NiPoint3 startDirection;
    float startAngle;
    BSPathingLocation goal;
    float angle, goalRadius;
    unsigned goalFlags;
    BSPathingAvoidNodeArray* target;
    NiPoint3 direction;
    float distance;
    struct SearchParameters {
        float cost, range;
        unsigned flags, options;
    } search;
    float radius, height;
    unsigned boundsFlags;
    BSPathingLockData* movement;
    unsigned flags;
    unsigned char mode;
    struct AvoidanceParameters {
        NiPoint3 velocity;
        float radius;
        NiPoint3 heading;
        float weight;
    } avoidance;
    IMovementParameters* avoidanceData;
    unsigned avoidanceCount;
    NiPoint3 offset;
    void* filter;
    BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator> avoidNodes;
    unsigned short options;
    bool shared;

    BSPathingLocation& GetStart() { return start; }
};

template<class T> class CombatFlagsT {
public:
    T flags;
    CombatFlagsT(const T& value) : flags(value) {}
};

class CombatPath : public NiRefObject {
public:
    enum STATE { Failed = 6, Ready = 8 };
    ActorHandle hActor;
    STATE state, lastState;
    int pathFlags;
    AITimer retryTimer, waitTimer;
    class CombatPathController* controller;
    int movementFlags;

    virtual void SaveGame(class BGSSaveGameBuffer*);
    virtual void LoadGame(class BGSLoadGameBuffer*);
    virtual unsigned GetClassType() const;
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void Stop();
    virtual bool GetPathDestination(BSPathingLocation&) const;
    virtual bool GetPathDistance(float&) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float, NiPoint3&) const;
    virtual void SetAccelerationDecelerationMult(float, float);
    virtual void BuildRequest(CombatFlagsT<__int64>);
    virtual CombatPathingRequest* CreateRequest();
    virtual CombatPathingRequest* CloneRequest();
    virtual CombatPathingRequest* GetRequest();

    float GetPathDistance() const;
    void SetPath(const SolutionPtr&);
    void AddAvoidNode(const BSPathingAvoidNode&);
};

extern NiPointer<CombatPath>& NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(NiPointer<CombatPath>*, CombatPath*);

class CombatMovementRequest : public NiRefObject {
public:
    enum PRIORITY { Follow = 1 };
    void SetFollowMode() {
        flags &= 0x1fffffff;
        flags |= 0x80000000;
    }
    unsigned flags;
    void* controller;
};

class CombatMovementRequestFollowActor : public CombatMovementRequest {
public:
    ActorHandle follower, leader;
    float distance;

    static void* operator new(size_t size) {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
};

// Q14: The constructor takes the addresses of two handle copies and returns the constructed request.
extern CombatMovementRequestFollowActor* CombatMovementRequestFollowActor_ctor_CombatBehaviorMovementRequest(
    void*, const ActorHandle&, const ActorHandle&, float, CombatMovementRequest::PRIORITY);

class CombatUtilities {
public:
    static float CalculateDistanceSquared(const TESObjectREFR*, const NiPoint3&);
};

class CombatPathUtilities {
public:
    static float CalculateFollowDistance(const Actor&, const Actor&, float);
    static CombatPath* CreatePath(Actor*, const NiPoint3&, float, CombatFlagsT<__int64>);
    static BSPathingAvoidNode CreateActorAvoidNode(const Actor&, float);
    static bool CheckLocationNearPath(const CombatPathingSolution&, BSPathingLocation&, float, NiPoint3&);
    static bool CheckLocationNearPath(const CombatPathingSolution& path, const BSPathingLocation& location,
                                      float distance, NiPoint3& result) {
        ScopedLocation copy(location);
        return CheckLocationNearPath(path, copy, distance, result);
    }
};

namespace CombatSharedPath {
    CombatPath* CreatePartnerPath(const Actor&, Actor&, const CombatPathingRequest&,
                                  const BSPathingLocation&, const BSPathingLocation&, float);
    CombatPath* CreatePartnerFollowPath(Actor&, Actor&, const NiPoint3&, float);
}

template<class Base> class CombatSharedPathT : public Base {
protected:
    SolutionPtr spPath;
    NiPointer<CombatPath> spMeetPartnerPath;
    NiPointer<CombatPath> spPartnerPath;
    NiPointer<CombatPath> spPartnerFollowPath;
    NiPointer<CombatMovementRequest> spMovementRequest;
    BSTArray<ActorHandle, BSTArrayHeapAllocator> PartnerArray;
    CombatPath::STATE eInternalState;
    CombatFlagsT<int> InternalFlags;
    AITimer UpdateTimer;
    float fPathLength, fFollowPathLength;

    bool HasSearchCandidates() const { return PartnerArray.size && spPath->nodes.size; }
    void ClearCurrentPartner();
    void BuildPartnerPath();
    void BeginPath();
    void UpdatePartnerSearch();
};

// src: PC_PDB_2019 0x140880bf0; body ported from the verified sibling
// instantiation 0x14087ff20 (donors/14087ff20.cpp)
template<> void CombatSharedPathT<CombatPath>::UpdatePartnerSearch()
{
    // A finished meeting route is useful only if it shortens the combined trip.
    if (spMeetPartnerPath && spMeetPartnerPath->state != Ready) {
        spMeetPartnerPath->Update();
        if (spMeetPartnerPath->state == Failed || spMeetPartnerPath->state == Ready) {
            float distance = spMeetPartnerPath->state == Failed ? FLT_MAX :
                spMeetPartnerPath->GetPathDistance() + spPartnerPath->GetPathDistance();
            if (distance < fPathLength + fFollowPathLength) {
                void* storage = ::operator new(sizeof(CombatMovementRequestFollowActor));
                spMovementRequest = storage ? CombatMovementRequestFollowActor_ctor_CombatBehaviorMovementRequest(storage,
                    ActorHandle(PartnerArray.size ? *static_cast<const ActorHandle*>(PartnerArray.data) : BSUntypedPointerHandle_21_5_hNull),
                    ActorHandle(hActor), fCombatSharedPathPartnerFollowDistance_uValue_str, CombatMovementRequest::Follow) : 0;
                spMovementRequest->SetFollowMode();
                BeginPath();
            } else {
                spPartnerPath = 0;
                spMeetPartnerPath = 0;
                BuildPartnerPath();
            }
        }
        return;
    }

    if (spPartnerPath) {
        spPartnerPath->Update();
        if (spPartnerPath->state == Failed) {
            if (spPartnerFollowPath &&
                spPartnerPath->GetRequest()->start.Location == spPartnerFollowPath->GetRequest()->start.Location) {
                spPartnerPath = 0;
                BuildPartnerPath();
            } else {
                ClearCurrentPartner();
            }
        } else if (spPartnerPath->state == Ready) {
            // Keep the initial follow route while checking a possible shortcut.
            if (!spPartnerFollowPath) {
                spPartnerFollowPath = spPartnerPath;
                spPartnerPath = 0;
                fFollowPathLength = spPartnerFollowPath->GetPathDistance();
            }

            AcquirePartnerLock partnerLock(hActor, PartnerArray.size ?
                *static_cast<const ActorHandle*>(PartnerArray.data) : BSUntypedPointerHandle_21_5_hNull);
            Actor* owner = partnerLock.self.actor;
            Actor* partner = partnerLock.other.actor;
            if (!owner || !partner || !owner->pCombatController || !partner->pCombatController) {
                partnerLock.other.Clear();
                partnerLock.self.Clear();
                ClearCurrentPartner();
                return;
            }

            NiPoint3 pathLocation = NiPoint3::ZERO;
            if (!spPartnerPath && fFollowPathLength > fCombatSharedPathMeetPartnerFollowPathMinimumLength_uValue_str) {
                float distanceSquared = CombatUtilities::CalculateDistanceSquared(partner, spPath->GetLastNode()->Location);
                if (distanceSquared < fPathLength * fPathLength) {
                    if (partnerLock.Lock()) {
                        NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(&spPartnerPath, CombatSharedPath::CreatePartnerPath(
                            *partnerLock.self.actor, *partnerLock.other.actor, *GetRequest(),
                            spPartnerFollowPath->GetRequest()->GetStart(), *spPath->GetLastNode(), fPathLength));
                        spPartnerPath->Queue();
                        return;
                    }
                    owner = partnerLock.self.actor;
                    partner = partnerLock.other.actor;
                }
            }

            if (spPartnerPath &&
                spPartnerPath->GetRequest()->start.Location == spPartnerFollowPath->GetRequest()->start.Location &&
                spPartnerPath->CalculatePathLocation(CombatPathUtilities::CalculateFollowDistance(
                    *partner, *owner, fCombatSharedPathPartnerFollowDistance_uValue_str), pathLocation)) {
                NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(&spMeetPartnerPath, CombatPathUtilities::CreatePath(owner, pathLocation,
                    CombatPath_DEFAULT_RADIUS, (movementFlags & 0x7ff8) | (pathFlags & ~0x8000LL) | 0x400000));
                spMeetPartnerPath->GetRequest()->start.SetLocation(*spPath->GetFirstNode());
                spMeetPartnerPath->AddAvoidNode(CombatPathUtilities::CreateActorAvoidNode(
                    *partner, FLT_MAX));
                spMeetPartnerPath->GetRequest()->shared = true;
                spMeetPartnerPath->Queue();
            } else {
                BuildPartnerPath();
            }
        }
        return;
    }

    if (HasSearchCandidates()) {
        // Try candidates in order until a path is queued or the list is exhausted.
        NiPoint3 followPathDestination;
        float distance;
        spPath->ComputeApproxLocationForDistance(0.0f, fCombatSharedPathPartnerFollowDistance_uValue_str, distance, followPathDestination);
        while (PartnerArray.size && !spPartnerPath && !spMeetPartnerPath) {
            AcquirePartnerLock partnerLock(hActor, PartnerArray.size ?
                *static_cast<const ActorHandle*>(PartnerArray.data) : BSUntypedPointerHandle_21_5_hNull);
            bool valid = false;
            if (partnerLock.self.actor && partnerLock.other.actor &&
                partnerLock.self.actor->pCombatController && partnerLock.other.actor->pCombatController) {
                partnerLock.Lock();
                valid = true;
            } else {
                partnerLock.other.Clear();
                partnerLock.self.Clear();
            }

            if (valid && partnerLock.CanFollow(*spPath)) {
                NiPoint3 pathLocation = NiPoint3::ZERO;
                float radius = GetRequest()->radius;
                if (Actor_GetPathingRadius(partnerLock.other.actor) <= radius &&
                    CombatPathUtilities::CheckLocationNearPath(spPath,
                        Pathing::GetSingleton()->MakePathingLocation(partnerLock.other.actor),
                        CombatPathUtilities::CalculateFollowDistance(*partnerLock.other.actor,
                            *partnerLock.self.actor, fCombatSharedPathStartPartnerPathDistance_uValue_str), pathLocation)) {
                    partnerLock.Unlock();
                    void* storage = CombatMovementRequestFollowActor::operator new(
                        sizeof(CombatMovementRequestFollowActor));
                    spMovementRequest = storage ? CombatMovementRequestFollowActor_ctor_CombatBehaviorMovementRequest(storage,
                        ActorHandle(PartnerArray.size ? *static_cast<const ActorHandle*>(PartnerArray.data) : BSUntypedPointerHandle_21_5_hNull),
                        ActorHandle(hActor), fCombatSharedPathPartnerFollowDistance_uValue_str, CombatMovementRequest::Follow) : 0;
                    spMovementRequest->SetFollowMode();

                    SolutionPtr spmeetPath(new BSPathingSolution(*spPath));
                    spmeetPath->TrimPath(pathLocation);
                    spMeetPartnerPath = CombatPathUtilities::CreatePath(
                        partnerLock.self.actor, pathLocation, CombatPath_DEFAULT_RADIUS,
                        ((movementFlags & 0x7ff8) | static_cast<__int64>(pathFlags)) & ~0x8000LL);
                    spMeetPartnerPath->GetRequest()->shared = true;
                    spMeetPartnerPath->SetPath(spmeetPath);
                    BeginPath();
                } else {
                    spPartnerPath = CombatSharedPath::CreatePartnerFollowPath(
                        *partnerLock.self.actor, *partnerLock.other.actor, followPathDestination, fCombatSharedPathPartnerFollowSearchDistanceMult_uValue_str * 0.0f);
                    spPartnerPath->Queue();
                }
            } else {
                ClearCurrentPartner();
            }
        }
    }

    if (!spPartnerPath && !spMeetPartnerPath)
        BeginPath();
}

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// src: PDB 1.10.155 0x140878bf0
// @f4-second-body 0x140878bf0
bool AcquirePartnerLock::Lock()
{
    CombatController* candidate = other.actor->pCombatController;
    BSSpinLock& current = self.actor->pCombatController->lock;
    if (current.owningThread == GetCurrentThreadId()) {
        original = &current;
        partner = &candidate->lock;
        original->Unlock();
        partner->Lock();
    }
    return true;
}
