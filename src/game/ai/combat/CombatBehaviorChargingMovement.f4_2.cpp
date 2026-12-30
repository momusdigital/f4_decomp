// Functions of game/ai/combat/CombatBehaviorChargingMovement in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "MagicTarget.h"
#include "ActorValueOwner.h"
#include "AITimer.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <float.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "shared/CombatPtr.h"
#include "shared/NiTFlags.h"
#include "ActorState.h"
#include "AIProcess.h"
#include "shared/ArrayEqualFunctor.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BGSLocation.h"
#include "types/ActorMover.h"
#include "types/BGSKeyword.h"
#include "types/CombatDelegateBase.h"

// @f4 0x140846430  game/ai/combat/CombatBehaviorChargingMovement.cpp:383
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorContextChargingMovement_ctor {
#define BSTARRAY_SPECIAL_MEMBERS

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (!(count & 0x3ff))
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
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor;
class bhkCharacterController {
public:
  struct Methods {
    void *slots[74];
    void (*SetPositionPointer)(bhkCharacterController *, void *, bool);
  } *methods;
};
class Actor : public TESObjectREFR {
public:
  char actorState[0x158 - 0x30];
  char pCurrentProcess[8];
  bhkCharacterController *GetCharController() const throw();
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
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
  explicit BSPointerHandle(unsigned bits = 0) { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &handle,
      NiPointer<T> &out) throw() {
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
  ActorSource(Actor *ptr, const ActorHandle &h)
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
struct CombatController {
  char behaviorState[0x68];
  unsigned hAttacker, hTarget;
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

class CombatTargetLocation : public BSHandleRefObject {};
class CombatTargetSelectorPreferred : public BSHandleRefObject {};
struct AITimeStamp {
  float fStamp;
  AITimeStamp() : fStamp(-FLT_MAX) {}
};
template <class T, class Event> class CombatBehaviorEventSink {
public:
  CombatBehaviorEventSink();
};
class CombatActorHitEvent;
class CombatMeleeAttackEvent;
class CombatBehaviorContextCloseMovement {
public:
  CombatBehaviorContextCloseMovement();
  char closeMovementState[0x10];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
struct CombatProblematicTargets {
  BSTArray<unsigned> targets;
};

class CombatBehaviorContextChargingMovement
    : public CombatBehaviorContextCloseMovement,
      public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement,
                                     const CombatActorHitEvent>,
      public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement,
                                     const CombatMeleeAttackEvent> {
public:
  NiPointer<CombatTargetLocation> spChargeTargetLocation;
  ObjectHandle hMoveTarget;
  NiPointer<CombatTargetSelectorPreferred> spPriorityTarget;
  AITimeStamp AllowFlipDynamicObject;
  AITimeStamp AllowRecheckNearDynamicObject;
  AITimeStamp AllowAOEAttack;
  AITimeStamp AllowSideswipe;
  AITimeStamp AllowChargeRoar;
  AITimeStamp AllowDisengage;
  ObjectHandle hDynamicObjectThatTargetIsNear;
  float fTimeInCloseProximityToTarget;
  float fTimeNearTargetWithoutHitting;
  bool bKeepTryingToFlipThrow;
  CombatProblematicTargets ProblematicFlipThrowTargets;
  CombatBehaviorContextChargingMovement();
};

// src: PC_PDB_2019 0x140846430
CombatBehaviorContextChargingMovement::CombatBehaviorContextChargingMovement()
    : hMoveTarget(), hDynamicObjectThatTargetIsNear(), fTimeInCloseProximityToTarget(0.0f),
      fTimeNearTargetWithoutHitting(0.0f), bKeepTryingToFlipThrow(false) {
  CombatController *controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;
  ActorRef spattacker(ActorSource(controller->spCachedAttacker,
                                  ActorHandle(controller->hAttacker)));
  if (spattacker.actor) {
    bhkCharacterController *pController = spattacker.actor->GetCharController();
    if (pController)
      pController->methods->SetPositionPointer(pController, spattacker.actor->pCurrentProcess, true);
  }
}
}   // namespace ns_CombatBehaviorContextChargingMovement_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140846590  game/ai/combat/CombatBehaviorChargingMovement.cpp:395
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorContextChargingMovement_dtor {
#define BSTARRAY_SPECIAL_MEMBERS

class HandleManager;
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;
class CombatController;
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    long uiRefCount;
    long DecRefCount()
    {
        long count = _InterlockedDecrement(&uiRefCount);
        if (!count)
            DeleteSelf();
        return count;
    }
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

template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;                                    // +00
    BSTArray<BSTEventSink<Event>*> pSinksA;              // +08
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;   // +20
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA; // +38
    signed char cNotifying;                              // +50
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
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

class TESBoundObject;
class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }


struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

struct OBJ_REFR
{
    NiPoint3A uiUnknown00;                    // meaning unknown
    NiPoint3A uiUnknown10;                 // meaning unknown
    TESBoundObject* pUnknown20;         // meaning unknown
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +100
    unsigned short usRefScale;                   // +108
    unsigned char eModelState;                   // +10A
    bool bPredestroyed;                          // +10B
};


class ActorState
{
public:
    virtual ~ActorState();

    unsigned int uiUnknown08;  // meaning unknown
    unsigned int uiUnknown0C;  // meaning unknown
};

class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;

class bhkNonSupportContactEvent;
class bhkCharacterController;
class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>
{
public:
    bhkCharacterController* GetCharController() const;
};
class NiObject;
class NiCloningProcess;
class NiRTTI;
class NiAVObject;
class NiUpdateData;
class bhkWorld;
class CFilter;
class bhkCharacterControllerCinfo;
class hkVector4f;
class hknpBody;
class hknpShape;
class hkTransformf;
template<class T> class BSScrapArray;

class bhkCharacterController
{
protected:
    virtual ~bhkCharacterController();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual NiObject* CreateClone(NiCloningProcess&);
    virtual void UnknownVirtualD8();
    virtual void UnknownVirtualE0();
    virtual void UnknownVirtualE8();
    virtual void UnknownVirtualF0();
    virtual bool IsEqual(NiObject*);
    virtual void ProcessClone(NiCloningProcess&);
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void SetSceneGraphObject(NiAVObject*);
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void CreateInstance(bhkWorld&);
    virtual void UnknownVirtual170();
    virtual void RemoveFromWorld();
    virtual bool SetCollisionFilterInfo(CFilter);
    virtual void UnknownVirtual188();
    virtual void InitPhysicsSystemImpl(const bhkCharacterControllerCinfo&);
    virtual void GetPositionImpl(hkVector4f&, bool) const;
    virtual void SetPositionImpl(const hkVector4f&, bool, bool);
    virtual void UnknownVirtual1A8();
    virtual void UnknownVirtual1B0();
    virtual void UnknownVirtual1B8();
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual bool CheckPenetrationImpl();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void SetWorldImpl(bhkWorld*);
    virtual void UnknownVirtual200();
    virtual void UnknownVirtual208();
    virtual const hknpBody* GetBodyImpl() const;
    virtual bool SetShapeImpl(hknpShape*, const hkVector4f&);
    virtual void UnknownVirtual220();
    virtual bool GetCurrentCollisionsImpl(BSScrapArray<const hknpBody*>&);
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual240();
    virtual void RotateImpl(const hkTransformf&, bool);
public:
    virtual void SendEventOnNonSupportContactsImpl(BSTEventSink<bhkNonSupportContactEvent>& arSink, bool abEnable) = 0;

};
template <unsigned int IndexBits, unsigned int AgeBits>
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
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : uiHandle(ahHandle.uiHandle) {}

    unsigned int uiHandle;  // guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int uiBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            unsigned int uiIndex = uiHandle & Handle::INDEX_MASK;
            unsigned int uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (arspObject->uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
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

// Holds the object of a CombatHandlePtrProxy alive while it is used (member names are guesses).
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

class BSFixedString;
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

    class CombatGroup* pCombatGroup;
    class CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
    class CombatBlackboard* pCombatBlackboard;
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

extern unsigned int CombatEventT_CombatMeleeAttackEvent_uiEventID;
extern unsigned int CombatEventT_CombatActorHitEvent_uiEventID;
class CombatActorHitEvent;
class CombatMeleeAttackEvent;
template<class Event> unsigned int EventID();
template<> inline unsigned int EventID<const CombatActorHitEvent>() { return CombatEventT_CombatActorHitEvent_uiEventID; }
template<> inline unsigned int EventID<const CombatMeleeAttackEvent>() { return CombatEventT_CombatMeleeAttackEvent_uiEventID; }

CombatPtr* CombatPtr_ctor_CombatBehaviorThread(CombatPtr*, CombatBehaviorThread*, const void*);

template<class Owner, class Event>
class CombatBehaviorEventSink
{
public:
    ~CombatBehaviorEventSink()
    {
        CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
        Owner* context = static_cast<Owner*>(this);
        CombatEventSource* source = thread->pController->pCombatController;
        CombatPtr ptr;
        const CombatPtr& owner = *CombatPtr_ctor_CombatBehaviorThread(&ptr, thread, context);
        source->Unregister(EventID<Event>(), owner);
    }
};

class CombatTargetLocation : public NiRefObject {};
class CombatTargetSelectorPreferred : public NiRefObject {};
class CombatTrackTargetAimController;
class CombatBehaviorContextCloseMovement
{
    NiPointer<CombatTrackTargetAimController> spAimController;
    NiPointer<CombatTargetLocation> spTargetLocation;
public:
    ~CombatBehaviorContextCloseMovement();
};

class AITimeStamp
{
    float fTimeStamp;
};

class CombatProblematicTargets
{
    class Target;
    BSTArray<Target> targets;
};

class CombatBehaviorContextChargingMovement : public CombatBehaviorContextCloseMovement,
    public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatActorHitEvent>,
    public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatMeleeAttackEvent>
{
    NiPointer<CombatTargetLocation> spChargeTargetLocation;
    BSPointerHandle<Actor> hMoveTarget;
    NiPointer<CombatTargetSelectorPreferred> spPriorityTarget;
    AITimeStamp AllowFlipDynamicObject;
    AITimeStamp AllowRecheckNearDynamicObject;
    AITimeStamp AllowAOEAttack;
    AITimeStamp AllowSideswipe;
    AITimeStamp AllowChargeRoar;
    AITimeStamp AllowDisengage;
    BSPointerHandle<TESObjectREFR> hDynamicObjectThatTargetIsNear;
    float fTimeInCloseProximityToTarget;
    float fTimeNearTargetWithoutHitting;
    bool bKeepTryingToFlipThrow;
    CombatProblematicTargets ProblematicFlipThrowTargets;
public:
    ~CombatBehaviorContextChargingMovement();
};

// src: PC_PDB_2019 0x140846590
CombatBehaviorContextChargingMovement::~CombatBehaviorContextChargingMovement()
{
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
    if (spattacker.pPointer)
    {
        bhkCharacterController* controller = spattacker.pPointer->GetCharController();
        if (controller)
            controller->SendEventOnNonSupportContactsImpl(*spattacker.pPointer, false);
    }
}
}   // namespace ns_CombatBehaviorContextChargingMovement_dtor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140847ef0  game/ai/combat/CombatBehaviorChargingMovement.cpp:643
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorContextChargingMovement_CalcInitialStompRoarChance {
#define BSTARRAY_SPECIAL_MEMBERS

class HandleManager;

class BSFixedString
{
public:
    ~BSFixedString();

    const char* pData;  // name guessed
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();  // name guessed

    unsigned int uiRefCount;  // +08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
    }
};

// Only the members this function needs.
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    TESFileArray* SourceFiles;                // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

class Actor : public TESForm, public BSHandleRefObject
{
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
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
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    unsigned int iHandle;  // name guessed

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iHandle(arHandle.iHandle) {}

    operator bool() const { return iHandle != 0; }
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;  // the empty handle

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>, 16 bytes; member names are guesses)
// An actor known either by a cached pointer or, when there is none, by its handle.
template <class T>
class CombatHandlePtrProxy
{
public:
    T* pObject;                  // +00
    BSPointerHandle<T> hObject;  // +08

    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject)
    {
    }
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>, 16 bytes; member names are guesses)
// The object of a CombatHandlePtrProxy; a reference is held only when it was looked up through the handle.
template <class T>
class CombatHandlePtr
{
public:
    NiPointer<T> spObject;  // +00
    T* pObject;             // +08

    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        }
        else
        {
            pObject = arProxy.pObject;
        }
    }
};

// A named blackboard flag: one bit of the blackboard's flags.  src: its constructor (0x1410013b0)
class CombatBlackboardFlag
{
public:
    BSFixedString strName;  // +00 name guessed
    unsigned int uiMask;    // +08 name guessed: 1 << the bit index given to the constructor
};

// The flag this function tests; its name is not known.
extern CombatBlackboardFlag InitialFlourishBlackboardFlag;

// Field names are guesses; only the flags are used here.
class CombatBlackboard
{
public:
    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    unsigned int uiFlags;  // +48 name guessed

    // Name guessed (the behavior tree binds a const member of this shape).
    bool GetFlag(const CombatBlackboardFlag* apFlag) const { return (uiFlags & apFlag->uiMask) > 0; }
};

class CombatEventSource
{
public:
    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
};

class CombatGroup;
class CombatState;
class CombatInventory;
class CombatBehaviorController;

// Only the members this function needs; names and offsets from the pdb layout.
class CombatController : public CombatEventSource
{
public:
    CombatGroup* pCombatGroup;                      // +40
    CombatState* pCombatState;                      // +48
    CombatInventory* pCombatInventory;              // +50
    CombatBlackboard* pCombatBlackboard;            // +58
    CombatBehaviorController* pBehaviorController;  // +60
    BSPointerHandle<Actor> hAttacker;               // +68
    BSPointerHandle<Actor> hTarget;                 // +6C
    BSPointerHandle<Actor> hLastTarget;             // +70
    unsigned int eCurrentStance;                    // +74
    unsigned int eDesiredStance;                    // +78
    uint64_t uiUnknown80;                           // pCurrentCombatStyle, unused here
    uint64_t uiUnknown88;                           // UpdateTimer, unused here
    uint64_t uiUnknown90;                           // fLowMovementDelta, unused here
    uint64_t uiUnknown98;                           // AimControllerArray, unused here
    uint64_t uiUnknownA0;                           // unused here
    uint64_t uiUnknownA8;                           // unused here
    uint64_t uiUnknownB0;                           // pActiveAimController, unused here
    uint64_t uiUnknownB8;                           // pCurrentAimController, unused here
    uint64_t uiUnknownC0;                           // ViewControllerArray, unused here
    uint64_t uiUnknownC8;                           // unused here
    uint64_t uiUnknownD0;                           // unused here
    uint64_t uiUnknownD8;                           // pActiveViewController, unused here
    uint64_t uiUnknownE0;                           // CombatAreaArray, unused here
    uint64_t uiUnknownE8;                           // unused here
    uint64_t uiUnknownF0;                           // unused here
    uint64_t uiUnknownF8;                           // pActiveCombatArea, unused here
    uint64_t uiUnknown100;                          // TargetSelectorArray, unused here
    uint64_t uiUnknown108;                          // unused here
    uint64_t uiUnknown110;                          // unused here
    uint64_t uiUnknown118;                          // spDefaultTargetSelector, unused here
    uint64_t uiUnknown120;                          // pActiveTargetSelector, unused here
    uint64_t uiUnknown128;                          // CombatObjectArray, unused here
    uint64_t uiUnknown130;                          // unused here
    uint64_t uiUnknown138;                          // unused here
    uint64_t uiUnknown140;                          // BehaviorTreeMap, unused here
    uint64_t uiUnknown148;                          // unused here
    uint64_t uiUnknown150;                          // unused here
    uint64_t uiUnknown158;                          // unused here
    uint64_t uiUnknown160;                          // unused here
    uint64_t uiUnknown168;                          // unused here
    unsigned int uiCacheCount;                      // +170
    NiPointer<Actor> spCachedAttacker;              // +178
};

class CombatBehaviorThread;

// Only the members this function needs; names and offsets from the pdb layout.
class CombatBehaviorController
{
public:
    uint64_t uiUnknown00;                  // ResourceMap, unused here
    uint64_t uiUnknown08;                  // unused here
    uint64_t uiUnknown10;                  // unused here
    uint64_t uiUnknown18;                  // unused here
    uint64_t uiUnknown20;                  // unused here
    uint64_t uiUnknown28;                  // unused here
    uint64_t uiUnknown30;                  // ThreadArray, unused here
    uint64_t uiUnknown38;                  // unused here
    uint64_t uiUnknown40;                  // unused here
    uint64_t uiUnknown48;                  // CurrentThreadStack, unused here
    uint64_t uiUnknown50;                  // unused here
    uint64_t uiUnknown58;                  // unused here
    CombatBehaviorThread* pDefaultThread;  // +60
    CombatController* pCombatController;   // +68
};

// Only the members this function needs; names and offsets from the pdb layout.
class CombatBehaviorThread
{
public:
    uint64_t uiUnknown00;   // Stack, unused here
    uint64_t uiUnknown08;   // unused here
    uint64_t uiUnknown10;   // StackFrameArray (a small array of 16 entries), unused here
    uint64_t uiUnknown18;   // unused here
    uint64_t uiUnknown20;   // unused here
    uint64_t uiUnknown28;   // unused here
    uint64_t uiUnknown30;   // unused here
    uint64_t uiUnknown38;   // unused here
    uint64_t uiUnknown40;   // unused here
    uint64_t uiUnknown48;   // unused here
    uint64_t uiUnknown50;   // unused here
    uint64_t uiUnknown58;   // unused here
    uint64_t uiUnknown60;   // unused here
    uint64_t uiUnknown68;   // unused here
    uint64_t uiUnknown70;   // unused here
    uint64_t uiUnknown78;   // unused here
    uint64_t uiUnknown80;   // unused here
    uint64_t uiUnknown88;   // unused here
    uint64_t uiUnknown90;   // unused here
    uint64_t uiUnknown98;   // unused here
    uint64_t uiUnknownA0;   // unused here
    uint64_t uiUnknownA8;   // unused here
    uint64_t uiUnknownB0;   // unused here
    uint64_t uiUnknownB8;   // unused here
    uint64_t uiUnknownC0;   // unused here
    uint64_t uiUnknownC8;   // unused here
    uint64_t uiUnknownD0;   // unused here
    uint64_t uiUnknownD8;   // unused here
    uint64_t uiUnknownE0;   // unused here
    uint64_t uiUnknownE8;   // unused here
    uint64_t uiUnknownF0;   // unused here
    uint64_t uiUnknownF8;   // unused here
    uint64_t uiUnknown100;  // unused here
    uint64_t uiUnknown108;  // unused here
    uint64_t uiUnknown110;  // unused here
    uint64_t uiUnknown118;  // unused here
    unsigned int uiStackPosition;  // +120
    uint64_t uiUnknown128;  // ContextPtr, unused here
    uint64_t uiUnknown130;  // unused here
    uint64_t uiUnknown138;  // pCurrentNode, unused here
    uint64_t uiUnknown140;  // pPreviousNode, unused here
    unsigned int eStatus;   // +148
    unsigned int eState;    // +14C
    unsigned int Flags;     // +150
    unsigned int uiThreadID;                // +154
    CombatBehaviorController* pController;  // +158
};

// The behavior thread that is updating on this thread (name is a guess).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 BGSEquipIndex
class BGSEquipIndex
{
public:
    explicit BGSEquipIndex(unsigned int auiIndex) : uiIndex(auiIndex) {}

    unsigned int uiIndex;
};

class ActionInput
{
public:
    struct Data
    {
        Data(const BGSEquipIndex& aEquipIndex) : EquipIndex(aEquipIndex) {}
        BGSEquipIndex EquipIndex;
    };

    virtual ~ActionInput();

    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
};

class BGSActionData : public ActionInput
{
public:
    virtual ~BGSActionData() {}

    BSFixedString strAnimEvent;   // +28 name guessed
    BSFixedString strTargetEvent; // +30 name guessed
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
};

class TESActionData : public BGSActionData
{
};

namespace AnimationSystemUtils
{
    struct UtilsClipData
    {
        ~UtilsClipData();

        const class ClipGeneratorData* pClipData;
        const class BoundAnimationData* pAnimData;
        float fPlaybackSpeed;
        float fMotionWeight;
        float fCurrentTime;
    };
}


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->data)
        {
            T* pItems = static_cast<T*>(this->data);
            uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pItems[i].~T();
            this->Deallocate();
            size = 0;
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

class CombatAnimation
{
public:
    enum ANIM
    {
        kStompRoar = 25  // name guessed
    };
    enum STATE
    {
    };

    CombatAnimation(Actor* apActor, ANIM aeAnim, ActionInput::Data aData);
    bool CanExecute() const;

    TESActionData ActionData;                                     // +00
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;   // +60
    STATE eState;                                                 // +80
};

template <class Sink, class Event>
class CombatBehaviorEventSink
{
};

class CombatActorHitEvent;
class CombatMeleeAttackEvent;
class CombatBehaviorContextCloseMovement
{
public:
    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
};

class CombatBehaviorContextChargingMovement
    : public CombatBehaviorContextCloseMovement,
      public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatActorHitEvent>,
      public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatMeleeAttackEvent>
{
public:
    float CalcInitialStompRoarChance() const;
};

// src: PC_PDB_2019 0x140847ef0
float CombatBehaviorContextChargingMovement::CalcInitialStompRoarChance() const
{
    float fChance = 0.0f;
    CombatController* pController = CombatBehaviorController_pCurrentThread->pController->pCombatController;
    if (!pController->pCombatBlackboard->GetFlag(&InitialFlourishBlackboardFlag))
    {
        CombatHandlePtr<Actor> spattacker(CombatHandlePtrProxy<Actor>(pController->spCachedAttacker, pController->hAttacker));
        CombatAnimation anim(spattacker.pObject, CombatAnimation::kStompRoar, BGSEquipIndex(1));
        if (anim.CanExecute())
            fChance = 1.0f;
    }
    return fChance;
}
}   // namespace ns_CombatBehaviorContextChargingMovement_CalcInitialStompRoarChance
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140862cd0  game/ai/combat/CombatSharedPath.inl:68
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatSharedPathT_CombatCoveredPath_dtor {
#define BSTARRAY_SPECIAL_MEMBERS

extern char MemoryManager_Instance_cbuffer[];          // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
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
    long DecRefCount()
    {
        long lCount = _InterlockedDecrement(&uiRefCount);
        if (lCount == 0)
            DeleteSelf();
        return lCount;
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

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    ~BSPathingSolution();
    static void operator delete(void* apMemory)
    {
        MemoryManager::GetSingleton().Deallocate(apMemory, false);
    }
};


struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;                                      // +00
    BSTArray<BSTEventSink<Event>*> pSinksA;                // +08
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;     // +20
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;   // +38
    signed char cNotifying;                                // +50
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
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

class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class TESBoundObject;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +100
    unsigned short usRefScale;                   // +108
    unsigned char eModelState;                   // +10A
    bool bPredestroyed;                          // +10B
};



