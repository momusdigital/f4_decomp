// src: PC_PDB_2019 0x14089c630 (CombatController::CombatController, its parameters apAttacker and apCombatGroup; the
// layouts of CombatController, Actor, TESObjectREFR, TESRace and BGSWorldLocation)
#define BSSPINLOCK_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "TESForm.h"
#include "IAnimationGraphManagerHolder.h"
#include "ActorValueOwner.h"
#include "OBJ_REFR.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "ActorState.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "NiPoint3.h"
#include <float.h>
#include "BSFixedString.h"
#include "shared/HandleManager.h"
#include "shared/CombatBehaviorTree.h"


// src: PC_PDB_2019 (the BSTScatterTable building blocks; layout as in the matched 0x1411ba4e0)
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;

    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(QTerminator()) {}

    // The end-of-chain marker every empty table points at (the word 0xDEADBEEF): one static per instantiation, which
    // the shared map does not name, so each instantiation used here reads its own through its address (reasoned name).
    static entry_type* QTerminator();

    unsigned int uiSize;   // 0x4
    unsigned int uiFree;   // 0x8
    unsigned int uiLastFree;   // 0xc
    entry_type* pTerminator;   // 0x10
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    BSTScatterTableBase() : pTable(0) {}

protected:
    ~BSTScatterTableBase();

    typename Traits::entry_type* pTable;   // 0x20
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
    typedef BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > kernel_type;
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

// src: PDB 1.10.155 (class template BSUntypedPointerHandle, its member iBits)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}

    unsigned int iBits;
};

// src: PDB 1.10.155 (class template BSPointerHandle, the constructor from the base handle)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const Handle& ahThat) : Handle(ahThat) {}
};

// BSUntypedPointerHandle<21,5>::hNull, the null handle: a static member the shared map does not name, so it is read
// through its address.
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;

// src: PDB 1.10.155 (BSHandleRefObject: base NiRefObject, the constant REFCOUNT_MASK)
class BSHandleRefObject : public NiRefObject
{
public:
    enum Constants
    {
        REFCOUNT_MASK = 0x3ff
    };

    virtual ~BSHandleRefObject();
};


// src: PC_PDB_2019 0x1400229c0 (CreateHandle) and 0x1400234e0 (GetHandle, inlined here: its kept copy tests the pointer
// and the reference count and returns hNull or CreateHandle; body as in the verified claim of 0x140d79580)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef BSPointerHandle<T> H;

    static H CreateHandle(T* apPtr);
    static H GetHandle(T* apObject)
    {
        if (apObject && !(apObject->m_uiRefCount & BSHandleRefObject::REFCOUNT_MASK))
            return BSUntypedPointerHandle_21_5_hNull;
        return CreateHandle(apObject);
    }
};

class TESPackage;
class TESCombatStyle;
class BGSKeyword;
class TBO_InstanceData;
class CombatPathStateChangeEvent;
class CombatPathStartedEvent;
class TESObjectCELL;
struct LOADED_REF_DATA;
class BGSInventoryList;
class ActorPackageData;
struct MiddleLowProcessData;
struct MiddleHighProcessData;
struct HighProcessData;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
struct BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
struct ActorCPMEvent;
namespace ActorValueEvents
{
struct ActorValueChangedEvent;
}
namespace BGSInventoryListEvent
{
struct Event;
}
namespace PerkValueEvents
{
struct PerkValueChangedEvent;
struct PerkEntryUpdatedEvent;
}

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

// src: PC_PDB_2019 (IKeywordFormBase; HasKeyword is slot 1, which the shared header leaves unnamed)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const = 0;
};

class TESForm;

// src: PC_PDB_2019 (BGSWorldLocation, 0x18 bytes)
class BGSWorldLocation
{
public:
    NiPoint3 Point;   // 0x0
    TESForm* pSpace;   // 0x10
};

// src: PC_PDB_2019 (TESObjectREFR: the bases and the fields at their offsets, 0x110 bytes)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    BGSWorldLocation GetWorldLocation() const;

    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;   // 0xc0
    LOADED_REF_DATA* pLoadedData;   // 0xf0
    BGSInventoryList* pInventoryList;   // 0xf8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;   // 0x100
    unsigned short usRefScale;   // 0x108
    unsigned char eModelState;   // 0x10a
    bool bPredestroyed;   // 0x10b
    unsigned char pad_010c[0x4];
};

// src: PC_PDB_2019 (ActorPackage, 0x30 bytes)
class ActorPackage
{
public:
    // src: reasoned name (bit 27 of the package flags, the "no combat alert" flag of the package records). Q14: written as
    // a "clear" test that the caller negates: the plain bit test (bool cast or != 0) gives a different test sequence than
    // the game's shift, not and test.
    bool QNoCombatAlertClear() const { return ((iModifiedPackageFlag >> 27) & 1) == 0; }

