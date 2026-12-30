// Functions of game/ai/combat/CombatBehaviorRangedGrenade in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AITimer.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <float.h>
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "BSScrapArray.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/CombatBehaviorContext.h"
#include "shared/CombatStaticBlackboard.h"
#include "shared/CombatBehaviorContextBase.h"
#include "shared/BGSObjectInstanceT.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "shared/BGSObjectInstance.h"
#include "BSFixedString.h"
#include "Actor.h"
#include "types/CombatBehaviorContextGrenade.h"

// @f4 0x140886f80  game/ai/combat/CombatBehaviorRangedGrenade.cpp:103
namespace ns_CombatBehaviorContextGrenade_ctor_CombatInventoryItem {
class NiAVObject;
class BGSEquipSlot;
class BGSEquipIndex {
public:
  unsigned index;
  BGSEquipIndex() : index(~0u) {}
};
class BSHandleRefObject : public NiRefObject {
public:
  void release() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  BGSEquipIndex GetEquipIndex(const BGSEquipSlot *) const;
};
class Actor : public TESObjectREFR {};

class CombatController {
public:
  char behaviorState[0x68];
  unsigned hAttacker;
  char actorState[0x178 - 0x6c];
  Actor *spCachedAttacker;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char executionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                              NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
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
  ActorSource(Actor *ptr, ActorHandle h) throw() : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

extern float AITimer_fTimer;
extern const float fCombatRangedGrenadeThrowMinimumRange_uValue_str, fCombatRangedGrenadeProjectileDelay_uValue_str, fCombatRangedGrenadeExplosionRadiusPower_uValue_str;
class TESAmmo;
class BGSProjectile;
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refs;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm*, TBO_InstanceData*);
  BGSObjectInstance(const BGSObjectInstance &);
  BGSObjectInstance& operator=(const BGSObjectInstance&);
  ~BGSObjectInstance() {
    TBO_InstanceData* old = spInstanceData;
    if (old && !_InterlockedDecrement(&old->refs)) delete old;
  }
};
class CombatInventoryItem {
public:
  struct Methods {
    void *slots[5];
    float (*GetMinRange)(const CombatInventoryItem *);
    float (*GetMaxRange)(const CombatInventoryItem *);
  } *methods;
  unsigned referenceCount, itemID;
  BGSObjectInstance Item;
  float fScore;
  unsigned Flags;
  const BGSEquipSlot *Slot;
};
class CombatInventoryItemRanged : public CombatInventoryItem {
public:
  TESAmmo *QAmmo() const;
};
class CombatAimController : public NiRefObject {
public:
  enum PRIORITY { kNormal = 0 };
  char targetingState[0x20];
  unsigned uiOwnerID, Flags;
  void SetOwnerID(const BGSObjectInstance &item, BGSEquipIndex equip) {
    uiOwnerID = (item.pObject ? item.pObject->iFormID << 8 : 0) | equip.index;
  }
  struct Timer {
    float fStartTime, fTargetTime;
    bool Expired() const { return AITimer_fTimer - fStartTime >= fTargetTime; }
  } UpdateTimer;
};
class CombatProjectileAimController : public CombatAimController {
public:
  char projectileData[0x10];
  float fProjectileDelay;
  char aimData[0xa8 - 0x54];
  float fFireTime;
  struct { float fMin, fMax; } Range;
  float fAimVariance;
  char fireNodeState[0x18];
  CombatProjectileAimController(CombatController *, BGSProjectile *, const BGSObjectInstance &,
                                NiAVObject *, float, PRIORITY);
  struct Methods {
    void *preceding[13];
    void (*Update)(CombatProjectileAimController *);
  };
  void release() { DecRefCount(); }
  void Update() { (*reinterpret_cast<Methods **>(this))->Update(this); }
  bool CanUpdate() const {
    return (static_cast<unsigned char>(~static_cast<unsigned char>(Flags >> 1)) & 1) != 0;
  }
};
extern const float TESObjectWEAP_fDefaultFireSeconds;
class TESObjectWEAP : public TESForm {
public:
  struct RangedData { BGSProjectile* pOverrideProjectile; float fFireSeconds; };
  struct InstanceData : TBO_InstanceData {
    char instanceState[0x98 - 0x10];
    RangedData* pRangedData;
    char weaponState[0xc8 - 0xa0];
    float fSpeed;
  };
  char weaponState[0x198 - 0x20];
  InstanceData WeaponData;
  float GetFireSeconds(const InstanceData* instance) const {
    float time = TESObjectWEAP_fDefaultFireSeconds;
    if (instance && instance->pRangedData) return instance->pRangedData->fFireSeconds;
    if (WeaponData.pRangedData) return WeaponData.pRangedData->fFireSeconds;
    return time;
  }
  BGSProjectile *GetProjectile(const TESAmmo *, const InstanceData *) const;
};
class CombatBehaviorContextGrenade;
template <class Context, class Base> class CombatBehaviorStaticBlackboardBase {};
template <class Context>
class CombatBehaviorContext
    : public CombatStaticBlackboard<
          CombatBehaviorStaticBlackboardBase<Context, CombatBehaviorContextBase>> {};
