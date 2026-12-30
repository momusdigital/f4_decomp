// Functions of game/ai/ActorStateManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "MagicTarget.h"
#include "Setting.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BSTSingletonImplicit.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140e246e0  game/ai/ActorStateManager.cpp:428
// ActorStateManager::SetStatesAfterAction: after an action runs, puts the actor into the state the action's
// outcome calls for. An idle that has a replay delay is queued for replay; a melee attack event (or the kill
// event, with a kill move on the target) starts the matching attack state, the bow and firearm events advance
// their attack states, and the jump and jetpack actions sync the jump animation state. Blocking is wanted
// while a shield is raised, unless the player holds a bow draw and is out of action points; sprinting
// follows the sprint start and stop actions.
// src: PC_PDB_2019 0x140e246e0 (function name, parameters and locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumerator names, layouts and virtual
// slots of the stand-in types; untouched ranges are gaps named by their offset)

class Actor;
class ActorValueInfo;
class BGSAttackData;
class TESIdleForm;
class TESObjectARMO;
class TESObjectWEAP;
// (TESObjectARMO is defined on TESForm below, before its first use.)
class TBO_InstanceData;

// src: PDB 1.10.155 (enumeration, the enumerator used)
enum ENUM_FORM_ID
{
    ACHR_ID = 0x41
};

// src: PDB 1.10.155 (enumeration, the enumerators used)
enum ATTACK_STATE_ENUM : int
{
    ATTACK_STATE_NONE = 0,
    ATTACK_STATE_DRAW = 1,
    ATTACK_STATE_BOW_DRAW = 8,
    ATTACK_STATE_BOW_DRAWN = 10,
    ATTACK_STATE_BOW_RELEASING = 11,
    ATTACK_STATE_FIRE = 15,
    ATTACK_STATE_FIRED = 0x11
};

// src: PDB 1.10.155 (enumeration, the enumerators used)
enum DEFAULT_OBJECT
{
    DO_ACTION_LEFTATTACK = 0x21,
    DO_ACTION_LEFTRELEASE = 0x23,
    DO_ACTION_JUMP = 0x2c,
    DO_ACTION_SPRINT_START = 0x36,
    DO_ACTION_SPRINT_STOP = 0x37,
    DO_ACTION_FIRESINGLE = 0x71,
    DO_ACTION_FIRECHARGEHOLD = 0x73,
    DO_ACTION_THROW = 0x76
};

// src: PDB 1.10.155 (enumeration, the enumerator used)
enum WEAPON_TYPE : int
{
    WEAPON_BOW = 7
};

// src: PDB 1.10.155 (enumeration, the enumerator used)
enum MEM_CONTEXT
{
    MC_GAME_ACTOR = 0x65
};

// src: PDB 1.10.155 (member, the constructor with its parameters, Enter and Leave with their parameters):
// the thread memory context is set for the scope and the old one put back at its end; the other
// constructor arguments do not change the code. The thread-local word is the shared header's placeholder
// for the PDB's etMemContextS.
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (members, the constructors, the destructor, the assignments, the conversion, the
// dereference, Acquire and Release with their parameters)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(TObject* apObject) : m_pObject(apObject) { Acquire(apObject); }
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pPrevious = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pPrevious);
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (m_pObject != arPtr.m_pObject)
        {
            TObject* pPrevious = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            Release(pPrevious);
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject& operator*() const { return *m_pObject; }
    TObject* getPtr() const { return m_pObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

// src: PC_PDB_2019 0x140e256f0 (Add); src: PDB 1.10.155 (class template, its bases, Add and its parameter)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    unsigned int Add(const T& aValue);
};

// src: PDB 1.10.155 (class template; the allocator's buffer holds the array's first items)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint8_t unknown000[BufferBytes + 0x8];
};

// src: PDB 1.10.155 (class template, base, the default constructor)
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

// src: PDB 1.10.155 (struct, members)
struct IDLE_REPLAY_DELAY
{
    const TESIdleForm* pIdleForm;   // 0x0
    float fDelay;                   // 0x8
};