    BSSpinLock PackageLock;   // 0x0
    TESPackage* pPackage;   // 0x8
    ActorPackageData* pData;   // 0x10
    BSPointerHandle<TESObjectREFR> hTarget;   // 0x18
    int iCurrentProcedureIndex;   // 0x1c
    float fPackageStartTime;   // 0x20
    unsigned int iModifiedPackageFlag;   // 0x24
    unsigned short iModifiedInterruptFlag;   // 0x28
    unsigned char ucActorPackageFlags;   // 0x2a
    unsigned char ucPreferredSpeed;   // 0x2b
};

// src: PC_PDB_2019 (AIProcess: the fields up to the current package)
class AIProcess
{
public:
    bool GetIgnoringCombat() const;
    // src: reasoned name (the current package while one is set, or none)
    ActorPackage* QRunningActorPackage() { return CurrentPackage.pPackage ? &CurrentPackage : 0; }

    MiddleLowProcessData* pMiddleLow;   // 0x0
    MiddleHighProcessData* pMiddleHigh;   // 0x8
    HighProcessData* pHigh;   // 0x10
    ActorPackage CurrentPackage;   // 0x18
};

// src: PC_PDB_2019 (TESRace: RACE_DATA Data at 0x180); the race data flags at Data+0x20 (reasoned)
class TESRace
{
public:
    // src: reasoned name (race data flag bit 15, probably "uses head track anims" in the race records)
    bool QUsesHeadTrackAnims() const { return ((uiDataFlags >> 15) & 1) != 0; }

    unsigned char pad_0000[0x1a0];
    unsigned int uiDataFlags;   // 0x1a0
};

// src: PC_PDB_2019 (MagicTarget, 0x18 bytes)
class MagicTarget
{
public:
    struct SpellDispelData;

    virtual ~MagicTarget();

    SpellDispelData* pPostUpdateDispelList;   // 0x8
    unsigned char ucFlags;   // 0x10
};

// src: PC_PDB_2019 (Actor: the bases, and the fields this function reads at their offsets; the gaps hold fields it
// does not use)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState, public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>, public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>, public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>, public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>, public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSource<ActorCPMEvent>
{
public:
    TESPackage* GetCurrentPackage() const;
    bool DoesStrafe();

    unsigned char pad_02d0[0x300 - 0x2d0];
    AIProcess* pCurrentProcess;   // 0x300
    unsigned char pad_0308[0x418 - 0x308];
    TESRace* pRace;   // 0x418
};

class CombatGroup
{
public:
    int GetMaxTargetDetectionLevel() const;
};

class CombatAnimation
{
public:
    enum ANIM
    {
        ANIM_36 = 0x24
    };

    static bool CanExecute(Actor* apActor, ANIM aeAnim);
};

class CombatController;

// A combat object reference as delegates hold it (out-of-line constructor).
class CombatPtr
{
public:
    explicit CombatPtr(CombatController* apController) { CombatPtr_ctor(apController); }
    void CombatPtr_ctor(CombatController* apController);

    CombatController* pController;
    unsigned int uiID;
};

class CombatDelegateBase
{
public:
    explicit CombatDelegateBase(CombatController* apController) : kObject(apController) {}

    CombatPtr kObject;
};

template <class A1>
class CombatDelegate1 : public CombatDelegateBase
{
public:
    typedef void (*Function)(const CombatPtr& arObject, A1 aArg);

    CombatDelegate1(CombatController* apController, Function apFunction) : CombatDelegateBase(apController)
    {
        pFunction = apFunction;
    }

    Function pFunction;
};

namespace CombatDelegateUtilities
{
template <class T, class R, class A1>
struct CombatDelegateFactory1
{
    template <R (T::*FUNC)(A1)>
    static R EvaluateFunction(const CombatPtr& arObject, A1 aArg);
};
}

template <class T, int N>
class BSTSmallArray;

class CombatEventSource
{
public:
    CombatEventSource() : uiRegisteredEvents(0), uiModifiedCount(0) {}

protected:
    void Register(unsigned int auiEventID, const CombatDelegateBase& arDelegate);

public:
    BSTHashMap<unsigned int, BSTSmallArray<CombatDelegateBase, 2>*> Map;
    BSSpinLock Lock;
    unsigned int uiRegisteredEvents;
    unsigned int uiModifiedCount;
};

