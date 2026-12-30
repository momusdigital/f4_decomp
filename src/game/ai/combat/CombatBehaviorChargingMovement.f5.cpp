// Functions of game/ai/combat/CombatBehaviorChargingMovement in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "NiPoint3.h"
#include "AITimeStamp.h"
#include "Actor.h"
#include "BSReadWriteLock.h"
#include <type_traits>
#include <math.h>
#include "Setting.h"
#include "AITimer.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "BSPathingLocation.h"
#include "NiPointer.h"
#include "shared/CombatProblematicTargets.h"
#include "BSPointerHandle.h"
#include "BSFixedString.h"
#include "shared/CombatBehaviorStack.h"
#include "shared/CombatBehaviorEventSink.h"
#include "shared/BSPathingRequest.h"
#include "shared/HandleManager.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "shared/CombatBehaviorAction.h"
#include "shared/CombatBehaviorContext.h"
#include "NiAVObject.h"
#include "shared/CombatPathController.h"
#include "types/BGSKeyword.h"
#include "types/bhkNPCollisionObject.h"
#include "types/BGSWorldLocation.h"
#include "types/MovementMessage.h"
#include "types/BSPathingNode.h"

// @f4 0x1408467a0  game/ai/combat/CombatBehaviorChargingMovement.cpp:416
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorContextChargingMovement_Update {
// src: PC_PDB_2019 0x1408467a0
#define BSTARRAY_SPECIAL_MEMBERS

class HandleManager;
class CombatController;

// bsmain/bspointerhandle.h
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iBits(ahHandle.iBits) {}

    unsigned int iBits;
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
    T* m_pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};


// shared/tesforms/world/bgsworldlocation.h
class BGSWorldLocation
{
public:
    NiPoint3 Point;   // +00
    TESForm* pSpace;  // +10
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // Placeholders for the TESObjectREFR virtual slots this function does not use (keep the slot offsets).
    virtual void Unused250(), Unused258(), Unused260(), Unused268(), Unused270(), Unused278(), Unused280(), Unused288();
    virtual void Unused290(), Unused298(), Unused2A0(), Unused2A8(), Unused2B0(), Unused2B8(), Unused2C0(), Unused2C8();
    virtual void Unused2D0(), Unused2D8(), Unused2E0(), Unused2E8(), Unused2F0(), Unused2F8(), Unused300(), Unused308();
    virtual void Unused310(), Unused318(), Unused320(), Unused328(), Unused330(), Unused338(), Unused340(), Unused348();
    virtual void Unused350(), Unused358(), Unused360(), Unused368(), Unused370(), Unused378(), Unused380(), Unused388();
    virtual void Unused390(), Unused398(), Unused3A0(), Unused3A8(), Unused3B0(), Unused3B8(), Unused3C0(), Unused3C8();
    virtual void Unused3D0(), Unused3D8(), Unused3E0(), Unused3E8(), Unused3F0(), Unused3F8(), Unused400(), Unused408();
    virtual void Unused410(), Unused418(), Unused420(), Unused428(), Unused430(), Unused438(), Unused440(), Unused448();
    virtual void Unused450(), Unused458(), Unused460(), Unused468(), Unused470(), Unused478(), Unused480(), Unused488();
    virtual void Unused490(), Unused498(), Unused4A0(), Unused4A8(), Unused4B0(), Unused4B8(), Unused4C0(), Unused4C8();
    virtual void Unused4D0(), Unused4D8(), Unused4E0(), Unused4E8(), Unused4F0(), Unused4F8(), Unused500(), Unused508();
    virtual void Unused510(), Unused518(), Unused520(), Unused528(), Unused530(), Unused538(), Unused540(), Unused548();
    virtual void Unused550(), Unused558(), Unused560(), Unused568(), Unused570(), Unused578(), Unused580(), Unused588();
    virtual void Unused590(), Unused598(), Unused5A0(), Unused5A8(), Unused5B0(), Unused5B8(), Unused5C0(), Unused5C8();
    virtual void Unused5D0(), Unused5D8(), Unused5E0(), Unused5E8(), Unused5F0(), Unused5F8();
    virtual bool IsDead(bool abNotEssential) const;   // slot 192 (+0x600)
    BGSWorldLocation GetWorldLocation() const;
    float GetDistanceSqFromReference(const TESObjectREFR* apOther, bool abIgnoreZ, bool abUseCollisionCenter,
                                     bool abUseActorBounds) const;
};

class Actor : public TESObjectREFR
{
public:
    bool IsFleeing();
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class HandleManager;
// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of each form.
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& arspObject)
    {
        uint32_t uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (static_cast<uint32_t>(arspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                arspObject = 0;
            }
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }

    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& arspObject)
    {
        uint32_t uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (static_cast<uint32_t>(arspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.iBits = 0;
                arspObject = 0;
            }
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;  // a null actor handle
// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahHandle) : pPointer(apPointer), hHandle(apPointer ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    T* pPointer;                 // +00
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spPointer);
        pPointer = spPointer;
    }

    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iBits)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};


// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];  // inline element storage used before the array grows
    } kData;
};


template<class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T)*N> > {};

template<class Key, class Value>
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
class CombatBehaviorThread;
class CombatEventSource
{
    template<class, class> friend class CombatBehaviorEventSink;
protected:
    void Unregister(unsigned int, const class CombatPtr&);
private:
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> Map;  // +00
    BSSpinLock Lock;                                                   // +30
    unsigned int uiRegisteredEvents;                                   // +38
    unsigned int uiModifiedCount;                                      // +3C
};

enum COMBAT_STANCE : int;

class CombatController : public CombatEventSource
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }

    class CombatState* GetCombatState() const { return pCombatState; }

    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedTarget, hTarget);
    }

    class CombatGroup* pCombatGroup;
    class CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
    class CombatBlackboard* pCombatBlackboard;
    class CombatBehaviorController* pBehaviorController;
    ActorHandle hAttacker;
    ActorHandle hTarget;
    ActorHandle hLastTarget;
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


template <class T, class U>
struct BSTTuple
{
    T first;
    U second;
};

template <class T>
struct CombatFlagsT
{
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

class CombatState
{
public:
    float GetUnreachableTargetDistance(Actor* apTarget) const;
};

class CombatAIFormulas
{
public:
    static float CalcRelentDistance(Actor* apAttacker, Actor* apTarget);
    static float CalcGoCloseIfNotHittingDistance(Actor* apAttacker, Actor* apTarget);
};

class CombatTargetLocation : public NiRefObject {};
class CombatTargetSelectorPreferred : public NiRefObject
{
public:
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual void Unused28();
    virtual ActorHandle SelectTarget();   // slot 6 (+0x30); src: map name CombatTargetSelector*::SelectTarget
};
class CombatTrackTargetAimController;
class CombatBehaviorContextCloseMovement
{
    NiPointer<CombatTrackTargetAimController> spAimController;
    NiPointer<CombatTargetLocation> spTargetLocation;
};

class CombatActorHitEvent;
class CombatMeleeAttackEvent;

class CombatProblematicTargets
{
public:
    void Update();
    class Target;
    BSTArray<Target> targets;
};

extern float appTimer_fDelta;
extern float fCombatChargingRelentTime_uValue_str;
extern float fCombatChargingGoCloseIfNotHittingTime_uValue_str;

class CombatBehaviorContextChargingMovement : public CombatBehaviorContextCloseMovement,
    public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatActorHitEvent>,
    public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatMeleeAttackEvent>
{
public:
    void Update();

    NiPointer<CombatTargetLocation> spChargeTargetLocation;
    ActorHandle hMoveTarget;
    NiPointer<CombatTargetSelectorPreferred> spPriorityTarget;
    AITimeStamp AllowFlipDynamicObject;
    AITimeStamp AllowRecheckNearDynamicObject;
    AITimeStamp AllowAOEAttack;
    AITimeStamp AllowSideswipe;
    AITimeStamp AllowChargeRoar;
    AITimeStamp AllowDisengage;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDynamicObjectThatTargetIsNear;
    float fTimeInCloseProximityToTarget;
    float fTimeNearTargetWithoutHitting;
    bool bKeepTryingToFlipThrow;
    CombatProblematicTargets ProblematicFlipThrowTargets;
};

// src: PC_PDB_2019 0x1408467a0
void CombatBehaviorContextChargingMovement::Update()
{
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
    CombatHandlePtr<Actor> sptarget(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetTarget());

    if (spPriorityTarget)
    {
        CombatHandlePtr<Actor> spnewPriorityTarget(spPriorityTarget->SelectTarget());
        if (spnewPriorityTarget.pPointer && !spnewPriorityTarget.pPointer->IsDead(false) && !spnewPriorityTarget.pPointer->IsFleeing()
            && !(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetCombatState()->GetUnreachableTargetDistance(spnewPriorityTarget.pPointer) > 0.0f))
        {
            BGSWorldLocation attackerWorldLoc = spattacker.pPointer->GetWorldLocation();
            BGSWorldLocation targetWorldLoc = spnewPriorityTarget.pPointer->GetWorldLocation();
            if (targetWorldLoc.pSpace != attackerWorldLoc.pSpace)
                spPriorityTarget = 0;
        }
        else
        {
            spPriorityTarget = 0;
        }
    }

    float fRelentDistance = CombatAIFormulas::CalcRelentDistance(spattacker.pPointer, sptarget.pPointer);
    float fGoCloseDistance = CombatAIFormulas::CalcGoCloseIfNotHittingDistance(spattacker.pPointer, sptarget.pPointer);
    float fGoCloseDistanceSq = fGoCloseDistance * fGoCloseDistance;
    float fDistanceSq = spattacker.pPointer->GetDistanceSqFromReference(sptarget.pPointer, false, false, true);

    if (fDistanceSq <= fRelentDistance * fRelentDistance)
    {
        float fTime = appTimer_fDelta + fTimeInCloseProximityToTarget;
        fTimeInCloseProximityToTarget = fCombatChargingRelentTime_uValue_str < fTime ? fCombatChargingRelentTime_uValue_str : fTime;
    }
    else
    {
        float fTime = fTimeInCloseProximityToTarget - appTimer_fDelta;
        fTimeInCloseProximityToTarget = fTime >= 0.0f ? fTime : 0.0f;
    }

    if (fDistanceSq <= fGoCloseDistanceSq)
    {
        float fTime = appTimer_fDelta + fTimeNearTargetWithoutHitting;
        fTimeNearTargetWithoutHitting = fCombatChargingGoCloseIfNotHittingTime_uValue_str < fTime ? fCombatChargingGoCloseIfNotHittingTime_uValue_str : fTime;
    }
    else
    {
        float fTime = fTimeNearTargetWithoutHitting - appTimer_fDelta;
        fTimeNearTargetWithoutHitting = fTime < 0.0f ? 0.0f : fTime;
    }

    ProblematicFlipThrowTargets.Update();
}
}   // namespace ns_CombatBehaviorContextChargingMovement_Update
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140847270  game/ai/combat/CombatBehaviorChargingMovement.cpp:686
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorContextChargingMovement_CalcAOEAttackChance {
// src: PC_PDB_2019 0x140847270
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class HandleManager;
class CombatController;

// bsmain/bspointerhandle.h
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iBits(ahHandle.iBits) {}

    unsigned int iBits;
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
    T* m_pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};


