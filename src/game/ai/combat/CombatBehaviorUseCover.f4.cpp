// Functions of game/ai/combat/CombatBehaviorUseCover in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "AITimeStamp.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "Setting.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/CombatBehaviorContext.h"
#include "shared/CombatBlackboardKey.h"
#include "BSFixedString.h"
#include "shared/CombatInventory.h"
#include "shared/CombatState.h"
#include "shared/CombatRange.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "AITimer.h"
#include "Actor.h"
#include "types/CombatBlackboard.h"
#include "types/CombatGroup.h"
#include "types/TESCombatStyle.h"
#include "shared/CombatViewController.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/BSNavmeshInfo.h"

// @f4 0x1411b9cb0  game/ai/combat/CombatBehaviorUseCover.cpp:233
namespace ns_CombatBehaviorContextCover_Enter {

template <class T>
class NiPointer
{
public:
    T* pObject;

    NiPointer() {}
    NiPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
        {
            pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (pObject)
        {
            pObject->DecRefCount();
        }
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    NiPointer& operator=(T* apObject)
    {
        T* pPrevious = pObject;
        if (pPrevious != apObject)
        {
            if (apObject)
            {
                apObject->IncRefCount();
            }
            pObject = apObject;
            if (pPrevious)
            {
                pPrevious->DecRefCount();
            }
        }
        return *this;
    }
};

template <unsigned int ID_BITS, unsigned int COUNT_BITS>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;

    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
};

template <class T, class HandleManagerT>
class BSPointerHandle
{
public:
    HandleManagerT hHandle;

    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : hHandle(arOther.hHandle) {}
};

struct BSHandleEntry
{
    BSHandleRefObject* pObject;
    uint32_t uiHandleBits;
    uint32_t uiPad;
};

class HandleManager
{
public:
    static BSHandleEntry* GetEntries();
    static void LockForRead();
    static void UnlockRead();
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T, class Mgr>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiBits = arHandle.hHandle.uiHandle;
        if (uiBits == 0)
        {
            arSmartPointer = 0;
            return false;
        }
        uint32_t uiIndex = uiBits & 0x1FFFFFu;
        uint32_t uiAge = uiBits & 0x3E00000u;
        Mgr::LockForRead();
        BSHandleEntry& rEntry = Mgr::GetEntries()[uiIndex];
        T* pFound = 0;
        if ((rEntry.uiHandleBits & 0x4000000u) != 0 &&
            (rEntry.uiHandleBits & 0x3E00000u) == uiAge &&
            rEntry.pObject != 0)
        {
            uint32_t uiRefIndex = (rEntry.pObject->GetRefCount() >> 11) & 0x1FFFFFu;
            if (uiRefIndex == uiIndex)
            {
                pFound = static_cast<T*>(static_cast<TESObjectREFR*>(rEntry.pObject));
            }
        }
        arSmartPointer = pFound;
        Mgr::UnlockRead();
        return arSmartPointer != 0;
    }
};

extern float AITimer_fTimer;
extern float fCombatCoverUpdateTime_uValue_str;
extern float fCombatCoverSearchFailedDelayMin_uValue_str;
extern ActorHandle BSUntypedPointerHandle_21_5_hNull;


class AITimer
{
public:
    float fStartTime;
    float fWaitTime;

    AITimer() {}
    AITimer(float afWaitTime) : fStartTime(AITimer_fTimer), fWaitTime(afWaitTime) {}

    bool IsElapsed() const
    {
        return (AITimer_fTimer - fStartTime) >= fWaitTime;
    }

    void Start(float afWaitTime)
    {
        fStartTime = AITimer_fTimer;
        fWaitTime = afWaitTime;
    }
};


extern const CombatBlackboardKey<AITimer> CoverSearchFailedTimerKey;

class CombatBlackboard
{
public:
    template <class T>
    T GetValue(const CombatBlackboardKey<T>& arKey) const;

    template <class T>
    void Set(const CombatBlackboardKey<T>& arKey, const T& arValue);
};

class CombatCoverLocation : public NiRefObject
{
};

class CombatSuppressiveFireBehavior : public NiRefObject
{
};