class CombatObject : public NiRefObject
{
public:
    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

class CombatArea : public CombatObject
{
};

class CombatAreaStandard : public CombatArea
{
public:
    CombatAreaStandard(CombatController* apController, const BGSWorldLocation& arLocation);

    char cUnk10[0xd0];
};

class CombatTargetSelector : public CombatObject
{
public:
    enum PRIORITY
    {
        PRIORITY_1 = 1
    };
};

class CombatTargetSelectorStandard : public CombatTargetSelector
{
public:
    CombatTargetSelectorStandard(CombatController* apController, CombatTargetSelector::PRIORITY aePriority);

    char cUnk10[0x20];
};

class CombatViewController : public CombatObject
{
public:
    enum PRIORITY
    {
        PRIORITY_1 = 1,
        PRIORITY_3 = 3
    };
};

class CombatViewControllerStandard : public CombatViewController
{
public:
    CombatViewControllerStandard(CombatController* apController, CombatViewController::PRIORITY aePriority);

    char cUnk10[0x20];
};

class CombatViewControllerPath : public CombatViewController
{
public:
    CombatViewControllerPath(CombatController* apController, CombatViewController::PRIORITY aePriority);

    char cUnk10[0x28];
};

class CombatPositionTracker : public CombatObject
{
public:
    CombatPositionTracker(CombatController* apController);

    char cUnk10[0x8];
};

class CombatAimController;

class CombatBlackboard
{
public:
    CombatBlackboard();

    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    char cUnk00[0x48];
    unsigned int uiFlags;
    char cUnk4C[0x4];
};

class CombatState
{
public:
    CombatState(CombatController* apController);

    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    char cUnk00[0xc0];
};

class CombatInventory
{
public:
    CombatInventory(CombatController* apController);

    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    char cUnk00[0x1f8];
};

class CombatBehaviorController
{
public:
    CombatBehaviorController(CombatController* apController);

    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    char cUnk00[0x78];
};

extern SettingT<GameSettingCollection> fCombatLowCombatUpdateTime;
extern float AITimer_fTimer;   // the AI timers' current time

// src: PC_PDB_2019 (AITimer, 8 bytes: fStartTime, fTargetTime); a timer starts out unset
class AITimer
{
public:
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}

    // src: reasoned name (starts the timer now for the given time, as in the matched 0x1411960d0)
    void Start(float afTime)
    {
        fStartTime = AITimer_fTimer;
        fTargetTime = afTime;
    }

    float fStartTime;   // 0x0
    float fTargetTime;   // 0x4
};

enum COMBAT_STANCE
{
    COMBAT_STANCE_NONE,
    COMBAT_STANCE_1,
    COMBAT_STANCE_2,
    COMBAT_STANCE_3
};

class CombatController : public CombatEventSource
{
public:
    CombatController(Actor* apAttacker, CombatGroup* apCombatGroup);

    void UpdatePackageData(TESPackage* apPackage);
    void SetInactive(bool abInactive);
    void AddCombatObject(CombatObject* apObject);
    void ProcessEvent(const CombatPathStateChangeEvent& arEvent);
    void ProcessEvent(const CombatPathStartedEvent& arEvent);

protected:
    void StartBehaviorController();
    void AddCombatArea(CombatArea* apArea);

public:
    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    COMBAT_STANCE eCurrentStance;
    COMBAT_STANCE eDesiredStance;
    TESCombatStyle* pCurrentCombatStyle;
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
    bool bFirstUpdate;
    bool bStopCombat;
    bool bStoppingCombat;
    bool bPaused;
    bool bInactive;
};

// The two tables' end-of-chain markers (each instantiation's own static; the shared map does not name them).
extern char BSTScatterTableKernel_deadbeef_CombatDelegateBase[];
extern char BSTScatterTableKernel_deadbeef_2[];
typedef BSTDefaultScatterTable<unsigned int, BSTSmallArray<CombatDelegateBase, 2>*>::kernel_type CombatDelegateTableKernel;
typedef BSTDefaultScatterTable<BSFixedString, const CombatBehaviorTree*>::kernel_type BehaviorTreeTableKernel;
template <> inline CombatDelegateTableKernel::entry_type* CombatDelegateTableKernel::QTerminator() { return reinterpret_cast<entry_type*>(BSTScatterTableKernel_deadbeef_CombatDelegateBase); }
template <> inline BehaviorTreeTableKernel::entry_type* BehaviorTreeTableKernel::QTerminator() { return reinterpret_cast<entry_type*>(BSTScatterTableKernel_deadbeef_2); }

