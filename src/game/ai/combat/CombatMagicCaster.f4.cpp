// Functions of game/ai/combat/CombatMagicCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "MagicTarget.h"
#include "ActorValueOwner.h"
#include "BaseFormComponent.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <float.h>
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "Setting.h"
#include "Actor.h"
#include "AITimer.h"
#include "BSPointerHandle.h"
#include "shared/BSTHashMapTraits.h"
#include "shared/BSTScatterTableTraits.h"
#include "shared/BSTSmallArrayHeapAllocatorCore.h"
#include "shared/CombatBlackboardKey.h"
#include "shared/HandleManager.h"
#include "NiPointer.h"
#include "shared/CombatState.h"
#include "shared/CombatInventory.h"
#include "shared/CombatViewController.h"
#include "shared/CombatBehaviorStack.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/CombatBehaviorTree.h"
#include "TESFileContainer.h"
#include "shared/CombatObjectBase.h"
#include "shared/EffectSetting.h"
#include "BSTSingletonImplicit.h"
#include "BSTArray_inst.h"
#include "types/BGSEquipSlot.h"
#include "types/EffectItem.h"
#include "types/CombatBlackboard.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/CombatGroup.h"
#include "types/CombatBehaviorController.h"
#include "types/TESCombatStyle.h"
#include "types/CombatDelegateBase.h"
#include "types/TBO_InstanceData.h"
#include "types/TESObjectCELL.h"

// @f4 0x141053b90  game/ai/combat/CombatMagicCaster.cpp:362
namespace ns_CombatMagicItemData_GatherData {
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
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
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
class HandleManager;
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
class MagicItem;
class EffectItem;
class CombatMagicEffectData;
class MagicItemTraversalFunctor {
public:
  virtual ~MagicItemTraversalFunctor();
  void *pad8;
};
class MagicItem {
public:
  void Traverse(MagicItemTraversalFunctor &arFunctor) const;
};
class CombatController {
public:
  char controllerState[0x68];
  unsigned hAttacker, hTarget;
  char behaviorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
class CombatMagicItemData : public MagicItemTraversalFunctor {
public:
  const MagicItem *pMagic;
  CombatController *pCombatController;
  NiPointer<Actor> spAttacker;
  NiPointer<Actor> spTarget;
  EffectItem *pBestEffect;
  float fBestEffectScore;
  CombatMagicEffectData *pBestEffectData;
  float fTotalScore;
  bool bSelf;
  bool bConcentration;
  bool GatherData();
};

// src: PC_PDB_2019 0x141053b90
bool CombatMagicItemData::GatherData() {
  {
    ActorRef ref(ActorSource(pCombatController->spCachedAttacker, ActorHandle(pCombatController->hAttacker)));
    spAttacker.Set(ref.actor);
  }
  {
    ActorRef ref(ActorSource(pCombatController->spCachedTarget, ActorHandle(pCombatController->hTarget)));
    spTarget.Set(ref.actor);
  }
  pMagic->Traverse(*this);
  spAttacker.Set(0);
  spTarget.Set(0);
  return pBestEffect != 0;
}
}   // namespace ns_CombatMagicItemData_GatherData

// @f4 0x1410546e0  game/ai/combat/CombatMagicCaster.cpp:530
namespace ns_CombatMagicCaster_CheckCost_CombatInventoryItemMagic {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    operator bool() const { return kHandle.uiBits != 0; }

    Handle kHandle;
};



class Actor;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20)
class TESObjectREFR
{
public:
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

class ActorValueInfo;

// src: PC_PDB_2019 (ActorValueOwner: slot 1 gives an actor value)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;   // slot 1
};

// src: PC_PDB_2019 (Actor: its ActorValueOwner at 0x58)
class Actor : public TESObjectREFR
{
public:
    char cData30[0x58 - 0x30];
    ActorValueOwner kActorValueOwner;   // 0x58
};


extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;   // the invalid actor handle

// A target given either directly or by its handle.
struct CombatTargetRef
{
    CombatTargetRef(Actor* apActor, BSPointerHandle<Actor> ahActor) : pActor(apActor), hActor(apActor ? BSUntypedPointerHandle_21_5_hNull : ahActor) {}

    Actor* pActor;                      // 0x00
    BSPointerHandle<Actor> hActor;      // 0x08
};

// The actor a target reference names, held while in use.
class CombatActorPtr
{
public:
    explicit CombatActorPtr(const CombatTargetRef& arTarget)
    {
        if (arTarget.hActor)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arTarget.hActor, spActor);
            pActor = spActor;
        }
        else
        {
            pActor = arTarget.pActor;
        }
    }
    operator Actor*() const { return pActor; }
    Actor* operator->() const { return pActor; }

    NiPointer<Actor> spActor;           // 0x00
    Actor* pActor;                      // 0x08
};

class MagicItem;

namespace MagicSystem
{
    enum CastingSource
    {
        CASTING_SOURCE_LEFT_HAND = 0
    };
}

namespace MagicUtilities
{
    const ActorValueInfo* GetAssociatedResource(const MagicItem* apMagicItem, MagicSystem::CastingSource aeSource) throw();
}

MagicSystem::CastingSource Actor_GetMagicCastingSource_BGSEquipSlot(Actor* apActor, BGSEquipSlot* apSlot) throw();   // the hand an actor casts from with an equip slot

// src: PC_PDB_2019 (CombatInventoryItemMagic, 88 bytes: pEffect 0x38, fDuration 0x40, fMagnitude 0x44, fCost 0x48; the base
// CombatInventoryItem's equip slot at 0x28 and its slot 22 giving the spell are assumed)
class CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemMagic();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void GetMinRange();
    virtual void GetMaxRange();
    virtual void GetOptimalRange();
    virtual void GetEquipRange();
    virtual void CalculateScore();
    virtual void Clone();
    virtual void CheckBusy();
    virtual void CheckShouldEquip();
    virtual void GetResource();
    virtual void Equip();
    virtual void Unequip();
    virtual void IsValid();
    virtual void GetDescription();
    virtual void GetType();
    virtual void GetEquipType();
    virtual void GetCategory();
    virtual void CreateCaster();
    virtual MagicItem* GetMagicItem() const;   // slot 22

    char cData08[0x28 - 0x08];
    BGSEquipSlot* pEquipSlot;   // 0x28
    char cData30[0x38 - 0x30];
    EffectItem* pEffect;              // 0x38
    float fDuration;            // 0x40
    float fMagnitude;           // 0x44
    float fCost;                // 0x48
};

// src: PC_PDB_2019 (CombatController, 400 bytes: hAttacker 0x68, spCachedAttacker 0x178)
class CombatController
{
public:
    // The attacker: the cached one when there is one, else the attacker handle.
    CombatTargetRef GetAttackerRef() const { return CombatTargetRef(spCachedAttacker, hAttacker); }

    char cData00[0x68];
    BSPointerHandle<Actor> hAttacker;           // 0x68
    char cData6C[0x178 - 0x6c];
    NiPointer<Actor> spCachedAttacker;          // 0x178
};

// src: PC_PDB_2019 (CombatMagicCaster, 32 bytes: spMagicItem 0x10, pMagic 0x18)
class CombatMagicCaster
{
protected:
    static bool CheckCost(const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem);
};

// Whether the attacker has enough of the spell's resource (its magicka or the like) to pay the item's cost.
// src: PC_PDB_2019 0x1410546e0
bool CombatMagicCaster::CheckCost(const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem)
{
    bool bResult = true;
    if (!(apMagicItem->fCost <= 0.0f))
    {
        CombatActorPtr spattacker(apCombatController->GetAttackerRef());
        const MagicSystem::CastingSource eSource = Actor_GetMagicCastingSource_BGSEquipSlot(spattacker, apMagicItem->pEquipSlot);
        const ActorValueInfo* pResource = MagicUtilities::GetAssociatedResource(apMagicItem->GetMagicItem(), eSource);
        if (pResource)
        {
            const float fCost = apMagicItem->fCost;
            bResult = spattacker->kActorValueOwner.GetActorValue(*pResource) > fCost;
        }
    }
    return bResult;
}
}   // namespace ns_CombatMagicCaster_CheckCost_CombatInventoryItemMagic

// @f4 0x141054800  game/ai/combat/CombatMagicCaster.cpp:566
namespace ns_CombatMagicCaster_CheckTargetValid_Actor {
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();  // reasoned name: slot 1, called when the count drops to zero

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

class TESFileArray;
struct TESFileContainer { const TESFileArray* pSourceFiles; };  // member name inferred

class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};




template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

struct OBJ_REFR
{
    NiPoint3A Angle;       // +00 guess
    NiPoint3A Location;    // +10 guess
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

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
    TESObjectCELL* pParentCell;        // +B8
    OBJ_REFR data;                     // +C0
    LOADED_REF_DATA* pLoadedData;      // +F0
    BGSInventoryList* pInventoryList;  // +F8
    ExtraDataList* pExtraList;         // +100 a BSTSmartPointer<ExtraDataList> in the game
    unsigned short usRefScale;         // +108
    unsigned char eModelState;         // +10A
    bool bPredestroyed;                // +10B
};


class Actor : public TESObjectREFR, public MagicTarget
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
        if (m_pObject)
            m_pObject->DecRefCount();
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

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iHandle(ahHandle.iHandle) {}

    unsigned int iHandle;  // guess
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

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy() : pPointer(0) {}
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
        if (arProxy.hHandle.iHandle)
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


class CombatGroup;
class CombatState;
class CombatInventory;
class CombatBlackboard;
class CombatBehaviorController;
class TESCombatStyle;

class CombatController
{
public:
    enum COMBAT_STANCE : int {};

    uint64_t uiUnknown00;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown08;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown10;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown18;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown20;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown28;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown30;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown38;  // CombatEventSource base, meaning unknown
    CombatGroup* pCombatGroup;                     // +0x40
    CombatState* pCombatState;                     // +0x48
    CombatInventory* pCombatInventory;             // +0x50
    CombatBlackboard* pCombatBlackboard;           // +0x58
    CombatBehaviorController* pBehaviorController; // +0x60
    BSPointerHandle<Actor> hAttacker;              // +0x68
    BSPointerHandle<Actor> hTarget;                // +0x6C
    BSPointerHandle<Actor> hLastTarget;            // +0x70
    COMBAT_STANCE eCurrentStance;                  // +0x74
    COMBAT_STANCE eDesiredStance;                  // +0x78
    TESCombatStyle* pCurrentCombatStyle;           // +0x80
    uint64_t uiUnknown88;  // not used here
    uint64_t uiUnknown90;  // not used here
    uint64_t uiUnknown98;  // not used here
    uint64_t uiUnknownA0;  // not used here
    uint64_t uiUnknownA8;  // not used here
    uint64_t uiUnknownB0;  // not used here
    uint64_t uiUnknownB8;  // not used here
    uint64_t uiUnknownC0;  // not used here
    uint64_t uiUnknownC8;  // not used here
    uint64_t uiUnknownD0;  // not used here
    uint64_t uiUnknownD8;  // not used here
    uint64_t uiUnknownE0;  // not used here
    uint64_t uiUnknownE8;  // not used here
    uint64_t uiUnknownF0;  // not used here
    uint64_t uiUnknownF8;  // not used here
    uint64_t uiUnknown100;  // not used here
    uint64_t uiUnknown108;  // not used here
    uint64_t uiUnknown110;  // not used here
    uint64_t uiUnknown118;  // not used here
    uint64_t uiUnknown120;  // not used here
    uint64_t uiUnknown128;  // not used here
    uint64_t uiUnknown130;  // not used here
    uint64_t uiUnknown138;  // not used here
    uint64_t uiUnknown140;  // not used here
    uint64_t uiUnknown148;  // not used here
    uint64_t uiUnknown150;  // not used here
    uint64_t uiUnknown158;  // not used here
    uint64_t uiUnknown160;  // not used here
    uint64_t uiUnknown168;  // not used here
    uint64_t uiUnknown170;  // not used here
    NiPointer<Actor> spCachedAttacker;  // +0x178
    NiPointer<Actor> spCachedTarget;    // +0x180
};


class MagicItem;
class EffectSetting
{
public:
    bool CheckConditions(TESObjectREFR* apTarget, TESObjectREFR* apCaster);  // parameter names are guesses
};

class EffectItemData
{
public:
    float fMagnitude;  // guess
    int iArea;         // guess
    int iDuration;     // guess
};

class EffectItem
{
public:
    float GetMagnitude() const;

    EffectItemData data;            // +0x00
    EffectSetting* pEffectSetting;  // +0x10
};

namespace ActiveEffectFactory
{
    // Arguments for a target check (member names are guesses).
    struct CheckTargetArgs
    {
        MagicTarget* pTarget;           // +0x00
        Actor* pCaster;                 // +0x08
        float fMagnitude;               // +0x10
        EffectSetting* pEffectSetting;  // +0x18
        MagicItem* pMagicItem;          // +0x20
        uint32_t uiUnknown28;           // meaning unknown, not set here
        uint32_t uiResult;              // +0x2C

        CheckTargetArgs(MagicTarget* apTarget, Actor* apCaster, float afMagnitude, EffectSetting* apEffectSetting,
            MagicItem* apMagicItem)
            : pTarget(apTarget), pCaster(apCaster), fMagnitude(afMagnitude), pEffectSetting(apEffectSetting),
              pMagicItem(apMagicItem), uiResult(0)
        {
        }
    };

    bool CheckTargetOverride(EffectItem* apEffect, CheckTargetArgs& arArgs);
}

class CombatController;
class CombatInventoryItemResource;
class BGSSaveFormBuffer;

class CombatInventoryItem
{
public:
    // Slots this function does not use are placeholders.
    virtual ~CombatInventoryItem();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10() = 0;
    virtual void SaveGame(BGSSaveFormBuffer* apBuffer) const;
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual float CalculateScore(CombatController* apCombatController) const = 0;
    virtual CombatInventoryItem* Clone() const = 0;
    virtual bool CheckBusy(CombatController* apCombatController) const;
    virtual void UnknownVirtual60();
    virtual bool GetResource(CombatController* apCombatController, CombatInventoryItemResource& arResource) const;
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    // Slots this function does not use are placeholders.
    virtual void UnknownVirtualA0() = 0;
    virtual void UnknownVirtualA8() = 0;
    virtual MagicItem* GetMagicItem() const;  // reasoned name: returns the spell of the item

    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    EffectItem* pEffect;   // +0x38
    float fDuration;       // +0x40
    float fMagnitude;      // +0x44
    float fCost;           // +0x48
};

class CombatFormObject
{
};

class CombatMagicCaster : public CombatFormObject
{
protected:
    static bool CheckTargetValid(const CombatController* apCombatController, Actor* apTarget,
        const CombatInventoryItemMagic* apMagicItem);
};

// src: PC_PDB_2019 0x141054800
bool CombatMagicCaster::CheckTargetValid(const CombatController* apCombatController, Actor* apTarget,
    const CombatInventoryItemMagic* apMagicItem)
{
    bool bValid = false;
    CombatHandlePtr<Actor> spattacker(CombatHandlePtrProxy<Actor>(apCombatController->spCachedAttacker, apCombatController->hAttacker));
    EffectSetting* pBaseEffect = apMagicItem->pEffect->pEffectSetting;
    if (pBaseEffect->CheckConditions(apTarget, spattacker.pPointer))
    {
        MagicTarget* pMagicTarget = apTarget;
        const EffectItem* pEffect = apMagicItem->pEffect;
        EffectSetting* pEffectSetting = pEffect->pEffectSetting;
        ActiveEffectFactory::CheckTargetArgs checkTarget(pMagicTarget, spattacker.pPointer, pEffect->GetMagnitude(), pEffectSetting,
            apMagicItem->GetMagicItem());
        if (ActiveEffectFactory::CheckTargetOverride(apMagicItem->pEffect, checkTarget))
            bValid = true;
    }
    return bValid;
}
}   // namespace ns_CombatMagicCaster_CheckTargetValid_Actor

// @f4 0x141054ae0  game/ai/combat/CombatMagicCaster.cpp:710
namespace ns_CombatMagicCaster_FindAreaEffectTargets {


class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};

class TESForm {
public:
  virtual ~TESForm() throw();
  char pad08[0x8];
  unsigned flags;
  char pad14[6];
  unsigned char formType;
  char pad1b[5];
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}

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
  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> GetActorHandle() throw();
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

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData() throw();
  long refCount;
};
class BGSObjectInstance {
public:
  BGSObjectInstance(const BGSObjectInstance &) throw();
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *data = spInstanceData;
    if (data && !_InterlockedDecrement(&data->refCount))
      delete data;
  }
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
};

class CombatController {
public:
  char state[0x68];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() const throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
};

struct MagicItemData {
  int iCostOverride;
  unsigned iFlags;
};
class MagicItem {
public:
  struct Methods {
    void *formMethods[128];
    MagicItemData *(*GetData)(MagicItem *) throw();
  } *methods;
  MagicItemData *GetData() throw() { return methods->GetData(this); }
};
class CombatInventoryItemMagic {
public:
  struct Methods {
    void *inventoryItemMethods[22];
    MagicItem *(*GetMagicItem)(const CombatInventoryItemMagic *) throw();
  } *methods;
  char itemData[0x8];
  BGSObjectInstance Item;
  MagicItem *GetMagicItem() const throw() { return methods->GetMagicItem(this); }
  __forceinline BGSObjectInstance GetObjectInstance() const throw() { return Item; }
};


template <class T> class BSScrapArray : public BSScrapArrayAllocator {
public:
  unsigned size;
};
extern unsigned BSTArray_Add_BSPointerHandle_Actor_BSUntypedPointerHandle_TESScriptFunctions_Console(BSScrapArray<ActorHandle> *self, ActorHandle &&amValue) throw();

class CombatUtilities {
public:
  static float CalculateDistanceSquared(const TESObjectREFR *apRef, const NiPoint3 &arLocation) throw();
};
class MagicCaster {
public:
  static bool RunExplosionLOSPick(const NiPoint3 &arLocation, Actor *apTarget) throw();
};
class PlayerCharacter;
extern Actor *pPlayer_2;
struct HighActorArray {
  void *data;
  unsigned capacity;
  unsigned size;
};
extern void BSTArray_ForEach_lambda_edb3efbe(HighActorArray *apHighActors, const void *apFunctor) throw();
class ProcessLists {
public:
  char state[0x40];
  HighActorArray highActorHandles;
  template <class F> __forceinline void ForEachHighActor(const F &arFunctor) throw() {
    const F *pFunctor = &arFunctor;
    BSTArray_ForEach_lambda_edb3efbe(&highActorHandles, &pFunctor);
  }
};
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;