namespace CombatCoverActorUtilities
{
    CombatCoverLocation* GetCoverLocation(const Actor& arActor);
}

struct CombatHandlePtrProxy
{
    Actor* pCached;
    ActorHandle hHandle;

    CombatHandlePtrProxy(Actor* apCached, const ActorHandle& arHandle)
        : pCached(apCached), hHandle(apCached ? BSUntypedPointerHandle_21_5_hNull : arHandle)
    {
    }
};

class CombatHandlePtr
{
public:
    NiPointer<Actor> spActor;
    Actor* pActor;

    CombatHandlePtr(CombatHandlePtrProxy aProxy)
    {
        spActor.pObject = 0;
        if (aProxy.hHandle.hHandle.uiHandle != 0)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(aProxy.hHandle, spActor);
            pActor = spActor.pObject;
        }
        else
        {
            pActor = aProxy.pCached;
        }
    }

    Actor* operator->() const { return pActor; }
    Actor& operator*() const { return *pActor; }
    operator Actor*() const { return pActor; }
};

struct CombatState
{
    uint8_t pad00[0x21];
    bool bIsDyingOrDead;
    uint8_t pad22[0x05];
    bool bInCover;
};

struct CombatAimController
{
    uint8_t pad00[0x34];
    uint32_t Flags;
};

class CombatController
{
public:
    uint8_t pad00[0x48];
    CombatState* pState;
    uint8_t pad50[0x08];
    CombatBlackboard* pBlackboard;
    uint8_t pad60[0x08];
    ActorHandle hAttackerHandle;
    uint8_t pad6C[0x44];
    CombatAimController* pCoverSettings;
    uint8_t padB8[0xC0];
    Actor* pCachedAttacker;

    ActorHandle GetAttackerHandle() const { return hAttackerHandle; }

    CombatHandlePtrProxy GetAttacker() const
    {
        return CombatHandlePtrProxy(pCachedAttacker, GetAttackerHandle());
    }
};

struct CombatBehaviorController
{
    uint8_t pad00[0x68];
    CombatController* pCombatController;
};

struct CombatBehaviorThread
{
    uint8_t pad00[0x158];
    CombatBehaviorController* pControl;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

template <class Derived>
class CombatBehaviorContext
{
public:
    void Fail();

    static CombatController* GetController()
    {
        return CombatBehaviorController_pCurrentThread->pControl->pCombatController;
    }

    static CombatHandlePtrProxy GetAttacker()
    {
        return GetController()->GetAttacker();
    }
};

class CombatBehaviorContextCover : public CombatBehaviorContext<CombatBehaviorContextCover>
{
public:
    NiPointer<CombatCoverLocation> spCoverLocation;
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;
    AITimer UpdateTimer;
    AITimeStamp fEnteredCoverTimeStamp;
    AITimeStamp fAttackedFromCoverTimeStamp;
    unsigned char ucAttackFromCoverFailedCount;
    bool bAttackLocationThreatened;
    bool bAttackLocationInvalid;

    bool CheckCoverLocation(const CombatCoverLocation* apCoverLocation) const;
    void EnteredCoverLocation(CombatCoverLocation* apCoverLocation);
    void Enter();
};

// src: PC_PDB_2019 0x1411b9cb0
void CombatBehaviorContextCover::Enter()
{
    CombatController* pController = GetController();
    if (!pController->pState->bIsDyingOrDead &&
        pController->pBlackboard->GetValue(CoverSearchFailedTimerKey).IsElapsed())
    {
        CombatHandlePtr spattacker(GetAttacker());
        if (pController->pCoverSettings &&
            (pController->pCoverSettings->Flags & 0xC) == 0xC &&
            spattacker->CanUseCover())
        {
            UpdateTimer.Start(fCombatCoverUpdateTime_uValue_str);
            CombatCoverLocation* pCover = CombatCoverActorUtilities::GetCoverLocation(*spattacker);
            if (pCover)
            {
                NiPointer<CombatCoverLocation> spCover(pCover);
                if (pController->pState->bInCover && CheckCoverLocation(pCover))
                {
                    EnteredCoverLocation(spCover);
                }
            }
        }
        else
        {
            pController->pBlackboard->Set(CoverSearchFailedTimerKey, AITimer(fCombatCoverSearchFailedDelayMin_uValue_str));
            Fail();
        }
    }
    else
    {
        Fail();
    }
}
}   // namespace ns_CombatBehaviorContextCover_Enter