// src: PDB 1.10.155 (struct, members)
struct IDLE_DATA
{
    unsigned char cLoopMin;     // 0x0
    unsigned char cLoopMax;     // 0x1
    unsigned char cFlags;       // 0x2
    uint8_t unknown003;         // 0x3
    unsigned short sReplayDelay; // 0x4
};

// src: PDB 1.10.155 (class BGSEquipIndex, member, the constructor and its parameter)
class BGSEquipIndex
{
public:
    BGSEquipIndex(unsigned int auiIndex) : uiIndex(auiIndex) {}

    unsigned int uiIndex;   // 0x0
};

// src: PDB 1.10.155 (the virtual destructor in slot 0, member cFormType, IsActor in both overloads; the
// size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

    Actor* IsActor();
    const Actor* IsActor() const;

private:
    uint8_t unknown008[0x12];
    unsigned char cFormType;    // 0x1a
    uint8_t unknown01b[0x5];
};

// src: PDB 1.10.155 (base, GetReplayDelay; the size, 0x70, the rest a gap named by its offset)
class TESIdleForm : public TESForm
{
public:
    unsigned short GetReplayDelay() const { return data.sReplayDelay; }

private:
    uint8_t unknown020[0x8];
    IDLE_DATA data;     // 0x28
    uint8_t unknown02e[0x70 - 0x2e];
};

// src: PDB 1.10.155 (base, members IncRef and DecRef; the size, 0x4): a private copy of the shared
// header's class, whose DecRef is out of line in the header, so the smart pointer below releases in line
// as the game does.
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (the virtual destructor in slot 0; the size, 0x10)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// src: PDB 1.10.155 (struct template, Acquire and Release with their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr)
        {
            unsigned int uiCount = apPtr->DecRef();
            if (uiCount == 0)
                delete apPtr;
        }
    }
};

// src: PDB 1.10.155 (class template; members, the constructors and the destructor)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (class, members, QObject; the size, 0x10)
class BGSObjectInstance
{
public:
    TESForm* QObject() const { return pObject; }

    TESForm* pObject;   // 0x0
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;   // 0x8
};

// src: PDB 1.10.155 (class, base TESForm; the size, 0x68, the rest a gap named by its offset)
class TESBoundObject : public TESForm
{
private:
    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (class, base TESBoundObject)
class TESObjectARMO : public TESBoundObject
{
};

// src: PDB 1.10.155 (class template, base, QObject; the size, 0x10)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    T* QObject() const { return static_cast<T*>(pObject); }
};

// src: PDB 1.10.155 (class, base, QWeaponType; the size, 0x300, the rest gaps named by their offsets)
class TESObjectWEAP : public TESForm
{
public:
    WEAPON_TYPE QWeaponType() const { return static_cast<WEAPON_TYPE>(WeaponData_eType); }

private:
    uint8_t unknown020[0x2cf - 0x20];
    signed char WeaponData_eType;     // 0x2cf
    uint8_t unknown2d0[0x300 - 0x2d0];
};

class AIProcess;

// src: PDB 1.10.155 (class template, the virtual destructor in slot 0; the size, 0x8)
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}


// src: PDB 1.10.155 (the virtual destructor in slot 0, SetGraphVariable with its parameters; the size,
// 0x8)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();

    // IAnimationGraphManagerHolder::SetGraphVariable (src: PDB 1.10.155): the shared map has no name at
    // this address, so it is called through its placeholder.
    bool SetGraphVariable(const BSFixedString& arVariable, int aiValue);
};

// src: PDB 1.10.155 (class, the virtual destructor in slot 0, GetActorValue with its parameter in slot 1,
// GetPermanentActorValue in slot 2 and GetBaseActorValue in slot 3; the size, 0x8)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo) const;
};

namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}

// src: PDB 1.10.155 (class template; the size, 0x58, a gap named by its offset)
template <class T>
class BSTEventSource
{
public:
    uint8_t unknown000[0x58];
};

// src: PDB 1.10.155 (class, base; the size, 0x10)
class BSHandleRefObject : public NiRefObject
{
};

class TESObjectCELL;

// src: PDB 1.10.155 (class, bases, member pParentCell; the size, 0x110, the rest a gap named by its
// offset)
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
private:
    TESObjectCELL* pParentCell;     // 0xb8
    uint8_t unknown0c0[0x110 - 0xc0];
};