template<class Context, class Event> class CombatBehaviorEventSink {
public:
  CombatBehaviorEventSink();
};
class CombatSuppressiveFireRequest;
template<class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  T* GetObject() const { return static_cast<T*>(pObject); }
  typename T::InstanceData* GetInstanceData() const { return static_cast<typename T::InstanceData*>(spInstanceData); }
  BGSObjectInstanceT() : BGSObjectInstance(0,0) {}
  BGSObjectInstanceT(const BGSObjectInstance& item) : BGSObjectInstance(item.pObject, item.spInstanceData) {}
};
class BGSExplosion {
public:
  char explosionState[0x124];
  float fInnerRadius, fOuterRadius;
};
class BGSProjectile {
public:
  char projectileState[0xe8];
  BGSExplosion* pExplosion;
};
class CombatFormulas {
public:
  static float CalcExplosionPowerDistance(float innerRadius, float outerRadius, float power);
};
class CombatBehaviorContextGrenade : public CombatBehaviorContext<CombatBehaviorContextGrenade>,
    public CombatBehaviorEventSink<CombatBehaviorContextGrenade, CombatSuppressiveFireRequest> {
public:
  NiPointer<CombatProjectileAimController> spAimController;
  BGSObjectInstanceT<TESObjectWEAP> Weapon;
  BGSEquipIndex EquipIndex;
  float fExplosionRadius;
  float fLastThrowTimeStamp;
  CombatBehaviorContextGrenade(const CombatInventoryItem*);
};

// src: PC_PDB_2019 0x140886f80
CombatBehaviorContextGrenade::CombatBehaviorContextGrenade(const CombatInventoryItem* apEquippedItem)
    : fExplosionRadius(0), fLastThrowTimeStamp(-FLT_MAX) {
  CombatController* combat = CombatBehaviorController_pCurrentThread->pController->pCombatController;
  ActorRef spattacker(ActorSource(combat->spCachedAttacker, ActorHandle(combat->hAttacker)));
  {
    BGSObjectInstance item(apEquippedItem->Item);
    Weapon = BGSObjectInstanceT<TESObjectWEAP>(item);
  }
  EquipIndex = spattacker.actor->GetEquipIndex(apEquippedItem->Slot);
  TESAmmo* ammo = static_cast<const CombatInventoryItemRanged*>(apEquippedItem)->QAmmo();
  BGSProjectile* projectile = Weapon.GetObject()->GetProjectile(
      ammo, Weapon.GetInstanceData());
  if (projectile) {
    void* memory = MemoryManager::Instance().Allocate(sizeof(CombatProjectileAimController), 0, false);
    CombatProjectileAimController* aim;
    if (memory) {
      CombatController* owner = CombatBehaviorController_pCurrentThread->pController->pCombatController;
      float range = apEquippedItem->methods->GetMaxRange(apEquippedItem);
      aim = new (memory) CombatProjectileAimController(owner, projectile, Weapon, 0, range, CombatAimController::kNormal);
    } else {
      aim = 0;
    }
    spAimController.Set(aim);
    spAimController.ptr->SetOwnerID(Weapon, EquipIndex);
    spAimController.ptr->Flags |= 0x1000;
    TESObjectWEAP* weapon = Weapon.GetObject();
    const TESObjectWEAP::InstanceData* instance = Weapon.GetInstanceData();
    float fireTime = weapon->GetFireSeconds(instance);
    spAimController.ptr->fFireTime = fireTime / (instance ? instance->fSpeed : weapon->WeaponData.fSpeed);
    float minimum = fCombatRangedGrenadeThrowMinimumRange_uValue_str;
    float range = apEquippedItem->methods->GetMinRange(apEquippedItem);
    spAimController.ptr->Range.fMin = range > minimum ? range : minimum;
    spAimController.ptr->fProjectileDelay = fCombatRangedGrenadeProjectileDelay_uValue_str;
    if (spAimController.ptr->UpdateTimer.Expired() && spAimController.ptr->CanUpdate())
      spAimController.ptr->Update();
    BGSExplosion* explosion = projectile->pExplosion;
    fExplosionRadius = explosion ? CombatFormulas::CalcExplosionPowerDistance(explosion->fInnerRadius,
        explosion->fOuterRadius, fCombatRangedGrenadeExplosionRadiusPower_uValue_str) : 0;
  }
}
}   // namespace ns_CombatBehaviorContextGrenade_ctor_CombatInventoryItem

// @f4 0x140887340  game/ai/combat/CombatBehaviorRangedGrenade.cpp:134
namespace ns_CombatBehaviorContextGrenade_StartThrow {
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

class BSFixedString;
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


// src: PC_PDB_2019 AITimeStamp
class AITimeStamp
{
public:
    AITimeStamp() {}
    explicit AITimeStamp(float afTimeStamp) : fTimeStamp(afTimeStamp) {}