// @f4 0x1411ba4e0  game/ai/combat/CombatBehaviorUseCover.cpp:335
namespace ns_CombatBehaviorContextCover_Exit {
class HandleManager;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}
    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            DeleteSelf();
    }

    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }
};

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
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
            {
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    T* pPointer;                 // +00
    BSPointerHandle<T> hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (layout from Add<CombatHandlePtr> at
// 0x1410332f0; the member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.uiHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    operator T*() const { return pPointer; }
    T* operator->() const { return pPointer; }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N]; // inline element storage
    } kData;
};

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key                                       key_type;
    typedef Value                                     value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy                                hash_policy_type;
    typedef Allocator                                 allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::key_type   key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    unsigned int uiSize;      // 04
    unsigned int uiFree;      // 08
    unsigned int uiLastFree;  // 0C
    entry_type*  pTerminator; // 10
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
protected:
    typename Traits::entry_type* pTable;  // 20

};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key   key_type;
    typedef Value value_type;
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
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
    unsigned uiRegisteredEvents;
    unsigned uiModifiedCount;
};

enum COMBAT_STANCE : int;
// The AI clock the timers are stamped from (a static member of AITimer; not in the shared symbol map).
extern float AITimer_fTimer;

// src: PC_PDB_2019 AITimer
class AITimer
{
public:
    AITimer() {}
    AITimer(float afTargetTime) : fStartTime(AITimer_fTimer), fTargetTime(afTargetTime) {}

    bool IsDone() const { return AITimer_fTimer - fStartTime >= fTargetTime; }

    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 CombatBlackboardKey<T>
template <class T>
class CombatBlackboardKey
{
public:
    uint64_t unk00;
};

// src: PC_PDB_2019 CombatBlackboard
class CombatBlackboard
{
public:
    template <class T>
    T GetValue(const CombatBlackboardKey<T>& arKey) const;

    template <class T>
    void Set(const CombatBlackboardKey<T>& arKey, const T& arValue);
};

class CombatController : public CombatEventSource
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }
    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedTarget, hTarget);
    }

    class CombatGroup* pCombatGroup;
    class CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
    class CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    COMBAT_STANCE eCurrentStance;
    COMBAT_STANCE eDesiredStance;
    class TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    BSTArray<class CombatAimController*> AimControllerArray;
    class CombatAimController* pActiveAimController;
    class CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController*> ViewControllerArray;
    class CombatViewController* pActiveViewController;
    BSTArray<NiPointer<class CombatArea>> CombatAreaArray;
    class CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*> TargetSelectorArray;
    NiPointer<class CombatTargetSelector> spDefaultTargetSelector;
    class CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject>> CombatObjectArray;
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
    BSTArray<CombatBehaviorThread*> ThreadArray;
    BSTArray<CombatBehaviorThread*> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
};

class CombatBehaviorStack
{
public:
    char* pBuffer;  // name inferred
    unsigned uiCapacity;  // name inferred from buffer growth
    unsigned uiUsed;  // name inferred from stack allocation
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
        CombatBehaviorThread* pThread;  // name inferred
        unsigned int uiStackPosition;   // name inferred
    };
    enum STATUS : int;
    enum STATE : int;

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

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// CombatController::ClearStance under the placeholder name the pack resolves by address.
void CombatController_ClearStance(CombatController* apController);

// The key the cover behaviors share for the time the group last left cover.
extern const CombatBlackboardKey<AITimer> CoverSearchFailedTimerKey;

namespace BSRandom
{
    float Float0To1();
}

class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRefA, const TESObjectREFR* apRefB);
};

// src: PC_PDB_2019 CombatSuppressiveFireBehavior
class CombatSuppressiveFireBehavior : public NiRefObject
{
public:
    void ClearSuppressor();
};

class CombatCoverLocation;

// src: PC_PDB_2019 CombatBehaviorContextCover
class CombatBehaviorContextCover
{
public:
    void Exit();