class CombatMagicCaster {
protected:
  static bool CheckTargetValid(const CombatController *apCombatController, Actor *apTarget,
                               const CombatInventoryItemMagic *apMagicItem) throw();
  static bool FindAreaEffectTargets(const CombatController *apCombatController,
                                    const CombatInventoryItemMagic *apMagicItem, const NiPoint3 &arLocation,
                                    float afRadius, BSScrapArray<ActorHandle> &arTargetArray);

  struct AreaEffectTargetCheck;
};

struct CombatMagicCaster::AreaEffectTargetCheck {
  ActorRef &spattacker;
  const NiPoint3 &arLocation;
  float &afRadius;
  const CombatController *&apCombatController;
  const CombatInventoryItemMagic *&apMagicItem;
  bool &bcheckLOS;
  BSScrapArray<ActorHandle> &arTargetArray;
  AreaEffectTargetCheck(ActorRef &a, const NiPoint3 &b, float &c, const CombatController *&d,
                        const CombatInventoryItemMagic *&e, bool &f, BSScrapArray<ActorHandle> &g) throw()
      : spattacker(a), arLocation(b), afRadius(c), apCombatController(d), apMagicItem(e), bcheckLOS(f),
        arTargetArray(g) {}
  __forceinline void operator()(Actor *apActor) const throw() {
    if (apActor != spattacker.actor) {
      float fDistSq = CombatUtilities::CalculateDistanceSquared(apActor, arLocation);
      if (!(fDistSq >= afRadius * afRadius) && CheckTargetValid(apCombatController, apActor, apMagicItem) &&
          (!bcheckLOS || MagicCaster::RunExplosionLOSPick(arLocation, apActor)))
        BSTArray_Add_BSPointerHandle_Actor_BSUntypedPointerHandle_TESScriptFunctions_Console(&arTargetArray, apActor->GetActorHandle());
    }
  }
};

template <class F> __forceinline void ForEachActor(const F &arFunctor) throw() {
  ProcessLists *pLists = BSTSingletonSDMBase_pinstanceS_ProcessLists;
  arFunctor(pPlayer_2);
  pLists->ForEachHighActor(arFunctor);
}

// src: PC_PDB_2019 0x141054ae0
bool CombatMagicCaster::FindAreaEffectTargets(const CombatController *apCombatController,
                                              const CombatInventoryItemMagic *apMagicItem,
                                              const NiPoint3 &arLocation, float afRadius,
                                              BSScrapArray<ActorHandle> &arTargetArray) {
  bool bcheckLOS;
  ActorRef spattacker(apCombatController->Attacker());
  bcheckLOS = apMagicItem->GetObjectInstance().pObject->formType == 0x19 &&
              !(apMagicItem->GetMagicItem()->GetData()->iFlags & 0x80000);
  ForEachActor(AreaEffectTargetCheck(spattacker, arLocation, afRadius, apCombatController,
                                       apMagicItem, bcheckLOS, arTargetArray));
  return arTargetArray.size > 0;
}
}   // namespace ns_CombatMagicCaster_FindAreaEffectTargets

// @f4 0x141054f80  game/ai/combat/CombatMagicCaster.cpp:840
namespace ns_CombatMagicCasterOffensive_CalcCastMagicChance {
// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();

    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR {
};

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

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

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

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<Actor,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; a null or stale handle is cleared and the pointer points at nothing.
// src: PC_PDB_2019 0x140023740
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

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
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// The handle that names no object.  src: PC_PDB_2019 (static null handle)
extern const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;

// An object given either directly or by handle.  src: PC_PDB_2019 CombatHandlePtrProxy<Actor>
template <class T>
class CombatHandlePtrProxy {
public:
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject)
    {
    }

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

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

// A BSTHashMap with the default scatter table; its members are not used here.  src: PC_PDB_2019 (BSTScatterTable layout, 48 bytes)
struct Unknown_HashMap {
    uint64_t uiTraits;
    uint32_t uiUnused08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    void* pAllocatorState;
    void* pEntries;
};

// A BSTArray<T> on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
template <class T>
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
};

class CombatBehaviorController;
class TESCombatStyle;
class CombatAimController;
class CombatArea;
class CombatTargetSelector;
class CombatObject;

// Sends combat events to registered delegates.  src: PC_PDB_2019 CombatEventSource (layout)
class CombatEventSource {
public:
    Unknown_HashMap Map;
    uint32_t uiLockOwningThread;
    uint32_t uiLockCount;
    uint32_t uiRegisteredEvents;
    uint32_t uiModifiedCount;
};


// The combat state of one actor; the members up to the cached target.  src: PC_PDB_2019 CombatController (layout)
class CombatController : public CombatEventSource {
public:

    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hLastTarget;
    int32_t eCurrentStance;
    int32_t eDesiredStance;
    TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    Unknown_Array<CombatAimController*> AimControllerArray;
    CombatAimController* pActiveAimController;
    CombatAimController* pCurrentAimController;
    Unknown_Array<CombatViewController*> ViewControllerArray;
    CombatViewController* pActiveViewController;
    Unknown_Array<NiPointer<CombatArea> > CombatAreaArray;
    CombatArea* pActiveCombatArea;
    Unknown_Array<CombatTargetSelector*> TargetSelectorArray;
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;
    CombatTargetSelector* pActiveTargetSelector;
    Unknown_Array<NiPointer<CombatObject> > CombatObjectArray;
    Unknown_HashMap BehaviorTreeMap;
    uint32_t uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
};

class CombatBehaviorThread;

// Runs the behavior trees of one actor.  src: PC_PDB_2019 CombatBehaviorController (layout)
class CombatBehaviorController {
public:
    Unknown_HashMap ResourceMap;
    Unknown_Array<CombatBehaviorThread*> ThreadArray;
    Unknown_Array<CombatBehaviorThread*> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
};



// A BSTTuple<const CombatBehaviorTreeNode*, unsigned int>.  src: PC_PDB_2019 BSTTuple
struct Unknown_FrameTuple {
    const CombatBehaviorTreeNode* first;
    uint32_t second;
};

// A BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>.  src: PC_PDB_2019 BSTSmallArray
class Unknown_FrameArray {
public:
    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        Unknown_FrameTuple* heap;
        Unknown_FrameTuple local[16];
    };
    BSTArrayBase base;
};

// A thread running a combat behavior tree.  src: PC_PDB_2019 CombatBehaviorThread (layout)
class CombatBehaviorThread {
public:
    // An object on the stack of a thread.  src: PC_PDB_2019 CombatBehaviorThread::ObjectPtr
    class ObjectPtr {
    public:
        CombatBehaviorThread* pThread;
        uint32_t uiStackIndex;
    };

    CombatBehaviorStack Stack;
    Unknown_FrameArray StackFrameArray;
    uint32_t uiStackPosition;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode* pCurrentNode;
    const CombatBehaviorTreeNode* pPreviousNode;
    int32_t eStatus;
    int32_t eState;
    int32_t Flags;
    uint32_t uiThreadID;
    CombatBehaviorController* pController;
};

// The behavior thread of the current OS thread.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 MagicSystem
namespace MagicSystem {
// The ways a spell is cast.  src: PC_PDB_2019 MagicSystem::CastingType; value names: modding community
enum CastingType {
    CONSTANT_EFFECT = 0,
    FIRE_AND_FORGET = 1,
    CONCENTRATION = 2
};
}

// A spell, enchantment or other magic.  src: PC_PDB_2019 MagicItem (vtable)
class MagicItem : public TESForm {
public:
    // vtable slots 0x008-0x340 are not used here
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk028();
    virtual void Unk030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk190();
    virtual void Unk198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void Unk270();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void Unk290();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual void GetBaseInstanceData();
    virtual void GetAttachedMarkersVisible();
    virtual void SetAttachedMarkersVisible();
    virtual void QSupportsCountPerInstance();
    virtual void SetObjectVoiceType();
    virtual void GetObjectVoiceType();
    virtual void GetSoundForTag();
    virtual void Unk2f0();
    virtual void Unk2f8();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual void GetSpellType();
    virtual void SetCastingType();
    // src: PC_PDB_2019 0x14007e7f0 (SpellItem::GetCastingType, vtable slot 0x348)
    virtual MagicSystem::CastingType GetCastingType() const = 0;
};

// A combat object tied to a form.  src: PC_PDB_2019 CombatFormObject (base chain not modelled)
class CombatFormObject : public NiRefObject {
};

class CombatInventoryItemMagic;

// Casts a spell in combat.  src: PC_PDB_2019 CombatMagicCaster
class CombatMagicCaster : public CombatFormObject {
public:
    virtual float CalcCastMagicChance(const CombatController* apCombatController) const;

    NiPointer<CombatInventoryItemMagic> spMagicItem;
    MagicItem* pMagic;
};

// src: PC_PDB_2019 CombatAIFormulas
class CombatAIFormulas {
public:
    static float CalcCastOffensiveImmediateMagicChance(Actor* apActor);
    static float CalcCastOffensiveConcentrationMagicChance(Actor* apActor);
};

// Casts an offensive spell in combat.  src: PC_PDB_2019 CombatMagicCasterOffensive
class CombatMagicCasterOffensive : public CombatMagicCaster {
public:
    virtual float CalcCastMagicChance(const CombatController* apCombatController) const;

    AITimer CastTimer;
    AITimer WaitTimer;
};

// The chance that the attacker casts the spell, by how the spell is cast.
// src: PC_PDB_2019 0x141054f80
float CombatMagicCasterOffensive::CalcCastMagicChance(const CombatController* apCombatController) const
{
    CombatHandlePtr<Actor> spattacker(CombatHandlePtrProxy<Actor>(apCombatController->spCachedAttacker, apCombatController->hAttacker));
    if (pMagic->GetCastingType() == MagicSystem::FIRE_AND_FORGET) {
        return CombatAIFormulas::CalcCastOffensiveImmediateMagicChance(spattacker);
    }
    return CombatAIFormulas::CalcCastOffensiveConcentrationMagicChance(spattacker);
}
}   // namespace ns_CombatMagicCasterOffensive_CalcCastMagicChance

// @f4 0x141055050  game/ai/combat/CombatMagicCaster.cpp:856
namespace ns_CombatMagicCasterOffensive_CalcMagicHoldTime {
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};






namespace MagicSystem {
    enum CastingSource {
        CASTING_SOURCE_0,
        CASTING_SOURCE_1
    };
}



template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // Declared noalias: the game's callers treat this call as keeping no pointer to its arguments (the CombatHandlePtr
    // fields stay in registers across later direct calls); noalias makes callers here assume the same.
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointerOut);
};

// The handle a proxy stores when it already holds the pointer (bss).
extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

// A reference to an actor that is either a cached pointer or a handle to look up.
template <class T>
class CombatHandlePtrProxy {
public:
    CombatHandlePtrProxy(T* apPtr, BSPointerHandle<T> ahHandle) : pPtr(apPtr), hHandle(apPtr ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    T* pPtr;
    BSPointerHandle<T> hHandle;
};

// A resolved proxy: keeps the looked-up actor alive while it is used.
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy) {
        if (arProxy.hHandle.m_uiHandle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPtr);
            pPtr = spPtr;
        } else {
            pPtr = arProxy.pPtr;
        }
    }

    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }

    NiPointer<T> spPtr;
    T* pPtr;
};

class CombatState;
class CombatInventory;
class CombatAimController;
class CombatArea;
class CombatTargetSelector;
class CombatController {
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker); }

    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    CombatGroup* pUnknown040;
    CombatState* pUnknown048;
    CombatInventory* pUnknown050;
    CombatBlackboard* pUnknown058;
    CombatBehaviorController* pUnknown060;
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

class CombatMagicCaster : public NiRefObject {
public:
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual float CalcMagicHoldTime(const CombatController* apCombatController) const;    // slot 9
    virtual CombatHandlePtrProxy<Actor> VirtualSlot10(const CombatController* apCombatController) const;    // slot 10: the cast target
};


class CombatInventoryItemMagic;
class CombatMagicCasterOffensive : public CombatMagicCaster {
public:
    virtual float CalcMagicHoldTime(const CombatController* apCombatController) const;

    CombatInventoryItemMagic* pUnknown18;
    AITimer CastTimer;    // +0x20
    AITimer WaitTimer;    // +0x28
};

class CombatAIFormulas {
public:
    static float CalcCastOffensiveImmediateMagicHoldTime(Actor* apAttacker, Actor* apTarget);
};

// src: PC_PDB_2019 0x141055050
float CombatMagicCasterOffensive::CalcMagicHoldTime(const CombatController* apCombatController) const
{
    CombatHandlePtr<Actor> spattacker(apCombatController->GetAttacker());
    CombatHandlePtr<Actor> sptarget(VirtualSlot10(apCombatController));
    return CombatAIFormulas::CalcCastOffensiveImmediateMagicHoldTime(spattacker, sptarget);
}
}   // namespace ns_CombatMagicCasterOffensive_CalcMagicHoldTime

// @f4 0x141055250  game/ai/combat/CombatMagicCaster.cpp:823
namespace ns_CombatMagicCasterOffensive_NotifyStopCast {


// Only the members this function needs.
class TESFile;
struct TESFileContainer { TESFile** pFiles; };

class TESForm
{
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short usInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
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

    unsigned int iHandle;  // guess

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
                || (arspObject->m_uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;  // an empty handle (guess)

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>, 16 bytes; member names are guesses)
// An actor known either by a cached pointer or, when there is none, by its handle.
template <class T>
class CombatHandlePtrProxy
{
public:
    T* pObject;                 // +00
    BSPointerHandle<T> hObject; // +08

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

    operator T*() const { return pObject; }
};

class MagicItem;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};

// Scatter table types cut down to the two template arguments this layout needs (the real traits take more).
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>,
                             BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value> >
{
    BSTScatterTableEntry<Key, Value>* pTable;
};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

template <class T, int N> class BSTSmallArray;
class AITimer
{
public:
    float fStartTime;  // name inferred
    float fDuration;   // name inferred
};

class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> delegates; // name and value type inferred
    BSSpinLock Lock; // name inferred from Register
    uint64_t uiUnknown38; // meaning unknown
};

enum COMBAT_STANCE : unsigned int;
class CombatController : public CombatEventSource
{
public:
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
    BSTArray<class CombatAimController *> AimControllerArray;
    class CombatAimController* pActiveAimController;
    class CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController *> ViewControllerArray;
    class CombatViewController* pActiveViewController;
    BSTArray<NiPointer<class CombatArea>> CombatAreaArray;
    class CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector *> TargetSelectorArray;
    NiPointer<class CombatTargetSelector> spDefaultTargetSelector;
    class CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject>> CombatObjectArray;
    BSTHashMap<BSFixedString,CombatBehaviorTree const *> BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
};

class CombatObjectBase : public NiRefObject {};

class CombatMagicCaster : public CombatObjectBase
{
protected:
    NiPointer<class CombatInventoryItemMagic> spInventoryItem; // name inferred
    const MagicItem* pMagicItem; // name inferred
};

class CombatMagicCasterOffensive : public CombatMagicCaster
{
public:
    virtual void NotifyStopCast(const CombatController* apCombatController);
    AITimer CastTimer; // +20
    AITimer WaitTimer; // +28
};

class CombatAIFormulas
{
public:
    static float CalcCastOffensiveConcentrationMagicWaitTime(Actor*, const MagicItem*);
};

extern const float real_ff7fffff;
extern float AITimer_fTimer;

// src: PC_PDB_2019 0x141055250
void CombatMagicCasterOffensive::NotifyStopCast(const CombatController* apCombatController)
{
    if (CastTimer.fDuration <= real_ff7fffff)
        return;

    CombatHandlePtr<Actor> spattacker(CombatHandlePtrProxy<Actor>(
        apCombatController->spCachedAttacker, apCombatController->hAttacker));
    if (spattacker)
    {
        float fWaitTime = CombatAIFormulas::CalcCastOffensiveConcentrationMagicWaitTime(spattacker, pMagicItem);
        WaitTimer.fStartTime = AITimer_fTimer;
        WaitTimer.fDuration = fWaitTime;
    }
    CastTimer.fStartTime = -FLT_MAX;
    CastTimer.fDuration = -FLT_MAX;
}
}   // namespace ns_CombatMagicCasterOffensive_NotifyStopCast

// @f4 0x141055d30  game/ai/combat/CombatMagicCaster.cpp:1099
namespace ns_CombatMagicCasterWard_CheckForIncomingProjectile {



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

    unsigned int iHandle;  // guess

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iHandle(arHandle.iHandle) {}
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
                || (arspObject->m_uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) const { return static_cast<T*>(this->data)[auiIndex]; }
};

class TESFile;