// src: PDB 1.10.155 (class, the virtual destructor in slot 0, the state bitfields, SetWantBlocking with
// its parameter; the size, 0x10)
class ActorState
{
public:
    virtual ~ActorState();

    bool SetWantBlocking(bool abTF)
    {
        bWantBlocking = abTF;
        return true;
    }

private:
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
    unsigned int unknown0d : 10;
};

// src: PDB 1.10.155 (base NiRefObject; the size, 0x60)
class BGSAttackData : public NiRefObject
{
};

// src: PDB 1.10.155 (class, base TESForm; the size, 0x30, member uiIndex)
class BGSAction : public TESForm
{
public:
    uint8_t unknown020[0x8];
    unsigned int uiIndex;   // 0x28
};

// src: PDB 1.10.155 (class, FindAttackData with its parameters; the process data is a gap here)
class AIProcess
{
public:
    bool FindAttackData(Actor* apActor, const BSFixedString& arAttackEvent, NiPointer<BGSAttackData>& arspAttackData);
};

// src: PDB 1.10.155 (class, base, members pABSORB_CHANCE and pACTION_POINTS; the size, 0x478, the rest a
// gap named by its offset): a private copy of the shared header's class; only the field read here is
// written, the rest is one gap to the PDB's size.
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    ActorValueInfo* pABSORB_CHANCE;     // 0x0
    ActorValueInfo* pACTION_POINTS;     // 0x8
    uint8_t unknown010[0x478 - 0x10];
};

// src: PDB 1.10.155 (class, bases, member pCurrentProcess, and the methods called here with their
// parameters; the size, 0x490, the rest gaps named by their offsets)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    BSTSmallArray<IDLE_REPLAY_DELAY, 1>* GetReplayDelayArray();
    void StartMeleeAttack(BGSEquipIndex aEquipIndex, const NiPointer<BGSAttackData>& arspAttackData);
    void SetAttackState(BGSEquipIndex aEquipIndex, ATTACK_STATE_ENUM aeAttackState);
    ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex aEquipIndex) const;
    void StartKillMove(Actor* apAttacker);
    BGSObjectInstanceT<TESObjectARMO> GetCurrentShield() const;
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
    bool SetWantSprinting(bool abTF);
    float GetActionPoints() const { ActorValueInfo* pAP = ActorValue::QInstance().pACTION_POINTS; return GetActorValue(*pAP); }   // Q14: helper sequencing QInstance() before GetActorValue, kept for the bytes (the PDB lists ActorValueOwner::GetActorValue)

    uint8_t unknown138[0x300 - 0x138];
    AIProcess* pCurrentProcess;     // 0x300
    uint8_t unknown308[0x490 - 0x308];
};

// IsActor in both overloads: the actor when the form type is the actor's.
// src: PC_PDB_2019 0x140024320, 0x1400439a0
inline Actor* TESForm::IsActor() { return cFormType == ACHR_ID ? static_cast<Actor*>(this) : 0; }
// src: PC_PDB_2019 0x1400439a0
inline const Actor* TESForm::IsActor() const { return cFormType == ACHR_ID ? static_cast<const Actor*>(this) : 0; }

// src: PDB 1.10.155 (class, bases, QDefaultObject with its parameter, members pObjectArray and
// pObjectInitArray; the size, 0xe00)
class BGSDefaultObjectManager : public TESForm, public BSTSingletonImplicit<BGSDefaultObjectManager>
{
public:
    TESForm* QDefaultObject(DEFAULT_OBJECT aeObject) { return pObjectArray[aeObject]; }

    TESForm* pObjectArray[394];     // 0x20
    bool pObjectInitArray[394];     // 0xc70
    uint8_t unknown0dfa[0xe00 - 0xdfa];
};

