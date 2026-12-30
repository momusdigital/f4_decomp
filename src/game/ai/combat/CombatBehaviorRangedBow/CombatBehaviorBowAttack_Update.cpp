#include "f4_common.h"
#include <float.h>
#include "AITimeStamp.h"
#include "AITimer.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "TESObjectREFR.h"
#include "shared/BGSEquipIndex.h"
#include "enums/ATTACK_STATE_ENUM.h"

class HandleManager;

template <int IndexBits, int AgeBits> class BSUntypedPointerHandle;

// The handle copy constructor copies the stored bits.
template <> class BSUntypedPointerHandle<21, 5>
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) {}

    unsigned int iBits;
};

template <class T, class H>
class BSPointerHandle : public H {};

// src: PC_PDB_2019 NiPointer<Actor>
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* const pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class Actor;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct HandleEntry
{
    unsigned int uiUnknown00;  // meaning unknown
    BSHandleRefObject* pUnknown08;  // meaning unknown
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    // @f4-second-body 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle,
                                NiPointer<T>& aspObject) throw()
    {
        unsigned int uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            unsigned int uiIndex = uiHandle & 0x1fffff;
            unsigned int uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pUnknown08);
            if (!(rEntry.uiUnknown00 & 0x4000000) || (rEntry.uiUnknown00 & 0x3e00000) != uiAge
                || (aspObject->NiRefObject::GetRefCount() >> 11) != uiIndex)
            {
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject.m_pObject != 0;
    }
};



class Actor : public TESObjectREFR
{
public:
    ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex) const throw();
};

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

// AI clock, timer sentinel, and dialogue delay.
extern float AITimer_fTimer;
extern float real_ff7fffff;
extern float real_bf800000;
extern SettingT<GameSettingCollection> fCombatRangedBowAttackMaximumHoldTime;
extern SettingT<GameSettingCollection> fCombatRangedBowProjectileFiringArc;

template <> class BSTSmallArrayHeapAllocator<256>
{
public:
    unsigned int uiUnknown00;  // meaning unknown
    union
    {
        void* pUnknown08;  // meaning unknown
        char cUnknown08[256];  // In-place storage for the stack frames.
    };
};

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typename Traits::entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

class CombatDelegateBase;
class CombatBehaviorTree;
class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> Map;
    BSSpinLock Lock;
    unsigned int uiRegisteredEvents;
    unsigned int uiModifiedCount;
};

enum COMBAT_STANCE : int;
class CombatGroup;
class CombatState;
class CombatInventory;
class CombatBlackboard;
class CombatBehaviorController;
class CombatAimController;
class CombatViewController;
class CombatArea;
class CombatTargetSelector;
class CombatObject;

class CombatController : public CombatEventSource
{
public:
    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hLastTarget;
    COMBAT_STANCE eCurrentStance;
    COMBAT_STANCE eDesiredStance;
    class TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    BSTArray<CombatAimController*, BSTArrayHeapAllocator> AimControllerArray;
    CombatAimController* pActiveAimController;
    CombatAimController* pCurrentAimController;
    BSTArray<CombatViewController*, BSTArrayHeapAllocator> ViewControllerArray;
    CombatViewController* pActiveViewController;
    BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator> CombatAreaArray;
    CombatArea* pActiveCombatArea;
    BSTArray<CombatTargetSelector*, BSTArrayHeapAllocator> TargetSelectorArray;
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;
    CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator> CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
};

class CombatBehaviorThread;
class CombatBehaviorController
{
public:
    BSTHashMap<BSFixedString, class CombatBehaviorResource*> ResourceMap;
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> ThreadArray;
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
};

class CombatBehaviorStack
{
public:
    char* pUnknown00;  // meaning unknown
    unsigned uiUnknown08;  // meaning unknown
    unsigned uiUnknown0C;  // meaning unknown
};

template <class T, class U>
struct BSTTuple
{
    T first;
    U second;
};

template <class T>
class CombatFlagsT
{
public:
    T Flags;  // src: PC_PDB_2019 (CombatFlagsT<__int64>)
};