// shared/tesforms/world/bgsworldlocation.h
class BGSWorldLocation
{
public:
    NiPoint3 Point;   // +00
    TESForm* pSpace;  // +10
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // Placeholders for the TESObjectREFR virtual slots this function does not use (keep the slot offsets).
    virtual void Unused250(), Unused258(), Unused260(), Unused268(), Unused270(), Unused278(), Unused280(), Unused288();
    virtual void Unused290(), Unused298(), Unused2A0(), Unused2A8(), Unused2B0(), Unused2B8(), Unused2C0(), Unused2C8();
    virtual void Unused2D0(), Unused2D8(), Unused2E0(), Unused2E8(), Unused2F0(), Unused2F8(), Unused300(), Unused308();
    virtual void Unused310(), Unused318(), Unused320(), Unused328(), Unused330(), Unused338(), Unused340(), Unused348();
    virtual void Unused350(), Unused358(), Unused360(), Unused368(), Unused370(), Unused378(), Unused380(), Unused388();
    virtual void Unused390(), Unused398(), Unused3A0(), Unused3A8(), Unused3B0(), Unused3B8(), Unused3C0(), Unused3C8();
    virtual void Unused3D0(), Unused3D8(), Unused3E0(), Unused3E8(), Unused3F0(), Unused3F8(), Unused400(), Unused408();
    virtual void Unused410(), Unused418(), Unused420(), Unused428(), Unused430(), Unused438(), Unused440(), Unused448();
    virtual void Unused450(), Unused458(), Unused460(), Unused468(), Unused470(), Unused478(), Unused480(), Unused488();
    virtual void Unused490(), Unused498(), Unused4A0(), Unused4A8(), Unused4B0(), Unused4B8(), Unused4C0(), Unused4C8();
    virtual void Unused4D0(), Unused4D8(), Unused4E0(), Unused4E8(), Unused4F0(), Unused4F8(), Unused500(), Unused508();
    virtual void Unused510(), Unused518(), Unused520(), Unused528(), Unused530(), Unused538(), Unused540(), Unused548();
    virtual void Unused550(), Unused558(), Unused560(), Unused568(), Unused570(), Unused578(), Unused580(), Unused588();
    virtual void Unused590(), Unused598(), Unused5A0(), Unused5A8(), Unused5B0(), Unused5B8(), Unused5C0(), Unused5C8();
    virtual void Unused5D0(), Unused5D8(), Unused5E0(), Unused5E8(), Unused5F0(), Unused5F8();
    virtual bool IsDead(bool abNotEssential) const;   // slot 192 (+0x600)
    BGSWorldLocation GetWorldLocation() const;
    float GetDistanceSqFromReference(const TESObjectREFR* apOther, bool abIgnoreZ, bool abUseCollisionCenter,
                                     bool abUseActorBounds) const;
};

class Actor : public TESObjectREFR
{
public:
    bool IsFleeing();
    const NiPoint3& GetLocationOnActor() const;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class HandleManager;
// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of each form.
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& arspObject)
    {
        uint32_t uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (static_cast<uint32_t>(arspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                arspObject = 0;
            }
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }

    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& arspObject)
    {
        uint32_t uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = rEntry.pObject;
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (static_cast<uint32_t>(arspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.iBits = 0;
                arspObject = 0;
            }
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;  // a null actor handle
// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahHandle) : pPointer(apPointer), hHandle(apPointer ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    T* pPointer;                 // +00
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spPointer);
        pPointer = spPointer;
    }

    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iBits)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};


// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];  // inline element storage used before the array grows
    } kData;
};


template<class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T)*N> > {};

template<class Key, class Value>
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
class CombatBehaviorThread;
class CombatEventSource
{
    template<class, class> friend class CombatBehaviorEventSink;
protected:
    void Unregister(unsigned int, const class CombatPtr&);
private:
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> Map;  // +00
    BSSpinLock Lock;                                                   // +30
    unsigned int uiRegisteredEvents;                                   // +38
    unsigned int uiModifiedCount;                                      // +3C
};

enum COMBAT_STANCE : int;

class CombatController : public CombatEventSource
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }

    class CombatState* GetCombatState() const { return pCombatState; }

    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedTarget, hTarget);
    }

    class CombatGroup* pCombatGroup;
    class CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
    class CombatBlackboard* pCombatBlackboard;
    class CombatBehaviorController* pBehaviorController;
    ActorHandle hAttacker;
    ActorHandle hTarget;
    ActorHandle hLastTarget;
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
struct CombatFlagsT
{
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

class CombatState
{
public:
    float GetUnreachableTargetDistance(Actor* apTarget) const;
};

class CombatAIFormulas
{
public:
    static float CalcRelentDistance(Actor* apAttacker, Actor* apTarget);
    static float CalcGoCloseIfNotHittingDistance(Actor* apAttacker, Actor* apTarget);
};

class CombatTargetLocation : public NiRefObject {};
class CombatTargetSelectorPreferred : public NiRefObject
{
public:
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual void Unused28();
    virtual ActorHandle SelectTarget();   // slot 6 (+0x30); src: map name CombatTargetSelector*::SelectTarget
};
class CombatTrackTargetAimController;
class CombatBehaviorContextCloseMovement
{
    NiPointer<CombatTrackTargetAimController> spAimController;
    NiPointer<CombatTargetLocation> spTargetLocation;
};

class CombatActorHitEvent;
class CombatMeleeAttackEvent;

class CombatProblematicTargets
{
public:
    void Update();
    class Target;
    BSTArray<Target> targets;
};

extern float appTimer_fDelta;
extern float fCombatChargingRelentTime_uValue_str;
extern float fCombatChargingGoCloseIfNotHittingTime_uValue_str;


class BSNavmeshInfo;
class BSPathingCell;


template <class T> struct BSTSmartPointerIntrusiveRefCount;

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};


class BSPathingStart
{
public:
    BSPathingLocation Location;              // +00
    float Tangent;                           // +30
};

class BSPathingGoal
{
public:
    NiPoint3 TargetPoint;                    // +00
    float fTargetAngleTolerance;             // +0c
    BSPathingLocation Location;              // +10
    float fZDelta;                           // +40
    float fGoalRadius;                       // +44
    float fNormalizedSpeedAtGoal;            // +48
};


class BSPathing
{
public:
    struct CheckLineOfSightFilter;
    bool CheckLineOfSightRadius(BSPathingLocation& arStart, BSPathingLocation& arEnd, float afRadius,
                                CheckLineOfSightFilter* apFilter, CheckLineOfSightFilter* apSecondFilter,
                                bool abUseFlightPath);
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const NiPoint3& arLocation, TESObjectREFR* apRef);
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;
extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

float Actor_GetWidth(const Actor* apActor);   // the actor's width
bool Actor_GetCurrentPathingRequest(const Actor* apActor, BSTSmartPointer<BSPathingRequest>& arspRequest);  // current pathing request

class CombatBehaviorContextChargingMovement : public CombatBehaviorContextCloseMovement,
    public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatActorHitEvent>,
    public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatMeleeAttackEvent>
{
public:
    float CalcAOEAttackChance() const;

    NiPointer<CombatTargetLocation> spChargeTargetLocation;
    ActorHandle hMoveTarget;
    NiPointer<CombatTargetSelectorPreferred> spPriorityTarget;
    AITimeStamp AllowFlipDynamicObject;
    AITimeStamp AllowRecheckNearDynamicObject;
    AITimeStamp AllowAOEAttack;
    AITimeStamp AllowSideswipe;
    AITimeStamp AllowChargeRoar;
    AITimeStamp AllowDisengage;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDynamicObjectThatTargetIsNear;
    float fTimeInCloseProximityToTarget;
    float fTimeNearTargetWithoutHitting;
    bool bKeepTryingToFlipThrow;
    CombatProblematicTargets ProblematicFlipThrowTargets;
};

extern float AITimer_fTimer;  // the current AI time
extern const float fCombatChargingAOEAttackRange_uValue_str;
extern const float fCombatChargingAOEAttackZRange_uValue_str;
extern const float real_3f800000;

// src: PC_PDB_2019 0x140847270
float CombatBehaviorContextChargingMovement::CalcAOEAttackChance() const
{
    float fChance = 0.0f;
    CombatHandlePtr<Actor> sptarget(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetTarget());
    if (sptarget.pPointer && !(AllowAOEAttack.fTimeStamp - AITimer_fTimer > 0.0f))
    {
        float fDistance = CombatBehaviorController_pCurrentThread->pController->pCombatController->GetCombatState()->GetUnreachableTargetDistance(sptarget.pPointer);
        if (fDistance > 0.0f && !(fDistance > fCombatChargingAOEAttackRange_uValue_str))
        {
            CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
            const NiPoint3& targetLoc = sptarget.pPointer->GetLocationOnActor();
            const NiPoint3& attackerLoc = spattacker.pPointer->GetLocationOnActor();
            if (!(fabsf(targetLoc.z - attackerLoc.z) > fCombatChargingAOEAttackZRange_uValue_str))
                fChance = real_3f800000;
        }
    }
    return fChance;
}
}   // namespace ns_CombatBehaviorContextChargingMovement_CalcAOEAttackChance
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1408474a0  game/ai/combat/CombatBehaviorChargingMovement.cpp:537
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorContextChargingMovement_CalcRelentChance {
// src: PC_PDB_2019 0x1408474a0
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class HandleManager;
class CombatController;

// bsmain/bspointerhandle.h
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iBits(ahHandle.iBits) {}

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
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
    T* m_pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};