class TESForm
{
public:
    virtual ~TESForm();
    // Placeholders for virtual slots this function does not use (keep the slot offsets).
    virtual void Unused008(), Unused010(), Unused018(), Unused020(), Unused028();
    virtual void Unused030(), Unused038(), Unused040(), Unused048(), Unused050(), Unused058();
    virtual void Unused060(), Unused068(), Unused070(), Unused078(), Unused080(), Unused088();
    virtual void Unused090(), Unused098(), Unused0A0(), Unused0A8(), Unused0B0(), Unused0B8();
    virtual void Unused0C0(), Unused0C8(), Unused0D0(), Unused0D8(), Unused0E0(), Unused0E8();
    virtual void Unused0F0(), Unused0F8(), Unused100(), Unused108(), Unused110(), Unused118();
    virtual void Unused120(), Unused128(), Unused130(), Unused138(), Unused140(), Unused148();
    virtual void Unused150(), Unused158(), Unused160(), Unused168(), Unused170(), Unused178();
    virtual void Unused180(), Unused188(), Unused190(), Unused198(), Unused1A0(), Unused1A8();
    virtual void Unused1B0(), Unused1B8(), Unused1C0(), Unused1C8(), Unused1D0(), Unused1D8();
    virtual void Unused1E0(), Unused1E8(), Unused1F0(), Unused1F8(), Unused200(), Unused208();
    virtual void Unused210(), Unused218(), Unused220(), Unused228(), Unused230(), Unused238();
    virtual void Unused240(), Unused248(), Unused250(), Unused258(), Unused260(), Unused268();
    virtual void Unused270(), Unused278(), Unused280(), Unused288(), Unused290(), Unused298();
    virtual void Unused2A0(), Unused2A8(), Unused2B0(), Unused2B8(), Unused2C0(), Unused2C8();
    virtual void Unused2D0(), Unused2D8(), Unused2E0(), Unused2E8(), Unused2F0(), Unused2F8();
    virtual void Unused300(), Unused308(), Unused310(), Unused318(), Unused320(), Unused328();
    virtual void Unused330(), Unused338(), Unused340(), Unused348(), Unused350(), Unused358();
    virtual void Unused360(), Unused368(), Unused370(), Unused378(), Unused380(), Unused388();
    virtual void Unused390(), Unused398(), Unused3A0(), Unused3A8(), Unused3B0(), Unused3B8();
    virtual void Unused3C0(), Unused3C8(), Unused3D0(), Unused3D8(), Unused3E0(), Unused3E8();
    virtual void Unused3F0(), Unused3F8(), Unused400(), Unused408(), Unused410(), Unused418();
    virtual void Unused420(), Unused428(), Unused430(), Unused438(), Unused440(), Unused448();
    virtual void Unused450(), Unused458(), Unused460(), Unused468(), Unused470(), Unused478();
    virtual void Unused480(), Unused488(), Unused490(), Unused498(), Unused4A0(), Unused4A8();
    virtual void Unused4B0(), Unused4B8(), Unused4C0(), Unused4C8(), Unused4D0(), Unused4D8();
    virtual void Unused4E0(), Unused4E8(), Unused4F0(), Unused4F8(), Unused500(), Unused508();
    virtual void Unused510(), Unused518(), Unused520(), Unused528(), Unused530(), Unused538();
    virtual void Unused540(), Unused548(), Unused550(), Unused558(), Unused560(), Unused568();
    virtual void Unused570(), Unused578(), Unused580(), Unused588(), Unused590(), Unused598();
    virtual void Unused5A0(), Unused5A8();
    virtual void* Unknown5B0() const;   // meaning unknown (non-null for a threat that counts as incoming)

    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short usInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class CombatObject : public NiRefObject
{
public:
    unsigned int uiUnknown10;           // meaning unknown
    BSPointerHandle<TESObjectREFR> hReference;   // +0x14 (name is a guess)
};

class CombatState
{
public:
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    BSTArray<CombatObject*> ThreatArray;   // +0x80 (name is a guess)
};

class CombatController
{
public:
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    class CombatGroup* pCombatGroup;
    CombatState* pCombatState;
};

class MagicItem;
class CombatInventoryItemMagic;


class CombatMagicCaster : public CombatObjectBase
{
protected:
    NiPointer<CombatInventoryItemMagic> spInventoryItem;   // name inferred
    const MagicItem* pMagicItem;                           // name inferred
};


class CombatMagicCasterWard : public CombatMagicCaster
{
protected:
    bool CheckForIncomingProjectile(const CombatController* apCombatController) const;

    AITimer CooldownTimer;   // +0x20
};

// src: PC_PDB_2019 0x141055d30
bool CombatMagicCasterWard::CheckForIncomingProjectile(const CombatController* apCombatController) const
{
    bool bFound = false;
    const BSTArray<CombatObject*>* pThreats = &apCombatController->pCombatState->ThreatArray;
    if (pThreats)
    {
        for (unsigned int i = 0; i < pThreats->size; ++i)
        {
            NiPointer<TESObjectREFR> spthreat;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
                BSPointerHandle<TESObjectREFR>((*pThreats)[i]->hReference), spthreat);
            if (spthreat && spthreat->Unknown5B0())
                bFound = true;
        }
    }
    return bFound;
}
}   // namespace ns_CombatMagicCasterWard_CheckForIncomingProjectile

// @f4 0x141055ed0  game/ai/combat/CombatMagicCaster.cpp:1151
namespace ns_CombatMagicCasterRestore_CheckShouldEquip {
class ActorValueInfo;

// The AI clock (seconds).
extern float AITimer_fTimer;

// src: PC_PDB_2019 (AITimer; IsDone as in the verified 0x1411ba4e0)
class AITimer
{
public:
    bool IsDone() const { return AITimer_fTimer - fStartTime >= fTargetTime; }

    float fStartTime;    // 0x0
    float fTargetTime;   // 0x4
};


// src: PC_PDB_2019 CombatBlackboard
class CombatBlackboard
{
public:
    template <class T>
    T GetValue(const CombatBlackboardKey<T>& arKey) const;
};

// The magic restore restriction timer's blackboard key (no name in the symbol map).
extern CombatBlackboardKey<AITimer> MagicRestoreRestrictionTimerKey;


template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};



// src: reasoned name (one entry of the handle table of BSPointerHandleManager<BSUntypedPointerHandle<21,5> >)
class BSPointerHandleManagerEntry
{
public:
    unsigned int m_handle;          // 00
    BSHandleRefObject* m_pObject;   // 08
};

// The handle table: one entry per handle index.
extern BSPointerHandleManagerEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<T,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870 (the Actor instance): looks the object up by handle; the pointer comes back
    // holding one reference (the body of the verified kept copy, as in the verified 0x140f0bd00)
    // @f4-second-body 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        unsigned int uiHandle = arHandle.iBits;
        if (uiHandle)
        {
            unsigned int uiIndex = uiHandle & 0x1fffff;
            unsigned int uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(entry.m_pObject);
            // The entry must be in use, of the same age, and its object must still carry this index.
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                (arSmartPointer->BSHandleRefObject::GetRefCount() >> 11) != uiIndex)
            {
                arSmartPointer = 0;
            }
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;   // the null actor handle

// A handle with the object it was last resolved to; the pointer, if set, wins (verified 0x141054cc0).
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(const NiPointer<T>& arCached, const BSPointerHandle<T>& arHandle)
        : m_pObject(arCached)
        , m_hHandle(arCached ? BSUntypedPointerHandle_21_5_hNull : arHandle)
    {}

    T* m_pObject;
    BSPointerHandle<T> m_hHandle;
};

// The object a combat handle stands for, held for the scope (verified 0x141054cc0).
template <class T>
class CombatHandlePtr
{
public:
    // Q14: the proxy is taken by value: the game copies the proxy a conditional selects into the parameter before
    // the lookup; the verified CheckCost 0x141054cc0 compiles to the same bytes with this signature.
    CombatHandlePtr(CombatHandlePtrProxy<T> arProxy)
    {
        if (arProxy.m_hHandle.iBits)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.m_hHandle, m_spObject);
            m_pObject = m_spObject;
        }
        else
        {
            m_pObject = arProxy.m_pObject;
        }
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    NiPointer<T> m_spObject;
    T* m_pObject;
};

// src: PC_PDB_2019 (layout)
class CombatController
{
public:
    BSPointerHandle<Actor> GetAttackerHandle() const { return hAttacker; }
    BSPointerHandle<Actor> GetTargetHandle() const { return hTarget; }
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, GetAttackerHandle()); }
    CombatHandlePtrProxy<Actor> GetTarget() const { return CombatHandlePtrProxy<Actor>(spCachedTarget, GetTargetHandle()); }

    char cEventSource[0x58];              // 0x000 CombatEventSource and the group/state pointers
    CombatBlackboard* pBlackboard;        // 0x058
    char cInventory[0x68 - 0x60];         // 0x060
    BSPointerHandle<Actor> hAttacker;     // 0x068
    BSPointerHandle<Actor> hTarget;       // 0x06c
    char cControllerData[0x178 - 0x70];   // 0x070
    NiPointer<Actor> spCachedAttacker;    // 0x178
    NiPointer<Actor> spCachedTarget;      // 0x180
};

namespace MagicSystem
{
// src: PC_PDB_2019 (MagicSystem::Delivery)
enum Delivery
{
    DELIVERY_SELF,
    DELIVERY_TOUCH,
    DELIVERY_AIMED,
    DELIVERY_TARGET_ACTOR,
    DELIVERY_TARGET_LOCATION
};
}

// src: PC_PDB_2019 (MagicItem: the TESBoundObject slots after TESForm's are placeholders, IsAutoCalc at 76 and the pure
// GetDelivery at 107 from the vftable)
class MagicItem : public TESForm
{
public:
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual bool IsAutoCalc() const;   // slot 76 (+0x260)
    virtual void SetAutoCalc();
    virtual void Unk_4E();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void Unk_52();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual void GetBaseInstanceData();
    virtual void GetAttachedMarkersVisible();
    virtual void SetAttachedMarkersVisible();
    virtual void QSupportsCountPerInstance();
    virtual void SetObjectVoiceType();
    virtual void GetObjectVoiceType();
    virtual void GetSoundForTag();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual void GetSpellType();
    virtual void SetCastingType();
    virtual void GetCastingType();
    virtual void SetDelivery();
    virtual MagicSystem::Delivery GetDelivery() const = 0;   // slot 107 (+0x358)
};

// src: PC_PDB_2019 (EffectSetting: its primary actor value at 0xd8)
class EffectSetting
{
public:
    char cPad000[0xd8];
    ActorValueInfo* pPrimaryAV;   // 0xd8
};

// src: reasoned name (the magic item's first effect: its setting at 0x10)
struct EffectItem
{
    char cPad00[0x10];
    EffectSetting* pEffectSetting;   // 0x10
};

// The magic item a combat caster uses.  src: PC_PDB_2019 (name); the item getter is slot 22 (no map name), fields reasoned
class CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemMagic();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void GetMinRange();
    virtual void GetMaxRange();
    virtual void GetOptimalRange();
    virtual void GetEquipRange();
    virtual void CalculateScore();
    virtual void Clone();
    virtual void CheckBusy();
    virtual void CheckShouldEquip();
    virtual void GetResource();
    virtual void Equip();
    virtual void Unequip();
    virtual void IsValid();
    virtual void GetDescription();
    virtual void GetType();
    virtual void GetEquipType();
    virtual void GetCategory();
    virtual void CreateCaster();
    virtual MagicItem* GetMagicItem() const;   // slot 22 (+0xb0)

    char cItemData[0x38 - 0x8];
    EffectItem* pEffect;   // 0x38
};

// src: PC_PDB_2019 (CombatMagicCaster: the protected static checks bound in the map)
class CombatMagicCaster
{
protected:
    static bool CheckCost(const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem);
    static bool CheckTargetValid(const CombatController* apCombatController, Actor* apTarget, const CombatInventoryItemMagic* apMagicItem);
    static bool CheckAlreadyCast(Actor* apTarget, const MagicItem* apMagicItem);
};

class CombatMagicCasterRestore : public CombatMagicCaster
{
public:
    static bool CheckRestoreTarget(const CombatController* apCombatController, Actor* apTarget, const EffectSetting& arEffectSetting,
                                   const ActorValueInfo* apActorValue, bool abCheckOnly);
    static bool CheckShouldEquip(const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem);
};

// src: PC_PDB_2019 0x141055ed0
bool CombatMagicCasterRestore::CheckShouldEquip(const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem)
{
    bool bShouldEquip = false;
    if (apCombatController->pBlackboard->GetValue<AITimer>(MagicRestoreRestrictionTimerKey).IsDone() && CheckCost(apCombatController, apMagicItem))
    {
        const MagicItem* pMagicItem = apMagicItem->GetMagicItem();
        CombatHandlePtr<Actor> sptarget(pMagicItem->GetDelivery() == MagicSystem::DELIVERY_SELF ? apCombatController->GetAttacker()
                                                                                              : apCombatController->GetTarget());
        if (sptarget && !CheckAlreadyCast(sptarget, pMagicItem) && CheckTargetValid(apCombatController, sptarget, apMagicItem))
        {
            const EffectSetting* pEffectSetting = apMagicItem->pEffect->pEffectSetting;
            bShouldEquip = CheckRestoreTarget(apCombatController, sptarget, *pEffectSetting, pEffectSetting->pPrimaryAV, false);
        }
    }
    return bShouldEquip;
}
}   // namespace ns_CombatMagicCasterRestore_CheckShouldEquip

// @f4 0x1410561c0  game/ai/combat/CombatMagicCaster.cpp:1191
namespace ns_CombatMagicCasterRestore_CheckStopCast {
class ActorValueInfo;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};


// src: PC_PDB_2019 (NiPointer<Actor>)
// Q14: this stand-in has no destructor; the reference it holds is dropped by BSScopedHandleRef below. With the
// release in this destructor the proxy is the only holder and the function is 12 bytes shorter.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: reasoned name (owns one reference to an object looked up by handle and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    // Takes over the reference the pointer already holds.
    explicit BSScopedHandleRef(T* apObject) { this->m_pObject = apObject; }
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtr
{
public:
    T* pObject;                         // 00
    BSPointerHandle<T> hObject;         // 08
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(const CombatHandlePtr<T>& arPtr)
    {
        if (arPtr.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arPtr.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arPtr.pObject;
        }
    }

    // src: reasoned name (the object the proxy stands for)
    T* GetPointer() const { return pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: reasoned name (the current time of the AI clock)
extern float AITimer_fTimer;
// src: reasoned name (how long a restore spell is cast before it may be stopped)
extern float fCombatMagicConcentrationMinCastTime_uValue_str;

// src: PC_PDB_2019 (AITimeStamp)
// src: reasoned layout (the time it was taken at 0)
class AITimeStamp
{
public:
    // src: reasoned name (the time passed since the stamp was taken)
    float GetElapsedTime() const { return AITimer_fTimer - fTime; }

    float fTime;                        // 00
};

// src: PC_PDB_2019 (AITimer)
// src: reasoned layout (the time it was started at 0, how long it runs at 4)
class AITimer
{
public:
    // src: reasoned name (true once the timer has run its time)
    bool IsExpired() const { return AITimer_fTimer - fStart >= fTarget; }

    float fStart;                       // 00
    float fTarget;                      // 04
};

// src: PC_PDB_2019 (CombatBlackboardKey<AITimer>)

// src: reasoned name (the blackboard timer a restore cast waits for)
extern CombatBlackboardKey<AITimer> MagicRestoreRestrictionTimerKey;

// src: PC_PDB_2019 (CombatBlackboard)
class CombatBlackboard
{
public:
    // src: PC_PDB_2019 0x1409baf30
    template <class T>
    T GetValue(const CombatBlackboardKey<T>& arKey) const;
};

// src: PC_PDB_2019 (CombatController)
// src: PC_PDB_2019 (the blackboard at 58)
class CombatController
{
public:
    uint64_t unk00;                     // 00
    uint64_t unk08;                     // 08
    uint64_t unk10;                     // 10
    uint64_t Map_pTerminator;                     // 18
    uint64_t unk20;                     // 20
    uint64_t Map_pTable;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t pCombatGroup;                     // 40
    uint64_t pCombatState;                     // 48
    uint64_t pCombatInventory;                     // 50
    CombatBlackboard* pCombatBlackboard;    // 58
};


// src: PC_PDB_2019 (CombatInventoryItemMagic)
class CombatInventoryItemMagic
{
public:
    uint64_t unk00;                     // 00
    uint64_t unk08;                     // 08
    uint64_t Item_pObject;                     // 10
    uint64_t Item_spInstanceData_pPtr;                     // 18
    uint64_t unk20;                     // 20
    uint64_t Slot_pEquipSlot;                     // 28
    uint64_t unk30;                     // 30
    EffectItem* pEffect;                // 38
    float fDuration;                    // 40
    float fMagnitude;                   // 44
};

// src: PC_PDB_2019 (CombatMagicCaster; 0x20 bytes)
class MagicItem;
class CombatMagicCaster
{
public:
    virtual ~CombatMagicCaster();                                       // 00
    virtual void DeleteThis();                                               // 08
    virtual void GetObjectType();                                               // 10
    virtual void SaveGame();                                               // 18
    virtual void LoadGame();                                               // 20
    virtual void GetCategory();                                               // 28
    virtual void CheckStartCast();                                               // 30
    virtual bool CheckStopCast(const CombatController* apCombatController);    // 38
    virtual void CalcCastMagicChance();                                               // 40
    virtual void CalcMagicHoldTime();                                               // 48
    // src: reasoned name (the actor the caster aims its spell at)
    virtual CombatHandlePtr<Actor> GetTarget(const CombatController* apCombatController);  // 50

    long m_uiRefCount;                                          // 08
    NiPointer<CombatInventoryItemMagic> spMagicItem;            // 10
    MagicItem* pMagic;                                               // 18
};

// src: PC_PDB_2019 (CombatMagicCasterRestore; 0x30 bytes)
class CombatMagicCasterRestore : public CombatMagicCaster
{
public:
    virtual bool CheckStopCast(const CombatController* apCombatController);

protected:
    // src: PC_PDB_2019 0x141056720
    void CheckTotalMagnitude(const CombatController* apCombatController, float afMagnitude);

public:
    // src: PC_PDB_2019 0x1410563d0
    static bool CheckRestoreTarget(const CombatController* apCombatController, Actor* apTarget,
        const EffectSetting& arEffect, const ActorValueInfo* apActorValue, bool abCheckStop);

    AITimeStamp fCastStartTimeStamp;    // 20
    float fTotalMagnitude;              // 24
    const ActorValueInfo* pActorValue;  // 28
};

// src: PC_PDB_2019 0x1410561c0
bool CombatMagicCasterRestore::CheckStopCast(const CombatController* apCombatController)
{
    // Add what was restored since the cast began.
    float fElapsed = fCastStartTimeStamp.GetElapsedTime();
    CheckTotalMagnitude(apCombatController, fElapsed * spMagicItem.m_pObject->fMagnitude);
    // After the minimum cast time, keep casting while the blackboard timer runs.
    if (fElapsed > fCombatMagicConcentrationMinCastTime_uValue_str) {
        if (!apCombatController->pCombatBlackboard->GetValue(MagicRestoreRestrictionTimerKey).IsExpired())
            return true;
    }
    // Stop once the target no longer needs restoring.
    CombatHandlePtrProxy<Actor> target(GetTarget(apCombatController));
    BSScopedHandleRef<Actor> sptarget(target.spObject.m_pObject);
    // Q14: the effect is taken into a reference first; written inside the call, its loads go through r8 after the
    // controller is moved to rcx.
    const EffectSetting& rEffect = *spMagicItem.m_pObject->pEffect->pEffectSetting;
    return !CheckRestoreTarget(apCombatController, target.GetPointer(), rEffect, pActorValue, true);
}
}   // namespace ns_CombatMagicCasterRestore_CheckStopCast

// @f4 0x1410563d0  game/ai/combat/CombatMagicCaster.cpp:1246
namespace ns_CombatMagicCasterRestore_CheckRestoreTarget {
class HandleManager;
class ActorValueInfo;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    unsigned int uiRefCount;  // +08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

// Only the members this function needs. No virtual function of TESForm is called here.
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    TESFileArray* SourceFiles;                // +08 real type TESFileContainer
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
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


class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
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


class ActorState
{
public:
    virtual ~ActorState();

    unsigned int uiStateFlags;  // +08 name guessed; bits 17-20 hold the life state
    unsigned int uiUnknown0C;   // meaning unknown
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    bool IsCrippled() const;
    float GetActorValuePercentage(const ActorValueInfo& arActorValue) const;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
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

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iHandle(ahHandle.iHandle) {}

    unsigned int iHandle;  // guess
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
        if (arProxy.hHandle.iHandle)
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

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

// Simplified scatter table: the real templates take more parameters (BSTScatterTableTraits<Key, Value,
// BSTScatterTableDefaultKVStorage, ...>); field names and offsets are the real ones.
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>
{
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* pTable;
};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

class BSFixedString;
class CombatDelegateBase;
template <class T, int N> class BSTSmallArray;
class CombatBehaviorTree;
class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> delegates; // name inferred
    BSSpinLock lock;
    uint64_t uiUnknown38; // meaning unknown
};

enum COMBAT_STANCE : int;

class CombatController : public CombatEventSource
{
public:
    // Name as CombatAimController::GetAttacker in the symbols.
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
    BSTArray<NiPointer<class CombatArea> > CombatAreaArray;
    class CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*> TargetSelectorArray;
    NiPointer<class CombatTargetSelector> spDefaultTargetSelector;
    class CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject> > CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;  // real: ..., BSTDefaultScatterTable>
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// Partial layout: one ActorValueInfo* per named actor value, up to HEALTH.
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    ActorValueInfo* pABSORB_CHANCE;             // +00
    ActorValueInfo* pACTION_POINTS;             // +08
    ActorValueInfo* pAGGRESSION;                // +10
    ActorValueInfo* pAGILITY;                   // +18
    ActorValueInfo* pAIM_STABILITY;             // +20
    ActorValueInfo* pALCHEMY;                   // +28
    ActorValueInfo* pANIMATION_MULT;            // +30
    ActorValueInfo* pARMOR_PERKS;               // +38
    ActorValueInfo* pASSISTANCE;                // +40
    ActorValueInfo* pATTACK_DAMAGE_MULT;        // +48
    ActorValueInfo* pBLINDNESS;                 // +50
    ActorValueInfo* pBLOCK;                     // +58
    ActorValueInfo* pBLOODY_MESS;               // +60
    ActorValueInfo* pBOW_SPEED_BONUS;           // +68
    ActorValueInfo* pBOW_STAGGER_BONUS;         // +70
    ActorValueInfo* pBRAIN_CONDITION;           // +78
    ActorValueInfo* pCARRY_WEIGHT;              // +80
    ActorValueInfo* pCHARISMA;                  // +88
    ActorValueInfo* pCOMBAT_HEALTH_REGEN_MULT;  // +90
    ActorValueInfo* pCONFIDENCE;                // +98
    ActorValueInfo* pCRITICAL_CHANCE;           // +A0
    ActorValueInfo* pDAMAGE_RESISTANCE;         // +A8
    ActorValueInfo* pDEAFNESS;                  // +B0
    ActorValueInfo* pENCHANTING;                // +B8
    ActorValueInfo* pENDURANCE;                 // +C0
    ActorValueInfo* pENDURANCE_CONDITION;       // +C8
    ActorValueInfo* pEXPERIENCE;                // +D0
    ActorValueInfo* pHEALTH;                    // +D8
};


class TESFullName : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;  // meaning unknown
};

class BGSMenuDisplayObject : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;  // meaning unknown
};