    NiPointer<CombatCoverLocation> spCoverLocation;                      // +0x00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;  // +0x08
};

// The chance of stamping the group's cover timer, the distance within which the pair still counts as together, and
// the timer's duration.
extern const float fCombatCoverSearchTargetNearDelayChance_uValue_str;
extern const float fCombatCoverSearchTargetNearDelayDistance_uValue_str;
extern const float fCombatCoverSearchTargetNearDelay_uValue_str;

// src: PC_PDB_2019 0x1411ba4e0
void CombatBehaviorContextCover::Exit()
{
    CombatController_ClearStance(CombatBehaviorController_pCurrentThread->pController->pCombatController);
    if (spSuppressiveFireBehavior) {
        spSuppressiveFireBehavior->ClearSuppressor();
        spSuppressiveFireBehavior = 0;
    }
    CombatBlackboard* pBlackboard = CombatBehaviorController_pCurrentThread->pController->pCombatController->pCombatBlackboard;
    if (pBlackboard->GetValue<AITimer>(CoverSearchFailedTimerKey).IsDone()) {
        CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
        CombatHandlePtr<Actor> sptarget(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetTarget());
        if (spattacker && sptarget) {
            const float fChance = fCombatCoverSearchTargetNearDelayChance_uValue_str;
            if (!(BSRandom::Float0To1() > fChance)) {
                const float fDistance = fCombatCoverSearchTargetNearDelayDistance_uValue_str;
                if (!(CombatUtilities::CalculateDistanceSquared(spattacker, sptarget) >= fDistance * fDistance)) {
                    CombatController* pController = CombatBehaviorController_pCurrentThread->pController->pCombatController;
                    pController->pCombatBlackboard->Set<AITimer>(CoverSearchFailedTimerKey, AITimer(fCombatCoverSearchTargetNearDelay_uValue_str));
                }
            }
        }
    }
}
}   // namespace ns_CombatBehaviorContextCover_Exit

// @f4 0x1411ba740  game/ai/combat/CombatBehaviorUseCover.cpp:357
namespace ns_CombatBehaviorContextCover_CheckCoverLocation {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  TESFileArray* sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
  bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
};
class TESObjectCELL;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
  char transformState[0x10];
  union {
    __m128 position;
    NiPoint3 location;
  };
};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h)
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
class CombatBehaviorController;
class TaskQueueInterface;
enum PROCESS_TYPE { PROCESS_HIGH };
class CombatController {
public:
  char controllerState[0x40];
  CombatGroup *pCombatGroup;
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  CombatBlackboard* pCombatBlackboard;
  CombatBehaviorController *pBehaviorController;
  ActorHandle hAttacker, hTarget;
  char updateState[0x20];
  float fLowMovementDelta;
  char cacheState[0x178 - 0x94];
  Actor *spCachedAttacker, *spCachedTarget;
  void ChangeProcessLevel(PROCESS_TYPE, PROCESS_TYPE);
};
class CombatTargetLocation;
class CombatBehaviorController {
public:
  char behaviorState[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char frameState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
inline CombatController *CurrentController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}
class CombatCoverLocation;
class CombatBehaviorContextCover {
public:
  CombatCoverLocation *spCoverLocation;
  bool CheckCoverLocation(const CombatCoverLocation *apCoverLocation) const;
};
extern void CombatAIFormulas_CalcActiveCoverRanges(class Actor *apActor, class NiPoint3 const &arTargetLocation,
                          class CombatRange &arCoverRange);
extern bool CombatCoverActorUtilities_CheckCoverLocation(class Actor const *apActor,
                          class CombatCoverLocation const *apCoverLocation,
                          class CombatRange const &arCoverRange);
// src: PC_PDB_2019 0x1411ba740
bool CombatBehaviorContextCover::CheckCoverLocation(
    const CombatCoverLocation *apCoverLocation) const {
  bool result = true;
  if (apCoverLocation) {
    CombatController *c = CurrentController();
    ActorRef spattacker(ActorSource(c->spCachedAttacker, c->hAttacker));
    c = CurrentController();
    ActorRef sptarget(ActorSource(c->spCachedTarget, c->hTarget));
    CombatRange coverRange = {0, 0};
    CombatAIFormulas_CalcActiveCoverRanges(spattacker.actor, sptarget.actor->location, coverRange);
    result = CombatCoverActorUtilities_CheckCoverLocation(spattacker.actor, apCoverLocation, coverRange);
  }
  return result;
}
}   // namespace ns_CombatBehaviorContextCover_CheckCoverLocation