    float fTimeStamp;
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

class CombatGroup
{
public:
    uint8_t unk00[0x78];
    CombatBlackboard* pBlackboard;  // +0x78
};

class CombatController : public CombatEventSource
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }

    CombatGroup* pCombatGroup;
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

class TESObjectWEAP;

namespace ActionInput
{
    // src: PC_PDB_2019 ActionInput::Data (layout reasoned: built from the equip index it is given)
    struct Data
    {
        Data(const BGSEquipIndex& aEquipIndex) : EquipIndex(aEquipIndex) {}
        BGSEquipIndex EquipIndex;
    };
}

class CombatAnimation
{
public:
    // src: reasoned name (the grenade throw animation)
    enum ANIM : int
    {
        kThrowGrenade = 0x14
    };
    static bool Execute(Actor* apActor, ANIM aeAnim, ActionInput::Data aData);
};

class CombatProjectileAimController : public NiRefObject
{
public:
    void StartFiring();
};

class CombatDialogueManager
{
public:
    bool StartDialogue(CombatController* apController, int aiType, int aiTopic, bool abInterrupt, float afTimer) const;
};

extern CombatDialogueManager* BSTSingletonSDMBase_pinstanceS_CombatDialogueManager;  // the combat dialogue manager
// When a grenade was last thrown by the group.
extern const CombatBlackboardKey<AITimeStamp> LastGrenadeThrowTimeStampKey;

class CombatSuppressiveFireRequest;
template <class T, class TEvent>
class CombatBehaviorEventSink
{
public:
    virtual ~CombatBehaviorEventSink();
};

// src: PC_PDB_2019 CombatBehaviorContextGrenade
class CombatBehaviorContextGrenade : public CombatBehaviorContext<CombatBehaviorContextGrenade>,
    public CombatBehaviorEventSink<CombatBehaviorContextGrenade, CombatSuppressiveFireRequest>
{
public:
    bool StartThrow();

    NiPointer<CombatProjectileAimController> spAimController;  // +0x08
    BGSObjectInstanceT<TESObjectWEAP> Weapon;                 // +0x10
    BGSEquipIndex EquipIndex;                                 // +0x20
    float fExplosionRadius;                                   // +0x24
    AITimeStamp fLastThrowTimeStamp;                          // +0x28
};

// src: PC_PDB_2019 0x140887340
bool CombatBehaviorContextGrenade::StartThrow()
{
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
    const bool bThrown = CombatAnimation::Execute(spattacker, CombatAnimation::kThrowGrenade, EquipIndex);
    if (bThrown && spAimController) {
        spAimController->StartFiring();
        fLastThrowTimeStamp = AITimeStamp(AITimer_fTimer);
        BSTSingletonSDMBase_pinstanceS_CombatDialogueManager->StartDialogue(CombatBehaviorController_pCurrentThread->pController->pCombatController, 3, 35, false, -1.0f);
        CombatBehaviorController_pCurrentThread->pController->pCombatController->pCombatGroup->pBlackboard->Set<AITimeStamp>(LastGrenadeThrowTimeStampKey,
            AITimeStamp(AITimer_fTimer));
    }
    return bThrown;
}
}   // namespace ns_CombatBehaviorContextGrenade_StartThrow