class BGSKeywordForm : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
};

class EffectSetting : public TESForm, public TESFullName, public BGSMenuDisplayObject, public BGSKeywordForm
{
public:
    enum Archetype { kStimpak = 0x1F };  // name guessed from the editor archetype list (31 = Stimpak)

    // Only the member this function reads; the other members of the real struct are not declared.
    struct EffectSettingData
    {
        uint64_t uiUnknown00;  // meaning unknown
        uint64_t uiUnknown08;  // meaning unknown
        uint64_t uiUnknown10;  // meaning unknown
        uint64_t uiUnknown18;  // meaning unknown
        uint64_t uiUnknown20;  // meaning unknown
        uint64_t uiUnknown28;  // meaning unknown
        uint64_t uiUnknown30;  // meaning unknown
        uint64_t uiUnknown38;  // meaning unknown
        uint64_t uiUnknown40;  // meaning unknown
        uint64_t uiUnknown48;  // meaning unknown
        uint64_t uiUnknown50;  // meaning unknown
        uint64_t uiUnknown58;  // meaning unknown
        Archetype eArchetype;  // +60 guess
    };

    void* pFilterValidationFunction;  // +60
    void* pFilterValidationItem;      // +68
    EffectSettingData data;           // +70
};

class CombatAIFormulas
{
public:
    static float CalcRestorePercentage(Actor* apActor, const ActorValueInfo* apActorValue);
};

class CombatMagicCaster : public NiRefObject
{
};

class CombatMagicCasterRestore : public CombatMagicCaster
{
public:
    static bool CheckRestoreTarget(const CombatController* apCombatController, Actor* apTarget,
                                   const EffectSetting& arMagicEffect, const ActorValueInfo* apActorValue, bool abStop);
};

// Life state in bits 17-20 of the actor state flags.
enum { kLifeStateMask = 0x1E0000, kLifeStateBleedout = 0x100000 };  // guess: state 8 is bleedout

extern SettingT<GameSettingCollection> fCombatRestoreStopCastThreshold;

// src: PC_PDB_2019 0x1410563d0
bool CombatMagicCasterRestore::CheckRestoreTarget(const CombatController* apCombatController, Actor* apTarget,
                                                  const EffectSetting& arMagicEffect, const ActorValueInfo* apActorValue,
                                                  bool abStop)
{
    bool bResult = false;
    if (apTarget)
    {
        if ((ActorValue::QInstance().pHEALTH == apActorValue && (apTarget->uiStateFlags & kLifeStateMask) == kLifeStateBleedout) ||
            (arMagicEffect.data.eArchetype == EffectSetting::kStimpak && apTarget->IsCrippled()))
        {
            bResult = true;
        }
        else if (apActorValue)
        {
            CombatHandlePtr<Actor> spattacker(apCombatController->GetAttacker());
            float fCurrent = apTarget->GetActorValuePercentage(*apActorValue);
            float fRestore = CombatAIFormulas::CalcRestorePercentage(spattacker.pPointer, apActorValue);
            bResult = (abStop ? fCombatRestoreStopCastThreshold.uValue.f : 0.0f) + fRestore > fCurrent;
        }
    }
    return bResult;
}
}   // namespace ns_CombatMagicCasterRestore_CheckRestoreTarget

// @f4 0x141056720  game/ai/combat/CombatMagicCaster.cpp:1272
namespace ns_CombatMagicCasterRestore_CheckTotalMagnitude {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}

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

class ActorValueInfo;
class ActorValueOwner {
public:
  virtual ~ActorValueOwner() throw();
  virtual float GetActorValue(const ActorValueInfo *) const;
  virtual float GetPermanentActorValue(const ActorValueInfo *) const;
  virtual float GetBaseActorValue(const ActorValueInfo *) const;
  float GetBaseActorValueNoThrow(const ActorValueInfo *apInfo) const throw() {
    return GetBaseActorValue(apInfo);
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0x58 - 0x30];
  ActorValueOwner avOwner;   // 58
};
class Actor : public TESObjectREFR {
public:
  char actorState[0x130 - 0x60];
  unsigned : 17;
  unsigned lifeState : 4;    // 130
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


extern float AITimer_fTimer;
class AITimer {
public:
  float fStartTime, fTargetTime;
  void Start(float t) throw() {
    fStartTime = AITimer_fTimer;
    fTargetTime = t;
  }
};
class CombatBlackboard {
public:
  template <class T>
  void Set(const CombatBlackboardKey<T> &arKey, const T &arData) throw();
};
extern const CombatBlackboardKey<AITimer> MagicRestoreRestrictionTimerKey;

class ActorValue {
public:
  char pad00[0xd8];
  ActorValueInfo *health;   // d8
};

class CombatController {
public:
  char state[0x58];
  CombatBlackboard *pBlackboard;   // 58
  char state2[0x8];
  unsigned hAttacker, hTarget;     // 68
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;   // 178
  ActorSource Attacker() const throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
};
class CombatAIFormulas {
public:
  static float CalcRestorePercentage(Actor *apActor, const ActorValueInfo *apActorValue) throw();
  static float CalcRestoreRestrictTime(const ActorValueInfo *apActorValue) throw();
};
extern float fCombatRestoreStopCastThreshold_uValue_str;

class CombatMagicCaster {
public:
  virtual ~CombatMagicCaster();
  virtual void CasterMethod1();
  virtual void CasterMethod2();
  virtual void CasterMethod3();
  virtual void CasterMethod4();
  virtual void CasterMethod5();
  virtual void CasterMethod6();
  virtual void CasterMethod7();
  virtual void CasterMethod8();
  virtual void CasterMethod9();
  virtual ActorSource GetTarget(const CombatController *apCombatController) const;
  ActorSource GetTargetNoThrow(const CombatController *apCombatController) const throw() {
    return GetTarget(apCombatController);
  }
  char caster[0x18];
};
class CombatMagicCasterRestore : public CombatMagicCaster {
protected:
  void CheckTotalMagnitude(const CombatController *apCombatController, float afAdditionalMagnitude);

  float fCastStartTimeStamp;           // 20
  float fTotalMagnitude;               // 24
  const ActorValueInfo *pActorValue;   // 28
};

// src: PC_PDB_2019 0x141056720
void CombatMagicCasterRestore::CheckTotalMagnitude(const CombatController *apCombatController,
                                                   float afAdditionalMagnitude) {
  ActorRef spattacker(apCombatController->Attacker());
  ActorRef sptarget(GetTarget(apCombatController));
  Actor *pTarget = sptarget.actor;
  if (pTarget) {
    ActorValue &rActorValue = BSTSingletonImplicit<ActorValue>::QInstance();
    if (rActorValue.health != pActorValue || pTarget->lifeState != 8) {
      float fPercent = CombatAIFormulas::CalcRestorePercentage(spattacker.actor, pActorValue) + fCombatRestoreStopCastThreshold_uValue_str;
      float fMaxMagnitude = pActorValue ? pTarget->avOwner.GetBaseActorValueNoThrow(pActorValue) * fPercent : 0.0f;
      if (afAdditionalMagnitude + fTotalMagnitude > fMaxMagnitude) {
        AITimer restrictTimer;
        restrictTimer.Start(CombatAIFormulas::CalcRestoreRestrictTime(pActorValue));
        apCombatController->pBlackboard->Set(MagicRestoreRestrictionTimerKey, restrictTimer);
        fTotalMagnitude = 0.0f;
      }
    }
  }
}
}   // namespace ns_CombatMagicCasterRestore_CheckTotalMagnitude

// @f4 0x141057170  game/ai/combat/CombatMagicCaster.cpp:1508
namespace ns_CombatMagicCasterDisarm_CheckStartCast {
template <class T> class NiPointer { public: T *ptr; };
template <> class NiPointer<Actor> {
  typedef Actor T;

public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  void reset() {
    if (ptr) {
      NiPointer<Actor> previous;
      previous.ptr = ptr;
      ptr = 0;
    }
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->DecRefCount();
    }
  }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// GetSmartPointer reads a handle and writes the owning actor pointer through its second argument.
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& aHandle, NiPointer<Actor>& spSmartPointerOut) {
    const unsigned bits = aHandle.iBits;
    if (bits) {
        unsigned index = bits & 0x1fffff;
        unsigned age = bits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        spSmartPointerOut.Set(static_cast<Actor*>(entry.object));
        if (!(entry.state & 0x4000000) ||
            (entry.state & 0x3e00000) != age ||
            (spSmartPointerOut.ptr->m_uiRefCount >> 11) != index)
            spSmartPointerOut.Set(0);
    } else {
        spSmartPointerOut.reset();
    }
    return spSmartPointerOut.ptr != 0;
}
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

// CanBeDisarmed takes only the actor in the first argument.
extern bool Actor_CanBeDisarmed(const Actor *self);
template <class T> class CombatHandlePtrProxy {
public:
  T *pObject;
  ActorHandle hObject;
  CombatHandlePtrProxy(T *ptr, const ActorHandle &h)
      : pObject(ptr) { hObject.iBits = (ptr ? BSUntypedPointerHandle_21_5_hNull : h).iBits; }
};
typedef CombatHandlePtrProxy<Actor> ActorSource;
template <class T> class CombatHandlePtr {
public:
  NiPointer<T> spObject;
  T *pObject;
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
  explicit CombatHandlePtr(const ActorSource &source) {
    if (source.hObject.iBits) {
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.hObject, spObject);
      pObject = spObject.ptr;
    } else {
      pObject = source.pObject;
    }
  }
};

typedef CombatHandlePtr<Actor> ActorRef;
extern float AITimer_fTimer;
static inline bool IsExpired(const AITimer &timer) {
  return AITimer_fTimer - timer.fStartTime >= timer.fTargetTime;
}
class CombatBlackboard {
public:
  template <class T>
  T GetValue(const CombatBlackboardKey<T> &arKey) const;
};
extern const CombatBlackboardKey<AITimer> MagicDisarmRestrictionTimerKey;

class CombatController {
public:
  char state[0x58];
  CombatBlackboard *pBlackboard; // 58
  char state2[0x8];
  ActorHandle hAttacker, hTarget; // 68
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget; // 178
  const CombatBlackboard &GetBlackboard() const { return *pBlackboard; }
  ActorSource Attacker() const {
    ActorHandle attacker = hAttacker;
    return ActorSource(spCachedAttacker, attacker);
  }
};

class CombatInventoryItemMagic;
class CombatMagicCaster {
protected:
  virtual ~CombatMagicCaster();
  virtual void CasterSlot1();
  virtual void CasterSlot2();
  virtual void CasterSlot3();
  virtual void CasterSlot4();
  virtual void CasterSlot5();
  virtual void CasterSlot6();
  virtual void CasterSlot7();
  virtual void CasterSlot8();
  virtual void CasterSlot9();
  virtual ActorSource GetMagicTarget(const CombatController *) const;
  char casterState[8];
  NiPointer<CombatInventoryItemMagic> spMagicItem;
  bool CheckCost(const CombatController *) const;
  static bool CheckTargetValid(const CombatController *, Actor *,
                               const CombatInventoryItemMagic *);
};
class CombatUtilities {
public:
  struct CheckDistanceProxy {
    float fDistanceSquared, fOffsetDistance;
    CheckDistanceProxy(float distance, float extent)
        : fDistanceSquared(distance), fOffsetDistance(extent) {}
    bool operator<(float range) const {
      range += fOffsetDistance;
      return fDistanceSquared < range * range;
    }
  };
  static CheckDistanceProxy CheckRange(const TESObjectREFR *attacker,
                                       const TESObjectREFR *target) {
    return CheckDistanceProxy(CalculateDistanceSquared(attacker, target),
                              GetAttackerTargetExtents(attacker, target));
  }

  static float GetAttackerTargetExtents(const TESObjectREFR *,
                                        const TESObjectREFR *);
  static float CalculateDistanceSquared(const TESObjectREFR *,
                                        const TESObjectREFR *);
};
extern float CombatUtilities_CalculateItemAttackRange(Actor *, TESObjectREFR *);
extern float fCombatMagicDisarmDistance_uValue_str;
class CombatMagicCasterDisarm : public CombatMagicCaster {
public:
  virtual bool CheckStartCast(const CombatController *);
};

// src: PC_PDB_2019 0x141057170
bool CombatMagicCasterDisarm::CheckStartCast(
    const CombatController *apCombatController) {
  bool result = false;
  if (IsExpired(apCombatController->GetBlackboard().GetValue(MagicDisarmRestrictionTimerKey))) {
    ActorRef sptarget(GetMagicTarget(apCombatController));
    if (sptarget && Actor_CanBeDisarmed(sptarget)) {
      ActorRef spattacker(apCombatController->Attacker());
      if (CheckCost(apCombatController) &&
          CheckTargetValid(apCombatController, sptarget, spMagicItem.ptr)) {
        float attackRange = CombatUtilities_CalculateItemAttackRange(sptarget, spattacker);
        float reach = fCombatMagicDisarmDistance_uValue_str;
        if (CombatUtilities::CheckRange(spattacker, sptarget) <
            (attackRange + reach))
          result = true;
      }
    }
  }
  return result;
}
}   // namespace ns_CombatMagicCasterDisarm_CheckStartCast

// @f4 0x1410576e0  game/ai/combat/CombatMagicCaster.cpp:1593
namespace ns_CombatMagicCasterCloak_CheckStartCast {
template <uint32_t INDEX_BITS, uint32_t AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_SHIFT) - 1) << INDEX_BITS,
        ACTIVE_BIT = 1u << (INDEX_BITS + AGE_SHIFT)
    };

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) { this->uiHandle = arHandle.uiHandle; }
    operator bool() const { return this->uiHandle != 0; }
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
    uint32_t GetHandleIndex() const { return (uint32_t)uiRefCount >> 11; }

    long uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pold = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pold)
                pold->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};


class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
};

class Actor : public TESObjectREFR {
public:
};

struct BSHandleEntry
{
    uint32_t uiBits;
    NiPointer<BSHandleRefObject> spPointer;
};

extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspSmartPointerOut)
    {
        const uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            const uint32_t uiIndex = uiHandle & BSPointerHandle<T>::INDEX_MASK;
            const uint32_t uiAge = uiHandle & BSPointerHandle<T>::AGE_MASK;
            BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!(rEntry.uiBits & BSPointerHandle<T>::ACTIVE_BIT)
                || (rEntry.uiBits & BSPointerHandle<T>::AGE_MASK) != uiAge
                || aspSmartPointerOut->GetHandleIndex() != uiIndex)
            {
                aspSmartPointerOut = 0;
            }
        }
        else
        {
            aspSmartPointerOut = 0;
        }
        return aspSmartPointerOut != 0;
    }
};

extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

struct CombatActorRef {
    CombatActorRef(Actor* apActor, const BSPointerHandle<Actor>& arHandle) : pActor(apActor), Handle(apActor ? BSUntypedPointerHandle_21_5_hNull : arHandle) {}

    Actor* pActor;
    BSPointerHandle<Actor> Handle;
};

class CombatActorPtr {
public:
    CombatActorPtr(const CombatActorRef& arRef)
    {
        if (arRef.Handle) {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arRef.Handle, spActor);
            pActor = spActor;
        } else {
            pActor = arRef.pActor;
        }
    }
    operator Actor*() const { return pActor; }
    Actor* operator->() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

class CombatInventory {
public:
    char pad000[0x1c4];
    float fMaximumRange;
};

class CombatController {
public:
    BSPointerHandle<Actor> GetAttackerHandle() const { return hAttacker; }
    BSPointerHandle<Actor> GetTargetHandle() const { return hTarget; }
    CombatActorRef GetAttacker() const { return CombatActorRef(spCachedAttacker, GetAttackerHandle()); }
    CombatActorRef GetTarget() const { return CombatActorRef(spCachedTarget, GetTargetHandle()); }