extern unsigned int CombatEventT_CombatPathStateChangeEvent_uiEventID;   // CombatPathStateChangeEvent's event type
extern unsigned int CombatEventT_CombatPathStartedEvent_uiEventID;   // CombatPathStartedEvent's event type
extern BGSKeyword* KeywordDisableTunneling_DO_pForm;
extern unsigned int CombatCanTunnelBlackboardFlag_uiFlag;   // a combat blackboard flag

// src: reasoned names (the two stance ranges the game tests: 2..5, then 1..4). Q14: the select is written as an inline
// helper taking the stance by value with two range predicates; written in the body (one ternary, if/else or a cast of the
// second test) VS2012 builds the value in ecx instead of the game's eax and stores it before the next call's setup.
inline bool IsStanceInRangeA(unsigned int auiStance) { return auiStance >= 2 && auiStance <= 5; }
inline bool IsStanceInRangeB(unsigned int auiStance) { return auiStance >= 1 && auiStance <= 4; }
inline COMBAT_STANCE GetCombatStanceForActorStance(unsigned int auiStance)
{
    return IsStanceInRangeA(auiStance) ? COMBAT_STANCE_3 : (IsStanceInRangeB(auiStance) ? COMBAT_STANCE_2 : COMBAT_STANCE_1);
}

// src: PC_PDB_2019 0x14089c630
CombatController::CombatController(Actor* apAttacker, CombatGroup* apCombatGroup)
    : eCurrentStance(COMBAT_STANCE_1),
      eDesiredStance(COMBAT_STANCE_1),
      pCurrentCombatStyle(0),
      fLowMovementDelta(0.0f),
      pActiveAimController(0),
      pCurrentAimController(0),
      pActiveViewController(0),
      pActiveCombatArea(0),
      pActiveTargetSelector(0),
      uiCacheCount(0),
      bFirstUpdate(false),
      bStopCombat(false),
      bStoppingCombat(false),
      bPaused(false),
      bInactive(false)
{
    hAttacker = BSPointerHandleManagerInterface<Actor, HandleManager>::GetHandle(apAttacker);
    pCombatGroup = apCombatGroup;
    pCombatBlackboard = new CombatBlackboard;
    pCombatState = new CombatState(this);
    pCombatInventory = new CombatInventory(this);
    pBehaviorController = new CombatBehaviorController(this);
    UpdateTimer.Start(fCombatLowCombatUpdateTime.uValue.f);

    if (apAttacker)
    {
        bPaused = apAttacker->pCurrentProcess->GetIgnoringCombat();
        eCurrentStance = GetCombatStanceForActorStance(apAttacker->nStance);
        UpdatePackageData(apAttacker->GetCurrentPackage());

        ActorPackage* pPackage = apAttacker->pCurrentProcess->QRunningActorPackage();
        if (pPackage && !pPackage->QNoCombatAlertClear() && pCombatGroup->GetMaxTargetDetectionLevel() <= 0)
            SetInactive(true);

        spDefaultTargetSelector = new CombatTargetSelectorStandard(this, CombatTargetSelector::PRIORITY_1);
        AddCombatArea(new CombatAreaStandard(this, apAttacker->GetWorldLocation()));

        if (apAttacker->pRace->QUsesHeadTrackAnims())
        {
            AddCombatObject(new CombatViewControllerStandard(this, CombatViewController::PRIORITY_1));
            if (apAttacker->DoesStrafe())
                AddCombatObject(new CombatViewControllerPath(this, CombatViewController::PRIORITY_3));
        }
        AddCombatObject(new CombatPositionTracker(this));

        if (CombatAnimation::CanExecute(apAttacker, CombatAnimation::ANIM_36))
        {
            const TBO_InstanceData* pInstanceData = apAttacker->spExtraList.pPtr->GetInstanceData();
            if (!apAttacker->HasKeyword(KeywordDisableTunneling_DO_pForm, pInstanceData))
                pCombatBlackboard->uiFlags |= CombatCanTunnelBlackboardFlag_uiFlag;
        }

        StartBehaviorController();
    }

    typedef CombatDelegateUtilities::CombatDelegateFactory1<CombatController, void, const CombatPathStateChangeEvent&> PathStateChangeFactory;
    typedef CombatDelegateUtilities::CombatDelegateFactory1<CombatController, void, const CombatPathStartedEvent&> PathStartedFactory;
    Register(CombatEventT_CombatPathStateChangeEvent_uiEventID, CombatDelegate1<const CombatPathStateChangeEvent&>(this, &PathStateChangeFactory::EvaluateFunction<&CombatController::ProcessEvent>));
    Register(CombatEventT_CombatPathStartedEvent_uiEventID, CombatDelegate1<const CombatPathStartedEvent&>(this, &PathStartedFactory::EvaluateFunction<&CombatController::ProcessEvent>));
}