// shared/tesforms/world/bgsworldlocation.h
class BGSWorldLocation
{
public:
    NiPoint3 Point;   // +00
    TESForm* pSpace;  // +10
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // Placeholders for the TESObjectREFR virtual slots this function does not use (keep the slot offsets).
    virtual void Unused250(), Unused258(), Unused260(), Unused268(), Unused270(), Unused278(), Unused280(), Unused288();
    virtual void Unused290(), Unused298(), Unused2A0(), Unused2A8(), Unused2B0(), Unused2B8(), Unused2C0(), Unused2C8();
    virtual void Unused2D0(), Unused2D8(), Unused2E0(), Unused2E8(), Unused2F0(), Unused2F8(), Unused300(), Unused308();
    virtual void Unused310(), Unused318(), Unused320(), Unused328(), Unused330(), Unused338(), Unused340(), Unused348();
    virtual void Unused350(), Unused358(), Unused360(), Unused368(), Unused370(), Unused378(), Unused380(), Unused388();
    virtual void Unused390(), Unused398(), Unused3A0(), Unused3A8(), Unused3B0(), Unused3B8(), Unused3C0(), Unused3C8();
    virtual void Unused3D0(), Unused3D8(), Unused3E0(), Unused3E8(), Unused3F0(), Unused3F8(), Unused400(), Unused408();
    virtual void Unused410(), Unused418(), Unused420(), Unused428(), Unused430(), Unused438(), Unused440(), Unused448();
    virtual void Unused450(), Unused458(), Unused460(), Unused468(), Unused470(), Unused478(), Unused480(), Unused488();
    virtual void Unused490(), Unused498(), Unused4A0(), Unused4A8(), Unused4B0(), Unused4B8(), Unused4C0(), Unused4C8();
    virtual void Unused4D0(), Unused4D8(), Unused4E0(), Unused4E8(), Unused4F0(), Unused4F8(), Unused500(), Unused508();
    virtual void Unused510(), Unused518(), Unused520(), Unused528(), Unused530(), Unused538(), Unused540(), Unused548();
    virtual void Unused550(), Unused558(), Unused560(), Unused568(), Unused570(), Unused578(), Unused580(), Unused588();
    virtual void Unused590(), Unused598(), Unused5A0(), Unused5A8(), Unused5B0(), Unused5B8(), Unused5C0(), Unused5C8();
    virtual void Unused5D0(), Unused5D8(), Unused5E0(), Unused5E8(), Unused5F0(), Unused5F8();
    virtual bool IsDead(bool abNotEssential) const;   // slot 192 (+0x600)
    BGSWorldLocation GetWorldLocation() const;
    float GetDistanceSqFromReference(const TESObjectREFR* apOther, bool abIgnoreZ, bool abUseCollisionCenter,
                                     bool abUseActorBounds) const;
};

class Actor : public TESObjectREFR
{
public:
    bool IsFleeing();
    const NiPoint3& GetLocationOnActor() const;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class HandleManager;
// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of each form.
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& arspObject)
    {
        uint32_t uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (static_cast<uint32_t>(arspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                arspObject = 0;
            }
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }

    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& arspObject)
    {
        uint32_t uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = rEntry.pObject;
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (static_cast<uint32_t>(arspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.iBits = 0;
                arspObject = 0;
            }
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;  // a null actor handle
// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahHandle) : pPointer(apPointer), hHandle(apPointer ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    T* pPointer;                 // +00
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spPointer);
        pPointer = spPointer;
    }

    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iBits)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};


// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];  // inline element storage used before the array grows
    } kData;
};


template<class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T)*N> > {};

template<class Key, class Value>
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
class CombatBehaviorThread;
class CombatEventSource
{
    template<class, class> friend class CombatBehaviorEventSink;
protected:
    void Unregister(unsigned int, const class CombatPtr&);
private:
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> Map;  // +00
    BSSpinLock Lock;                                                   // +30
    unsigned int uiRegisteredEvents;                                   // +38
    unsigned int uiModifiedCount;                                      // +3C
};

enum COMBAT_STANCE : int;

class CombatController : public CombatEventSource
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }

    class CombatState* GetCombatState() const { return pCombatState; }

    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedTarget, hTarget);
    }

    class CombatGroup* pCombatGroup;
    class CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
    class CombatBlackboard* pCombatBlackboard;
    class CombatBehaviorController* pBehaviorController;
    ActorHandle hAttacker;
    ActorHandle hTarget;
    ActorHandle hLastTarget;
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
struct CombatFlagsT
{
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

class CombatState
{
public:
    float GetUnreachableTargetDistance(Actor* apTarget) const;
};

class CombatAIFormulas
{
public:
    static float CalcRelentDistance(Actor* apAttacker, Actor* apTarget);
    static float CalcGoCloseIfNotHittingDistance(Actor* apAttacker, Actor* apTarget);
};

class CombatTargetLocation : public NiRefObject {};
class CombatTargetSelectorPreferred : public NiRefObject
{
public:
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual void Unused28();
    virtual ActorHandle SelectTarget();   // slot 6 (+0x30); src: map name CombatTargetSelector*::SelectTarget
};
class CombatTrackTargetAimController;
class CombatBehaviorContextCloseMovement
{
    NiPointer<CombatTrackTargetAimController> spAimController;
    NiPointer<CombatTargetLocation> spTargetLocation;
};

template <class Owner, class Event>
class CombatBehaviorEventSink
{
};
class CombatActorHitEvent;
class CombatMeleeAttackEvent;

class CombatProblematicTargets
{
public:
    void Update();
    class Target;
    BSTArray<Target> targets;
};

extern float appTimer_fDelta;
extern float fCombatChargingRelentTime_uValue_str;
extern float fCombatChargingGoCloseIfNotHittingTime_uValue_str;


class BSNavmeshInfo;
class BSPathingCell;


template <class T> struct BSTSmartPointerIntrusiveRefCount;

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount)) == 0)
            delete p;
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

// bspathfinding/bspathinglocation.h
class BSPathingLocation
{
public:
    BSPathingLocation();
    ~BSPathingLocation();

    NiPoint3 Location;                       // +00
    const BSNavmeshInfo* pNavMesh;           // +10
    const void* pNavMeshes;                  // +18
    BSPathingCell* spCell;                   // +20
    unsigned short usTriangle;               // +28
    unsigned char uiFlags;                   // +2a
    unsigned char uiClientData;              // +2b
};

class BSPathingStart
{
public:
    BSPathingLocation Location;              // +00
    float Tangent;                           // +30
};

class BSPathingGoal
{
public:
    NiPoint3 TargetPoint;                    // +00
    float fTargetAngleTolerance;             // +0c
    BSPathingLocation Location;              // +10
    float fZDelta;                           // +40
    float fGoalRadius;                       // +44
    float fNormalizedSpeedAtGoal;            // +48
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();

    BSPathingStart Start;                    // +10
    BSPathingGoal Goal;                      // +48
};

class BSPathing
{
public:
    struct CheckLineOfSightFilter;
    bool CheckLineOfSightRadius(BSPathingLocation& arStart, BSPathingLocation& arEnd, float afRadius,
                                CheckLineOfSightFilter* apFilter, CheckLineOfSightFilter* apSecondFilter,
                                bool abUseFlightPath);
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const NiPoint3& arLocation, TESObjectREFR* apRef);
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;
extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

float Actor_GetWidth(const Actor* apActor);   // the actor's width
bool Actor_GetCurrentPathingRequest(const Actor* apActor, BSTSmartPointer<BSPathingRequest>& arspRequest);  // current pathing request

class CombatBehaviorContextChargingMovement : public CombatBehaviorContextCloseMovement,
    public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatActorHitEvent>,
    public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatMeleeAttackEvent>
{
public:
    float CalcRelentChance(bool abCheckGoalTooCloseToTarget) const;

    NiPointer<CombatTargetLocation> spChargeTargetLocation;
    ActorHandle hMoveTarget;
    NiPointer<CombatTargetSelectorPreferred> spPriorityTarget;
    AITimeStamp AllowFlipDynamicObject;
    AITimeStamp AllowRecheckNearDynamicObject;
    AITimeStamp AllowAOEAttack;
    AITimeStamp AllowSideswipe;
    AITimeStamp AllowChargeRoar;
    AITimeStamp AllowDisengage;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDynamicObjectThatTargetIsNear;
    float fTimeInCloseProximityToTarget;
    float fTimeNearTargetWithoutHitting;
    bool bKeepTryingToFlipThrow;
    CombatProblematicTargets ProblematicFlipThrowTargets;
};

// src: PC_PDB_2019 0x1408474a0
float CombatBehaviorContextChargingMovement::CalcRelentChance(bool abCheckGoalTooCloseToTarget) const
{
    float fChance = 0.0f;
    bool bRelent = false;
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
    CombatHandlePtr<Actor> sptarget(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetTarget());

    if (fCombatChargingRelentTime_uValue_str > fTimeInCloseProximityToTarget)
    {
        if (abCheckGoalTooCloseToTarget)
        {
            BSTSmartPointer<BSPathingRequest> sprequest;
            if (spattacker.pPointer && sptarget.pPointer && Actor_GetCurrentPathingRequest(spattacker.pPointer, sprequest)
                && !((sprequest->Goal.Location.uiFlags & 2) > 0))
            {
                const NiPoint3& attackerLoc = spattacker.pPointer->GetLocationOnActor();
                const NiPoint3& targetLoc = sptarget.pPointer->GetLocationOnActor();
                float fWidth = Actor_GetWidth(sptarget.pPointer) + Actor_GetWidth(spattacker.pPointer);
                float fWidthSq = fWidth * fWidth;
                float fX = targetLoc.x - attackerLoc.x;
                float fY = targetLoc.y - attackerLoc.y;
                if (fX * fX + fY * fY < fWidthSq * 1.25f)
                {
                    float fGoalX = sprequest->Goal.Location.Location.x - targetLoc.x;
                    float fGoalY = sprequest->Goal.Location.Location.y - targetLoc.y;
                    if (fWidthSq > fGoalX * fGoalX + fGoalY * fGoalY)
                        bRelent = true;
                }
            }
        }
    }
    else
    {
        bRelent = true;
    }

    if (bRelent)
    {
        const NiPoint3& attackerLoc = spattacker.pPointer->GetLocationOnActor();
        const NiPoint3& targetLoc = sptarget.pPointer->GetLocationOnActor();
        NiPoint3 kDirection(targetLoc.x - attackerLoc.x, targetLoc.y - attackerLoc.y, 0.0f);
        float fTargetWidth = Actor_GetWidth(sptarget.pPointer);
        float fDistance = Actor_GetWidth(spattacker.pPointer) * 1.41421354f + fTargetWidth;
        kDirection.Unitize();
        kDirection *= fDistance;
        NiPoint3 kSide(kDirection.y, -kDirection.x, 0.0f);

        NiPoint3 escapePointA = attackerLoc + kDirection;
        NiPoint3 escapePointB1 = attackerLoc + kSide;
        NiPoint3 escapePointB2 = attackerLoc - kSide;

        BSPathingLocation pathingPointA = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(escapePointA, sptarget.pPointer);
        BSPathingLocation pathingPointB1 = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(escapePointB1, sptarget.pPointer);
        BSPathingLocation pathingPointB2 = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(escapePointB2, sptarget.pPointer);
        BSPathingLocation endPathingLocation;

        if (!BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->CheckLineOfSightRadius(pathingPointA, pathingPointB1, fTargetWidth, 0, 0, false)
            && !BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->CheckLineOfSightRadius(pathingPointA, pathingPointB2, fTargetWidth, 0, 0, false))
        {
            fChance = 1.0f;
        }
    }

    return fChance;
}
}   // namespace ns_CombatBehaviorContextChargingMovement_CalcRelentChance
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1408479b0  game/ai/combat/CombatBehaviorChargingMovement.cpp:710
namespace ns_CombatBehaviorContextChargingMovement_CheckShouldFlipThrow {
template <class T> class NiPointer {
public:
    T *ptr;
    NiPointer() : ptr(0) {}
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }
    void reset() {
        if (ptr) {
            NiPointer previous;
            previous.ptr = ptr;
            ptr = 0;
        }
    }
    NiPointer &operator=(T *p) {
        if (ptr != p) {
            T *old = ptr;
            if (p)
                p->IncRefCount();
            ptr = p;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
    unsigned state;
    BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ReferenceHandle;
template <class T, class Handle>
static __forceinline bool ResolveHandle(const Handle &handle, NiPointer<T> &out, ReferenceHandle *mutableHandle) {
    if (handle.iBits) {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned age = handle.iBits & 0x3e00000;
        HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        out = static_cast<T *>(entry.object);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (out.ptr->m_uiRefCount >> 11) != index) {
            if (mutableHandle)
                mutableHandle->iBits = 0;
            out = 0;
        }
    } else
        out.reset();
    return out.ptr != 0;
}
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &handle, NiPointer<Actor> &out) {
    return ResolveHandle(handle, out, 0);
}
// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ReferenceHandle &handle, NiPointer<TESObjectREFR> &out) {
    return ResolveHandle(handle, out, &handle);
}
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