    char pad000[0x50];
    CombatInventory* pCombatInventory;
    char pad058[0x10];
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    char pad070[0x178 - 0x70];
    Actor* spCachedAttacker;
    Actor* spCachedTarget;
};

class CombatUtilities {
public:
    static float CalculateDesiredAttackRange(Actor* apActor, TESObjectREFR* apTarget);
};


class CombatMagicItemData {
public:
    char pad00[0x38];
    EffectItem* GetEffect() const { return pEffect; }
    EffectItem* pEffect;
    float fRange;
};

class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster();
    virtual bool CheckStartCast(const CombatController* apCombatController);

protected:
    bool CheckCost(const CombatController* apCombatController) const;
    bool CheckAlreadyCast(const CombatController* apCombatController) const;

public:
    uint64_t unk08;
    CombatMagicItemData* pItemData;
    uint64_t pMagic;
};

class CombatMagicCasterCloak : public CombatMagicCaster {
public:
    virtual bool CheckStartCast(const CombatController* apCombatController);
};

extern float fCombatMagicTacticalDuration_uValue_str;
extern float fCombatMagicCloakDistanceMin_uValue_str;
extern float fMagicUnitsPerFoot_uValue_str;

// src: PC_PDB_2019 0x1410576e0
bool CombatMagicCasterCloak::CheckStartCast(const CombatController* apCombatController)
{
    bool bresult = false;
    if (CheckCost(apCombatController) && !CheckAlreadyCast(apCombatController)) {
        const float fscale = fMagicUnitsPerFoot_uValue_str;
        float frange = pItemData->GetEffect()->GetMagnitude() * fscale + fCombatMagicCloakDistanceMin_uValue_str;
        if (frange > apCombatController->pCombatInventory->fMaximumRange) {
            bresult = true;
        } else if (!(fCombatMagicTacticalDuration_uValue_str > pItemData->fRange)) {
            CombatActorPtr spattacker(apCombatController->GetAttacker());
            CombatActorPtr sptarget(apCombatController->GetTarget());
            if (frange > CombatUtilities::CalculateDesiredAttackRange(sptarget, spattacker))
                bresult = true;
        }
    }
    return bresult;
}
}   // namespace ns_CombatMagicCasterCloak_CheckStartCast

// @f4 0x141057e20  game/ai/combat/CombatMagicCaster.cpp:1759
namespace ns_CombatMagicCasterChameleon_CheckShouldEquip {
class MagicItem;


template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}
    Handle m_handle;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    long m_uiRefCount;          // 08
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};
class Actor : public TESObjectREFR
{
};


class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};
extern BSPointerHandleManagerEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(static_cast<TESObjectREFR*>(entry.m_pObject));
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer->QHandleIndex() != uiIndex) {
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

template class BSPointerHandleManagerInterface<Actor, HandleManager>;

extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(BSPointerHandle<T> ahObject, T* apObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject) {}
    T* pObject;
    BSPointerHandle<T> hObject;
};

template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(const CombatHandlePtr<T>& arPtr)
    {
        if (arPtr.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arPtr.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arPtr.pObject;
        }
    }
    operator T*() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

// src: PC_PDB_2019 (CombatController)
// src: reasoned layout (the attacker's handle at 68 and its cached pointer at 178)
class CombatController
{
public:
    // src: reasoned name (the actor this controller fights for)
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtr<Actor>(hAttacker, pAttacker);
    }

    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t Map_pTerminator;                     // 18
    uint64_t unk20;                     // 20
    uint64_t Map_pTable;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    class CombatGroup* pCombatGroup;                     // 40
    uint64_t pCombatState;                     // 48
    uint64_t pCombatInventory;                     // 50
    uint64_t pCombatBlackboard;                     // 58
    uint64_t pBehaviorController;                     // 60
    BSPointerHandle<Actor> hAttacker;   // 68
    BSPointerHandle<Actor> hTarget;                     // 6c
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t pCurrentCombatStyle;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t AimControllerArray_pBuffer;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t pActiveAimController;                     // b0
    uint64_t pCurrentAimController;                     // b8
    uint64_t ViewControllerArray_pBuffer;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t pActiveViewController;                     // d8
    uint64_t CombatAreaArray_pBuffer;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t pActiveCombatArea;                     // f8
    uint64_t TargetSelectorArray_pBuffer;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t spDefaultTargetSelector_m_pObject;                    // 118
    uint64_t pActiveTargetSelector;                    // 120
    uint64_t CombatObjectArray_pBuffer;                    // 128
    uint64_t unk130;                    // 130
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    uint64_t BehaviorTreeMap_pTerminator;                    // 158
    uint64_t unk160;                    // 160
    uint64_t BehaviorTreeMap_pTable;                    // 168
    uint64_t unk170;                    // 170
    Actor* pAttacker;                   // 178
};

// src: PC_PDB_2019 (CombatInventoryItemMagic)
// src: reasoned layout (the spell it casts is returned by virtual slot 22)
class CombatInventoryItemMagic
{
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void GetMinRange();
    virtual void GetMaxRange();
    virtual void GetOptimalRange();
    virtual void GetEquipRange();
    virtual void CalculateScore();
    virtual void Clone();
    virtual void CheckBusy();
    virtual void CheckShouldEquip();
    virtual void GetResource();
    virtual void Equip();
    virtual void Unequip();
    virtual void IsValid();
    virtual void GetDescription();
    virtual void GetType();
    virtual void GetEquipType();
    virtual void GetCategory();
    virtual void CreateCaster();
    // src: reasoned name (the spell this inventory item stands for)
    virtual MagicItem* GetMagicItem() const;
};

// src: PC_PDB_2019 (CombatMagicCaster)
class CombatMagicCaster
{
protected:
    // src: PC_PDB_2019 0x1410546e0
    static bool CheckCost(const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem);
    // src: PC_PDB_2019 0x141054980
    static bool CheckAlreadyCast(Actor* apActor, const MagicItem* apMagicItem);
};

// src: PC_PDB_2019 (CombatMagicCasterChameleon)
class CombatMagicCasterChameleon : public CombatMagicCaster
{
public:
    static bool CheckShouldEquip(const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem);
};

// src: PC_PDB_2019 0x141057e20
bool CombatMagicCasterChameleon::CheckShouldEquip(const CombatController* apCombatController,
    const CombatInventoryItemMagic* apMagicItem)
{
    bool bResult = false;
    CombatHandlePtrProxy<Actor> spattacker(apCombatController->GetAttacker());
    if (CheckCost(apCombatController, apMagicItem)) {
        if (!CheckAlreadyCast(spattacker, apMagicItem->GetMagicItem()))
            bResult = true;
    }
    return bResult;
}
}   // namespace ns_CombatMagicCasterChameleon_CheckShouldEquip

// @f4 0x141058250  game/ai/combat/CombatMagicCaster.cpp:1839
namespace ns_CombatMagicCasterBoundItem_CheckStartCast {
class HandleManager;


// Only the members this function needs. No virtual function of TESForm is called here.
struct TESFileContainer
{
    class TESFileArray* pFiles; // inferred from TESForm source-file access
};

class TESForm
{
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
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

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iHandle(ahHandle.iHandle) {}

    unsigned int iHandle;  // guess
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
                || (arspObject->m_uiRefCount >> 11) != uiIndex)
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

// Holds the object of a CombatHandlePtrProxy alive while it is used (layout from Add<CombatHandlePtr> at
// 0x1410332f0; the member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iHandle)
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

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};

// Simplified scatter table: the real templates take more parameters (BSTScatterTableTraits<Key, Value,
// BSTScatterTableDefaultKVStorage, ...>); field names and offsets are the real ones.
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>
{
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* pTable;
};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

class CombatDelegateBase;
template <class T, int N> class BSTSmallArray;
class CombatBehaviorTree;
class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> delegates; // name inferred
    BSSpinLock lock;
    uint64_t uiUnknown38; // meaning unknown
};

enum COMBAT_STANCE : int;

class CombatController : public CombatEventSource
{
public:
    // Name as CombatAimController::GetAttacker in the symbols.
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
    BSTArray<class CombatAimController*, BSTArrayHeapAllocator> AimControllerArray;
    class CombatAimController* pActiveAimController;
    class CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController*, BSTArrayHeapAllocator> ViewControllerArray;
    class CombatViewController* pActiveViewController;
    BSTArray<NiPointer<class CombatArea>, BSTArrayHeapAllocator> CombatAreaArray;
    class CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*, BSTArrayHeapAllocator> TargetSelectorArray;
    NiPointer<class CombatTargetSelector> spDefaultTargetSelector;
    class CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject>, BSTArrayHeapAllocator> CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;  // real: ..., BSTDefaultScatterTable>
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
};

class MagicItem;
class CombatInventoryItemMagic;

class CombatMagicCaster : public NiRefObject
{
public:
    // Vtable slots 0x10 to 0x28 are not named in the symbols.
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual bool CheckStartCast(const CombatController* apCombatController);  // vtable +0x30

protected:
    bool CheckCost(const CombatController*) const;
    static bool CheckAlreadyCast(Actor*, const MagicItem*);
    static bool CheckTargetValid(const CombatController*, Actor*, const CombatInventoryItemMagic*);

    NiPointer<CombatInventoryItemMagic> spInventoryItem; // name inferred
    MagicItem* pMagicItem; // name inferred
};

class CombatMagicCasterBoundItem : public CombatMagicCaster
{
public:
    virtual bool CheckStartCast(const CombatController* apCombatController);
};

// src: PC_PDB_2019 0x141058250
bool CombatMagicCasterBoundItem::CheckStartCast(const CombatController* apCombatController)
{
    bool bStart = false;
    CombatHandlePtr<Actor> spattacker(apCombatController->GetAttacker());
    if (CheckCost(apCombatController) && !CheckAlreadyCast(spattacker.pPointer, pMagicItem) &&
        CheckTargetValid(apCombatController, spattacker.pPointer, spInventoryItem))
    {
        bStart = true;
    }
    return bStart;
}
}   // namespace ns_CombatMagicCasterBoundItem_CheckStartCast

// @f4 0x141058640  game/ai/combat/CombatMagicCaster.cpp:1910
namespace ns_CombatMagicCasterArmor_CheckStopCast {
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
            NiPointer<Actor> previous;
            previous.ptr = ptr;
            ptr = 0;
        }
    }
    void Set(T *value) {
        T *old = ptr;
        if (old != value) {
            if (value)
                value->IncRefCount();
            ptr = value;
            if (old)
                old->DecRefCount();
        }
    }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
    unsigned state;
    BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// GetSmartPointer reads a handle and writes the owning actor pointer through its second argument.
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
    const unsigned bits = aHandle.iBits;
    if (bits) {
        unsigned index = bits & 0x1fffff;
        unsigned age = bits & 0x3e00000;
        HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        spSmartPointerOut.Set(static_cast<Actor *>(entry.object));
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (spSmartPointerOut.ptr->m_uiRefCount >> 11) != index)
            spSmartPointerOut.Set(0);
    } else {
        spSmartPointerOut.reset();
    }
    return spSmartPointerOut.ptr != 0;
}
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

template <class T> class CombatHandlePtrProxy {
  public:
    T *pObject;
    ActorHandle hObject;
    CombatHandlePtrProxy(T *ptr, const ActorHandle &h) : pObject(ptr) {
        hObject.iBits = (ptr ? BSUntypedPointerHandle_21_5_hNull : h).iBits;
    }
};
typedef CombatHandlePtrProxy<Actor> ActorSource;
template <class T> class CombatHandlePtr {
  public:
    NiPointer<T> spObject;
    T *pObject;
    operator T *() const { return pObject; }
    explicit CombatHandlePtr(const ActorSource &source) {
        if (source.hObject.iBits) {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.hObject, spObject);
            pObject = spObject.ptr;
        } else {
            pObject = source.pObject;
        }
    }
};

typedef CombatHandlePtr<Actor> ActorRef;
class CombatController {
  public:
    char controllerData[0x68];
    ActorHandle hAttacker, hTarget;
    char combatState[0x108];
    Actor *spCachedAttacker, *spCachedTarget;
    ActorSource Attacker() const {
        ActorHandle attacker = hAttacker;
        return ActorSource(spCachedAttacker, attacker);
    }
    ActorSource Target() const {
        ActorHandle target = hTarget;
        return ActorSource(spCachedTarget, target);
    }
};

class CombatUtilities {
  public:
    static float CalculateDistanceSquared(const TESObjectREFR *apRef1, const TESObjectREFR *apRef2);
    struct CheckDistanceProxy {
        float fDistanceSquared, fOffsetDistance;
        CheckDistanceProxy(float distance, float offset)
            : fDistanceSquared(distance), fOffsetDistance(offset) {}
        // This comparison consumes the temporary, turning the offset into a squared limit.
        bool Exceeds(float range) {
            fOffsetDistance += range;
            fOffsetDistance *= fOffsetDistance;
            return fDistanceSquared > fOffsetDistance;
        }
    };
    static CheckDistanceProxy CheckDistance(const TESObjectREFR *apRef1, const TESObjectREFR *apRef2,
                                            float offset) {
        return CheckDistanceProxy(CalculateDistanceSquared(apRef1, apRef2), offset);
    }
};

// The range query takes the two actors without a receiver.
extern float CombatUtilities_CalculatePhysicalAttackRange(Actor *apAttacker, TESObjectREFR *apTarget);
extern SettingT<GameSettingCollection> fCombatMagicArmorDistanceMax;
class CombatMagicCaster {
  public:
    virtual bool CheckStopCast(const CombatController *apCombatController);
};
class CombatMagicCasterArmor : public CombatMagicCaster {
  public:
    virtual bool CheckStopCast(const CombatController *apCombatController);
};
// src: PC_PDB_2019 0x141058640
bool CombatMagicCasterArmor::CheckStopCast(const CombatController *apCombatController) {
    bool result = false;
    ActorRef spattacker(apCombatController->Attacker());
    ActorRef sptarget(apCombatController->Target());
    float fRange = CombatUtilities_CalculatePhysicalAttackRange(sptarget, spattacker);
    if (!(fRange > 0.0f) ||
        CombatUtilities::CheckDistance(spattacker, sptarget, fCombatMagicArmorDistanceMax.Float())
            .Exceeds(fRange))
        result = true;
    return result;
}
}   // namespace ns_CombatMagicCasterArmor_CheckStopCast

// @f4 0x141058cb0  game/ai/combat/CombatMagicCaster.cpp:2012
namespace ns_CombatMagicCasterReanimate_CheckShouldEquip {
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();  // name is a guess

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

// Only the members this function needs. No virtual function of TESForm is called here.
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    TESFileArray* SourceFiles;                // +08 real type TESFileContainer
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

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
    BSSpinLock mLock;                                      // +00
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pSinksA;                // +08
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pPendingRegistersA;     // +20
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pPendingUnregistersA;   // +38
    signed char cNotifying;                                // +50
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};



class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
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


class ActorState
{
public:
    virtual ~ActorState();

    unsigned int uiStateFlags;  // +08 name guessed; bits 17-20 hold the life state
    unsigned int uiUnknown0C;   // meaning unknown
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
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
        if (m_pObject)
            m_pObject->DecRefCount();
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

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iHandle(ahHandle.iHandle) {}

    unsigned int iHandle;  // guess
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
        if (arProxy.hHandle.iHandle)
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

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

// Simplified scatter table: the real templates take more parameters (BSTScatterTableTraits<Key, Value,
// BSTScatterTableDefaultKVStorage, ...>); field names and offsets are the real ones.
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>
{
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* pTable;
};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

class CombatDelegateBase;
template <class T, int N> class BSTSmallArray;
class CombatBehaviorTree;
class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> delegates; // name inferred
    BSSpinLock lock;
    uint64_t uiUnknown38; // meaning unknown
};

enum COMBAT_STANCE : int;

extern float AITimer_fTimer;  // current AI time (guess)

class AITimer
{
public:
    float fStartTime;  // name inferred
    float fDuration;   // name inferred

    bool IsExpired() const { return AITimer_fTimer - fStartTime >= fDuration; }
};

extern CombatBlackboardKey<AITimer> MagicReanimateRestrictionTimerKey;  // the blackboard key of a reanimate cast timer (guess)

class CombatBlackboard
{
public:
    template <class T> T GetValue(const CombatBlackboardKey<T>& aKey) const;
};

class Actor;
class CombatController;

class CombatController : public CombatEventSource
{
public:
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
    BSTArray<class CombatAimController*, BSTArrayHeapAllocator> AimControllerArray;
    class CombatAimController* pActiveAimController;
    class CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController*, BSTArrayHeapAllocator> ViewControllerArray;
    class CombatViewController* pActiveViewController;
    BSTArray<NiPointer<class CombatArea>, BSTArrayHeapAllocator> CombatAreaArray;
    class CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*, BSTArrayHeapAllocator> TargetSelectorArray;
    NiPointer<class CombatTargetSelector> spDefaultTargetSelector;
    class CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject>, BSTArrayHeapAllocator> CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;  // real: ..., BSTDefaultScatterTable>
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
    bool IsFleeing() const;
};

class MagicItem;
class CombatInventoryItemResource;
class BGSSaveFormBuffer;

class CombatInventoryItem
{
public:
    // Slots this function does not use are placeholders.
    virtual ~CombatInventoryItem();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10() = 0;
    virtual void SaveGame(BGSSaveFormBuffer* apBuffer) const;
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual float CalculateScore(CombatController* apCombatController) const = 0;
    virtual CombatInventoryItem* Clone() const = 0;
    virtual bool CheckBusy(CombatController* apCombatController) const;
    virtual void UnknownVirtual60();
    virtual bool GetResource(CombatController* apCombatController, CombatInventoryItemResource& arResource) const;
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    // Slots this function does not use are placeholders.
    virtual void UnknownVirtualA0() = 0;
    virtual void UnknownVirtualA8() = 0;
    virtual MagicItem* GetMagicItem() const;  // reasoned name: returns the form of the BGSObjectInstance at +0x10
};

class CombatFormObject : public NiRefObject {};

class CombatMagicCaster : public CombatFormObject
{
protected:
    static bool CheckCost(const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem);
    static bool CheckAlreadyCast(Actor* apActor, const MagicItem* apMagicItem);

    NiPointer<CombatInventoryItemMagic> spMagicItem;
    MagicItem* pMagic;
};

class CombatProjectileAimController;

class CombatMagicCasterReanimate : public CombatMagicCaster
{
public:
    static bool CheckShouldEquip(const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem);

protected:
    static BSPointerHandle<Actor> FindTarget(const CombatController* apCombatController,
        const CombatInventoryItemMagic* apMagicItem);