class IPostAnimationChannelUpdateFunctor
{
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;
class MovementControllerNPC;
class TESPackage;
class CombatController;

class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    NiTFlags<unsigned int, Actor> m_uFlags;                    // +2D0
    float fUpdateTargetTimer;                                  // +2D4
    NiPoint3 EditorLocCoord;                                   // +2D8
    NiPoint3 EditorLocRot;                                     // +2E4
    TESForm* pEditorLocForm;                                   // +2F0
    BGSLocation* pEditorLocation;                              // +2F8
    AIProcess* pCurrentProcess;                                // +300
    ActorMover* pActorMover;                                   // +308
    BGSKeyword* pSpeakingAnimArchType;                         // +310
    BSTSmartPointer<MovementControllerNPC> spMovementController;   // +318
    TESPackage* pInitialPackage;                               // +320
    CombatController* pCombatController;                       // +328
};

class HandleManager;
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
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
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
                ahHandle.uiHandle = 0;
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

template <class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
        pObject = spObject;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    NiPointer<T> spObject;  // +00
    T* pObject;             // +08
};


template <class T>
class CombatFlagsT
{
public:
    T Flags;
};

class CombatEventSource
{
public:
    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
};

class CombatBlackboard
{
public:
    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint32_t uiFlags;      // +48 name is a guess
};