// src: PDB 1.10.155 (class, base, members, the nested enumeration and structure)
// A global with no name in the shared map, read at its use through its placeholder (fsBowAttackStart,
// src: PDB 1.10.155).
extern BSFixedString fsBowAttackStart;
// A global with no name in the shared map, read at its use through its placeholder
// (fspa_KillingBlow, src: PDB 1.10.155).
extern BSFixedString fspa_KillingBlow;
// A global with no name in the shared map, read at its use through its placeholder (fsAttackRelease,
// src: PDB 1.10.155).
extern BSFixedString fsAttackRelease;
// A global with no name in the shared map, read at its use through its placeholder (fsblockStart,
// src: PDB 1.10.155).
extern BSFixedString fsblockStart;
// A global with no name in the shared map, read at its use through its placeholder (fsblockStop,
// src: PDB 1.10.155).
extern BSFixedString fsblockStop;
// A global with no name in the shared map, read at its use through its placeholder
// (FixedStrings::strSyncJumpState, src: PDB 1.10.155).
extern BSFixedString FixedStrings_strSyncJumpState;
// A global with no name in the shared map, read at its use through its placeholder
// (TESObjectREFR::pPlayerRefr, src: PDB 1.10.155).
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;

namespace JetpackUtils
{
    // JetpackUtils::GetActionJetpack (src: PDB 1.10.155): the shared map has no name at this address, so
    // it is called through its placeholder.
    BGSAction* GetActionJetpack();
}

// src: PDB 1.10.155 (class, bases of BGSActionData below, members; the size, 0x28)
class ActionInput
{
public:
    // src: PDB 1.10.155 (enumeration)
    enum ACTIONPRIORITY
    {
        AP_IMPERATIVE = 0,
        AP_QUEUE = 1,
        AP_TRY = 2
    };

    // src: PDB 1.10.155 (struct, member uiData; the float and int views at the same offset are not used
    // here)
    struct Data
    {
        unsigned int uiData;
    };

    virtual ~ActionInput();

    NiPointer<TESObjectREFR> spRef;             // 0x8
    NiPointer<TESObjectREFR> spTargetRef;       // 0x10
    BGSAction* QAction() const { return pAction; }
    BGSAction* pAction;                         // 0x18
    ACTIONPRIORITY ePriority;                   // 0x20
    Data ActionData;                            // 0x24
};

// src: PDB 1.10.155 (class, members; the size, 0x30)
class ActionOutput
{
public:
    BSFixedString AnimEvent;            // 0x0
    BSFixedString TargetAnimEvent;      // 0x8
    int iResult;                        // 0x10
    TESIdleForm* pSequence;             // 0x18
    const TESIdleForm* pAnimObjIdle;    // 0x20
    unsigned int uiSequenceIndex;       // 0x28
};

// src: PDB 1.10.155 (class, bases, member uiFlags; the size, 0x60)
class BGSActionData : public ActionInput, public ActionOutput
{
public:
    unsigned int uiFlags;   // 0x58
};