    NiPointer<CombatProjectileAimController> spAimController;  // +20
    BSPointerHandle<Actor> hTarget;                            // +28
};

// Life state in bits 17-20 of the actor state flags.
enum { kLifeStateMask = 0x1E0000, kLifeStateReanimated = 0x80000 };  // guess: state 4 is reanimated

// src: PC_PDB_2019 0x141058cb0
bool CombatMagicCasterReanimate::CheckShouldEquip(const CombatController* apCombatController,
    const CombatInventoryItemMagic* apMagicItem)
{
    bool bEquip = false;
    CombatHandlePtr<Actor> spattacker(CombatHandlePtrProxy<Actor>(apCombatController->spCachedAttacker, apCombatController->hAttacker));
    if (!apCombatController->IsFleeing() && (spattacker.pPointer->uiStateFlags & kLifeStateMask) != kLifeStateReanimated
        && apCombatController->pCombatBlackboard->GetValue(MagicReanimateRestrictionTimerKey).IsExpired()
        && CheckCost(apCombatController, apMagicItem)
        && !CheckAlreadyCast(spattacker.pPointer, apMagicItem->GetMagicItem()))
    {
        if (FindTarget(apCombatController, apMagicItem).iHandle)
            bEquip = true;
    }
    return bEquip;
}
}   // namespace ns_CombatMagicCasterReanimate_CheckShouldEquip

// @f4 0x141059650  game/ai/combat/CombatMagicCaster.cpp:2195
namespace ns_CombatMagicCasterParalyze_CheckShouldEquip {

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) {}

    operator bool() const { return iBits != 0; }

    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointer);
};

// The handle that refers to no object.
extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;
// The current AI time.
extern float AITimer_fTimer;
// The extra range the paralyze check allows.
extern const float fCombatMagicParalyzeDistance_uValue_str;

// A combat actor: the cached pointer while it is set, otherwise the handle.
class CombatTargetRef {
public:
    CombatTargetRef(Actor* apActor, BSPointerHandle<Actor> ahActor) : pActor(apActor), hActor(apActor ? BSUntypedPointerHandle_21_5_hNull : ahActor) {}

    Actor* pActor;
    BSPointerHandle<Actor> hActor;
};

// Resolves a combat actor, holding a reference when it came from the handle.
class CombatTargetPtr {
public:
    CombatTargetPtr(CombatTargetRef arRef) {
        if (arRef.hActor) {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arRef.hActor, spActor);
            pActor = spActor;
        } else {
            pActor = arRef.pActor;
        }
    }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

// A timer on the AI clock.
class AITimer {
public:
    bool IsExpired() const { return AITimer_fTimer - fStartTime >= fDuration; }

    float fStartTime;
    float fDuration;
};


class CombatBlackboard {
public:
    template <class T>
    T GetValue(const CombatBlackboardKey<T>& arKey) const;
};

extern const CombatBlackboardKey<AITimer> MagicParalyzeRestrictionTimerKey;

class CombatInventory {
public:
    uint8_t pad000[0x1C4];
    float fMaximumRange;
    uint8_t pad1C8[0x4];
    float fOptimalRange;
};

class CombatController {
public:
    bool IsFleeing() const;
    CombatTargetRef GetAttacker() const { return CombatTargetRef(pCachedAttacker, hAttacker); }
    CombatTargetRef GetTarget() const { return CombatTargetRef(pCachedTarget, hTarget); }

    uint8_t pad00[0x50];
    CombatInventory* pInventory;
    CombatBlackboard* pBlackboard;
    uint8_t pad60[0x8];
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    uint8_t pad70[0x108];
    Actor* pCachedAttacker;
    Actor* pCachedTarget;
};

class MagicItem {
public:
    virtual void Slot000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot005();
    virtual void Slot006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Slot050();
    virtual void Slot051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void Slot078();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void Slot082();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual void GetBaseInstanceData();
    virtual void GetAttachedMarkersVisible();
    virtual void SetAttachedMarkersVisible();
    virtual void QSupportsCountPerInstance();
    virtual void SetObjectVoiceType();
    virtual void GetObjectVoiceType();
    virtual void GetSoundForTag();
    virtual void Slot094();
    virtual void Slot095();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual void GetSpellType();
    virtual void SetCastingType();
    virtual void GetCastingType();
    virtual void SetDelivery();
    virtual int GetDelivery() const;
};

class CombatInventoryItemMagic {
public:
    virtual void Slot000();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void GetMinRange();
    virtual void GetMaxRange();
    virtual void GetOptimalRange();
    virtual void GetEquipRange();
    virtual void CalculateScore();
    virtual void Clone();
    virtual void CheckBusy();
    virtual void CheckShouldEquip();
    virtual void GetResource();
    virtual void Equip();
    virtual void Unequip();
    virtual void IsValid();
    virtual void GetDescription();
    virtual void GetType();
    virtual void GetEquipType();
    virtual void GetCategory();
    virtual void CreateCaster();
    virtual MagicItem* GetMagicItem() const;
};

float CombatUtilities_CalculateAttackRange(Actor* apActor, Actor* apTarget);

class CombatMagicCaster {
protected:
    static bool CheckCost(const CombatController* apController, const CombatInventoryItemMagic* apItem);
    static bool CheckAlreadyCast(Actor* apTarget, const MagicItem* apMagicItem);
    static bool CheckTargetValid(const CombatController* apController, Actor* apTarget, const CombatInventoryItemMagic* apItem);
};

class CombatMagicCasterParalyze : public CombatMagicCaster {
public:
    static bool CheckShouldEquip(const CombatController* apController, const CombatInventoryItemMagic* apItem);
};

// src: PC_PDB_2019 0x141059650
// Equips paralyze when the timer has run out and the target is valid and out of the optimal range.
bool CombatMagicCasterParalyze::CheckShouldEquip(const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem) {
    bool bShouldEquip = false;
    if (!apCombatController->IsFleeing() && apCombatController->pBlackboard->GetValue(MagicParalyzeRestrictionTimerKey).IsExpired()) {
        CombatTargetPtr sptarget(apMagicItem->GetMagicItem()->GetDelivery() == 0 ? apCombatController->GetAttacker() : apCombatController->GetTarget());
        if (CheckCost(apCombatController, apMagicItem) && !CheckAlreadyCast(sptarget.pActor, apMagicItem->GetMagicItem()) &&
            CheckTargetValid(apCombatController, sptarget.pActor, apMagicItem)) {
            CombatTargetPtr spattacker(apCombatController->GetAttacker());
            float fDistance = CombatUtilities_CalculateAttackRange(sptarget.pActor, spattacker.pActor);
            float fRange = fDistance > apCombatController->pInventory->fOptimalRange ? fDistance : apCombatController->pInventory->fOptimalRange;
            if (fCombatMagicParalyzeDistance_uValue_str + fRange > apCombatController->pInventory->fMaximumRange) {
                bShouldEquip = true;
            }
        }
    }
    return bShouldEquip;
}
}   // namespace ns_CombatMagicCasterParalyze_CheckShouldEquip

// @f4 0x14105a590  game/ai/ProcessLists.h:447
namespace ns_CombatMagicCaster_lambda_edb3efbe_operator_call {

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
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

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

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

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// What a container's visitor tells the loop after one item.  src: PC_PDB_2019 BSContainer::ForEachResult
namespace BSContainer {
enum ForEachResult {
    FOR_EACH_STOP = 0,
    FOR_EACH_CONTINUE = 1
};
}

// The visitor the handle lambda forwards each live actor to.
struct Unknown_Lambda {
    // src: PC_PDB_2019 0x14105a800 (a lambda's operator())
    BSContainer::ForEachResult CombatMagicCaster_lambda_3e443665_operator_call(Actor& arActor) const;
};

// The captures of the lambda: the actor visitor, by reference.
struct LocalUnknown_Lambda {
    // Visits the handle's actor, if it still exists.
    BSContainer::ForEachResult CombatMagicCaster_lambda_edb3efbe_operator_call(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const;

    Unknown_Lambda& rFunctor;
};

// src: PC_PDB_2019 0x14105a8b0 (a lambda's operator())
BSContainer::ForEachResult LocalUnknown_Lambda::CombatMagicCaster_lambda_edb3efbe_operator_call(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spactor);
    if (spactor) {
        return rFunctor.CombatMagicCaster_lambda_3e443665_operator_call(*spactor);
    }
    return BSContainer::FOR_EACH_CONTINUE;
}
}   // namespace ns_CombatMagicCaster_lambda_edb3efbe_operator_call

// @f4 0x14105a8b0  game/ai/ProcessLists.h:447
namespace ns_CombatMagicCaster_lambda_ac43a502_operator_call {

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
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

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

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

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// What a container's visitor tells the loop after one item.  src: PC_PDB_2019 BSContainer::ForEachResult
namespace BSContainer {
enum ForEachResult {
    FOR_EACH_STOP = 0,
    FOR_EACH_CONTINUE = 1
};
}

// The visitor the handle lambda forwards each live actor to.
struct Unknown_Lambda {
    // src: PC_PDB_2019 0x14105a800 (a lambda's operator())
    BSContainer::ForEachResult CombatMagicCaster_lambda_046db60e_operator_call(Actor& arActor) const;
};

// The captures of the lambda: the actor visitor, by reference.
struct LocalUnknown_Lambda {
    // Visits the handle's actor, if it still exists.
    BSContainer::ForEachResult CombatMagicCaster_lambda_ac43a502_operator_call(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const;

    Unknown_Lambda& rFunctor;
};

// src: PC_PDB_2019 0x14105a8b0 (a lambda's operator())
BSContainer::ForEachResult LocalUnknown_Lambda::CombatMagicCaster_lambda_ac43a502_operator_call(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spactor);
    if (spactor) {
        return rFunctor.CombatMagicCaster_lambda_046db60e_operator_call(*spactor);
    }
    return BSContainer::FOR_EACH_CONTINUE;
}
}   // namespace ns_CombatMagicCaster_lambda_ac43a502_operator_call

