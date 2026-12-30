// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include "Setting.h"
#include <type_traits>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include "Actor.h"
#include "BSFixedString.h"
#include "BSPathingLocation.h"
#include "NiPoint3A.h"
#include "BSTSingletonImplicit.h"
#include "types/BGSAction.h"
#include "types/TESConditionItem.h"

// @f4 0x140dacfa0  game/ai/Actor.cpp:30494
class TESIdleForm;

// src: reasoned name for the flight state set after a failed hover action.
enum FLY_STATE { kFlyStateHovering = 3 };

extern "C" void BSFixedString_ctor(BSFixedString*);
extern "C" void BSFixedString_dtor(BSFixedString*);
extern "C" BSFixedString& BSFixedString_operator_assign(BSFixedString*, const BSFixedString&);
extern "C" unsigned int PathingRequestFlyHover_GetClassType();
extern const float real_7f7fffff;

// src: PC_PDB_2019 0x14016a990, with the layout from Actor::StopHover.
class ActionInput {
public:
    enum ACTIONPRIORITY { kNormal = 0 };

    struct Data {
        Data() : value(0.0f) {}

        union {
            float value;
            unsigned int equipIndex;
        };
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY, TESObjectREFR*, BGSAction*, TESObjectREFR*, Data);

private:
    TESObjectREFR* subject;
    TESObjectREFR* target;
    BGSAction* action;
    ACTIONPRIORITY priority;
    Data data;
};

// src: Actor::StopHover.
class ActionOutput {
public:
    ActionOutput()
    {
        BSFixedString_ctor(&animEvent);
        BSFixedString_ctor(&targetAnimEvent);
        sequenceType = kNoSequence;
        idleSequence = nullptr;
        selectedIdle = nullptr;
        sequenceIndex = 0;
    }

    ~ActionOutput()
    {
        BSFixedString_dtor(&targetAnimEvent);
        BSFixedString_dtor(&animEvent);
    }

    BSFixedString animEvent;
    BSFixedString targetAnimEvent;
    enum SequenceType { kNoSequence } sequenceType;
    TESIdleForm* idleSequence;
    TESIdleForm* selectedIdle;
    unsigned int sequenceIndex;
};

// src: Actor::StopHover.
class BGSActionData : public ActionInput, public ActionOutput {
public:
    virtual ~BGSActionData() {}

protected:
    BGSActionData(ACTIONPRIORITY priority, TESObjectREFR* subject, BGSAction* action,
                  TESObjectREFR* target, Data data)
        : ActionInput(priority, subject, action, target, data), flags(0) {}

private:
    unsigned int flags;
};

// src: Actor::StopHover.
class TESActionData : public BGSActionData {
public:
    virtual ~TESActionData() {}

    TESActionData(TESObjectREFR* subject, BGSAction* action, TESObjectREFR* target, Data data)
        : BGSActionData(kNormal, subject, action, target, data) {}
};

static_assert(sizeof(TESActionData) == 0x60, "TESActionData layout");

class BGSDefaultObjectManager;


// src: Actor::StopHover, with the start-hover action index inferred from its slot.
enum DEFAULT_OBJECT { kActionStartHover = 0x4f, kTotalDefaultObjects = 0x18a };

class BGSDefaultObjectManager : public TESForm, public BSTSingletonImplicit<BGSDefaultObjectManager> {
public:
    TESForm* objects[kTotalDefaultObjects];
};

// src: Actor::StopHover, which uses the same event-name member.
class TESIdleForm : public TESForm {
private:
    // src: Reasoned prefix from the idle condition, child, and event members.
    TESConditionItem* conditions;
    uint32_t idleFlags;
    TESIdleForm** children;
    TESIdleForm* parent;
    TESIdleForm* previous;
    BSFixedString animationFile;

public:
    BSFixedString eventName;
};