// @f4 0x140887850  game/ai/combat/CombatBehaviorRangedGrenade.cpp:225
namespace ns_CombatBehaviorContextGrenade_ProcessEvent {


template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  void reset() {
    if (m_pObject) {
      NiPointer<T> previous;
      previous.m_pObject = m_pObject;
      m_pObject = 0;
    }
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> HandleType;
  static bool GetSmartPointer(const HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};

typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
// @f4-second-body 0x140023870
template <>
inline bool
BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
    const HandleType &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<Actor *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != 0;
}

struct ActorSource {
  Actor *pDirect;
  ActorHandle hActor;
  ActorSource(Actor *apActor, const ActorHandle &ahActor)
      : pDirect(apActor), hActor(apActor ? BSUntypedPointerHandle_21_5_hNull : ahActor) {}
};
struct ActorRef {
  NiPointer<Actor> spHeld;
  Actor *pActor;
  ActorRef(const ActorSource &arSource) {
    if (arSource.hActor.iBits) {
      ActorManager::GetSmartPointer(arSource.hActor, spHeld);
      pActor = spHeld;
    } else
      pActor = arSource.pDirect;
  }
  operator Actor *() const { return pActor; }
  Actor *operator->() const { return pActor; }
};

class CombatState {
public:
  char targetState[0x22];
  bool bCanAttack;
  const NiPoint3 &GetTargetLocation() const;
};
class CombatController {
public:
  char behaviorState[0x48];
  CombatState *pCombatState;
  char behaviorOwnership[0x18];
  ActorHandle hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() const {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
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
static inline CombatController *GetCombatController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

class CombatSuppressiveFireBehavior {
public:
  void StartedSuppression();
};
template <class A, class B> struct BSTTuple {
  A first;
  B second;
};
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  template <class A, class B> unsigned Add(A, B);
};
class CombatSuppressiveFireRequest {
public:
  BSTArray<BSTTuple<float, CombatController *>, BSTArrayHeapAllocator>
      SuppressorArray;
  Actor *pActor;
  NiPoint3 ActorLocation, ThreatLocation;
  float fActorThreatAngle;
  CombatSuppressiveFireBehavior* spBehavior;
  unsigned eType, Flags;
  void AddSuppressor(float afScore,
                     CombatController *apSuppressorCombatController) {
    if (afScore > 0.0f)
      SuppressorArray.Add(afScore, apSuppressorCombatController);
  }
  bool GetFlag(unsigned bit) const {
    return (static_cast<unsigned char>(Flags >> bit) & 1) != 0;
  }
  float CalculateSuppressorScore(Actor *, const NiPoint3 &) const;
  const NiPointer<CombatSuppressiveFireBehavior> &
  CreateSuppressiveFireBehavior(Actor *);
};
class CombatProjectileAimController {
public:
  virtual ~CombatProjectileAimController();
  virtual void DeleteThis();
  virtual void GetObjectType();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual bool CheckAim(float);
  bool CheckRange();
  char projectileAimState[0x80 - sizeof(void *)];
  NiPoint3 TargetLocation;
};
class CombatBehaviorContextGrenade {
public:
  char contextBase[8];
  CombatProjectileAimController *spAimController;
  BGSObjectInstance Weapon;
  BGSEquipIndex EquipIndex;
  float fExplosionRadius, fLastThrowTimeStamp;
  bool CheckShouldThrow() const;
  bool StartThrow();
  void ProcessEvent(CombatSuppressiveFireRequest &);
};
extern SettingT<GameSettingCollection> fCombatRangedGrenadeProjectileFiringArc;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeSuppressChanceSelf;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeSuppressChance;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeSuppressScoreMult;
namespace BSRandom {
float Float0To1();
}
// src: PC_PDB_2019 0x140887850
void CombatBehaviorContextGrenade::ProcessEvent(
    CombatSuppressiveFireRequest &arRequest) {
  if (arRequest.GetFlag(29)) {
    ActorRef spattacker(GetCombatController()->Attacker());
    if (spattacker->CanThrow(EquipIndex) &&
        (!spAimController || spAimController->CheckRange()) &&
        (!spAimController ||
         spAimController->CheckAim(
             fCombatRangedGrenadeProjectileFiringArc.uValue.f)) &&
        StartThrow()) {
      Actor *suppressor;
      {
        ActorRef current(GetCombatController()->Attacker());
        suppressor = current.pActor;
      }
      arRequest.CreateSuppressiveFireBehavior(suppressor)->StartedSuppression();
    }
  } else {
    ActorRef spattacker(GetCombatController()->Attacker());
    float chance = arRequest.pActor == spattacker.pActor
                       ? fCombatRangedGrenadeSuppressChanceSelf.uValue.f
                       : fCombatRangedGrenadeSuppressChance.uValue.f;
    if (!(BSRandom::Float0To1() > chance) && !(arRequest.Flags & 0x80000000u) &&
        spattacker->CanThrow(EquipIndex) && CheckShouldThrow()) {
      CombatState *state = GetCombatController()->pCombatState;
      if (state->bCanAttack) {
        const NiPoint3 &target = spAimController
                                     ? spAimController->TargetLocation
                                     : state->GetTargetLocation();
        float score =
            arRequest.CalculateSuppressorScore(spattacker.pActor, target);
        score *= fCombatRangedGrenadeSuppressScoreMult.uValue.f;
        arRequest.AddSuppressor(score, GetCombatController());
      }
    }
  }
}
}   // namespace ns_CombatBehaviorContextGrenade_ProcessEvent

// @f4 0x140887ca0  game/ai/combat/CombatBehaviorRangedGrenade.cpp:279
namespace ns_CombatBehaviorGrenadeThrow_Enter {
class TESObjectCELL;


class HandleManager;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  T *operator->() const throw() { return ptr; }
  operator T *() const throw() { return ptr; }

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
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
  const unsigned *Raw() const { return &this->value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
};
class Actor : public TESObjectREFR {
public:
  bool IsStartingAttack(BGSEquipIndex aEquipIndex) const throw();
  bool CanThrow(BGSEquipIndex aEquipIndex) const throw();
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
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
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

class CombatState {
public:
  char state[0x22];
  bool bCanAttack;
};
struct CombatController {
  char state[0x48];
  CombatState *pCombatState;
  char state50[0x68 - 0x50];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorStack {
  unsigned char *pBuffer;
  unsigned uiBufferSize;
  unsigned uiSize;
};
struct BehaviorFrame {
  const void *node;
  unsigned stackOffset;
  unsigned state;
};
struct BehaviorFrames {
  CombatBehaviorStack stack;
  unsigned capacity;
  union {
    BehaviorFrame *heap;
    BehaviorFrame local[1];
  };
};
struct ObjectPtr {
  BehaviorFrames *pThread;
  unsigned uiStackIndex;
  unsigned depth;
};
class CombatBehaviorThread {
public:
  char stack[0x128];
  ObjectPtr current;
  char pad[0x158 - 0x128 - sizeof(ObjectPtr)];
  CombatBehaviorController *pController;
  void SetFailed(bool abFailed) throw();
  void Ascend() throw();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
static inline CombatController *CurrentController() throw() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}
template <class T> class CombatBehaviorContext {
public:
  static T *GetContext() throw() {
    ObjectPtr current = CombatBehaviorController_pCurrentThread->current;
    BehaviorFrames *frames = current.pThread;
    BehaviorFrame *entries =
        (frames->capacity & 0x80000000u) ? frames->local : frames->heap;
    return reinterpret_cast<T *>(frames->stack.pBuffer +
                                 entries[current.uiStackIndex].stackOffset);
  }
};

class CombatProjectileAimController {
public:
  virtual ~CombatProjectileAimController() throw();
  virtual void DeleteThis() throw();
  virtual void GetObjectType() throw();
  virtual void SaveGame() throw();
  virtual void LoadGame() throw();
  virtual void Slot05() throw();
  virtual void Slot06() throw();
  virtual void Slot07() throw();
  virtual void Slot08() throw();
  virtual void Slot09() throw();
  virtual bool CheckAim(float afArc) throw();
  bool CheckRange() throw();
};

class CombatBehaviorContextGrenade : public CombatBehaviorContext<CombatBehaviorContextGrenade> {
public:
  void *pad00;
  CombatProjectileAimController *pAimController;
  char pad10[0x10];
  BGSEquipIndex EquipIndex;
  bool CheckShouldThrow() const throw();
  bool StartThrow() throw();
};
template <class Context> class CombatBehaviorContextAction {};

extern BGSEquipIndex BGSEquipIndex_INVALID;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeProjectileFiringArc;

class CombatBehaviorGrenadeThrow
    : public CombatBehaviorContextAction<CombatBehaviorContextGrenade> {
public:
  void Enter();
};

// src: PC_PDB_2019 0x140887ca0
void CombatBehaviorGrenadeThrow::Enter() {
  ActorRef spattacker(CurrentController()->Attacker());
  CombatBehaviorContextGrenade *context = CombatBehaviorContextGrenade::GetContext();
  if (spattacker.actor->IsStartingAttack(BGSEquipIndex_INVALID) ||
      !spattacker.actor->CanThrow(context->EquipIndex) || !context->CheckShouldThrow() ||
      !CurrentController()->pCombatState->bCanAttack ||
      (context->pAimController && !context->pAimController->CheckRange()) ||
      (context->pAimController &&
       !context->pAimController->CheckAim(fCombatRangedGrenadeProjectileFiringArc.uValue.f)) ||
      !context->StartThrow()) {
    CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
    thread->SetFailed(true);
    thread->Ascend();
  }
}
}   // namespace ns_CombatBehaviorGrenadeThrow_Enter

// @f4 0x1408881d0  game/ai/combat/CombatBehaviorRangedGrenade.cpp:343
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorGrenadeThrowAtGroup_Enter {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
  NiPoint3A(const NiPoint3 &p) { x = p.x; y = p.y; z = p.z; }
};


class HandleManager;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};

class TESForm {
public:
  virtual ~TESForm();
  char pad08[0x18];
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  operator T *() const { return ptr; }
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
  explicit BSPointerHandle(unsigned bits = 0) { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
};
class Actor : public TESObjectREFR {
public:
  bool IsStartingAttack(BGSEquipIndex aEquipIndex) const;
  bool CanThrow(BGSEquipIndex aEquipIndex) const;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle, NiPointer<T> &out) {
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
extern const NiPoint3 NiPoint3_UNIT_Z;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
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

class CombatState {
public:
  char state[0x22];
  bool bCanAttack;
};
class CombatGroup {
public:
  char state[0x18];
  unsigned uiTargetCount;
};
struct CombatController {
  char state[0x40];
  CombatGroup *pCombatGroup;
  CombatState *pCombatState;
  char state50[0x68 - 0x50];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() { return ActorSource(spCachedAttacker, ActorHandle(hAttacker)); }
  ActorSource Target() { return ActorSource(spCachedTarget, ActorHandle(hTarget)); }
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorStack {
  unsigned char *pBuffer;
  unsigned uiBufferSize;
  unsigned uiSize;
};
struct BehaviorFrame {
  const void *node;
  unsigned stackOffset;
  unsigned state;
};
struct BehaviorFrames {
  CombatBehaviorStack stack;
  unsigned capacity;
  union {
    BehaviorFrame *heap;
    BehaviorFrame local[1];
  };
};
struct ObjectPtr {
  BehaviorFrames *pThread;
  unsigned uiStackIndex;
  unsigned depth;
};
class CombatBehaviorThread {
public:
  char stack[0x128];
  ObjectPtr current;
  char pad[0x158 - 0x128 - sizeof(ObjectPtr)];
  CombatBehaviorController *pController;
  void SetFailed(bool abFailed);
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
static inline CombatController *CurrentController() { return CombatBehaviorController_pCurrentThread->pController->pCombatController; }
template <class T> class CombatBehaviorContext {
public:
  static T *GetContext() {
    ObjectPtr current = CombatBehaviorController_pCurrentThread->current;
    BehaviorFrames *frames = current.pThread;
    BehaviorFrame *entries = (frames->capacity & 0x80000000u) ? frames->local : frames->heap;
    return reinterpret_cast<T *>(frames->stack.pBuffer + entries[current.uiStackIndex].stackOffset);
  }
};

class CombatProjectileAimController {
public:
  virtual ~CombatProjectileAimController();
  virtual void DeleteThis();
  virtual void GetObjectType();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void Slot05();
  virtual void Slot06();
  virtual void Slot07();
  virtual void Slot08();
  virtual void Slot09();
  virtual bool CheckAim(float afArc);
  bool CheckRange();
  char state[0x78];
  NiPoint3 kTargetPoint;
  char aimState[0x18];
  float fAttackTime;
};

class CombatBehaviorContextGrenade : public CombatBehaviorContext<CombatBehaviorContextGrenade> {
public:
  void *pad00;
  CombatProjectileAimController *pAimController;
  char pad10[0x10];
  BGSEquipIndex EquipIndex;
  float fThrowChance;
  bool CheckShouldThrow() const;
  bool StartThrow();
  bool CheckThrowAim(float afArc) {
    CombatProjectileAimController *paim = pAimController;
    return !paim || paim->CheckAim(afArc);
  }
};

struct TargetLocation {
  NiPointer<TESObjectREFR> spTarget;
  NiPoint3 kLocation;
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  __forceinline explicit BSTArray(unsigned auiReserveSize) {
    InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiReserveSize, sizeof(T));
  }
  __forceinline ~BSTArray() { clear(); }
  __forceinline void clear() {
    if (this->QBuffer()) {
      T *element = static_cast<T *>(this->QBuffer());
      if (size) {
        size_t remaining = size;
        do {
          element->~T();
          ++element;
        } while (--remaining);
      }
      this->Deallocate();
      size = 0;
    }
  }
  T *begin() {
    T *p = static_cast<T *>(this->QBuffer());
    if (!size)
      p = 0;
    return p;
  }
  T *end() {
    if (!size)
      return 0;
    return static_cast<T *>(this->QBuffer()) + size;
  }
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
template <class Array, class Functor> __forceinline void ForEach(Array &arArray, Functor aFunctor) {
  for (auto it = arArray.begin(), last = arArray.end(); it != last; ++it) {
    if (aFunctor(*it) == kStop)
      break;
  }
}
}

class Explosion {
public:
  static bool RunLOSPick(const Explosion *apExplosion, const NiPoint3A &arStart, TESObjectREFR *apTarget,
                         const NiPoint3A &arEnd, const NiPoint3A &arOffset, ObjectHandle ahIgnore);
};
class CombatUtilities {
public:
  static float CalculateDesiredAttackRange(Actor *apTarget, TESObjectREFR *apAttacker);
};

static inline bool IsBeyondRange(Actor *apTarget, Actor *apAttacker, float afRange) {
  return CombatUtilities::CalculateDesiredAttackRange(apTarget, apAttacker) > afRange;
}

struct CollectTargets {
  float &fattackTime;
  const NiPoint3 &kTargetPoint;
  CombatBehaviorContextGrenade *&pcontext;
  BSTArray<TargetLocation, BSScrapArrayAllocator> &targetLocationArray;
};
extern BSContainer::ForEachResult CombatGroup_ForEachTargetT_lambda_e926cdb3(const CombatGroup *apGroup, const CollectTargets &arFunctor,
                                                Actor *apIgnoreTarget);

struct CountVisibleTargets {
  const NiPoint3 &kTargetPoint;
  unsigned &uivalidTargetCount;
  const unsigned &uirequiredTargetCount;
  __forceinline BSContainer::ForEachResult operator()(TargetLocation &arLocation) const {
    if (Explosion::RunLOSPick(0, kTargetPoint, arLocation.spTarget, arLocation.kLocation,
                              NiPoint3_UNIT_Z, ObjectHandle(BSUntypedPointerHandle_21_5_hNull.value)))
      ++uivalidTargetCount;
    return uivalidTargetCount >= uirequiredTargetCount ? BSContainer::kStop : BSContainer::kContinue;
  }
};

extern unsigned iCombatRangedGrenadeThrowAtGroupTargetCountMin_uValue_str, iCombatRangedGrenadeThrowAtGroupTargetCountMax_uValue_str;
extern float fCombatRangedGrenadeThrowMinimumRange_uValue_str, fCombatRangedGrenadeThrowAtGroupMinExplosionRadius_uValue_str, fCombatRangedGrenadeProjectileFiringArc_uValue_str;
extern Actor *TESObjectREFR_pPlayerRefr;
extern BGSEquipIndex BGSEquipIndex_INVALID;

class CombatBehaviorGrenadeThrowAtGroup {
public:
  void Enter();
};

// src: PC_PDB_2019 0x1408881d0
void CombatBehaviorGrenadeThrowAtGroup::Enter() {
  bool bstarted = false;
  CombatGroup *pgroup = CurrentController()->pCombatGroup;
  CombatBehaviorContextGrenade *pcontext = CombatBehaviorContextGrenade::GetContext();
  if (pgroup->uiTargetCount >= iCombatRangedGrenadeThrowAtGroupTargetCountMin_uValue_str && !(fCombatRangedGrenadeThrowAtGroupMinExplosionRadius_uValue_str >= pcontext->fThrowChance)) {
    ActorRef spattacker(CurrentController()->Attacker());
    ActorRef sptarget(CurrentController()->Target());
    unsigned uirequiredTargetCount =
        sptarget.actor == TESObjectREFR_pPlayerRefr || IsBeyondRange(sptarget.actor, spattacker.actor, fCombatRangedGrenadeThrowMinimumRange_uValue_str) ? iCombatRangedGrenadeThrowAtGroupTargetCountMax_uValue_str : iCombatRangedGrenadeThrowAtGroupTargetCountMin_uValue_str;
    if (pgroup->uiTargetCount >= uirequiredTargetCount && !spattacker.actor->IsStartingAttack(BGSEquipIndex_INVALID) &&
        spattacker.actor->CanThrow(pcontext->EquipIndex) && pcontext->pAimController && pcontext->CheckShouldThrow() &&
        CurrentController()->pCombatState->bCanAttack &&
        (!pcontext->pAimController || pcontext->pAimController->CheckRange())) {
      const NiPoint3 &ktargetPoint = pcontext->pAimController->kTargetPoint;
      float fattackTime = pcontext->pAimController->fAttackTime;
      BSTArray<TargetLocation, BSScrapArrayAllocator> targetLocationArray(pgroup->uiTargetCount);
      CollectTargets collect = {fattackTime, ktargetPoint, pcontext, targetLocationArray};
      CombatGroup_ForEachTargetT_lambda_e926cdb3(pgroup, collect, sptarget.actor);
      const unsigned uiothersRequired = uirequiredTargetCount - 1;
      if (targetLocationArray.size >= uiothersRequired) {
        unsigned uivalidTargetCount = 0;
        CountVisibleTargets count = {ktargetPoint, uivalidTargetCount, uiothersRequired};
        BSContainer::ForEach(targetLocationArray, count);
        if (uivalidTargetCount >= uiothersRequired &&
            pcontext->CheckThrowAim(fCombatRangedGrenadeProjectileFiringArc_uValue_str))
          bstarted = pcontext->StartThrow();
      }
    }
  }
  if (!bstarted) {
    CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
    thread->SetFailed(true);
    thread->Ascend();
  }
}
}   // namespace ns_CombatBehaviorGrenadeThrowAtGroup_Enter
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140889610  game/ai/combat/CombatBehaviorTree.inl:41
namespace ns_CombatBehaviorTree_AddConditionalSelectorNode_CombatBehaviorFunc1 {
struct BSFixedString {
    const char* data;
    BSFixedString(const char* text);
    ~BSFixedString();
};

struct Node {
    char header[8];
    char name[8];
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
Node* CombatBehaviorTree_CreateConditionalNode_Actor_CombatBehaviorAttacker(void* owner, bool flag);
void BSFixedString_operator_assign_2(void* destination, const BSFixedString& source);
void CombatBehaviorTreeNode_AddChild(Node* node, void* context);
void CombatBehaviorTree_AddNode(void* result, void* name, void* context);

// Creates a named node, labels it and registers it.
void* CombatBehaviorTree_AddConditionalSelectorNode_CombatBehaviorFunc1(void* result, void* apName, void* arCondition, void* apNode)
{
    Node* node = CombatBehaviorTree_CreateConditionalNode_Actor_CombatBehaviorAttacker(arCondition, true);
    char pname[260];
    FormatTextBuffer(pname, 260, "ConditionalNode - %s", apName);
    BSFixedString_operator_assign_2(node->name, BSFixedString(pname));
    CombatBehaviorTreeNode_AddChild(node, apNode);
    CombatBehaviorTree_AddNode(result, apName, apNode);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddConditionalSelectorNode_CombatBehaviorFunc1

// @f4 0x1408896c0  game/ai/combat/CombatBehaviorTree.inl:56
namespace ns_CombatBehaviorTree_AddRandomNode_CombatBehaviorContextGrenade {
// BSFixedString: a pooled engine string, one pointer wide. The constructor from text, assignment from text and the
// destructor are bound by name; the move construction and move assignment are called by their addresses.
class BSFixedString
{
public:
	BSFixedString(const char* a_string);
	BSFixedString& operator=(const char* a_string);

	BSFixedString() {}
	~BSFixedString();
	BSFixedString* BSFixedString_ctor_3(BSFixedString* a_other);
	BSFixedString& BSFixedString_operator_assign_2(BSFixedString&& a_other);

	const char* m_data;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

int FormatTextBuffer(char* a_buffer, size_t a_size, const char* a_format, ...);

// src: RTTI (??_7?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBe
// haviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextGrenade@@P81@EBAMXZ@@@@@@@@@@6B@
// at CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextGrenade, the vtable installed here).
extern const void* const CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextGrenade;

// The behaviour context the chance is read from. It is declared with two empty bases (multiple inheritance), which
// is what makes its member function pointers a pointer and an adjustment, 16 bytes.
class CombatBehaviorContextGrenadeFirstBase
{
};

class CombatBehaviorContextGrenadeSecondBase
{
};


// The chance: an expression that calls a float const member function of the context.
struct GrenadeConstChanceExpression
{
	float (CombatBehaviorContextGrenade::*m_function)() const;  // 00
};

// The condition: a bool function of one float, called with the chance.
struct GrenadeConstRandomCondition
{
	bool (*m_function)(float);                 // 00
	GrenadeConstChanceExpression m_argument;  // 08
};

bool RandomBoolChance(float a_chance);

// A behaviour-tree node: vtable, name, the rest of the base part (built by CombatBehaviorTreeNode_ctor).
struct CombatBehaviorTreeNode
{
	const void* const* m_vtable;  // 00
	BSFixedString m_name;         // 08
	CombatBehaviorTreeNode* pParent;                  // 10
	void* pChildArray;                  // 18
	void* unk20;                  // 20
};

// The conditional node built here: the base node, its condition and a flag set on creation.
struct GrenadeConstRandomConditionalNode : CombatBehaviorTreeNode
{
	GrenadeConstRandomCondition m_condition;  // 28
	bool m_flag40;                             // 40
};


struct TreeBuilder;

// The value returned: what CombatBehaviorTree_AddNode makes of the node's name and the builder.
struct TreeNodeResult
{
	void* m_first;   // 00
	void* m_second;  // 08

	TreeNodeResult(const TreeNodeResult& a_other);
};

void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* a_node);
void CombatBehaviorTreeNode_AddChild(CombatBehaviorTreeNode* a_node, TreeBuilder* a_builder);
TreeNodeResult CombatBehaviorTree_AddNode(const char* a_name, TreeBuilder* a_builder);

// Creates a random node: a conditional node that passes with the given chance, named "RandomNode - <name>", hands
// it to the builder and returns the builder's result for the name.
TreeNodeResult CombatBehaviorTree_AddRandomNode_CombatBehaviorContextGrenade(const char* apName, const GrenadeConstChanceExpression* arChance, TreeBuilder* apNode)
{
	GrenadeConstRandomCondition condition;
	condition.m_function = RandomBoolChance;
	condition.m_argument = *arChance;

	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	GrenadeConstRandomConditionalNode* node =
		static_cast<GrenadeConstRandomConditionalNode*>(MemoryManager_Instance_cbuffer.Allocate(sizeof(GrenadeConstRandomConditionalNode), 0, false));
	if (node)
	{
		CombatBehaviorTreeNode_ctor(node);
		node->m_vtable = &CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextGrenade;
		node->m_condition = condition;
		node->m_flag40 = true;
	}
	else
	{
		node = 0;
	}

	char pname[260];
	FormatTextBuffer(pname, 260, "RandomNode - %s", apName);
	node->m_name.BSFixedString_operator_assign_2(BSFixedString(pname));
	CombatBehaviorTreeNode_AddChild(node, apNode);
	return CombatBehaviorTree_AddNode(apName, apNode);
}
}   // namespace ns_CombatBehaviorTree_AddRandomNode_CombatBehaviorContextGrenade

// @f4 0x14088bb10  game/ai/combat/CombatDefs.h:146
namespace ns_CombatHandlePtrProxy_Actor_operator_cast_Actor_CombatBehaviorRangedGrenade {

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<Actor,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


// An object given either directly or by handle.  src: PC_PDB_2019 CombatHandlePtrProxy<Actor>
template <class T>
class CombatHandlePtrProxy {
public:
    operator T*() const;

    T* pObject;
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
};

// An object held while it is used, looked up by handle when needed.  src: PC_PDB_2019 CombatHandlePtr<Actor>
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arProxy.pObject;
        }
    }

    NiPointer<T> spObject;
    T* pObject;
};

// The object: looked up by handle when there is one, else the pointer given.
// src: PC_PDB_2019 0x14088bb10
template <class T>
CombatHandlePtrProxy<T>::operator T*() const
{
    return CombatHandlePtr<T>(*this).pObject;
}

template class CombatHandlePtrProxy<Actor>;
}   // namespace ns_CombatHandlePtrProxy_Actor_operator_cast_Actor_CombatBehaviorRangedGrenade