// @f4 0x14105c8b0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_ac43a502 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; its own members are not used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI (Actor: its TESObjectREFR base is at 0; its own members are not used here)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(BSPointerHandle<Actor> handle)
{
    NiPointer<Actor> spref;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: modding-community layout (the two values)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (<lambda_046db60ea36cc45748cbc251cb19c566>, a lambda of Game/AI/Combat/CombatMagicCaster.cpp
// that is called for every actor)
struct lambda_046db60ea36cc45748cbc251cb19c566
{
};

// src: PC_PDB_2019 0x14105a800 (<lambda_046db60ea36cc45748cbc251cb19c566>::operator())
BSContainer::ForEachResult CombatMagicCaster_lambda_046db60e_operator_call(const lambda_046db60ea36cc45748cbc251cb19c566* apThis, Actor* apActor);

// src: PC_PDB_2019 (<lambda_ac43a5024e63dc020ebdd3c33b873008>: looks each handle up and hands the actor on to the
// lambda it captured by reference)
struct lambda_ac43a5024e63dc020ebdd3c33b873008
{
    const lambda_046db60ea36cc45748cbc251cb19c566& rfunctor;

    BSContainer::ForEachResult operator()(BSPointerHandle<Actor> ahActor) const
    {
        BSScopedHandleRef<Actor> spref(LookupActorByHandle(ahActor));
        if (spref)
            return CombatMagicCaster_lambda_046db60e_operator_call(&rfunctor, spref);
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    // src: reasoned name (walks the elements in order)
    struct const_iterator
    {
        const_iterator(const T* apElement) : pElement(apElement) {}
        bool operator!=(const const_iterator& arOther) const { return pElement != arOther.pElement; }
        const_iterator& operator++() { ++pElement; return *this; }
        const T& operator*() const { return *pElement; }

        const T* pElement;
    };

    // src: reasoned name (the first element, or null when the array is empty)
    // Q14: written as a null pointer that is set when the array has elements; the conditional expression
    // (size ? data : 0) compiles to longer code.
    const T* GetData() const
    {
        const T* pData = 0;
        if (size)
            pData = static_cast<const T*>(data);
        return pData;
    }

    const_iterator cbegin() const { return const_iterator(GetData()); }
    // Q14: the empty case comes first and the buffer is read directly; with (size ? data + size : 0) the code is
    // longer, and with GetData() + size the count and the array pointer swap registers.
    const_iterator cend() const { return const_iterator(!size ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

// src: PC_PDB_2019 0x14105c8b0
template <class T>
template <class F>
BSContainer::ForEachResult BSTArray<T>::ForEach(const F& functor) const
{
    // Call the functor for every element until it asks to stop; the answer of the last call is returned.
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    const_iterator it = cbegin();
    const_iterator itEnd = cend();
    for (; it != itEnd; ++it) {
        // Q14: the answer for one element is kept in a local of its own and tested there; assigning it to eResult
        // and testing eResult duplicates the test of the answer behind the release of the actor.
        BSContainer::ForEachResult eItemResult = functor(*it);
        eResult = eItemResult;
        if (eItemResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<BSPointerHandle<Actor> >::ForEach<lambda_ac43a5024e63dc020ebdd3c33b873008>(
    const lambda_ac43a5024e63dc020ebdd3c33b873008& functor) const;
}   // namespace ns_BSTArray_ForEach_lambda_ac43a502

// @f4 0x14105ca10  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_edb3efbe {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};


// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; none of its own members is used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base; none of its own members is used here)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(BSPointerHandle<Actor> handle)
{
    NiPointer<Actor> spref;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: modding-community layout (the two values)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (the closure of a lambda in Game/AI/Combat/CombatMagicCaster.cpp that takes each live actor)
struct lambda_3e44366572dffbf29d7070b448c653d1;

// src: PC_PDB_2019 0x141059f10 (<lambda_3e44366572dffbf29d7070b448c653d1>::operator())
BSContainer::ForEachResult CombatMagicCaster_lambda_3e443665_operator_call(const lambda_3e44366572dffbf29d7070b448c653d1& functor, Actor* apActor);

// src: PC_PDB_2019 (the closure of a lambda in Game/AI/Combat/CombatMagicCaster.cpp: the actor callback captured by
// reference)
struct lambda_edb3efbee7942f7c0519ee4c31165bbd
{
    const lambda_3e44366572dffbf29d7070b448c653d1& actorFunctor;

    // Looks the actor of a handle up and hands it to the actor callback; a handle without an actor is skipped.
    BSContainer::ForEachResult operator()(const BSPointerHandle<Actor>& ahActor) const
    {
        BSScopedHandleRef<Actor> spactor(LookupActorByHandle(ahActor));
        // A handle whose actor is gone is skipped; otherwise the actor callback decides.
        return spactor ? CombatMagicCaster_lambda_3e443665_operator_call(actorFunctor, spactor) : BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 (BSTArrayIterator<T>: the element pointer)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    T* pCurrent;
};

// src: PC_PDB_2019 (BSTArray<T,Allocator>: the allocator at 0, BSTArrayBase with the count at 10)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<const T> const_iterator;

    // src: reasoned name (the first element, or no element when the array is empty)
    const_iterator begin() const
    {
        const T* p = 0;
        if (size != 0)
            p = static_cast<const T*>(this->data);
        return const_iterator(p);
    }

    // src: reasoned name (one past the last element, or no element when the array is empty)
    const_iterator end() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data) + size);
    }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

// Hands every element to the functor in order and stops as soon as the functor answers anything but continue.
// src: PC_PDB_2019 0x14105ca10
template <>
template <>
BSContainer::ForEachResult
BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator>::ForEach<lambda_edb3efbee7942f7c0519ee4c31165bbd>(
    const lambda_edb3efbee7942f7c0519ee4c31165bbd& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    const_iterator it = begin();
    const_iterator itEnd = end();
    for (; it != itEnd; ++it)
    {
        // Q14: the answer is kept in one local and the loop is left with break; returning the answer from inside
        // the loop and continue after it compiles to different, 12 bytes shorter code.
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_ForEach_lambda_edb3efbe

// @f4 0x14105cc10  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_766a347b {
struct Flagged {
    uint8_t unk00[0x1a];
    uint8_t kind;              // +0x1a
};

struct Target {
    uint8_t unk00[0x38];
    uint32_t state;            // +0x38
};

struct Entry {
    Flagged* owner;  // +0x00
    uint8_t unk08[0x18];
    Target* target;  // +0x20
};

template <class T>
class Iter {
public:
    explicit Iter(T* a_ptr) : ptr(a_ptr) {}
    T& operator*() const { return *ptr; }
    T* operator->() const { return ptr; }
    Iter& operator++()
    {
        ++ptr;
        return *this;
    }
    bool operator!=(const Iter& a_other) const { return ptr != a_other.ptr; }

    T* ptr;
};

struct EntryArray {
    Iter<Entry> begin()
    {
        Entry* first = 0;
        if (size) {
            first = data;
        }
        return Iter<Entry>(first);
    }
    Iter<Entry> end()
    {
        Entry* last;
        if (!size) {
            last = 0;
        } else {
            last = data + size;
        }
        return Iter<Entry>(last);
    }

    Entry* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;             // +0x10
};

struct Functor {
    uint32_t operator()(Entry& a_entry) const
    {
        bool*& found = *flag;
        const uint32_t state = a_entry.target->state;
        *found = *found || (state - 1 <= 5);
        if (state == 0) {
            return 1;
        }
        return !(state - 15 <= 1 || state - 8 <= 3);
    }
    bool** flag;
};

class AIProcess {
public:
    BSSpinLock* GetEquippedItemArrayLock();
    EntryArray* GetEquippedItemArray();
    uint32_t ForEachEquippedItem(uint8_t a_kind, const Functor& a_functor);
};

// AIProcess::ForEachEquippedItem<lambda> in the 2019 build's symbols (a lambda instantiation has no name to give
// it here). Runs the functor on every equipped item of that form type until it says stop, under the process lock;
// the functor notes whether any such item is in states 1-6 and stops at the first item in states 8-11 or 15-16.
uint32_t AIProcess::ForEachEquippedItem(uint8_t aeFormType, const Functor& arFunctor)
{
    BSAutoLock<BSSpinLock> guard(GetEquippedItemArrayLock());
    EntryArray* entries = GetEquippedItemArray();
    uint32_t result = 1;
    if (entries) {
        for (Entry& entry : *entries) {
            if (entry.owner->kind == aeFormType && arFunctor(entry) != 1) {
                result = 0;
                break;
            }
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_766a347b

// @f4 0x1410653f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterArmor_CombatMagicCaster_2 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
	CombatInventoryItemMagic() : i4c(0) {}
	virtual ~CombatInventoryItemMagic();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterArmor;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterArmor_CombatMagicCaster_2

// @f4 0x1410654f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_2 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
	CombatInventoryItemMagic() : i4c(0) {}
	virtual ~CombatInventoryItemMagic();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterBoundItem;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_2

// @f4 0x1410655f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_4 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
	CombatInventoryItemMagic() : i4c(0) {}
	virtual ~CombatInventoryItemMagic();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterChameleon;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_4

// @f4 0x1410656f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterCloak_CombatMagicCaster_2 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
	CombatInventoryItemMagic() : i4c(0) {}
	virtual ~CombatInventoryItemMagic();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterCloak;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterCloak_CombatMagicCaster_2

// @f4 0x1410657f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterDisarm_CombatMagicCaster_2 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
	CombatInventoryItemMagic() : i4c(0) {}
	virtual ~CombatInventoryItemMagic();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterDisarm;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterDisarm_CombatMagicCaster_2

// @f4 0x1410658f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_6 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
	CombatInventoryItemMagic() : i4c(0) {}
	virtual ~CombatInventoryItemMagic();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterInvisibility;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_6

// @f4 0x1410659f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterLight_CombatMagicCaster_2 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
	CombatInventoryItemMagic() : i4c(0) {}
	virtual ~CombatInventoryItemMagic();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterLight;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterLight_CombatMagicCaster_2

// @f4 0x141065af0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_8 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
	CombatInventoryItemMagic() : i4c(0) {}
	virtual ~CombatInventoryItemMagic();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterOffensive;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_8

// @f4 0x141065bf0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_10 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
	CombatInventoryItemMagic() : i4c(0) {}
	virtual ~CombatInventoryItemMagic();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterParalyze;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_10

// @f4 0x141065cf0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_12 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
	CombatInventoryItemMagic() : i4c(0) {}
	virtual ~CombatInventoryItemMagic();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterReanimate;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_12

// @f4 0x141065df0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterRestore_CombatMagicCaster_2 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
	CombatInventoryItemMagic() : i4c(0) {}
	virtual ~CombatInventoryItemMagic();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterRestore;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterRestore_CombatMagicCaster_2

// @f4 0x141065ef0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterScript_CombatMagicCaster_2 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
	CombatInventoryItemMagic() : i4c(0) {}
	virtual ~CombatInventoryItemMagic();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterScript;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterScript_CombatMagicCaster_2

// @f4 0x141065ff0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterStagger_CombatMagicCaster_2 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
	CombatInventoryItemMagic() : i4c(0) {}
	virtual ~CombatInventoryItemMagic();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterStagger;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterStagger_CombatMagicCaster_2

// @f4 0x1410660f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterSummon_CombatMagicCaster_2 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
	CombatInventoryItemMagic() : i4c(0) {}
	virtual ~CombatInventoryItemMagic();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterSummon;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterSummon_CombatMagicCaster_2

// @f4 0x1410661f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_14 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
	CombatInventoryItemMagic() : i4c(0) {}
	virtual ~CombatInventoryItemMagic();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterTargetEffect;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_14

// @f4 0x1410663f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterArmor_CombatMagicCaster_2 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemPotion : public CombatInventoryItem
{
public:
	CombatInventoryItemPotion() : i4c(0) {}
	virtual ~CombatInventoryItemPotion();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterArmor;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterArmor_CombatMagicCaster_2

// @f4 0x1410664f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_16 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemPotion : public CombatInventoryItem
{
public:
	CombatInventoryItemPotion() : i4c(0) {}
	virtual ~CombatInventoryItemPotion();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterBoundItem;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_16

// @f4 0x1410665f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_18 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemPotion : public CombatInventoryItem
{
public:
	CombatInventoryItemPotion() : i4c(0) {}
	virtual ~CombatInventoryItemPotion();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterChameleon;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_18

// @f4 0x1410666f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterCloak_CombatMagicCaster_2 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemPotion : public CombatInventoryItem
{
public:
	CombatInventoryItemPotion() : i4c(0) {}
	virtual ~CombatInventoryItemPotion();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterCloak;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterCloak_CombatMagicCaster_2

// @f4 0x1410667f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterDisarm_CombatMagicCaster_2 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemPotion : public CombatInventoryItem
{
public:
	CombatInventoryItemPotion() : i4c(0) {}
	virtual ~CombatInventoryItemPotion();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterDisarm;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterDisarm_CombatMagicCaster_2

// @f4 0x1410668f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_20 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemPotion : public CombatInventoryItem
{
public:
	CombatInventoryItemPotion() : i4c(0) {}
	virtual ~CombatInventoryItemPotion();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterInvisibility;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_20

// @f4 0x1410669f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterLight_CombatMagicCaster_2 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemPotion : public CombatInventoryItem
{
public:
	CombatInventoryItemPotion() : i4c(0) {}
	virtual ~CombatInventoryItemPotion();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterLight;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterLight_CombatMagicCaster_2

// @f4 0x141066af0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_22 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemPotion : public CombatInventoryItem
{
public:
	CombatInventoryItemPotion() : i4c(0) {}
	virtual ~CombatInventoryItemPotion();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterOffensive;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_22

// @f4 0x141066bf0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_24 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemPotion : public CombatInventoryItem
{
public:
	CombatInventoryItemPotion() : i4c(0) {}
	virtual ~CombatInventoryItemPotion();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterParalyze;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_24

// @f4 0x141066cf0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_26 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemPotion : public CombatInventoryItem
{
public:
	CombatInventoryItemPotion() : i4c(0) {}
	virtual ~CombatInventoryItemPotion();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterReanimate;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_26

// @f4 0x141066df0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_28 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemPotion : public CombatInventoryItem
{
public:
	CombatInventoryItemPotion() : i4c(0) {}
	virtual ~CombatInventoryItemPotion();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterRestore;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_28

// @f4 0x141066ff0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_30 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemPotion : public CombatInventoryItem
{
public:
	CombatInventoryItemPotion() : i4c(0) {}
	virtual ~CombatInventoryItemPotion();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterStagger;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_30

// @f4 0x1410670f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterSummon_CombatMagicCaster_2 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemPotion : public CombatInventoryItem
{
public:
	CombatInventoryItemPotion() : i4c(0) {}
	virtual ~CombatInventoryItemPotion();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterSummon;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterSummon_CombatMagicCaster_2

// @f4 0x1410671f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_32 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemPotion : public CombatInventoryItem
{
public:
	CombatInventoryItemPotion() : i4c(0) {}
	virtual ~CombatInventoryItemPotion();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterTargetEffect;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_32

// @f4 0x1410672f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterWard_CombatMagicCaster_2 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemPotion : public CombatInventoryItem
{
public:
	CombatInventoryItemPotion() : i4c(0) {}
	virtual ~CombatInventoryItemPotion();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterWard;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterWard_CombatMagicCaster_2

// @f4 0x1410674f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_34 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemScroll : public CombatInventoryItem
{
public:
	CombatInventoryItemScroll() : i4c(0) {}
	virtual ~CombatInventoryItemScroll();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterBoundItem;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_34

// @f4 0x1410675f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_36 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemScroll : public CombatInventoryItem
{
public:
	CombatInventoryItemScroll() : i4c(0) {}
	virtual ~CombatInventoryItemScroll();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterChameleon;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_36

// @f4 0x1410677f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterDisarm_CombatMagicCaster_2 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemScroll : public CombatInventoryItem
{
public:
	CombatInventoryItemScroll() : i4c(0) {}
	virtual ~CombatInventoryItemScroll();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterDisarm;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterDisarm_CombatMagicCaster_2

// @f4 0x1410678f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_38 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemScroll : public CombatInventoryItem
{
public:
	CombatInventoryItemScroll() : i4c(0) {}
	virtual ~CombatInventoryItemScroll();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterInvisibility;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_38

// @f4 0x141067af0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_40 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemScroll : public CombatInventoryItem
{
public:
	CombatInventoryItemScroll() : i4c(0) {}
	virtual ~CombatInventoryItemScroll();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterOffensive;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_40

// @f4 0x141067bf0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_42 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemScroll : public CombatInventoryItem
{
public:
	CombatInventoryItemScroll() : i4c(0) {}
	virtual ~CombatInventoryItemScroll();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterParalyze;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_42

// @f4 0x141067cf0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_44 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemScroll : public CombatInventoryItem
{
public:
	CombatInventoryItemScroll() : i4c(0) {}
	virtual ~CombatInventoryItemScroll();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterReanimate;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_44

// @f4 0x141067df0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_46 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemScroll : public CombatInventoryItem
{
public:
	CombatInventoryItemScroll() : i4c(0) {}
	virtual ~CombatInventoryItemScroll();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterRestore;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_46

// @f4 0x141067ef0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterScript_CombatMagicCaster_2 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemScroll : public CombatInventoryItem
{
public:
	CombatInventoryItemScroll() : i4c(0) {}
	virtual ~CombatInventoryItemScroll();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterScript;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterScript_CombatMagicCaster_2

// @f4 0x141067ff0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_48 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemScroll : public CombatInventoryItem
{
public:
	CombatInventoryItemScroll() : i4c(0) {}
	virtual ~CombatInventoryItemScroll();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterStagger;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_48

// @f4 0x1410680f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterSummon_CombatMagicCaster_2 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemScroll : public CombatInventoryItem
{
public:
	CombatInventoryItemScroll() : i4c(0) {}
	virtual ~CombatInventoryItemScroll();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterSummon;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterSummon_CombatMagicCaster_2

// @f4 0x1410681f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_50 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemScroll : public CombatInventoryItem
{
public:
	CombatInventoryItemScroll() : i4c(0) {}
	virtual ~CombatInventoryItemScroll();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterTargetEffect;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_50

// @f4 0x1410682f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterWard_CombatMagicCaster_2 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemScroll : public CombatInventoryItem
{
public:
	CombatInventoryItemScroll() : i4c(0) {}
	virtual ~CombatInventoryItemScroll();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterWard;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterWard_CombatMagicCaster_2

// @f4 0x1410683f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterArmor_CombatMagicCaster_2 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemStaff : public CombatInventoryItem
{
public:
	CombatInventoryItemStaff() : i4c(0) {}
	virtual ~CombatInventoryItemStaff();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterArmor;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterArmor_CombatMagicCaster_2

// @f4 0x1410684f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_52 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemStaff : public CombatInventoryItem
{
public:
	CombatInventoryItemStaff() : i4c(0) {}
	virtual ~CombatInventoryItemStaff();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterBoundItem;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_52

// @f4 0x1410685f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_54 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemStaff : public CombatInventoryItem
{
public:
	CombatInventoryItemStaff() : i4c(0) {}
	virtual ~CombatInventoryItemStaff();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterChameleon;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_54

// @f4 0x1410686f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterCloak_CombatMagicCaster_2 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemStaff : public CombatInventoryItem
{
public:
	CombatInventoryItemStaff() : i4c(0) {}
	virtual ~CombatInventoryItemStaff();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterCloak;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterCloak_CombatMagicCaster_2

// @f4 0x1410687f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterDisarm_CombatMagicCaster_2 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemStaff : public CombatInventoryItem
{
public:
	CombatInventoryItemStaff() : i4c(0) {}
	virtual ~CombatInventoryItemStaff();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterDisarm;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterDisarm_CombatMagicCaster_2

// @f4 0x1410688f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_56 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemStaff : public CombatInventoryItem
{
public:
	CombatInventoryItemStaff() : i4c(0) {}
	virtual ~CombatInventoryItemStaff();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterInvisibility;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_56

// @f4 0x1410689f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterLight_CombatMagicCaster_2 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemStaff : public CombatInventoryItem
{
public:
	CombatInventoryItemStaff() : i4c(0) {}
	virtual ~CombatInventoryItemStaff();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterLight;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterLight_CombatMagicCaster_2

// @f4 0x141068bf0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_60 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemStaff : public CombatInventoryItem
{
public:
	CombatInventoryItemStaff() : i4c(0) {}
	virtual ~CombatInventoryItemStaff();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterParalyze;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterParalyze>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_60

// @f4 0x141068cf0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_62 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemStaff : public CombatInventoryItem
{
public:
	CombatInventoryItemStaff() : i4c(0) {}
	virtual ~CombatInventoryItemStaff();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterReanimate;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_62

// @f4 0x141068df0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterRestore_CombatMagicCaster_2 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemStaff : public CombatInventoryItem
{
public:
	CombatInventoryItemStaff() : i4c(0) {}
	virtual ~CombatInventoryItemStaff();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterRestore;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterRestore_CombatMagicCaster_2

// @f4 0x141068ff0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterStagger_CombatMagicCaster_2 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemStaff : public CombatInventoryItem
{
public:
	CombatInventoryItemStaff() : i4c(0) {}
	virtual ~CombatInventoryItemStaff();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterStagger;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterStagger_CombatMagicCaster_2

// @f4 0x1410690f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterSummon_CombatMagicCaster_2 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemStaff : public CombatInventoryItem
{
public:
	CombatInventoryItemStaff() : i4c(0) {}
	virtual ~CombatInventoryItemStaff();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterSummon;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterSummon_CombatMagicCaster_2

// @f4 0x1410691f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_64 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemStaff : public CombatInventoryItem
{
public:
	CombatInventoryItemStaff() : i4c(0) {}
	virtual ~CombatInventoryItemStaff();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterTargetEffect;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_64

// @f4 0x1410692f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterWard_CombatMagicCaster_2 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemStaff : public CombatInventoryItem
{
public:
	CombatInventoryItemStaff() : i4c(0) {}
	virtual ~CombatInventoryItemStaff();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterWard;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard>::CombatInventoryItemMagicT()
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterWard_CombatMagicCaster_2

// @f4 0x141069420  game/ai/combat/CombatInventoryItem.h:343
namespace ns_CombatInventoryItemMagic_ctor_CombatMagicCaster_2 {
extern "C" long NiRefObject_ms_uiObjects;


class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* object, TBO_InstanceData* instanceData);
    TESForm* object;
    TBO_InstanceData* instanceData;
};

class CombatInventoryItem : public NiRefObject {
public:
    CombatInventoryItem() : instance(0, 0) {}
    virtual ~CombatInventoryItem();
    BGSObjectInstance instance;
    struct Sub { uint32_t a; uint32_t b; void* c; uint32_t d; uint32_t e; Sub() : b(0), c(0), d(0) {} } sub20;
    uint64_t unk38;
    uint64_t unk40;
};

class CombatInventoryItemMagic : public CombatInventoryItem {
public:
    CombatInventoryItemMagic();
    virtual ~CombatInventoryItemMagic();
    struct Sub48 { uint32_t a; uint32_t b; uint32_t c; Sub48() : b(0), c(0) {} } sub48;
};

// src: PC_PDB_2019 0x141069420
CombatInventoryItemMagic::CombatInventoryItemMagic()
{
}
}   // namespace ns_CombatInventoryItemMagic_ctor_CombatMagicCaster_2

// @f4 0x141069620  game/ai/combat/CombatInventoryItem.h:427
namespace ns_CombatInventoryItemScroll_ctor_CombatMagicCaster_2 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemScroll : public CombatInventoryItem
{
public:
	CombatInventoryItemScroll();
	virtual ~CombatInventoryItemScroll();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)


// src: RTTI
CombatInventoryItemScroll::CombatInventoryItemScroll() : i4c(0)
{
}
}   // namespace ns_CombatInventoryItemScroll_ctor_CombatMagicCaster_2

// @f4 0x141069720  game/ai/combat/CombatInventoryItem.h:398
namespace ns_CombatInventoryItemStaff_ctor_CombatMagicCaster_2 {
extern volatile long NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct BGSObjectInstance
{
	char data[0x14];
	BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
struct CombatInventoryItemSlot
{
	BGSEquipSlot* p;
	int i;
	CombatInventoryItemSlot() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	BGSObjectInstance kData;
	int i24;
	CombatInventoryItemSlot kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemStaff : public CombatInventoryItem
{
public:
	CombatInventoryItemStaff();
	virtual ~CombatInventoryItemStaff();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)


// src: RTTI
CombatInventoryItemStaff::CombatInventoryItemStaff() : i4c(0)
{
}
}   // namespace ns_CombatInventoryItemStaff_ctor_CombatMagicCaster_2

// @f4 0x1410697c0  game/ai/combat/CombatMagicCaster.h:387
namespace ns_CombatMagicCasterArmor_ctor {
class MagicItem;

extern volatile long NiRefObject_ms_uiObjects;

// src: RTTI
class NiRefObject
{
public:
    NiRefObject()
    {
        m_uiRefCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    long m_uiRefCount;  // 08
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* a_object) :
        m_pObject(a_object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI
class CombatInventoryItemMagic : public NiRefObject
{
public:
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void GetMinRange();
    virtual void GetMaxRange();
    virtual void GetOptimalRange();
    virtual void GetEquipRange();
    virtual void CalculateScore();
    virtual void Clone();
    virtual void CheckBusy();
    virtual void CheckShouldEquip();
    virtual void GetResource();
    virtual void Equip();
    virtual void Unequip();
    virtual void IsValid();
    virtual void GetDescription();
    virtual void GetType();
    virtual void GetEquipType();
    virtual void GetCategory();
    virtual void CreateCaster();
    virtual MagicItem* GetMagicItem();
};

// src: RTTI
class CombatMagicCaster : public NiRefObject
{
public:
    CombatMagicCaster(CombatInventoryItemMagic* a_item) :
        inventoryItem(a_item)
    {
        magicItem = inventoryItem->GetMagicItem();
    }
    virtual ~CombatMagicCaster();

    NiPointer<CombatInventoryItemMagic> inventoryItem;  // 10
    MagicItem* magicItem;                               // 18
};

// src: RTTI
class CombatMagicCasterArmor : public CombatMagicCaster
{
public:
    CombatMagicCasterArmor(CombatInventoryItemMagic* a_item);
    virtual ~CombatMagicCasterArmor();
};

// src: RTTI
CombatMagicCasterArmor::CombatMagicCasterArmor(CombatInventoryItemMagic* apMagicItem) :
    CombatMagicCaster(apMagicItem)
{
}
}   // namespace ns_CombatMagicCasterArmor_ctor

// @f4 0x141069850  game/ai/combat/CombatMagicCaster.h:370
namespace ns_CombatMagicCasterBoundItem_ctor {
class MagicItem;

extern volatile long NiRefObject_ms_uiObjects;

// src: RTTI
class NiRefObject
{
public:
    NiRefObject()
    {
        m_uiRefCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    long m_uiRefCount;  // 08
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* a_object) :
        m_pObject(a_object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI
class CombatInventoryItemMagic : public NiRefObject
{
public:
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void GetMinRange();
    virtual void GetMaxRange();
    virtual void GetOptimalRange();
    virtual void GetEquipRange();
    virtual void CalculateScore();
    virtual void Clone();
    virtual void CheckBusy();
    virtual void CheckShouldEquip();
    virtual void GetResource();
    virtual void Equip();
    virtual void Unequip();
    virtual void IsValid();
    virtual void GetDescription();
    virtual void GetType();
    virtual void GetEquipType();
    virtual void GetCategory();
    virtual void CreateCaster();
    virtual MagicItem* GetMagicItem();
};

// src: RTTI
class CombatMagicCaster : public NiRefObject
{
public:
    CombatMagicCaster(CombatInventoryItemMagic* a_item) :
        inventoryItem(a_item)
    {
        magicItem = inventoryItem->GetMagicItem();
    }
    virtual ~CombatMagicCaster();

    NiPointer<CombatInventoryItemMagic> inventoryItem;  // 10
    MagicItem* magicItem;                               // 18
};

// src: RTTI
class CombatMagicCasterBoundItem : public CombatMagicCaster
{
public:
    CombatMagicCasterBoundItem(CombatInventoryItemMagic* a_item);
    virtual ~CombatMagicCasterBoundItem();
};

// src: RTTI
CombatMagicCasterBoundItem::CombatMagicCasterBoundItem(CombatInventoryItemMagic* apMagicItem) :
    CombatMagicCaster(apMagicItem)
{
}
}   // namespace ns_CombatMagicCasterBoundItem_ctor

// @f4 0x1410698e0  game/ai/combat/CombatMagicCaster.h:353
namespace ns_CombatMagicCasterChameleon_ctor {
class MagicItem;

extern volatile long NiRefObject_ms_uiObjects;

// src: RTTI
class NiRefObject
{
public:
    NiRefObject()
    {
        m_uiRefCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    long m_uiRefCount;  // 08
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* a_object) :
        m_pObject(a_object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI
class CombatInventoryItemMagic : public NiRefObject
{
public:
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void GetMinRange();
    virtual void GetMaxRange();
    virtual void GetOptimalRange();
    virtual void GetEquipRange();
    virtual void CalculateScore();
    virtual void Clone();
    virtual void CheckBusy();
    virtual void CheckShouldEquip();
    virtual void GetResource();
    virtual void Equip();
    virtual void Unequip();
    virtual void IsValid();
    virtual void GetDescription();
    virtual void GetType();
    virtual void GetEquipType();
    virtual void GetCategory();
    virtual void CreateCaster();
    virtual MagicItem* GetMagicItem();
};

// src: RTTI
class CombatMagicCaster : public NiRefObject
{
public:
    CombatMagicCaster(CombatInventoryItemMagic* a_item) :
        inventoryItem(a_item)
    {
        magicItem = inventoryItem->GetMagicItem();
    }
    virtual ~CombatMagicCaster();

    NiPointer<CombatInventoryItemMagic> inventoryItem;  // 10
    MagicItem* magicItem;                               // 18
};

// src: RTTI
class CombatMagicCasterChameleon : public CombatMagicCaster
{
public:
    CombatMagicCasterChameleon(CombatInventoryItemMagic* a_item);
    virtual ~CombatMagicCasterChameleon();
};

// src: RTTI
CombatMagicCasterChameleon::CombatMagicCasterChameleon(CombatInventoryItemMagic* apMagicItem) :
    CombatMagicCaster(apMagicItem)
{
}
}   // namespace ns_CombatMagicCasterChameleon_ctor

// @f4 0x141069970  game/ai/combat/CombatMagicCaster.h:300
namespace ns_CombatMagicCasterCloak_ctor {
class MagicItem;

extern volatile long NiRefObject_ms_uiObjects;

// src: RTTI
class NiRefObject
{
public:
    NiRefObject()
    {
        m_uiRefCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    long m_uiRefCount;  // 08
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* a_object) :
        m_pObject(a_object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI
class CombatInventoryItemMagic : public NiRefObject
{
public:
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void GetMinRange();
    virtual void GetMaxRange();
    virtual void GetOptimalRange();
    virtual void GetEquipRange();
    virtual void CalculateScore();
    virtual void Clone();
    virtual void CheckBusy();
    virtual void CheckShouldEquip();
    virtual void GetResource();
    virtual void Equip();
    virtual void Unequip();
    virtual void IsValid();
    virtual void GetDescription();
    virtual void GetType();
    virtual void GetEquipType();
    virtual void GetCategory();
    virtual void CreateCaster();
    virtual MagicItem* GetMagicItem();
};

// src: RTTI
class CombatMagicCaster : public NiRefObject
{
public:
    CombatMagicCaster(CombatInventoryItemMagic* a_item) :
        inventoryItem(a_item)
    {
        magicItem = inventoryItem->GetMagicItem();
    }
    virtual ~CombatMagicCaster();

    NiPointer<CombatInventoryItemMagic> inventoryItem;  // 10
    MagicItem* magicItem;                               // 18
};

// src: RTTI
class CombatMagicCasterCloak : public CombatMagicCaster
{
public:
    CombatMagicCasterCloak(CombatInventoryItemMagic* a_item);
    virtual ~CombatMagicCasterCloak();
};

// src: RTTI
CombatMagicCasterCloak::CombatMagicCasterCloak(CombatInventoryItemMagic* apMagicItem) :
    CombatMagicCaster(apMagicItem)
{
}
}   // namespace ns_CombatMagicCasterCloak_ctor

// @f4 0x141069a90  game/ai/combat/CombatMagicCaster.h:336
namespace ns_CombatMagicCasterInvisibility_ctor {
class MagicItem;

extern volatile long NiRefObject_ms_uiObjects;

// src: RTTI
class NiRefObject
{
public:
    NiRefObject()
    {
        m_uiRefCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    long m_uiRefCount;  // 08
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* a_object) :
        m_pObject(a_object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI
class CombatInventoryItemMagic : public NiRefObject
{
public:
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void GetMinRange();
    virtual void GetMaxRange();
    virtual void GetOptimalRange();
    virtual void GetEquipRange();
    virtual void CalculateScore();
    virtual void Clone();
    virtual void CheckBusy();
    virtual void CheckShouldEquip();
    virtual void GetResource();
    virtual void Equip();
    virtual void Unequip();
    virtual void IsValid();
    virtual void GetDescription();
    virtual void GetType();
    virtual void GetEquipType();
    virtual void GetCategory();
    virtual void CreateCaster();
    virtual MagicItem* GetMagicItem();
};

// src: RTTI
class CombatMagicCaster : public NiRefObject
{
public:
    CombatMagicCaster(CombatInventoryItemMagic* a_item) :
        inventoryItem(a_item)
    {
        magicItem = inventoryItem->GetMagicItem();
    }
    virtual ~CombatMagicCaster();

    NiPointer<CombatInventoryItemMagic> inventoryItem;  // 10
    MagicItem* magicItem;                               // 18
};

// src: RTTI
class CombatMagicCasterInvisibility : public CombatMagicCaster
{
public:
    CombatMagicCasterInvisibility(CombatInventoryItemMagic* a_item);
    virtual ~CombatMagicCasterInvisibility();
};

// src: RTTI
CombatMagicCasterInvisibility::CombatMagicCasterInvisibility(CombatInventoryItemMagic* apMagicItem) :
    CombatMagicCaster(apMagicItem)
{
}
}   // namespace ns_CombatMagicCasterInvisibility_ctor

// @f4 0x141069b20  game/ai/combat/CombatMagicCaster.h:318
namespace ns_CombatMagicCasterLight_ctor {
class MagicItem;

extern volatile long NiRefObject_ms_uiObjects;

// src: RTTI
class NiRefObject
{
public:
    NiRefObject()
    {
        m_uiRefCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    long m_uiRefCount;  // 08
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* a_object) :
        m_pObject(a_object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI
class CombatInventoryItemMagic : public NiRefObject
{
public:
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void GetMinRange();
    virtual void GetMaxRange();
    virtual void GetOptimalRange();
    virtual void GetEquipRange();
    virtual void CalculateScore();
    virtual void Clone();
    virtual void CheckBusy();
    virtual void CheckShouldEquip();
    virtual void GetResource();
    virtual void Equip();
    virtual void Unequip();
    virtual void IsValid();
    virtual void GetDescription();
    virtual void GetType();
    virtual void GetEquipType();
    virtual void GetCategory();
    virtual void CreateCaster();
    virtual MagicItem* GetMagicItem();
};

// src: RTTI
class CombatMagicCaster : public NiRefObject
{
public:
    CombatMagicCaster(CombatInventoryItemMagic* a_item) :
        inventoryItem(a_item)
    {
        magicItem = inventoryItem->GetMagicItem();
    }
    virtual ~CombatMagicCaster();

    NiPointer<CombatInventoryItemMagic> inventoryItem;  // 10
    MagicItem* magicItem;                               // 18
};

// src: RTTI
class CombatMagicCasterLight : public CombatMagicCaster
{
public:
    CombatMagicCasterLight(CombatInventoryItemMagic* a_item);
    virtual ~CombatMagicCasterLight();
};

// src: RTTI
CombatMagicCasterLight::CombatMagicCasterLight(CombatInventoryItemMagic* apMagicItem) :
    CombatMagicCaster(apMagicItem)
{
}
}   // namespace ns_CombatMagicCasterLight_ctor

// @f4 0x141069c80  game/ai/combat/CombatMagicCaster.h:459
namespace ns_CombatMagicCasterParalyze_ctor {
class MagicItem;

extern volatile long NiRefObject_ms_uiObjects;

// src: RTTI
class NiRefObject
{
public:
    NiRefObject()
    {
        m_uiRefCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    long m_uiRefCount;  // 08
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* a_object) :
        m_pObject(a_object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI
class CombatInventoryItemMagic : public NiRefObject
{
public:
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void GetMinRange();
    virtual void GetMaxRange();
    virtual void GetOptimalRange();
    virtual void GetEquipRange();
    virtual void CalculateScore();
    virtual void Clone();
    virtual void CheckBusy();
    virtual void CheckShouldEquip();
    virtual void GetResource();
    virtual void Equip();
    virtual void Unequip();
    virtual void IsValid();
    virtual void GetDescription();
    virtual void GetType();
    virtual void GetEquipType();
    virtual void GetCategory();
    virtual void CreateCaster();
    virtual MagicItem* GetMagicItem();
};

// src: RTTI
class CombatMagicCaster : public NiRefObject
{
public:
    CombatMagicCaster(CombatInventoryItemMagic* a_item) :
        inventoryItem(a_item)
    {
        magicItem = inventoryItem->GetMagicItem();
    }
    virtual ~CombatMagicCaster();

    NiPointer<CombatInventoryItemMagic> inventoryItem;  // 10
    MagicItem* magicItem;                               // 18
};

// src: RTTI
class CombatMagicCasterParalyze : public CombatMagicCaster
{
public:
    CombatMagicCasterParalyze(CombatInventoryItemMagic* a_item);
    virtual ~CombatMagicCasterParalyze();
};

// src: RTTI
CombatMagicCasterParalyze::CombatMagicCasterParalyze(CombatInventoryItemMagic* apMagicItem) :
    CombatMagicCaster(apMagicItem)
{
}
}   // namespace ns_CombatMagicCasterParalyze_ctor

// @f4 0x141069d40  game/ai/combat/CombatMagicCaster.h:479
namespace ns_CombatMagicCasterScript_ctor {
class MagicItem;

extern volatile long NiRefObject_ms_uiObjects;

// src: RTTI
class NiRefObject
{
public:
    NiRefObject()
    {
        m_uiRefCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    long m_uiRefCount;  // 08
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* a_object) :
        m_pObject(a_object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI
class CombatInventoryItemMagic : public NiRefObject
{
public:
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void GetMinRange();
    virtual void GetMaxRange();
    virtual void GetOptimalRange();
    virtual void GetEquipRange();
    virtual void CalculateScore();
    virtual void Clone();
    virtual void CheckBusy();
    virtual void CheckShouldEquip();
    virtual void GetResource();
    virtual void Equip();
    virtual void Unequip();
    virtual void IsValid();
    virtual void GetDescription();
    virtual void GetType();
    virtual void GetEquipType();
    virtual void GetCategory();
    virtual void CreateCaster();
    virtual MagicItem* GetMagicItem();
};

// src: RTTI
class CombatMagicCaster : public NiRefObject
{
public:
    CombatMagicCaster(CombatInventoryItemMagic* a_item) :
        inventoryItem(a_item)
    {
        magicItem = inventoryItem->GetMagicItem();
    }
    virtual ~CombatMagicCaster();

    NiPointer<CombatInventoryItemMagic> inventoryItem;  // 10
    MagicItem* magicItem;                               // 18
};

// src: RTTI
class CombatMagicCasterScript : public CombatMagicCaster
{
public:
    CombatMagicCasterScript(CombatInventoryItemMagic* a_item);
    virtual ~CombatMagicCasterScript();
};

// src: RTTI
CombatMagicCasterScript::CombatMagicCasterScript(CombatInventoryItemMagic* apMagicItem) :
    CombatMagicCaster(apMagicItem)
{
}
}   // namespace ns_CombatMagicCasterScript_ctor

// @f4 0x141069dd0  game/ai/combat/CombatMagicCaster.h:261
namespace ns_CombatMagicCasterStagger_ctor {
class MagicItem;

extern volatile long NiRefObject_ms_uiObjects;

// src: RTTI
class NiRefObject
{
public:
    NiRefObject()
    {
        m_uiRefCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    long m_uiRefCount;  // 08
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* a_object) :
        m_pObject(a_object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI
class CombatInventoryItemMagic : public NiRefObject
{
public:
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void GetMinRange();
    virtual void GetMaxRange();
    virtual void GetOptimalRange();
    virtual void GetEquipRange();
    virtual void CalculateScore();
    virtual void Clone();
    virtual void CheckBusy();
    virtual void CheckShouldEquip();
    virtual void GetResource();
    virtual void Equip();
    virtual void Unequip();
    virtual void IsValid();
    virtual void GetDescription();
    virtual void GetType();
    virtual void GetEquipType();
    virtual void GetCategory();
    virtual void CreateCaster();
    virtual MagicItem* GetMagicItem();
};

// src: RTTI
class CombatMagicCaster : public NiRefObject
{
public:
    CombatMagicCaster(CombatInventoryItemMagic* a_item) :
        inventoryItem(a_item)
    {
        magicItem = inventoryItem->GetMagicItem();
    }
    virtual ~CombatMagicCaster();

    NiPointer<CombatInventoryItemMagic> inventoryItem;  // 10
    MagicItem* magicItem;                               // 18
};

// src: RTTI
class CombatMagicCasterStagger : public CombatMagicCaster
{
public:
    CombatMagicCasterStagger(CombatInventoryItemMagic* a_item);
    virtual ~CombatMagicCasterStagger();
};

// src: RTTI
CombatMagicCasterStagger::CombatMagicCasterStagger(CombatInventoryItemMagic* apMagicItem) :
    CombatMagicCaster(apMagicItem)
{
}
}   // namespace ns_CombatMagicCasterStagger_ctor

// @f4 0x141069e60  game/ai/combat/CombatMagicCaster.h:242
namespace ns_CombatMagicCasterSummon_ctor {
class MagicItem;

extern volatile long NiRefObject_ms_uiObjects;

// src: RTTI
class NiRefObject
{
public:
    NiRefObject()
    {
        m_uiRefCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    long m_uiRefCount;  // 08
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* a_object) :
        m_pObject(a_object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI
class CombatInventoryItemMagic : public NiRefObject
{
public:
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void GetMinRange();
    virtual void GetMaxRange();
    virtual void GetOptimalRange();
    virtual void GetEquipRange();
    virtual void CalculateScore();
    virtual void Clone();
    virtual void CheckBusy();
    virtual void CheckShouldEquip();
    virtual void GetResource();
    virtual void Equip();
    virtual void Unequip();
    virtual void IsValid();
    virtual void GetDescription();
    virtual void GetType();
    virtual void GetEquipType();
    virtual void GetCategory();
    virtual void CreateCaster();
    virtual MagicItem* GetMagicItem();
};

// src: RTTI
class CombatMagicCaster : public NiRefObject
{
public:
    CombatMagicCaster(CombatInventoryItemMagic* a_item) :
        inventoryItem(a_item)
    {
        magicItem = inventoryItem->GetMagicItem();
    }
    virtual ~CombatMagicCaster();

    NiPointer<CombatInventoryItemMagic> inventoryItem;  // 10
    MagicItem* magicItem;                               // 18
};

// src: RTTI
class CombatMagicCasterSummon : public CombatMagicCaster
{
public:
    CombatMagicCasterSummon(CombatInventoryItemMagic* a_item);
    virtual ~CombatMagicCasterSummon();
};

// src: RTTI
CombatMagicCasterSummon::CombatMagicCasterSummon(CombatInventoryItemMagic* apMagicItem) :
    CombatMagicCaster(apMagicItem)
{
}
}   // namespace ns_CombatMagicCasterSummon_ctor

// @f4 0x141069ef0  game/ai/combat/CombatMagicCaster.h:405
namespace ns_CombatMagicCasterTargetEffect_ctor {
class MagicItem;

extern volatile long NiRefObject_ms_uiObjects;

// src: RTTI
class NiRefObject
{
public:
    NiRefObject()
    {
        m_uiRefCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    long m_uiRefCount;  // 08
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* a_object) :
        m_pObject(a_object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI
class CombatInventoryItemMagic : public NiRefObject
{
public:
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void GetMinRange();
    virtual void GetMaxRange();
    virtual void GetOptimalRange();
    virtual void GetEquipRange();
    virtual void CalculateScore();
    virtual void Clone();
    virtual void CheckBusy();
    virtual void CheckShouldEquip();
    virtual void GetResource();
    virtual void Equip();
    virtual void Unequip();
    virtual void IsValid();
    virtual void GetDescription();
    virtual void GetType();
    virtual void GetEquipType();
    virtual void GetCategory();
    virtual void CreateCaster();
    virtual MagicItem* GetMagicItem();
};

// src: RTTI
class CombatMagicCaster : public NiRefObject
{
public:
    CombatMagicCaster(CombatInventoryItemMagic* a_item) :
        inventoryItem(a_item)
    {
        magicItem = inventoryItem->GetMagicItem();
    }
    virtual ~CombatMagicCaster();

    NiPointer<CombatInventoryItemMagic> inventoryItem;  // 10
    MagicItem* magicItem;                               // 18
};

// src: RTTI
class CombatMagicCasterTargetEffect : public CombatMagicCaster
{
public:
    CombatMagicCasterTargetEffect(CombatInventoryItemMagic* a_item);
    virtual ~CombatMagicCasterTargetEffect();
};

// src: RTTI
CombatMagicCasterTargetEffect::CombatMagicCasterTargetEffect(CombatInventoryItemMagic* apMagicItem) :
    CombatMagicCaster(apMagicItem)
{
}
}   // namespace ns_CombatMagicCasterTargetEffect_ctor