struct ActorSource {
    Actor *direct;
    ActorHandle handle;
    ActorSource(Actor *ptr, const ActorHandle &h) : direct(ptr) { handle.iBits = (ptr ? BSUntypedPointerHandle_21_5_hNull : h).iBits; }
};
struct ActorRef {
    NiPointer<Actor> held;
    Actor *actor;
    explicit ActorRef(const ActorSource &source) {
        if (source.handle.iBits) {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle, held);
            actor = held.ptr;
        } else {
            actor = source.direct;
        }
    }
};

class BGSWorldLocation {
public:
    NiPoint3 Point;
    TESForm *pSpace;
};
// GetWorldLocation returns a class through the buffer following the receiver.
extern BGSWorldLocation *TESObjectREFR_GetWorldLocation(const TESObjectREFR *, BGSWorldLocation *);
class BGSKeyword;
struct CombatGroup {
    char state[0x18];
    unsigned targetCount;
};
// The shared primary table stops before slot 242. This call takes the actor and returns its group.
struct ActorVirtuals {
    void (*otherMethods[242])();
    CombatGroup *(*GetCombatGroup)(Actor *);
};
static inline CombatGroup *GetCombatGroup(Actor *actor) {
    return (*reinterpret_cast<ActorVirtuals **>(actor))->GetCombatGroup(actor);
}
// Slot one on the keyword base tests the supplied keyword and optional context.
struct KeywordVirtuals {
    void (*destructor)();
    bool (*HasKeyword)(const IKeywordFormBase *, const BGSKeyword *, void *);
};
static inline bool Matches(const IKeywordFormBase *base, const BGSKeyword *keyword) {
    return (*reinterpret_cast<const KeywordVirtuals *const *>(base))->HasKeyword(base, keyword, 0);
}
static inline bool HasFlag(const TESForm *form, unsigned bit) {
    return ((form->iFormFlags >> bit) & 1) != 0;
}
class CombatState {
public:
    char state[0x22];
    bool bTargetKnown;
    float GetUnreachableTargetDistance(Actor *apTarget) const;
};
class CombatController {
public:
    char behaviorState[0x48];
    CombatState *pCombatState;
    CombatState *GetState() { return pCombatState; }
    char steering[0x18];
    ActorHandle hAttacker, hTarget;
    char actorState[0x108];
    Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
    char state[0x68];
    CombatController *pCombatController;
};
struct CombatBehaviorThread {
    char stackAndExecutionState[0x158];
    CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
static inline CombatController *GetController() {
    return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}
struct ReadGuard {
    BSReadWriteLock *lock;
    ReadGuard(BSReadWriteLock &l) : lock(&l) { lock->LockForRead(); }
    ~ReadGuard() {
        if (lock)
            lock->UnlockRead();
    }
};
struct LockedReferences {
    BSReadWriteLock lock;
    void *owner;
    void *collection;
};
struct LoadedReferences {
    char state[0x1f8];
    LockedReferences references;
};
extern LoadedReferences *pLoadedReferenceCollection;
extern BGSKeyword *KeywordCanBeThrownDO_SC_pForm;
extern float fCombatChargingHealthLow_uValue_str, AITimer_fTimer, fCombatChargingFlipThrowCheckTime_uValue_str, fCombatChargingFlipThrowCheckRadius_uValue_str, fCombatChargingFlipThrowCheckVeryNearRadius_uValue_str;
// The two direct actor calls take the receiver first. The shared class omits these methods.
extern unsigned char Actor_GetMobilityCrippled(const Actor *self);     // GetMobilityCrippled
extern float Actor_GetHealthPercentage(const Actor *self);             // GetHealthPercentage
extern bool BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_IsValid(const ReferenceHandle &aHandle); // IsValid
class CombatAnimation {
public:
    enum ANIM { FlipThrow = 27 };
    static bool CanExecute(Actor *apActor, ANIM aeAnim);
};
class CombatAIFormulas {
public:
    static unsigned CalcThrowMaxTargets(Actor *apActor);
};
class CombatUtilities {
public:
    static float CalculateDistanceSquared(const TESObjectREFR *apRef1, const TESObjectREFR *apRef2);
};
static inline bool HasEnoughHealth(const Actor *actor, float minimum) {
    return Actor_GetHealthPercentage(actor) > minimum;
}
static inline bool IsWithinRadius(const TESObjectREFR *reference, const Actor *actor, float radius) {
    float distance = CombatUtilities::CalculateDistanceSquared(reference, actor);
    return !(distance > radius * radius);
}
class CombatBehaviorContextChargingMovement;
struct NearbyObjectSearch {
    BGSKeyword *&throwable;
    CombatBehaviorContextChargingMovement *context;
    const float &radius;
    const bool &targetMustBeOnOtherSide;
    const BGSWorldLocation &attacker;
    const BGSWorldLocation &target;
    float &closestDistSqr;
    bool &result;
};
// The visitor receives the collection and a block of eight captures.
extern void BSTScatterTableBase_ForEachImpl_lambda_38c8ef60(void *, const NearbyObjectSearch &);
class CombatBehaviorContextChargingMovement {
public:
    char movementState[0x30];
    AITimeStamp AllowFlipDynamicObject, AllowRecheckNearDynamicObject;
    AITimeStamp AllowAOEAttack, AllowSideswipe, AllowChargeRoar, AllowDisengage;
    ReferenceHandle hDynamicObjectThatTargetIsNear;
    float fTimeInCloseProximityToTarget, fTimeNearTargetWithoutHitting;
    bool bKeepTryingToFlipThrow;
    bool CheckShouldFlipThrow(bool);
};
// src: PC_PDB_2019 0x1408479b0
bool CombatBehaviorContextChargingMovement::CheckShouldFlipThrow(bool abVeryNear) {
    bool bresult = false;
    CombatController *controller = GetController();
    ActorRef spattacker(ActorSource(controller->spCachedAttacker, ActorHandle(controller->hAttacker)));
    Actor *attacker = spattacker.actor;
    if (attacker && GetController()->pCombatState->bTargetKnown && !Actor_GetMobilityCrippled(attacker) &&
        CombatAnimation::CanExecute(attacker, CombatAnimation::FlipThrow)) {
        CombatGroup *group = GetCombatGroup(attacker);
        const unsigned count = group ? group->targetCount : 0;
        if (!group || count <= CombatAIFormulas::CalcThrowMaxTargets(attacker)) {
            if (abVeryNear || HasEnoughHealth(attacker, fCombatChargingHealthLow_uValue_str)) {
                bresult = bKeepTryingToFlipThrow && BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_IsValid(hDynamicObjectThatTargetIsNear);
                controller = GetController();
                ActorRef sptarget(ActorSource(controller->spCachedTarget, ActorHandle(controller->hTarget)));
                Actor *target = sptarget.actor;
                if (!(AllowFlipDynamicObject.fTimeStamp - AITimer_fTimer > 0) && target) {
                    if (!(AllowRecheckNearDynamicObject.fTimeStamp - AITimer_fTimer > 0)) {
                        AllowRecheckNearDynamicObject.fTimeStamp = fCombatChargingFlipThrowCheckTime_uValue_str + AITimer_fTimer;
                        float fradiusBase = fCombatChargingFlipThrowCheckRadius_uValue_str;
                        float radius = abVeryNear ? fCombatChargingFlipThrowCheckVeryNearRadius_uValue_str : fradiusBase;
                        float fclosestDistSqr = fradiusBase * fradiusBase;
                        BGSWorldLocation worldLocTarget;
                        TESObjectREFR_GetWorldLocation(target, &worldLocTarget);
                        BGSWorldLocation worldLocAttacker;
                        TESObjectREFR_GetWorldLocation(attacker, &worldLocAttacker);
                        bool btargetMustBeOnOtherSide =
                            GetController()->GetState()->GetUnreachableTargetDistance(target) <= 0;
                        BGSKeyword *pthrowable = KeywordCanBeThrownDO_SC_pForm;
                        NearbyObjectSearch search = {
                            pthrowable,       this,           radius,          btargetMustBeOnOtherSide,
                            worldLocAttacker, worldLocTarget, fclosestDistSqr, bresult};
                        LockedReferences *refs = &pLoadedReferenceCollection->references;
                        ReadGuard guard(refs->lock);
                        BSTScatterTableBase_ForEachImpl_lambda_38c8ef60(&refs->collection, search);
                    } else {
                        ReferenceHandle &objectHandle = hDynamicObjectThatTargetIsNear;
                        NiPointer<TESObjectREFR> spref;
                        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(objectHandle, spref);
                        TESObjectREFR *reference = spref.ptr;
                        if (reference) {
                            if (!HasFlag(reference, 11) && !HasFlag(reference, 5) &&
                                IsWithinRadius(reference, attacker, fCombatChargingFlipThrowCheckRadius_uValue_str) &&
                                Matches(reference, KeywordCanBeThrownDO_SC_pForm))
                                bresult = true;
                            else {
                                objectHandle.iBits = BSUntypedPointerHandle_21_5_hNull.iBits;
                                bKeepTryingToFlipThrow = false;
                            }
                        }
                    }
                }
            }
        }
    }
    return bresult;
}
}   // namespace ns_CombatBehaviorContextChargingMovement_CheckShouldFlipThrow