// src: PC_PDB_2019 0x142503660. The location follows the goal's facing data.
class BSPathingGoal {
public:
    float GetZAngle(const NiPoint3&, float) const;

private:
    std::aligned_storage<0x10, 8>::type faceTarget;

public:
    BSPathingLocation destination;
};

// src: Actor::StopHover for the request hierarchy and intrusive reference count.
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;

    mutable long refCount;

private:
    BSPathingLocation start;
    float startAngle;

public:
    BSPathingGoal goal;

private:
    // The flight request follows the base request's search parameters.
    std::aligned_storage<0xb8, 8>::type pathSearchData;
};

// src: RTTI.
class PathingRequest : public BSPathingRequest {};

// src: RTTI, with the flight request fields from Actor::StopHover.
class PathingRequestFly : public PathingRequest {
private:
    unsigned int conditionSubjectHandle;
    unsigned int flightFlags;
};

// src: Actor::StopHover for the adjacent idle field. The start idle and hover
// position are named for their use in preparing the hover action.
class PathingRequestFlyHover : public PathingRequestFly {
public:
    TESIdleForm* hoverIdle;

private:
    NiPoint3A hoverOrientation;

public:
    NiPoint3 hoverPosition;
};

static_assert(sizeof(BSPathingRequest) == 0x140, "BSPathingRequest layout");

// src: Actor::StopHover, with the policy template from the request signature.
template <>
class BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> {
public:
    BSTSmartPointer() : pPtr(nullptr) {}

    ~BSTSmartPointer() { Release(pPtr); }

    BSPathingRequest* get() const { return pPtr; }
    BSPathingRequest* operator->() const { return pPtr; }

private:
    static void Release(BSPathingRequest* request)
    {
        if (request && _InterlockedDecrement(&request->refCount) == 0)
            delete request;
    }

    BSPathingRequest* pPtr;
};

// src: PC_PDB_2019 0x140f21130.
class ActorMover {
public:
    bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>&) const;
};

// src: PC_PDB_2019 0x140e20fb0.
class ActorMediator {
public:
    bool DoAction(BGSActionData&);
};

// src: PC_PDB_2019, ActorMediator::pinstanceS.
extern ActorMediator* BSTSingletonSDMBase_pinstanceS_ActorMediator;

extern "C" ActorMover* Actor_GetCurrentActorMover(const Actor*);
extern "C" bool Actor_SetFlyState(Actor*, FLY_STATE);
extern "C" void Actor_SetupGraphTweener(Actor*, const NiPoint3&, const NiPoint3&);

// src: PC_PDB_2019 0x140dacfa0, Actor::StartHover.
extern "C" void Actor_StartHover(Actor* actor)
{
    const BGSDefaultObjectManager& defaults = BGSDefaultObjectManager::QInstance();
    BGSAction* action = reinterpret_cast<BGSAction*>(defaults.objects[kActionStartHover]);
    TESObjectREFR* subject = actor;
    TESActionData actionData(subject, action, nullptr, ActionInput::Data());

    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> sprequest;
    Actor_GetCurrentActorMover(actor)->GetCurrentRequest(sprequest);
    if (sprequest.get() && sprequest->GetType() == PathingRequestFlyHover_GetClassType()) {
        PathingRequestFlyHover* hover = static_cast<PathingRequestFlyHover*>(sprequest.get());
        if (const TESIdleForm* idle = hover->hoverIdle)
            BSFixedString_operator_assign(&actionData.animEvent, idle->eventName);

        const BSPathingGoal& goal = sprequest->goal;
        const NiPoint3 targetRotation = {
            0.0f, 0.0f, goal.GetZAngle(goal.destination.Location, real_7f7fffff)
        };
        Actor_SetupGraphTweener(actor, hover->hoverPosition, targetRotation);
    }

    if (!BSTSingletonSDMBase_pinstanceS_ActorMediator->DoAction(actionData))
        Actor_SetFlyState(actor, kFlyStateHovering);
}