class CombatBehaviorThread
{
public:
    struct ObjectPtr
    {
        CombatBehaviorThread* pUnknown00;  // meaning unknown
        unsigned int uiUnknown08;  // meaning unknown
    };
    enum STATUS : int;
    enum STATE : int;
    void Ascend() throw();

    CombatBehaviorStack Stack;
    BSTSmallArray<BSTTuple<const class CombatBehaviorTreeNode*, unsigned>, 16> StackFrameArray;
    unsigned uiStackPosition;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode* pCurrentNode;
    const CombatBehaviorTreeNode* pPreviousNode;
    STATUS eStatus;
    STATE eState;
    CombatFlagsT<int> Flags;
    unsigned uiThreadID;
    CombatBehaviorController* pController;
};

class CombatUnreachableTarget;

class CombatState
{
public:
    BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator> UnreachableTargetArray;
    CombatController* pCombatController;
    bool bTargetDetected;
    bool bTargetLost;
    bool bTargetKnown;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 CombatDialogueManager
class CombatDialogueManager
{
public:
    // src: PC_PDB_2019 0x141022d00
    bool StartDialogue(CombatController* apController, int aeType, int aeSubtype, bool abForce,
                       float afDelay) const throw();
};

extern CombatDialogueManager* BSTSingletonSDMBase_pinstanceS_CombatDialogueManager;

class CombatAIFormulas
{
public:
    // src: PC_PDB_2019 0x14123f6b0
    static float CalcRangedBowAttackHoldTime(Actor* apAttacker, Actor* apTarget) throw();
};

class CombatAimControllerBase
{
public:
    virtual ~CombatAimControllerBase();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual bool CheckAim(float afMaxAngle);
};

class CombatAimController : public CombatAimControllerBase {};
class CombatProjectileAimController : public CombatAimController
{
public:
    bool CheckRange() throw();
};

template <class TContext>
class CombatBehaviorContext
{
};

// src: PC_PDB_2019 CombatBehaviorContextBow
class CombatBehaviorContextBow : public CombatBehaviorContext<CombatBehaviorContextBow>
{
public:
    // src: PC_PDB_2019 0x141188850
    void BowDrawn() throw();
    // src: PC_PDB_2019 0x1411889b0
    bool ReleaseBow() throw();
    // src: PC_PDB_2019 0x141188ab0
    void LowerBow() throw();

    NiPointer<CombatProjectileAimController> spAimController;  // +0x000
    BGSEquipIndex EquipIndex;                                   // +0x008
};

// An actor named by the controller: its cached pointer, and the handle to resolve when there is none.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPointer, ActorHandle ahHandle)
        : pUnknown00(apPointer), hUnknown08(apPointer ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    T* pUnknown00;  // meaning unknown
    ActorHandle hUnknown08;  // meaning unknown
};

// The actor held for the length of a behaviour step.
template <class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hUnknown08.iBits)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hUnknown08, spUnknown00);
            pUnknown08 = spUnknown00.m_pObject;
        }
        else
        {
            pUnknown08 = arProxy.pUnknown00;
        }
    }

    NiPointer<T> spUnknown00;  // meaning unknown
    T* pUnknown08;  // meaning unknown
};

class CombatBehaviorAction;

template <class TContext, class TAction>
class CombatBehaviorContextChild
{
};

template <class TContext>
class CombatBehaviorContextAction : public CombatBehaviorContextChild<TContext, CombatBehaviorAction> {};

// src: PC_PDB_2019 CombatBehaviorBowAttack
class CombatBehaviorBowAttack : public CombatBehaviorContextAction<CombatBehaviorContextBow>
{
public:
    void Update();

    AITimer HoldBowTimer;
    AITimeStamp BowDrawnTimeStamp;
};