// @f4 0x140848d90  game/ai/combat/CombatBehaviorChargingMovement.cpp:1677
namespace ns_CombatBehaviorSideswipe_Update {
// CombatBehaviorSideswipe::Update (0x140848d90, 966 bytes).
// src: PC_PDB_2019 0x140848d90
//
// One behaviour step of the sideswipe action: the aim controller is pointed at the attacker's
// current attack (a power attack aims differently from an ordinary one), the location search
// result is handed to the charging movement context while the path is still searching, and the
// action fails and ascends when the context no longer allows a sideswipe, when the path failed
// (the unreachable distance of its destination is then recorded on the combat state) or when the
// path is no longer moving the actor close enough to its target.



// src: PC_PDB_2019 NiPointer<Actor>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer() { }

    __forceinline NiPointer& operator=(T* apObject)
    {
        T* const pOld = m_pObject;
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

    T* operator->() const { return m_pObject; }

    T* m_pObject;

private:
    NiPointer(const NiPointer&);
};

// A smart pointer that releases its object when the step that holds it ends.
template <class T>
class NiPointerHolder : public NiPointer<T>
{
public:
    ~NiPointerHolder()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }
};

template <unsigned int FREE_LIST_BITS, unsigned int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() { }
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) { }
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }

    unsigned int iBits;
};


class Actor;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// The handle manager resolves a handle into a smart pointer: it touches the handle and the smart
// pointer it is given and nothing else, so the holder an action keeps for the length of one
// behaviour step stays private to that action.
__declspec(noalias) bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& arHandle, NiPointer<Actor>& arspOut);


// src: PC_PDB_2019 BGSWorldLocation  (shared/tesforms/world/bgsworldlocation.h)
class TESForm;

class BGSWorldLocation
{
public:
    BGSWorldLocation(const BSPathingLocation& arLocation);

    NiPoint3 Point;
    TESForm* pSpace;
};

// src: modding community form layout
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    TESFileArray* pSourceFiles;
    unsigned int uiFormFlags;
    unsigned int uiFormID;
    unsigned short usInGameFormFlags;
    unsigned char ucFormType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class BGSAttackData : public NiRefObject
{
public:
    std::aligned_storage<0x18, 8>::type AttackData;          // +0x010
    __forceinline bool QSideswipeAttack() const
    {
        return ((uiAttackDataFlags >> 2) & 1) != 0;
    }

    unsigned int uiAttackDataFlags;                          // +0x028 (bit 2: a sideswipe)
};

class Actor : public TESObjectREFR
{
public:
    const NiPointer<BGSAttackData>& GetCurrentAttackData() const;

    std::aligned_storage<0x100, 8>::type ActorData;          // +0x030
    unsigned int uiActorFlagsLow : 25;                       // +0x130
    unsigned int eAttackState : 3;
    unsigned int uiActorFlagsHigh : 4;
};

class CombatState
{
public:
    void ModifyUnreachableTargetDistance(Actor* apTarget, const BGSWorldLocation& arLocation,
                                         float afDistance, bool abAdd);
};

class CombatTargetLocation : public NiRefObject
{
};

class CombatTargetLocationSearch : public NiRefObject
{
public:
    std::aligned_storage<0x50, 8>::type SearchData;          // +0x010
    float fMaxDistance;                                      // +0x060
};

class CombatTargetLocationSearchResult : public NiRefObject
{
public:
    bool GetResult(NiPointer<CombatTargetLocation>& arspLocation);
};

class CombatChargingSearchData : public NiRefObject
{
};

class CombatDisableAimController : public NiRefObject
{
public:
    std::aligned_storage<0x18, 8>::type ControllerData;      // +0x010
    unsigned int uiAimMode;                                  // +0x028
    unsigned int uiAimModeGoal;                              // +0x02c
};

// src: PC_PDB_2019 0x1411d8f80
class BSPathingRequest;

class CombatPath : public NiRefObject
{
public:
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;
    virtual bool GetPathDistance(float& arfDistance) const;
    virtual bool CalculatePathLocation(float afDistance, NiPoint3& arLocation) const;
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void Unk_008();
    virtual void Unk_009();
    virtual void Unk_010();
    virtual void CheckFinalPathSegment();
    virtual void Unk_012();
    virtual void Unk_013();
    virtual void Unk_014();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual const BSPathingRequest* QPathingRequest() const;

    unsigned int uiRequestID;                                // +0x010
    unsigned int eState;                                     // +0x014
    unsigned int eSearchState;                               // +0x018
};


class BSPathingRequest
{
public:
    std::aligned_storage<0x58, 8>::type RequestData;         // +0x000
    BSPathingLocation kDestination;                          // +0x058
};

class CombatController
{
public:
    std::aligned_storage<0x48, 8>::type ContextData;         // +0x000
    CombatState* pCombatState;                               // +0x048
    std::aligned_storage<0x18, 8>::type ContextData050;      // +0x050
    ActorHandle hAttacker;                                   // +0x068
    ActorHandle hTarget;                                     // +0x06c
    std::aligned_storage<0x108, 8>::type ContextData070;     // +0x070
    Actor* spCachedAttacker;                                  // +0x178
    Actor* spCachedTarget;                                    // +0x180
};

class CombatBehaviorController
{
public:
    std::aligned_storage<0x68, 8>::type BehaviorData;        // +0x000
    CombatController* pCombatController;                       // +0x068
};

// One context on the behaviour thread's context stack: where the context's data sits in the
// thread's context buffer.
class CombatBehaviorContextEntry
{
public:
    unsigned long long uiContextType;                        // +0x000
    unsigned int uiContextOffset;                            // +0x008
    unsigned int uiContextSize;                              // +0x00c
};

class CombatBehaviorContextStack
{
public:
    char* pBuffer;                                           // +0x000
    unsigned long long uiBufferSize;                         // +0x008
    unsigned int uiCapacityAndLocal;                         // +0x010 (bit 31: entries are local)
    unsigned int uiEntryCount;                               // +0x014
    CombatBehaviorContextEntry* pEntries;                    // +0x018 (the local entries, when
                                                             //         bit 31 of the capacity is set)
};

// src: PC_PDB_2019 0x1410c7be0
class CombatBehaviorThread
{
public:
    void SetFailed(bool abFailed);
    void Ascend();

    std::aligned_storage<0x128, 8>::type ThreadData;         // +0x000
    CombatBehaviorContextStack* pContextStack;               // +0x128
    unsigned long long uiContextIndex;                       // +0x130
    std::aligned_storage<0x20, 8>::type ThreadData138;       // +0x138
    CombatBehaviorController* pContextData;                 // +0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// The null actor handle, the sideswipe switch, the path failure allowance, the current AI time
// and the time in close proximity a sideswipe needs.
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
extern bool bCombatChargingAimPowerAttacks_uValue_str;
extern const unsigned int uiCombatChargingRepathThresholdFail_uValue_str;
extern const float AITimer_fTimer;
extern const float fCombatChargingSideswipeRelentTime_uValue_str;

class CombatTrackTargetAimController;
class CombatActorHitEvent;
class CombatMeleeAttackEvent;
class CombatNonSupportContactEvent;



class AITimeStamp
{
public:
    float fTime;
};

// src: PC_PDB_2019 CombatBehaviorContextCloseMovement  (game/ai/combat/combatbehaviorclosemovement.h)
class CombatBehaviorContextCloseMovement : public CombatBehaviorContext<CombatBehaviorContextCloseMovement>
{
public:
    NiPointer<CombatTrackTargetAimController> spAimController;      // +0x000
    NiPointer<CombatTargetLocation> spTargetLocation;               // +0x008
};

// src: PC_PDB_2019 CombatBehaviorContextChargingMovement
// (game/ai/combat/combatbehaviorchargingmovement.h)
class CombatBehaviorContextChargingMovement :
    public CombatBehaviorContextCloseMovement,
    public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatActorHitEvent>,
    public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatMeleeAttackEvent>
{
public:
    bool QCanSideswipe() const;
    bool CheckMoveTarget() const;

    NiPointer<CombatTargetLocation> spChargeTargetLocation;         // +0x018
    ActorHandle hMoveTarget;                                        // +0x020
    NiPointer<Actor> spPriorityTarget;                              // +0x028
    AITimeStamp AllowFlipDynamicObject;                             // +0x030
    AITimeStamp AllowRecheckNearDynamicObject;                      // +0x034
    AITimeStamp AllowAOEAttack;                                     // +0x038
    AITimeStamp AllowSideswipe;                                     // +0x03c
    AITimeStamp AllowChargeRoar;                                    // +0x040
    AITimeStamp AllowDisengage;                                     // +0x044
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDynamicObjectThatTargetIsNear;
    float fTimeInCloseProximityToTarget;                            // +0x04c
    float fTimeNearTargetWithoutHitting;                            // +0x050
    bool bKeepTryingToFlipThrow;                                    // +0x054
    CombatProblematicTargets ProblematicFlipThrowTargets;           // +0x058
};

// An actor named by the context: its cached pointer, and the handle to resolve when there is none.
struct CombatActorRef
{
    CombatActorRef(Actor* apActor, const ActorHandle& arhContext)
        : pActor(apActor), hActor(apActor ? BSUntypedPointerHandle_21_5_hNull : arhContext)
    {
    }

    Actor* pActor;
    ActorHandle hActor;
};

// An actor held for the length of a behaviour step: the smart pointer that keeps a resolved actor
// alive, and the pointer to use (the resolved one, or the context's cached one).
struct CombatActorPtr
{
    NiPointer<Actor> spActor;
    Actor* pActor;
};

class CombatBehaviorAccessors
{
public:
    static ActorHandle GetAttackerHandle()
    {
        return CombatBehaviorController_pCurrentThread->pContextData->pCombatController->hAttacker;
    }
    static Actor* GetCachedAttacker()
    {
        return CombatBehaviorController_pCurrentThread->pContextData->pCombatController->spCachedAttacker;
    }
    static CombatState* GetCombatState()
    {
        return CombatBehaviorController_pCurrentThread->pContextData->pCombatController->pCombatState;
    }