namespace ActorStateManager
{

// src: PC_PDB_2019 0x140e246e0
void SetStatesAfterAction(BGSActionData& arData, bool abAnimGraphStarted)
{
    AutoMemContext memContext(MC_GAME_ACTOR, false, __FILE__, __LINE__);

    IDLE_REPLAY_DELAY delay;

    Actor* pActor = arData.spRef ? arData.spRef->IsActor() : 0;   // Q14: the actor the action acts on, kept for the bytes (the PDB lists no such local)
    if (!pActor)
        return;

    if (abAnimGraphStarted)
    {
        const TESIdleForm* pIdle = arData.pAnimObjIdle;   // Q14: the idle being replayed, kept for the bytes (the PDB lists no such local)
        if (pIdle)
        {
            float fDelay = static_cast<float>(pIdle->GetReplayDelay());   // Q14: the idle's replay delay as a float, kept for the bytes (the PDB lists no such local)
            if (fDelay > 0.0f)
            {
                delay.pIdleForm = pIdle;
                delay.fDelay = fDelay;
                pActor->GetReplayDelayArray()->Add(delay);
            }
        }

        if (arData.iResult >= 0)
        {
            BGSEquipIndex equipIndex(arData.ActionData.uiData);   // Q14: the equip index carried through the attack-state calls, kept for the bytes (the PDB lists no such local)
            NiPointer<BGSAttackData> spattackData;

            if (pActor->pCurrentProcess->FindAttackData(pActor, arData.AnimEvent, spattackData))
            {
                pActor->StartMeleeAttack(equipIndex, spattackData);
            }
            else if (_strnicmp(arData.AnimEvent.QString(), "pa_Kill", 7) == 0)
            {
                pActor->SetAttackState(equipIndex, ATTACK_STATE_DRAW);

                Actor* pTarget = arData.spTargetRef ? arData.spTargetRef->IsActor() : 0;   // Q14: the kill-move target as an actor, kept for the bytes (the PDB lists no such local)
                if (pTarget)
                {
                    pActor->StartKillMove(0);
                    pTarget->StartKillMove(pActor);
                }
            }
            else if (arData.AnimEvent.pData == fsBowAttackStart.pData)
            {
                pActor->SetAttackState(equipIndex, ATTACK_STATE_BOW_DRAW);
            }
            else if (arData.AnimEvent.pData == fspa_KillingBlow.pData)
            {
                pActor->SetAttackState(equipIndex, ATTACK_STATE_DRAW);
            }
            else if (arData.AnimEvent.pData == fsAttackRelease.pData)
            {
                ATTACK_STATE_ENUM attackState = pActor->GetAttackState(equipIndex);   // Q14: the current attack state, kept for the bytes (the PDB lists no such local)
                if (attackState == ATTACK_STATE_BOW_DRAWN)
                    pActor->SetAttackState(equipIndex, static_cast<ATTACK_STATE_ENUM>(attackState + 1));
            }
            else if (arData.QAction() == BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().QDefaultObject(DO_ACTION_FIRESINGLE) ||
                     arData.QAction() == BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().QDefaultObject(DO_ACTION_THROW) ||
                     arData.QAction() == BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().QDefaultObject(DO_ACTION_FIRECHARGEHOLD))
            {
                ATTACK_STATE_ENUM attackState = pActor->GetAttackState(equipIndex);   // Q14: the current attack state, kept for the bytes (the PDB lists no such local)
                if (attackState == ATTACK_STATE_FIRED)
                    pActor->SetAttackState(equipIndex, static_cast<ATTACK_STATE_ENUM>(attackState - 2));
            }
            else if (arData.QAction() == BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().QDefaultObject(DO_ACTION_JUMP))
            {
                pActor->SetGraphVariable(FixedStrings_strSyncJumpState, 1);
            }
            else if (arData.QAction() == JetpackUtils::GetActionJetpack())
            {
                pActor->SetGraphVariable(FixedStrings_strSyncJumpState, 3);
            }
        }
    }

    if (arData.QAction() == BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().QDefaultObject(DO_ACTION_LEFTATTACK) &&
            arData.AnimEvent.pData == fsblockStart.pData && pActor->GetCurrentShield().QObject())
    {
        BGSEquipIndex equipIndex(arData.ActionData.uiData);   // Q14: the equip index carried through the weapon calls, kept for the bytes (the PDB lists no such local)
        TESObjectWEAP* pWeapon = pActor->GetCurrentWeapon(equipIndex).QObject();   // Q14: the weapon in hand for the blocking test, kept for the bytes (the PDB lists no such local)
        ATTACK_STATE_ENUM attackState = pActor->GetAttackState(equipIndex);

        if (!(pActor == TESObjectREFR_pPlayerRefr && pWeapon && pWeapon->QWeaponType() == WEAPON_BOW &&
                attackState != ATTACK_STATE_NONE &&
                pActor->GetActionPoints() <= 0.0f))
            pActor->SetWantBlocking(true);
    }
    else if (arData.QAction() == BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().QDefaultObject(DO_ACTION_LEFTRELEASE) &&
             arData.AnimEvent.pData == fsblockStop.pData)
    {
        pActor->SetWantBlocking(false);
    }
    else if (arData.QAction() == BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().QDefaultObject(DO_ACTION_SPRINT_START) &&
             arData.iResult != -1)
    {
        pActor->SetWantSprinting(true);
    }
    else if (arData.QAction() == BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().QDefaultObject(DO_ACTION_SPRINT_STOP))
    {
        pActor->SetWantSprinting(false);
    }
}

}
