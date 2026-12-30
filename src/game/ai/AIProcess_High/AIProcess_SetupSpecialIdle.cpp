#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "Actor.h"
#include "AIProcess.h"
#include "BSFixedString.h"
#include "BSTSingletonImplicit.h"
#include <string.h>
#include "shared/BGSDefaultObjectManager.h"
#include "types/BGSAction.h"

enum DEFAULT_OBJECT : int;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
// GetHandle writes a handle to the caller's buffer and returns its address.
extern Handle* TESObjectREFR_GetHandle(TESObjectREFR* self, Handle* out);
class BGSSynchronizedAnimationManager;
// The manager receives the address of the returned handle as its second argument.
extern bool BGSSynchronizedAnimationManager_IsReferenceInSynchronizedScene(const BGSSynchronizedAnimationManager*, const Handle*);

class TESBoundObject : public TESForm
{
};
class TESCondition
{
  public:
    bool IsTrue(TESObjectREFR*, TESObjectREFR*) const;
};
class TESIdleForm : public TESForm
{
  public:
    TESCondition Conditions;
    char idleState[0x50 - 0x21];
    BSFixedString AnimEventName;
};

template <class T> class NiPointer
{
  public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* value)
    {
        if (m_pObject != value)
        {
            T* old = m_pObject;
            if (value)
                value->IncRefCount();
            m_pObject = value;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& rhs)
    {
        if (m_pObject != rhs.m_pObject)
        {
            T* old = m_pObject;
            if (rhs.m_pObject)
                rhs.m_pObject->IncRefCount();
            m_pObject = rhs.m_pObject;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};
typedef NiPointer<TESObjectREFR> RefPointer;
struct HandleEntry
{
    unsigned state;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Both handle lookups write the target through their second argument.
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Handle& aHandle, RefPointer& spSmartPointerOut);
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const Handle& aHandle, RefPointer& spSmartPointerOut)
{
    unsigned value = aHandle.iBits;
    if (value)
    {
        unsigned index = value & 0x1fffff;
        unsigned age = value & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        spSmartPointerOut = static_cast<TESObjectREFR*>(entry.spPointer.m_pObject);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index)
        {
            spSmartPointerOut = nullptr;
        }
    }
    else
    {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != 0;
}
struct HighProcessData
{
  public:
    char idleTimers[0x3e4];
    float fIdleTimer;
    char idleSettings[0x410 - 0x3e8];
    TESIdleForm* pIdleToPlay;
    char fileData[8];
    BSFixedString LoadingDynamicIdleFilename;
    unsigned hIdleTarget;
    char idleState[0x571 - 0x42c];
    bool bPickNewIdle, bSkipVoiceEndIdleStop;
};
struct VATS
{
    char state[0x40];
    unsigned eMode;
};
extern BGSSynchronizedAnimationManager* BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
extern Actor* pPlayer_2;
extern unsigned BSUntypedPointerHandle_21_5_hNull, Main_iSceneIsComplex;
extern float fAIIdleWaitTimeComplexScene_uValue_str, fAIIdleWaitTime_uValue_str;

class ActionInput
{
  public:
    enum ACTIONPRIORITY
    {
        Normal = 2
    };
    struct Data
    {
        union {
            float f;
            unsigned u;
        };
        Data(float value) : f(value) {}
    };

  protected:
    ActionInput(ACTIONPRIORITY, TESObjectREFR*, BGSAction*, TESObjectREFR*, Data);

  public:
    virtual ~ActionInput();
    virtual void* GetSourceContext() const;
    virtual void* GetTargetContext() const;
    virtual void* GetSourceObject() const;
    TESObjectREFR* spRef;
    TESObjectREFR* spTargetRef;
    BGSAction* pAction;
    unsigned ePriority;
    Data ActionData;
};
class ActionOutput
{
  public:
    BSFixedString AnimEvent, TargetAnimEvent;
    unsigned iResult;
    TESIdleForm* pSequence;
    const TESIdleForm* pAnimObjIdle;
    unsigned uiSequenceIndex;
    ActionOutput() : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput
{
  public:
    virtual ~BGSActionData() {}
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();
    unsigned uiFlags;
    BGSActionData(ACTIONPRIORITY priority, Actor* source, BGSAction* action, TESObjectREFR* target, Data data)
        : ActionInput(priority, source, action, target, data), uiFlags(0)
    {
    }
};
class TESActionData : public BGSActionData
{
  public:
    virtual void* GetSourceContext() const;
    virtual void* GetTargetContext() const;
    virtual void* GetSourceObject() const;
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();
    TESActionData(ACTIONPRIORITY priority, Actor* source, BGSAction* action, TESObjectREFR* target, Data data)
        : BGSActionData(priority, source, action, target, data)
    {
    }
};


// These actor queries take the actor as their only argument.
extern bool Actor_IsKnockedOut(Actor const* self); // IsKnockedOut
extern bool Actor_IsKnockedDown(Actor const* self); // IsKnockedDown

namespace BGSAnimationSystemUtils
{
bool RunActionOnActorGetFile(class Actor& arActor, class TESActionData& arActionData,
                             class BSFixedString& arDynamicAnimationFilename,
                             bool abAllowActiveButReleasedRoots);
}
// The actor's first three bases locate the state without a nullable base conversion.
// Slot 36 supplies the unsigned state tested below.
struct ActorStateMethods
{
    void* preceding[36];
    unsigned (*GetSitSleepState)(ActorState*);
};
struct ActorStateDispatch
{
    TESObjectREFR reference;
    MagicTarget magicTarget;
    ActorState state;
};

static inline bool IsAnimationBlocked(const Actor& actor)
{
    unsigned flags;
    memcpy(&flags, actor.m_uFlags, sizeof flags);
    return (flags >> 31) & 1;
}
__forceinline bool CanPlayIdle(AIProcess* process, Actor& actor, TESIdleForm* idle)
{
    if (!process->pHigh || (&actor == pPlayer_2 && BSTSingletonSDMBase_pinstanceS_VATS->eMode == 1))
        return false;
    BGSSynchronizedAnimationManager* manager = BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
    Handle actorHandle;
    if (BGSSynchronizedAnimationManager_IsReferenceInSynchronizedScene(manager, TESObjectREFR_GetHandle(&actor, &actorHandle)))
        return false;
    ActorState& state = reinterpret_cast<ActorStateDispatch&>(actor).state;
    ActorStateMethods* methods = *reinterpret_cast<ActorStateMethods**>(&state);
    switch (methods->GetSitSleepState(&state))
    {
    case 0:
    case 3:
    case 7:
        break;
    default:
        return false;
    }
    return (actor.nLifeState != 6 || idle) && !IsAnimationBlocked(actor) && !Actor_IsKnockedOut(&actor) &&
           !Actor_IsKnockedDown(&actor);
}

// The process arrives first. Its shared layout has no member declaration for this call.
// src: PC_PDB_2019 0x140e35510
bool SetupSpecialIdle(AIProcess* process, Actor& arActor, DEFAULT_OBJECT aeDefaultAction, TESIdleForm* apIdle,
                      bool abTestConditions, TESObjectREFR* apTargetOverride)
{
    bool result = false;
    if (CanPlayIdle(process, arActor, apIdle))
    {
        Handle invalid;
        invalid.iBits = BSUntypedPointerHandle_21_5_hNull;
        RefPointer sptarget;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(invalid, sptarget);
        TESObjectREFR* target = apTargetOverride;
        TESObjectREFR* actionTarget = apTargetOverride;
        if (!apTargetOverride)
        {
            {
                RefPointer resolved;
                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(process->hTarget, resolved);
                sptarget = resolved;
            }
            target = sptarget.m_pObject;
            actionTarget = process->pItemBeingUsed ? process->pItemBeingUsed->IsReference() : target;
        }
        if (apIdle)
        {
            if (abTestConditions && &apIdle->Conditions && !apIdle->Conditions.IsTrue(&arActor, target))
                return false;
        }
        if (apIdle || process->pHigh->bPickNewIdle)
        {
            BGSDefaultObjectManager& defaults = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
            TESActionData actionData(ActionInput::Normal, &arActor, defaults.objects[aeDefaultAction],
                                     actionTarget, 0.0f);
            if (apIdle)
            {
                actionData.AnimEvent = apIdle->AnimEventName;
                actionData.pAnimObjIdle = apIdle;
            }
            const bool played = BGSAnimationSystemUtils::RunActionOnActorGetFile(
                arActor, actionData, process->pHigh->LoadingDynamicIdleFilename, false);
            if (played && (actionData.pSequence || actionData.pAnimObjIdle))
            {
                HighProcessData* high = process->pHigh;
                if (apIdle)
                    process->pHigh->bSkipVoiceEndIdleStop = true;
                else
                    high->bSkipVoiceEndIdleStop = false;
                process->pHigh->bPickNewIdle = false;
                float timer = Main_iSceneIsComplex ? fAIIdleWaitTimeComplexScene_uValue_str : fAIIdleWaitTime_uValue_str;
                if (process->pHigh)
                    process->pHigh->fIdleTimer = timer;
                process->pHigh->pIdleToPlay = 0;
                process->pHigh->hIdleTarget = BSUntypedPointerHandle_21_5_hNull;
            }
            else
            {
                process->pHigh->bPickNewIdle = true;
            }
            result = played;
        }
    }
    return result;
}