// @f4 0x1411babd0  game/ai/combat/CombatBehaviorUseCover.cpp:451
namespace ns_CombatBehaviorContextCover_CalcChangePositionChance {
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};








template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // Declared noalias: the game's callers treat this call as keeping no pointer to its arguments (a value stored next
    // to the smart pointer is read back from the stack after later calls); noalias makes callers here assume the same.
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointerOut);
};

// The handle a proxy stores when it already holds the pointer (bss).
extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

// A handle lookup's smart pointer together with the raw pointer it yields.
template <class T>
struct LookupResult {
    NiPointer<T> spPtr;
    T* pPtr;
};

// A reference to an actor that is either a cached pointer or a handle to look up.
template <class T>
class CombatHandlePtrProxy {
public:
    CombatHandlePtrProxy(T* apPtr, BSPointerHandle<T> ahHandle) : pPtr(apPtr), hHandle(apPtr ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    operator T*() const {
        LookupResult<T> result;
        if (hHandle.m_uiHandle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(hHandle, result.spPtr);
            result.pPtr = result.spPtr;
        } else {
            result.pPtr = pPtr;
        }
        return result.pPtr;
    }

    T* pPtr;
    BSPointerHandle<T> hHandle;
};

class CombatState {
public:
    const NiPoint3& GetTargetLocation() const;
};

class CombatInventory;
class CombatAimController;
class CombatArea;
class CombatTargetSelector;
class CombatController {
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker); }
    CombatState* GetCombatState() const { return pCombatState; }

    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    CombatGroup* pUnknown040;
    CombatState* pCombatState;                // +0x048
    CombatInventory* pUnknown050;
    CombatBlackboard* pUnknown058;
    void* pUnknown060;
    BSPointerHandle<Actor> hAttacker;         // +0x068
    BSPointerHandle<Actor> hTarget;           // +0x06c
    void* pUnknown070;
    void* pUnknown078;
    TESCombatStyle* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    CombatAimController* pUnknown0B0;
    CombatAimController* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    CombatViewController* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    CombatArea* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    CombatTargetSelector* pUnknown118;
    CombatTargetSelector* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    uint32_t uiCachedHandleCount;             // +0x170
    NiPointer<Actor> spCachedAttacker;        // +0x178
    NiPointer<Actor> spCachedTarget;          // +0x180
};

class CombatBehaviorThread;

// The behavior thread running on this thread (TLS).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorController {
public:
    static CombatController* GetCurrentCombatController();

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    CombatBehaviorThread* pUnknown60;
    CombatController* pCombatController;      // +0x68
};

class CombatBehaviorThread {
public:
    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    CombatBehaviorThread* pUnknown128;
    void* pUnknown130;
    CombatBehaviorTreeNode* pUnknown138;
    CombatBehaviorTreeNode* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    CombatBehaviorController* pController;    // +0x158
    CombatBehaviorThread* pParent;            // +0x160
};