// src: PC_PDB_2019 0x141188e60
void CombatBehaviorBowAttack::Update()
{
    CombatController* const pAttackerController = CombatBehaviorController_pCurrentThread->pController->pCombatController;
    CombatHandlePtr<Actor> spattacker(CombatHandlePtrProxy<Actor>(pAttackerController->spCachedAttacker.m_pObject,
                                                                pAttackerController->hAttacker));
    const CombatBehaviorThread::ObjectPtr& rContextPtr = CombatBehaviorController_pCurrentThread->ContextPtr;
    const BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned>, 16>& rFrames =
        rContextPtr.pUnknown00->StackFrameArray;
    const BSTTuple<const CombatBehaviorTreeNode*, unsigned>* const pFrames =
        (rFrames.uiUnknown00 & 0x80000000)
        ? reinterpret_cast<const BSTTuple<const CombatBehaviorTreeNode*, unsigned>*>(rFrames.cUnknown08)
        : static_cast<const BSTTuple<const CombatBehaviorTreeNode*, unsigned>*>(rFrames.pUnknown08);
    CombatBehaviorContextBow* const pContext = reinterpret_cast<CombatBehaviorContextBow*>(
        rContextPtr.pUnknown00->Stack.pUnknown00 + pFrames[rContextPtr.uiUnknown08].second);
    const BGSEquipIndex kEquipIndex = pContext->EquipIndex;
    const ATTACK_STATE_ENUM eState = spattacker.pUnknown08->GetAttackState(kEquipIndex);

    if (eState == ATTACK_STATE_NONE || eState == ATTACK_STATE_BOW_NEXT_ATTACK)
    {
        CombatBehaviorController_pCurrentThread->Ascend();
    }
    else if (HoldBowTimer.fTargetTime > real_ff7fffff)
    {
        if (AITimer_fTimer - BowDrawnTimeStamp.fTimeStamp > fCombatRangedBowAttackMaximumHoldTime.uValue.f)
        {
            pContext->LowerBow();
            HoldBowTimer.fStartTime = -FLT_MAX;
            HoldBowTimer.fTargetTime = -FLT_MAX;
        }
        else if (AITimer_fTimer - HoldBowTimer.fStartTime >= HoldBowTimer.fTargetTime)
        {
            if (CombatBehaviorController_pCurrentThread->pController->pCombatController->pCombatState->bTargetKnown
                && (!pContext->spAimController.m_pObject
                    || (pContext->spAimController->CheckRange()
                        && (!pContext->spAimController.m_pObject
                            || pContext->spAimController->CheckAim(fCombatRangedBowProjectileFiringArc.uValue.f)))))
            {
                if (pContext->ReleaseBow())
                {
                    BSTSingletonSDMBase_pinstanceS_CombatDialogueManager->StartDialogue(CombatBehaviorController_pCurrentThread->pController->pCombatController, 3, 25,
                                                 false, real_bf800000);
                    HoldBowTimer.fStartTime = -FLT_MAX;
                    HoldBowTimer.fTargetTime = -FLT_MAX;
                }
                else
                {
                    HoldBowTimer.fStartTime = AITimer_fTimer;
                    HoldBowTimer.fTargetTime = 0.25f;
                }
            }
            else
            {
                HoldBowTimer.fStartTime = AITimer_fTimer;
                HoldBowTimer.fTargetTime = 0.25f;
            }
        }
    }
    else if (eState == ATTACK_STATE_BOW_DRAWN)
    {
        pContext->BowDrawn();
        CombatController* const pTargetController = CombatBehaviorController_pCurrentThread->pController->pCombatController;
        CombatHandlePtr<Actor> sptarget(CombatHandlePtrProxy<Actor>(pTargetController->spCachedTarget.m_pObject,
                                                                  pTargetController->hTarget));
        const float fHoldTime = CombatAIFormulas::CalcRangedBowAttackHoldTime(
            spattacker.pUnknown08, sptarget.pUnknown08);
        HoldBowTimer.fStartTime = AITimer_fTimer;
        HoldBowTimer.fTargetTime = fHoldTime;
        const AITimeStamp kNow = { AITimer_fTimer };
        BowDrawnTimeStamp = kNow;
    }
}