// The blackboard flag bit this path sets while it is shared (real symbol unknown).
extern uint32_t CombatBlackboardDisableMovementRequestFlag_uiFlag;

class CombatGroup;
class CombatState;
class CombatInventory;

class CombatController : public CombatEventSource
{
public:
    CombatGroup* pCombatGroup;              // +40
    CombatState* pCombatState;              // +48
    CombatInventory* pCombatInventory;      // +50
    CombatBlackboard* pCombatBlackboard;    // +58
};

class CombatObject : public NiRefObject {};

class CombatPathController;

class CombatPath : public CombatObject
{
public:
    enum STATE {};
    enum SPEED {};

    virtual ~CombatPath();

    BSPointerHandle<Actor> hActor;
    STATE eState;
    STATE eLastState;
    SPEED eSpeed;
    AITimer RetryTimer;
    AITimer WaitTimer;
    NiPointer<CombatPathController> spPathController;
    CombatFlagsT<int> Flags;
};

class CombatCoveredPath : public CombatPath
{
public:
    virtual ~CombatCoveredPath();

    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint64_t uiUnknown60;  // meaning unknown
    uint64_t uiUnknown68;  // meaning unknown
    uint64_t uiUnknown70;  // meaning unknown
};

class CombatMovementRequest : public CombatObject
{
public:
    unsigned int uiUnknownBits : 29;  // meaning unknown
    unsigned int uiStatus : 3;        // +10 top bits; name is a guess
};