inline CombatController* CombatBehaviorController::GetCurrentCombatController()
{
    return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

class CombatCoverEdge {
public:
    float GetHeadingDelta(const NiPoint3& arFrom, const NiPoint3& arTo) const;

    bool QEdgeFlag2() const { return (sEdgeFlags & 4) != 0; }

    BSNavmeshInfo* pNavmeshInfo;      // +0x00
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    float fUnknown30;
    float fUnknown34;
    float fUnknown38;
    float fUnknown3C;
    float fUnknown40;
    float fUnknown44;
    float fUnknown48;
    float fUnknown4C;
    uint16_t usEdgeIndex;    // +0x50
    uint16_t usUnknown52;
    uint32_t uiUnknown54;
    uint32_t uiUnknown58;
    uint16_t usUnknown5C;
    short sEdgeFlags;        // +0x5e
};

class CombatCoverLocation : public BSHandleRefObject {
public:
    // Flag 0x400 here and edge flag 4 together are what QCoverType reports as cover type 3.
    bool QLocationFlag10() const { return (uiFlags & 0x400) != 0; }
    float GetHeadingDelta(const NiPoint3& arTarget) const { return Edge.GetHeadingDelta(GetStanceLocation(), arTarget); }
    const NiPoint3& GetStanceLocation() const {
        switch (eStance) {
        case 2:
        case 3:
        case 4:
        case 5:
            return StanceLocation;
        default:
            return Location;
        }
    }

    CombatCoverEdge Edge;          // +0x10
    float fUnknown70;
    float fUnknown74;
    float fUnknown78;
    float fUnknown7C;
    NiPoint3 Location;             // +0x80
    NiPoint3 StanceLocation;       // +0x8c
    float fUnknown98;
    float fUnknown9C;
    float fUnknownA0;
    float fUnknownA4;
    int eStance;                   // +0xa8, the ACTOR_STANCE given to Initialize
    uint32_t uiFlags;              // +0xac
    float fUnknownB0;
    float fUnknownB4;
};

class CombatSuppressiveFireBehavior;



class CombatAIFormulas {
public:
    static float Approach(float afCurrent, float afTarget, float afRate);
};

// CombatAIFormulas::CalcCoverChangePositionChance (2019 symbols); returns fCombatCoverChangePositionChance.
float CombatAIFormulas_CalcCoverChangePositionChance();

// DEG_1 in the 2019 symbols (bss).
extern const float DEG_1_CombatBehaviorUseCover;

extern SettingT<GameSettingCollection> fCombatCoverChangePositionInvalidAttackFailedBonus;
extern SettingT<GameSettingCollection> fCombatCoverChangePositionThreatenedBonus;
extern SettingT<GameSettingCollection> fCombatCoverChangeDirectionAngle;
extern SettingT<GameSettingCollection> fCombatCoverChangePositionThreatDirectionBonus;

class CombatBehaviorContextCover : public CombatBehaviorContext<CombatBehaviorContextCover> {
public:
    float CalcChangePositionChance() const;

    NiPointer<CombatCoverLocation> spCoverLocation;                       // +0x00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;   // +0x08
    AITimer UpdateTimer;                                                  // +0x10
    AITimeStamp fEnteredCoverTimeStamp;                                   // +0x18
    AITimeStamp fAttackedFromCoverTimeStamp;                              // +0x1c
    unsigned char ucAttackFromCoverFailedCount;                           // +0x20
    bool bAttackLocationThreatened;                                       // +0x21
    bool bAttackLocationInvalid;                                          // +0x22
};

// src: PC_PDB_2019 0x1411babd0
float CombatBehaviorContextCover::CalcChangePositionChance() const
{
    float fChance = 0.0f;
    if (spCoverLocation) {
        fChance = CombatAIFormulas_CalcCoverChangePositionChance();
        if (fChance > 0.0f) {
            if (bAttackLocationInvalid || ucAttackFromCoverFailedCount > 0) {
                fChance = CombatAIFormulas::Approach(fChance, 1.0f, fCombatCoverChangePositionInvalidAttackFailedBonus.uValue.f);
            } else if (bAttackLocationThreatened) {
                fChance = CombatAIFormulas::Approach(fChance, 1.0f, fCombatCoverChangePositionThreatenedBonus.uValue.f);
            } else if (spCoverLocation->QLocationFlag10() && spCoverLocation->Edge.QEdgeFlag2()) {
                Actor* pAttacker = CombatBehaviorController::GetCurrentCombatController()->GetAttacker();
                if ((pAttacker->IsMirrored() ? -1.0f : 1.0f) *
                        spCoverLocation->GetHeadingDelta(CombatBehaviorController::GetCurrentCombatController()->GetCombatState()->GetTargetLocation()) >
                    fCombatCoverChangeDirectionAngle.uValue.f * DEG_1_CombatBehaviorUseCover) {
                    fChance = CombatAIFormulas::Approach(fChance, 1.0f, fCombatCoverChangePositionThreatDirectionBonus.uValue.f);
                }
            }
        }
    }
    return fChance;
}
}   // namespace ns_CombatBehaviorContextCover_CalcChangePositionChance
