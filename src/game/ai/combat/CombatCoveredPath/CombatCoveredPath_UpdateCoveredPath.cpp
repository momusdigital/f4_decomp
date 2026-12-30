#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "Actor.h"
#include "NiPointer.h"
#include "AITimer.h"
#include "shared/CombatPtr.h"
#include "shared/CombatRange.h"
#include "types/CombatSuppressiveFireRequest.h"
#include "types/CombatController.h"
#include "shared/CombatPathController.h"

class CombatCoverSearchResult;

class CombatCoverLocation {
public:
    char coverGeometry[0xac];
    unsigned Flags;
    bool Test(unsigned bit) const { return ((Flags >> bit) & 1) != 0; }
};

class CombatSuppressiveFireBehavior : public NiRefObject {
public:
    NiPoint3 TargetLocation;
    bool CheckReady() const;
};

class CombatAimController : public NiRefObject {
public:
    char aimState[0x24];
    unsigned Flags;
    char aimParameters[8];
};
// The constructor takes allocated storage and returns the initialized controller.
extern CombatAimController* CombatAimController_ctor_NiPoint3(CombatAimController*, CombatController*, unsigned, const NiPoint3&);
extern void* operator_new(size_t);
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > ActorHandle;
struct HandleEntry {
    unsigned iHandleEntryBits;
    BSHandleRefObject* pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x140023740
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle& aHandle, NiPointer<Actor>& spSmartPointerOut) {
    const unsigned iBits = aHandle.iBits;
    if (iBits) {
        const unsigned iIndex = iBits & 0x1fffff;
        const unsigned iAge = iBits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<Actor*>(entry.pObject);
        if (!(entry.iHandleEntryBits & 0x4000000) ||
            (entry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

class ResolvedActor {
public:
    NiPointer<Actor> owner;
    Actor* actor;
    explicit ResolvedActor(ActorHandle handle) {
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, owner);
        actor = owner;
    }
};

class CombatPath : public NiRefObject {
public:
    virtual unsigned GetObjectType() const;
    virtual void SaveGame(class BGSSaveGameBuffer*) const;
    virtual void LoadGame(class BGSLoadGameBuffer*);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void PathSlot8();
    virtual bool GetPathDestination(class BSPathingLocation&) const;
    virtual bool GetPathDistance(float&) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float, NiPoint3&) const;
    virtual void PathSlot13();
    virtual void PathSlot14();
    virtual void SetAccelerationDecelerationMult(float,float);
    virtual void PathSlot16();
    virtual class BSPathingRequest* GetPathingRequest() const;
    virtual BSPathingRequest* GetRequest() const;
    virtual void PathSlot19();
    virtual void PathSlot20();
    virtual void PathSlot21();
    virtual void UpdateActivePath();
    enum STATE { ActiveFirst = 1, ActiveLast = 4, Arrived, Failed, Queued = 8 };
    ActorHandle hActor;
    STATE eState, eLastState;
    int eSpeed;
    AITimer RetryTimer, WaitTimer;
    CombatPathController* spPathController;
    unsigned Flags;
    STATE GetState() const { return eState; }
    bool IsActive() const { return eState >= ActiveFirst && eState <= ActiveLast; }
    void SetState(STATE);
    void UpdatePathControllers();
};
extern float AITimer_fTimer;
static inline void StartTimer(AITimer& timer, float duration) {
    timer.fStartTime = AITimer_fTimer;
    timer.fTargetTime = duration;
}

class CombatCoveredPath : public CombatPath {
public:
    unsigned eInternalState;
    NiPointer<CombatPath> spCoveredPath;
    NiPointer<CombatCoverLocation> spCoverLocation;
    CombatCoverSearchResult* spCoverSearchResult;
    NiPointer<CombatAimController> spAimController;
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;
    AITimer CoverTimer;
    void ProcessEvent(CombatSuppressiveFireRequest&);
protected:
    bool RequestSuppressiveFire(NiPointer<CombatSuppressiveFireBehavior>&) const;
    bool ShouldPeek(Actor*) const;
    NiPoint3 CalculateAimLocation(const NiPoint3&) const;
    void BeginPath();
    void Repath();
    void UpdateCoveredPath();
};

// The delegate passes its embedded pointer as the constructor destination.
extern CombatPtr* CombatPtr_ctor(CombatPtr*, CombatCoveredPath*);
class CombatDelegateBase {
public:
    CombatPtr Ptr;
    void (*pFunction)(const CombatPtr&, CombatSuppressiveFireRequest&);
};
namespace CombatDelegateUtilities {
template<class T, class R, class A> class CombatDelegateFactory1 {
public:
    template<R (T::*Fn)(A)> static R EvaluateFunction(const CombatPtr&, A);
};
}
// Registration uses the controller directly as its event source.
extern void CombatEventSource_Register(CombatController*, unsigned, const CombatDelegateBase&);
extern bool CombatCoverActorUtilities_CheckCoverLocation(const Actor*, const CombatCoverLocation*, const CombatRange&);
extern unsigned CombatEventT_CombatSuppressiveFireRequest_uiEventID;
extern const float fCombatCoveredPathPeekWaitTime_uValue_str, fCombatCoveredPathWaitTime_uValue_str, fCombatCoveredPathCheckCoverLocationTime_uValue_str, fCombatCoveredPathCheckCoverLocationMinRange_uValue_str, real_7f7fffff;

// The height query returns a float through movement slot 16 after both bases.
struct ActorMovementView {
    TESObjectREFR reference;
    MagicTarget magic;
    struct MovementMethods {
        void* beforeEyeHeight[16];
        float (*GetEyeHeight)(const IMovementState*);
    };
    const MovementMethods* methods;
    float GetEyeHeight() const {
        return methods->GetEyeHeight(reinterpret_cast<const IMovementState*>(&methods));
    }
};

static inline CombatController* GetCombatController(const Actor* actor) {
    return actor->pCombatController;
}

// src: SYMBOL_MAP 0x1408ac010
void CombatCoveredPath::UpdateCoveredPath() {
    spCoveredPath->Update();
    if (spCoveredPath->GetState() == Queued && eState != Queued) {
        if (!RequestSuppressiveFire(spSuppressiveFireBehavior) || spSuppressiveFireBehavior->CheckReady())
            BeginPath();
    } else if (spCoveredPath->GetState() == Failed) {
        if (!RequestSuppressiveFire(spSuppressiveFireBehavior) || spSuppressiveFireBehavior->CheckReady()) {
            spCoveredPath = 0;
            BeginPath();
        }
    } else if (spCoveredPath->GetState() == Arrived) {
        ResolvedActor spactor(hActor);
        Actor* actor = spactor.actor;
        float delay;
        if (ShouldPeek(actor)) {
            NiPoint3 aim = spSuppressiveFireBehavior
                ? spSuppressiveFireBehavior->TargetLocation
                : CalculateAimLocation(actor->data.Location);
            CombatAimController* controller;
            void* storage = operator_new(sizeof(CombatAimController));
            if (storage) {
                controller = CombatAimController_ctor_NiPoint3(static_cast<CombatAimController*>(storage),
                    GetCombatController(spactor.owner), 2,
                    NiPoint3(aim.x, aim.y, aim.z + reinterpret_cast<const ActorMovementView*>(actor)->GetEyeHeight()));
            } else {
                controller = 0;
            }
            spAimController = controller;
            spAimController->Flags |= 0x4000;
            delay = spCoverLocation->Test(10) ? 0.0f : fCombatCoveredPathPeekWaitTime_uValue_str;
        } else {
            delay = fCombatCoveredPathWaitTime_uValue_str;
        }
        StartTimer(CoverTimer, delay);
        Flags |= 0x2000;
        spCoveredPath = 0;
        spSuppressiveFireBehavior = 0;
        SetState(eState);
        eInternalState = 0;
        if (GetCombatController(spactor.owner)) {
            CombatDelegateBase delegate;
            CombatPtr_ctor(&delegate.Ptr, this);
            typedef CombatDelegateUtilities::CombatDelegateFactory1<CombatCoveredPath, void,
                CombatSuppressiveFireRequest&> Factory;
            delegate.pFunction = &Factory::EvaluateFunction<&CombatCoveredPath::ProcessEvent>;
            CombatEventSource_Register(GetCombatController(spactor.owner), CombatEventT_CombatSuppressiveFireRequest_uiEventID, delegate);
        }
    } else if (spCoveredPath->IsActive() && AITimer_fTimer - CoverTimer.fStartTime >= CoverTimer.fTargetTime) {
        StartTimer(CoverTimer, fCombatCoveredPathCheckCoverLocationTime_uValue_str);
        ResolvedActor spactor(hActor);
        Actor* actor = spactor.actor;
        if (actor && spCoverLocation) {
            CombatRange range = { fCombatCoveredPathCheckCoverLocationMinRange_uValue_str, real_7f7fffff };
            if (!CombatCoverActorUtilities_CheckCoverLocation(actor, spCoverLocation, range)) {
                spCoveredPath = 0;
                Repath();
            }
        }
    }
    if (IsActive()) {
        if (eInternalState == 2) UpdateActivePath();
        UpdatePathControllers();
    }
}