    __forceinline static Actor* GetAttacker(CombatActorPtr& arAttacker)
    {
        const ActorHandle hContext = GetAttackerHandle();
        const CombatActorRef kRef(GetCachedAttacker(), hContext);
        Actor* pAcquired = 0;
        arAttacker.spActor.m_pObject = 0;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(kRef.hActor, arAttacker.spActor);
            pAcquired = arAttacker.spActor.m_pObject;
            arAttacker.pActor = pAcquired;
        }
        else
        {
            arAttacker.pActor = kRef.pActor;
        }
        return pAcquired;
    }

    // The context of the behaviour node the thread is running, in the thread's context buffer.
    __forceinline static CombatBehaviorContextChargingMovement* GetCurrentContext()
    {
        CombatBehaviorThread* const pThread = CombatBehaviorController_pCurrentThread;
        CombatBehaviorContextStack* const pStack = pThread->pContextStack;
        const unsigned long long uiContext = pThread->uiContextIndex;
        const CombatBehaviorContextEntry* const pEntries =
            (pStack->uiCapacityAndLocal & 0x80000000) != 0
                ? reinterpret_cast<const CombatBehaviorContextEntry*>(&pStack->pEntries)
                : pStack->pEntries;
        return reinterpret_cast<CombatBehaviorContextChargingMovement*>(
            pStack->pBuffer +
            pEntries[static_cast<unsigned int>(uiContext)].uiContextOffset);
    }
};

template <class TContext, class TAction>
class CombatBehaviorContextChild
{
public:
    TContext* GetContext() const;
};

template <class TContext>
class CombatBehaviorContextAction :
    public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};

// src: PC_PDB_2019 CombatBehaviorSideswipe  (game/ai/combat/combatbehaviorchargingmovement.h)
class CombatBehaviorSideswipe :
    public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement>,
    public CombatBehaviorEventSink<CombatBehaviorSideswipe, const CombatNonSupportContactEvent>
{
public:
    void Update();
    void Enter();

    NiPointer<CombatPath> spPath;                                               // +0x008
    NiPointer<CombatDisableAimController> spAimController;                      // +0x010
    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;               // +0x018
    NiPointer<CombatTargetLocationSearchResult> spTargetLocationSearchResult;   // +0x020
    NiPointer<CombatChargingSearchData> spSearchData;                           // +0x028
    unsigned int uiConsecutiveSideswipePathFailures;                            // +0x030
};

// src: PC_PDB_2019 0x140848d90
void CombatBehaviorSideswipe::Update()
{
    spPath->Update();

    if (bCombatChargingAimPowerAttacks_uValue_str && spAimController.m_pObject)
    {
        bool bPowerAttack = false;
        CombatActorPtr spattacker;
        Actor* const pAcquiredAttacker = CombatBehaviorAccessors::GetAttacker(spattacker);

        if (spattacker.pActor)
        {
            const unsigned int eAttackState = spattacker.pActor->eAttackState;
            if (eAttackState != 0 && eAttackState != 4)
            {
                const NiPointer<BGSAttackData>& spAttackData =
                    spattacker.pActor->GetCurrentAttackData();
                bPowerAttack = spAttackData.m_pObject != 0 &&
                               spAttackData.m_pObject->QSideswipeAttack();
            }
        }

        CombatDisableAimController* const pAimController = spAimController.m_pObject;
        const unsigned int uiAimMode = bPowerAttack ? 2 : 6;
        pAimController->uiAimMode = uiAimMode;
        pAimController->uiAimModeGoal = uiAimMode;

        if (pAcquiredAttacker)
            pAcquiredAttacker->DecRefCount();
    }

    NiPointerHolder<CombatTargetLocation> sptargetLocation;
    sptargetLocation.m_pObject = 0;

    const CombatPath* const pPath = spPath.m_pObject;
    if (pPath->eSearchState == 1 || pPath->eSearchState == 7)
    {
        const unsigned int uiState = pPath->eState;
        if (uiState != 1 && uiState != 3 && uiState != 7 && uiState != 9)
        {
            if (spTargetLocationSearchResult->GetResult(sptargetLocation))
            {
                CombatTargetLocation* const pTargetLocation = sptargetLocation.m_pObject;
                CombatBehaviorAccessors::GetCurrentContext()->spChargeTargetLocation =
                    pTargetLocation;
            }
        }
    }

    if (!CombatBehaviorAccessors::GetCurrentContext()->QCanSideswipe())
    {
        CombatBehaviorThread* const pThread = CombatBehaviorController_pCurrentThread;
        pThread->SetFailed(true);
        pThread->Ascend();
    }
    else if (spPath->eState == 6)
    {
        if (++uiConsecutiveSideswipePathFailures <= uiCombatChargingRepathThresholdFail_uValue_str)
        {
            CombatBehaviorContextChargingMovement* const pContext = GetContext();
            if (pContext->AllowSideswipe.fTime - AITimer_fTimer <= 0.0f && pContext->QCanSideswipe())
            {
                Enter();
                return;
            }
        }

        spSearchData = 0;
        const BGSWorldLocation kDestination(spPath->QPathingRequest()->kDestination);
        CombatBehaviorAccessors::GetCombatState()->ModifyUnreachableTargetDistance(
            0, kDestination, spTargetLocationSearch->fMaxDistance, true);
        CombatBehaviorThread* const pThread = CombatBehaviorController_pCurrentThread;
        pThread->SetFailed(true);
        pThread->Ascend();
    }
    else
    {
        const CombatPath* __restrict pFailedPath = spPath.m_pObject;
        if (pFailedPath->eState - 1 <= 3 && GetContext()->CheckMoveTarget() &&
            fCombatChargingSideswipeRelentTime_uValue_str > GetContext()->fTimeInCloseProximityToTarget)
        {
            if (spPath->eState == 2)
                uiConsecutiveSideswipePathFailures = 0;
            return;
        }

        spSearchData = 0;
        CombatBehaviorController_pCurrentThread->Ascend();
    }
}
}   // namespace ns_CombatBehaviorSideswipe_Update

// @f4 0x140851440  game/ai/combat/CombatBehaviorChargingMovement.cpp:755
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorChargingMovement_lambda_38c8ef60_operator_call {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
struct TargetHandle : RefHandle {
  TargetHandle(const RefHandle &src) { iBits = src.iBits; }
  TargetHandle(const TargetHandle &src) { iBits = src.iBits; }
};
static inline bool HasFormFlag(const TESForm &form, unsigned bit) {
  return ((form.iFormFlags >> bit) & 1u) != 0;
}
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  void Set(T *value) {
    T *old = m_pObject;
    if (value != old) {
      if (value)
        value->IncRefCount();
      m_pObject = value;
      if (old)
        old->DecRefCount();
    }
  }
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &result) {
    unsigned bits = aHandle.iBits;
    if (bits) {
      unsigned index = bits & 0x1fffff;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      result.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || ((entry.state ^ bits) & 0x3e00000) ||
          (result.m_pObject->m_uiRefCount >> 11) != index) {
        aHandle.iBits = 0;
        result.Set(0);
      }
    } else
      result.Set(0);
    return result.m_pObject != 0;
  }
};
struct ReferenceMethods {
  void *earlier[140];
  NiAVObject *(*Get3D)(TESObjectREFR *);
};
struct KeywordView {
  virtual ~KeywordView();
  virtual bool HasKeyword(const BGSKeyword *, void *) const = 0;
};
struct ChargingState {
  char chargingData[0x48];
  RefHandle selected;
  char selectionData[12];
  char problematicTargets[1];
  bool contains(TargetHandle h) const;
};
extern bool CombatProblematicTargets_QContains(const void *, TargetHandle) throw();
inline bool ChargingState::contains(TargetHandle h) const {
  return CombatProblematicTargets_QContains(problematicTargets, h);
}
extern bhkNPCollisionObject *bhkUtilFunctions_FindFirstCollisionObject(NiAVObject *) throw();
extern BGSWorldLocation *TESObjectREFR_GetWorldLocation(const TESObjectREFR *,
                                       BGSWorldLocation *) throw();
extern float TESObjectREFR_GetModelBoundSize(const TESObjectREFR *) throw();
extern float NiPoint3_GetZAngleFromVector(const NiPoint3 *) throw();
extern float GetAngleDelta(float, float) throw();
extern const float fCombatChargingFlipThrowMaxDegrees_uValue_str, DEG_TO_RAD_CombatBehaviorChargingMovement;