template <class Path>
class CombatSharedPathT : public Path
{
public:
    virtual ~CombatSharedPathT();

    BSTSmartPointer<BSPathingSolution> spPath;
    NiPointer<CombatPath> spMeetPartnerPath;
    NiPointer<CombatPath> spPartnerPath;
    NiPointer<CombatPath> spPartnerFollowPath;
    NiPointer<CombatMovementRequest> spMovementRequest;
    BSTArray<BSPointerHandle<Actor> > PartnerArray;
    CombatPath::STATE eInternalState;
    CombatFlagsT<int> InternalFlags;
    AITimer UpdateTimer;
    float fPathLength;
    float fFollowPathLength;
};

// src: PC_PDB_2019 0x140862cd0
template <class Path>
CombatSharedPathT<Path>::~CombatSharedPathT()
{
    CombatHandlePtr<Actor> spactor((this->hActor));
    if (spactor && spactor->pCombatController)
        spactor->pCombatController->pCombatBlackboard->uiFlags &= ~CombatBlackboardDisableMovementRequestFlag_uiFlag;

    if (spMovementRequest)
        spMovementRequest->uiStatus = eState == 6 ? 3 : 2;
}

template class CombatSharedPathT<CombatCoveredPath>;
}   // namespace ns_CombatSharedPathT_CombatCoveredPath_dtor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14087a350  game/ai/combat/CombatEvent.inl:73
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatEventSource_Register {
#define BSTARRAY_SPECIAL_MEMBERS

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t pObjectPtr_pPointer;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t pObjectPtr_pPointer;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x14085af90
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t pObjectPtr_pPointer;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

template <unsigned int Size>
class BSTSmallArrayHeapAllocator {
public:
    BSTSmallArrayHeapAllocator() : capacity(0x80000000) {}

    uint32_t capacity;
    union {
        char local[Size];
        void* heap;
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> > {
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }
};


class CombatEventSource {
protected:
    void Register(unsigned int auiEventID, const CombatDelegateBase& arDelegate);

    BSTHashMap<unsigned int, BSTSmallArray<CombatDelegateBase, 2>*, BSTDefaultScatterTable> Map;
    BSSpinLock Lock;
    unsigned int uiRegisteredEvents;
    unsigned int uiModifiedCount;
};

// src: PC_PDB_2019 0x14087a350
void CombatEventSource::Register(unsigned int auiEventID, const CombatDelegateBase& arDelegate)
{
    BSAutoLock<BSSpinLock> lock(Lock);

    BSTSmallArray<CombatDelegateBase, 2>* parray;
    if (!Map.GetAt(auiEventID, parray)) {
        parray = new BSTSmallArray<CombatDelegateBase, 2>;
        Map.SetAt(auiEventID, parray);
        uiRegisteredEvents |= 1 << auiEventID;
    }
    parray->Add(arDelegate);
}
}   // namespace ns_CombatEventSource_Register
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14087ecd0  game/ai/combat/CombatEvent.inl:92
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatEventSource_Unregister {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14087ecd0

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned int auiValue, unsigned int auiStart);
}

extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apInitFence);



class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();
};

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    const void* QBuffer() const { return bLocal ? LocalBuffer : pHeapBuffer; }

    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    union {
        void* pHeapBuffer;
        char LocalBuffer[SIZE];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->QBuffer()) {
            Allocator::Deallocate();
            this->size = 0;
        }
    }
};

template <class T, unsigned int COUNT>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * COUNT> > {
public:
};

__forceinline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *(MemoryManager*)&MemoryManager_Instance_cbuffer;
}

template <class T, class F, class A, class K>
unsigned int RemoveAllEqual(BSTArray<T, A>& arArray, const K& arKey, const F& arFunctor);

typedef BSTSmallArray<CombatDelegateBase, 2> CombatDelegateArray;

struct CombatEventEntry {
    unsigned int uiKey;
    CombatDelegateArray* pValue;
    CombatEventEntry* pNext;
};

struct CombatEventMap {
    static __forceinline unsigned int Hash(unsigned int auiKey) {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, auiKey, 0);
        return uiHash;
    }
    struct iterator {
        iterator(CombatEventEntry* apEntry) : pEntry(apEntry) {}
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }
        bool operator==(const iterator& arOther) const { return pEntry == arOther.pEntry; }
        CombatEventEntry* operator->() const { return pEntry; }
        CombatEventEntry* pEntry;
    };
    iterator end() const { return iterator(0); }
    __forceinline iterator Find(unsigned int auiKey) const {
        CombatEventEntry* presult = 0;
        unsigned int uiHash = Hash(auiKey);
        if (pEntries) {
            CombatEventEntry* pentry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pentry && pentry->pNext) {
                do {
                    if (pentry->uiKey == auiKey) {
                        presult = pentry;
                        break;
                    }
                    pentry = pentry->pNext;
                } while (pentry && pentry != pSentinel);
            }
        }
        return iterator(presult);
    }
    bool GetAt(unsigned int auiKey, CombatDelegateArray*& arValue) const {
        iterator it = Find(auiKey);
        if (it != end()) {
            arValue = it->pValue;
            return true;
        }
        return false;
    }
    __forceinline unsigned int Remove(unsigned int auiKey) {
        unsigned int uiHash = Hash(auiKey);
        if (!pEntries) return 0;
        CombatEventEntry* pentry = &pEntries[uiHash & (uiCapacity - 1)];
        if (!pentry->pNext) return 0;
        CombatEventEntry* pprev = 0;
        do {
            if (pentry->uiKey == auiKey) {
                CombatEventEntry* pnext = pentry->pNext;
                if (pnext == pSentinel) {
                    if (pprev) pprev->pNext = pSentinel;
                    pentry->pNext = 0;
                } else {
                    pentry->pNext = 0;
                    memcpy_s(pentry, sizeof(CombatEventEntry), pnext, sizeof(CombatEventEntry));
                    pnext->pNext = 0;
                }
                ++uiFree;
                return 1;
            }
            pprev = pentry;
            pentry = pentry->pNext;
        } while (pentry != pSentinel);
        return 0;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    CombatEventEntry* pSentinel;
    uint64_t allocPad;
    CombatEventEntry* pEntries;
};

class CombatEventSource {
protected:
    void Unregister(unsigned int auiEventID, const CombatPtr& arObjectPtr);

    CombatEventMap Map;
    BSSpinLock Lock;
    unsigned int uiRegisteredEvents;
    unsigned int uiModifiedCount;
};

void CombatEventSource::Unregister(unsigned int auiEventID, const CombatPtr& arObjectPtr) {
    BSAutoLock<BSSpinLock> lock(Lock);
    CombatDelegateArray* pdelegates;
    ArrayEqualFunctor<CombatDelegateBase, CombatPtr> functor;
    if (Map.GetAt(auiEventID, pdelegates) && pdelegates) {
        if (RemoveAllEqual(*pdelegates, arObjectPtr, functor)
            && pdelegates->size == 0) {
            Map.Remove(auiEventID);
            pdelegates->~CombatDelegateArray();
            GetMemoryManager().Deallocate(pdelegates, false);
            uiRegisteredEvents &= ~(1 << auiEventID);
            ++uiModifiedCount;
        }
    }
}
}   // namespace ns_CombatEventSource_Unregister
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