struct lambda_38c8ef606d2f3268bc0c6a6be8487a4d {
  BGSKeyword **keyword;
  ChargingState *charging;
  float *radius;
  bool *testHeading;
  BGSWorldLocation *attacker;
  BGSWorldLocation *target;
  float *closest;
  bool *found;
  int operator()(void *, RefHandle &ahRef) const;
};
// src: PC_PDB_2019 0x140851440
int lambda_38c8ef606d2f3268bc0c6a6be8487a4d::operator()(
    void *, RefHandle &ahRef) const {
  NiPointer<TESObjectREFR> spref;
  BSPointerHandleManagerInterface<TESObjectREFR,
                                  HandleManager>::GetSmartPointer(ahRef, spref);
  TESObjectREFR *ref = spref.m_pObject;
  if (!ref)
    return 1;
  if (HasFormFlag(*ref, 11) || HasFormFlag(*ref, 5))
    return 1;
  const BGSKeyword *expected = *keyword;
  IKeywordFormBase *form = ref;
  if (!reinterpret_cast<const KeywordView *>(form)->HasKeyword(expected, 0))
    return 1;
  if (charging->contains(ahRef))
    return 1;
  NiAVObject *model =
      (*reinterpret_cast<const ReferenceMethods *const *>(ref))->Get3D(ref);
  if (!model || !bhkUtilFunctions_FindFirstCollisionObject(model))
    return 1;
  BGSWorldLocation worldLocObject;
  TESObjectREFR_GetWorldLocation(ref, &worldLocObject);
  float range = TESObjectREFR_GetModelBoundSize(ref) + *radius;
  if (*testHeading) {
    const NiPoint3 &attackerPoint = attacker->Point;
    const NiPoint3 &targetPoint = target->Point;
    NiPoint3 attackerToObject = worldLocObject.Point - attackerPoint;
    NiPoint3 objecttoTarget = targetPoint - worldLocObject.Point;
    bool validAngle = true;
    if ((attackerToObject.x || attackerToObject.y) &&
        (objecttoTarget.x || objecttoTarget.y)) {
      float delta = GetAngleDelta(NiPoint3_GetZAngleFromVector(&attackerToObject),
                                  NiPoint3_GetZAngleFromVector(&objecttoTarget));
      validAngle = DEG_TO_RAD_CombatBehaviorChargingMovement * fCombatChargingFlipThrowMaxDegrees_uValue_str >= fabsf(delta);
    }
    if (!validAngle)
      return 1;
  }
  if (worldLocObject.GetDistanceSquared(*target) <= range * range) {
    float distance = worldLocObject.GetDistanceSquared(*attacker);
    if (distance <= *closest) {
      *closest = distance;
      charging->selected = ahRef;
      *found = true;
    }
  }
  return 1;
}
}   // namespace ns_CombatBehaviorChargingMovement_lambda_38c8ef60_operator_call
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14087f790  game/ai/combat/CombatSharedPath.inl:446
namespace ns_CombatSharedPathT_CombatCoveredPath_UpdatePartner {
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  uint32_t iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The static lookup receives the mutable handle and output pointer by reference.
// @f4-second-body 0x140023740
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<Actor *>(static_cast<BSHandleRefObject *>(rEntry.spPointer));
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

class CombatActorPtr {
public:
  NiPointer<Actor> spHeld;
  Actor *pActor;
  explicit CombatActorPtr(ActorHandle hActor) {
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(hActor, spHeld);
    pActor = spHeld;
  }
};

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
extern float AITimer_fTimer;
template <class T> class CombatFlagsT {
public:
  T iFlags;
};
class BSPathingRequest {
public:
  // The release passes the delete flag to the first virtual slot.
  virtual void *DestroyInPlace(unsigned);
  long uiRefCount;
};
class BSPathingSolution;
extern void BSPathingSolution_dtor(BSPathingSolution *);
// The location copy and both destructor calls are out of line.
extern void BSPathingLocation_ctor_2(BSPathingLocation *self, const BSPathingLocation &other);
extern void BSPathingLocation_dtor(BSPathingLocation *self);
class BSPathingSolution {
public:
  long uiRefCount;
  char pathState[0x90 - 4];
  BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
  void Destroy() {
    BSPathingSolution_dtor(this);
    MemoryManager::Instance().Deallocate(this, false);
  }
  const NiPoint3 *firstLocation() const {
    if (!CurrentPathingNodes.size)
      return nullptr;
    return &static_cast<const BSPathingNode *>(CurrentPathingNodes.data)->Location.Location;
  }
};
template <> class BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> {
public:
  BSPathingSolution *ptr;
  BSTSmartPointer(BSPathingSolution *p = 0) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->uiRefCount);
  }
  ~BSTSmartPointer() {
    BSPathingSolution *p = ptr;
    if (p && !_InterlockedDecrement(&p->uiRefCount))
      p->Destroy();
  }
};
template <> class BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> {
public:
  BSPathingRequest *ptr;
  BSTSmartPointer(BSPathingRequest *p) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->uiRefCount);
  }
  ~BSTSmartPointer() {
    BSPathingRequest *p = ptr;
    if (p && !_InterlockedDecrement(&p->uiRefCount))
      p->DestroyInPlace(1);
  }
};
typedef BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> SolutionPtr;
typedef BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> RequestPtr;
class CombatPathingSolution {
public:
  SolutionPtr spPath;
  float fPosition;
  CombatPathingSolution(BSPathingSolution *p) : spPath(p), fPosition(0) {}
};
class CombatPathingData {
public:
  char movementState[0xc0];
  float fSpeed;
  float GetSpeed() const { return fSpeed; }
  void SetSpeed(float f) { fSpeed = f; }
};
class CombatPath : public NiRefObject {
public:
  virtual unsigned GetObjectType() const;
  virtual void SaveGame(class BGSSaveGameBuffer *) const;
  virtual void LoadGame(class BGSLoadGameBuffer *);
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  virtual void pathSlot8();
  virtual bool GetPathDestination(BSPathingLocation &) const;
  virtual bool GetPathDistance(float &) const;
  virtual bool CheckFinalPathSegment() const;
  virtual bool CalculatePathLocation(float, NiPoint3 &) const;
  virtual void pathSlot13();
  virtual void pathSlot14();
  virtual void SetAccelerationDecelerationMult(float, float);
  virtual void pathSlot16();
  virtual CombatPathingData *GetPathingData();
  virtual BSPathingRequest *GetPathingRequest();
  void Repath();
  enum STATE { RUNNING = 2 };
  ActorHandle hActor;
  STATE eState, eLastState;
  int eSpeed;
  AITimer RetryTimer, WaitTimer;
  CombatPathController *spPathController;
  CombatFlagsT<int> Flags;
};

class CombatPathManager {
public:
  bool GetPath(const CombatPath *, SolutionPtr &);
  bool SetPath(const CombatPath *, const RequestPtr &, const SolutionPtr &);
};
extern CombatPathManager *BSTSingletonSDMBase_pinstanceS_CombatPathManager;
class Pathing;
// The member call passes the destination after this and returns it for the copy constructor.
extern BSPathingLocation *Pathing_MakePathingLocation_Actor(Pathing *self, BSPathingLocation *result, const Actor *actor);
extern Pathing *BSTSingletonSDMBase_pinstanceS_Pathing;
class CombatPathUtilities {
public:
  static float CalculateFollowDistance(const Actor &, const Actor &, float);
  static bool CheckLocationNearPath(const CombatPathingSolution &, BSPathingLocation &, float,
                                    NiPoint3 &);
};
class CombatUtilities {
public:
  static float CalculateDistanceSquared(const TESObjectREFR *, const TESObjectREFR *);
};
// An empty solution passes null in the position argument, so the reference is shown as a pointer.
extern float CombatUtilities_CalculateDistanceSquared_NiPoint3(const TESObjectREFR *, const NiPoint3 *);
extern SettingT<GameSettingCollection> fCombatSharedPathStartPartnerDistance;
extern SettingT<GameSettingCollection> fCombatSharedPathStartPartnerPathDistance;
extern SettingT<GameSettingCollection> fCombatSharedPathUpdatePartnerTime;
class CombatMovementRequest {
public:
  char header[8];
  unsigned count;
  unsigned priority;
  int flags;
  unsigned Type() const { return (flags >> 29) & 7; }
};
template <class T> static inline void clear(BSTArray<T, BSTArrayHeapAllocator> &array) {
  if (array.data) {
    array.Deallocate();
    array.size = 0;
  }
}
class CombatCoveredPath : public CombatPath {
  char coverState[0x38];

protected:
  void Repath();
};
template <class Base> class CombatSharedPathT : public Base {
  SolutionPtr spPath;
  NiPointer<CombatPath> spMeetPartnerPath, spPartnerPath, spPartnerFollowPath;
  NiPointer<CombatMovementRequest> spMovementRequest;
  BSTArray<ActorHandle, BSTArrayHeapAllocator> PartnerArray;
  typename Base::STATE eInternalState;
  CombatFlagsT<int> InternalFlags;
  AITimer UpdateTimer;
  float fPathLength, fFollowPathLength;
  const ActorHandle &GetPartner() const {
    return PartnerArray.size ? *static_cast<const ActorHandle *>(PartnerArray.data) : BSUntypedPointerHandle_21_5_hNull;
  }

protected:
  bool StartQueuedPath();
  void UpdatePartner();
  void BeginPath();
  void ClearCurrentPartner();
};

struct CheckDistanceProxy {
  float fDistanceSquared, fOffsetDistance;
  CheckDistanceProxy(float distance, float offset)
      : fDistanceSquared(distance), fOffsetDistance(offset) {}
  bool operator<(float range) const {
    range += fOffsetDistance;
    return fDistanceSquared < range * range;
  }
};

static inline CheckDistanceProxy CheckDistance(const Actor *actor, const Actor *target, float offset) {
  return CheckDistanceProxy(CombatUtilities::CalculateDistanceSquared(actor, target), offset);
}
static inline CheckDistanceProxy CheckDistance(const Actor *actor, const NiPoint3 *location, float offset) {
  return CheckDistanceProxy(CombatUtilities_CalculateDistanceSquared_NiPoint3(actor, location), offset);
}
static inline bool IsNearPath(const CombatPathingSolution &path, const Actor *actor, float follow,
                              float extra) {
  BSPathingLocation original, copy;
  BSPathingLocation_ctor_2(&copy, *Pathing_MakePathingLocation_Actor(BSTSingletonSDMBase_pinstanceS_Pathing, &original, actor));
  NiPoint3 closest;
  bool near = CombatPathUtilities::CheckLocationNearPath(path, copy, follow + extra, closest);
  BSPathingLocation_dtor(&copy);
  BSPathingLocation_dtor(&original);
  return near;
}
template <>
// src: PC_PDB_2019 0x14087f790
void CombatSharedPathT<CombatCoveredPath>::UpdatePartner() {
  CombatActorPtr spactor(hActor);
  CombatActorPtr sppartner(GetPartner());
  if (!spactor.pActor || !sppartner.pActor || spMovementRequest->Type() == 3 ||
      spMovementRequest->count < 2) {
    ClearCurrentPartner();
    clear(PartnerArray);
    BeginPath();
  } else if (spMovementRequest->Type() == 1 &&
             AITimer_fTimer - UpdateTimer.fStartTime >= UpdateTimer.fTargetTime) {
    float follow = CombatPathUtilities::CalculateFollowDistance(*sppartner.pActor, *spactor.pActor, 0);
    bool near = CheckDistance(sppartner.pActor, spactor.pActor,
                              fCombatSharedPathStartPartnerDistance.Float()) < follow ||
                CheckDistance(sppartner.pActor, spPath.ptr->firstLocation(),
                              fCombatSharedPathStartPartnerDistance.Float()) < follow;
    if (!near) {
      CombatPathingSolution path(spPath.ptr);
      near =
          IsNearPath(path, sppartner.pActor, follow, fCombatSharedPathStartPartnerPathDistance.Float());
    }
    if (near) {
      SolutionPtr sppartnerPath;
      if (spPartnerPath && BSTSingletonSDMBase_pinstanceS_CombatPathManager->GetPath(spPartnerPath, sppartnerPath)) {
        BSTSingletonSDMBase_pinstanceS_CombatPathManager->SetPath(this, GetPathingRequest(), sppartnerPath);
        GetPathingData()->SetSpeed(spPartnerPath->GetPathingData()->GetSpeed());
      }
      if (!StartQueuedPath())
        Repath();
    }
    const float interval = fCombatSharedPathUpdatePartnerTime.Float();
    UpdateTimer.fStartTime = AITimer_fTimer;
    UpdateTimer.fTargetTime = interval;
  }
}
}   // namespace ns_CombatSharedPathT_CombatCoveredPath_UpdatePartner

// @f4 0x14087fb60  game/ai/combat/CombatSharedPath.inl:446
namespace ns_CombatSharedPathT_CombatPath_UpdatePartner {
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  uint32_t iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The static lookup receives the mutable handle and output pointer by reference.
// @f4-second-body 0x140023740
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<Actor *>(static_cast<BSHandleRefObject *>(rEntry.spPointer));
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

class CombatActorPtr {
public:
  NiPointer<Actor> spHeld;
  Actor *pActor;
  explicit CombatActorPtr(ActorHandle hActor) {
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(hActor, spHeld);
    pActor = spHeld;
  }
};

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
extern float AITimer_fTimer;
template <class T> class CombatFlagsT {
public:
  T iFlags;
};
class BSPathingRequest {
public:
  virtual void *DestroyInPlace(unsigned);
  long uiRefCount;
};
class BSPathingSolution;
// Release destroys the solution before freeing its storage.
extern void BSPathingSolution_dtor(BSPathingSolution *);
// The location copy and both releases call out of line.
extern void BSPathingLocation_ctor_2(BSPathingLocation *, const BSPathingLocation &);
extern void BSPathingLocation_dtor(BSPathingLocation *);
struct ScopedLocation {
  BSPathingLocation location;
  ScopedLocation() {}
  ScopedLocation(const ScopedLocation &src) {
    BSPathingLocation_ctor_2(&location, src.location);
  }
  ~ScopedLocation() { BSPathingLocation_dtor(&location); }
};
class MovementMessage;
struct BSPathingNode {
  BSPathingLocation Location;
  MovementMessage* spActionAtNode;
  NiPoint3 Tangent;
};
class BSPathingSolution {
public:
  long uiRefCount;
  char pathState[0x90 - 4];
  BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
  void Destroy() {
    BSPathingSolution_dtor(this);
    MemoryManager::Instance().Deallocate(this, false);
  }
  const BSPathingNode *first() const {
    return !CurrentPathingNodes.size
               ? 0
               : static_cast<const BSPathingNode *>(CurrentPathingNodes.data);
  }
};
template <class T,
          template <class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;
template <> class BSTSmartPointer<BSPathingSolution> {
public:
  BSPathingSolution *ptr;
  BSTSmartPointer(BSPathingSolution *p = 0) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->uiRefCount);
  }
  ~BSTSmartPointer() {
    BSPathingSolution *p = ptr;
    if (p && !_InterlockedDecrement(&p->uiRefCount))
      p->Destroy();
  }
};
template <> class BSTSmartPointer<BSPathingRequest> {
public:
  BSPathingRequest *ptr;
  BSTSmartPointer(BSPathingRequest *p) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->uiRefCount);
  }
  ~BSTSmartPointer() {
    BSPathingRequest *p = ptr;
    if (p && !_InterlockedDecrement(&p->uiRefCount))
      p->DestroyInPlace(1);
  }
};
typedef BSTSmartPointer<BSPathingSolution> SolutionPtr;
typedef BSTSmartPointer<BSPathingRequest> RequestPtr;
class CombatPathingSolution {
public:
  SolutionPtr spPath;
  float fPosition;
  CombatPathingSolution(BSPathingSolution *p) : spPath(p), fPosition(0) {}
};
class CombatPathingData {
public:
  char movementState[0xc0];
  float fSpeed;
  float GetSpeed() const { return fSpeed; }
  void SetSpeed(float f) { fSpeed = f; }
};
class CombatPath : public NiRefObject {
public:
  virtual unsigned GetObjectType() const;
  virtual void SaveGame(class BGSSaveGameBuffer *) const;
  virtual void LoadGame(class BGSLoadGameBuffer *);
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  // Unused virtual slots keep the two path queries at their original indices.
  virtual void pathSlot8();
  virtual bool GetPathDestination(BSPathingLocation &) const;
  virtual bool GetPathDistance(float &) const;
  virtual bool CheckFinalPathSegment() const;
  virtual bool CalculatePathLocation(float, NiPoint3 &) const;
  virtual void pathSlot13();
  virtual void pathSlot14();
  virtual void SetAccelerationDecelerationMult(float, float);
  virtual void pathSlot16();
  virtual CombatPathingData *GetPathingData();
  virtual BSPathingRequest *GetPathingRequest();
  void Repath();
  enum STATE { RUNNING = 2 };
  ActorHandle hActor;
  STATE eState, eLastState;
  int eSpeed;
  AITimer RetryTimer, WaitTimer;
  CombatPathController *spPathController;
  CombatFlagsT<int> Flags;
};

class CombatPathManager {
public:
  bool GetPath(const CombatPath *, SolutionPtr &);
  bool SetPath(const CombatPath *, const RequestPtr &, const SolutionPtr &);
};
extern CombatPathManager *BSTSingletonSDMBase_pinstanceS_CombatPathManager;
class Pathing;
// The factory receives its return buffer after this and the caller releases the
// result.
extern ScopedLocation *Pathing_MakePathingLocation_Actor(Pathing *, ScopedLocation *,
                                     const Actor *);
extern Pathing *BSTSingletonSDMBase_pinstanceS_Pathing;
class CombatPathUtilities {
public:
  static float CalculateFollowDistance(const Actor &, const Actor &, float);
  static bool CheckLocationNearPath(const CombatPathingSolution &,
                                    BSPathingLocation &, float, NiPoint3 &);
};
class CombatUtilities {
public:
  struct CheckDistanceProxy {
    float fDistanceSquared, fOffsetDistance;
    CheckDistanceProxy(float distance, float offset)
        : fDistanceSquared(distance), fOffsetDistance(offset) {}
    bool operator<(float range) const {
      range += fOffsetDistance;
      return fDistanceSquared < range * range;
    }
  };
  template <class T>
  static CheckDistanceProxy CheckDistance(const Actor *actor, const T &target,
                                          float offset) {
    return CheckDistanceProxy(CalculateDistanceSquared(actor, target), offset);
  }
  static float CalculateDistanceSquared(const TESObjectREFR *,
                                        const TESObjectREFR *);
  static float CalculateDistanceSquared(const TESObjectREFR *,
                                        const NiPoint3 &);
};
extern const float fCombatSharedPathStartPartnerDistance_uValue_str, fCombatSharedPathStartPartnerPathDistance_uValue_str, fCombatSharedPathUpdatePartnerTime_uValue_str;
static inline float PartnerOffset() { return fCombatSharedPathStartPartnerDistance_uValue_str; }
class CombatMovementRequest {
public:
  char header[8];
  unsigned count;
  unsigned priority;
  int flags;
  unsigned Type() const { return (flags >> 29) & 7; }
};
template <class Base> class CombatSharedPathT : public Base {
  SolutionPtr spPath;
  NiPointer<CombatPath> spMeetPartnerPath, spPartnerPath, spPartnerFollowPath;
  NiPointer<CombatMovementRequest> spMovementRequest;
  BSTArray<ActorHandle, BSTArrayHeapAllocator> PartnerArray;
  typename Base::STATE eInternalState;
  CombatFlagsT<int> InternalFlags;
  AITimer UpdateTimer;
  float fPathLength, fFollowPathLength;
  const ActorHandle &GetPartner() const {
    return PartnerArray.size
               ? *static_cast<const ActorHandle *>(PartnerArray.data)
               : BSUntypedPointerHandle_21_5_hNull;
  }

protected:
  bool StartQueuedPath();
  void UpdatePartner();
  void BeginPath();
  void ClearCurrentPartner();
};

static inline void
ClearPartners(BSTArray<ActorHandle, BSTArrayHeapAllocator> &partners) {
  if (partners.data) {
    partners.Deallocate();
    partners.size = 0;
  }
}
static inline bool IsNearPath(const CombatPathingSolution &path,
                              const ScopedLocation &loc, float follow,
                              float extra) {
  ScopedLocation copy(loc);
  NiPoint3 closest;
  return CombatPathUtilities::CheckLocationNearPath(path, copy.location,
                                                    follow + extra, closest);
}
// src: PC_PDB_2019 0x14087fb60
template <> void CombatSharedPathT<CombatPath>::UpdatePartner() {
  CombatActorPtr spactor(hActor);
  CombatActorPtr sppartner(GetPartner());
  if (!spactor.pActor || !sppartner.pActor ||
      spMovementRequest->Type() == 3 ||
      spMovementRequest->count < 2) {
    ClearCurrentPartner();
    ClearPartners(PartnerArray);
    BeginPath();
  } else if (spMovementRequest->Type() == 1 &&
             AITimer_fTimer - UpdateTimer.fStartTime >=
                 UpdateTimer.fTargetTime) {
    float follow = CombatPathUtilities::CalculateFollowDistance(
        *sppartner.pActor, *spactor.pActor, 0);
    bool near = CombatUtilities::CheckDistance(sppartner.pActor, spactor.pActor,
                                               PartnerOffset()) < follow ||
                CombatUtilities::CheckDistance(
                    sppartner.pActor, spPath.ptr->first()->Location.Location,
                    PartnerOffset()) < follow;
    if (!near) {
      CombatPathingSolution path(spPath.ptr);
      ScopedLocation partnerLocation;
      near = IsNearPath(
          path,
          *Pathing_MakePathingLocation_Actor(BSTSingletonSDMBase_pinstanceS_Pathing, &partnerLocation, sppartner.pActor),
          follow, fCombatSharedPathStartPartnerPathDistance_uValue_str);
    }
    if (near) {
      SolutionPtr sppartnerPath;
      if (spPartnerPath &&
          BSTSingletonSDMBase_pinstanceS_CombatPathManager->GetPath(spPartnerPath, sppartnerPath)) {
        BSTSingletonSDMBase_pinstanceS_CombatPathManager->SetPath(this, GetPathingRequest(), sppartnerPath);
        GetPathingData()->SetSpeed(
            spPartnerPath->GetPathingData()->GetSpeed());
      }
      if (!StartQueuedPath())
        Repath();
    }
    float interval = fCombatSharedPathUpdatePartnerTime_uValue_str;
    UpdateTimer.fStartTime = AITimer_fTimer;
    UpdateTimer.fTargetTime = interval;
  }
}
}   // namespace ns_CombatSharedPathT_CombatPath_UpdatePartner
