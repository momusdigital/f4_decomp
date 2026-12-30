// Functions of game/interface/hud/HUDAmmoCountModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <new>
#include "shared/BGSEquipIndex.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "AIProcess.h"
#include "types/TESWaterForm.h"
#include "types/PlayerAmmoCountEvent.h"

// @f4 0x140a19c00  game/interface/hud/HUDAmmoCountModel.cpp:36
namespace ns_HUDAmmoCountModel_UpdateAmmoCount {
extern BGSEquipIndex BGSEquipIndex_DEFAULT;
class TBO_InstanceData;
class TESObject : public TESForm {
public:
  virtual bool IsBoundAnimObject();
  virtual TESWaterForm *GetWaterType() const;
  virtual bool IsAutoCalc() const;
  virtual void SetAutoCalc(bool __formal);
  virtual void Clone3D(TESObjectREFR *, NiPointer<NiAVObject> &, bool);
  virtual void UnClone3D(TESObjectREFR *apRequester);
  virtual bool IsMarker();
  virtual bool IsOcclusionMarker();
  virtual bool ReplaceModel();
  virtual unsigned int IncRef();
  virtual unsigned int DecRef();
  virtual NiAVObject *LoadGraphics(TESObjectREFR *apRef);
};
class TESBoundObject : public TESObject {
public:
  virtual TBO_InstanceData *
  CreateInstanceData(TBO_InstanceData const *__formal) const;
  virtual TBO_InstanceData const *GetBaseInstanceData() const;
};

class TESAmmo : public TESBoundObject {
public:
  char itemData[0x168 - sizeof(TESBoundObject)];
  unsigned uiHealth;
  unsigned char flags;
  static bool GetReloadsWithAmmoRef(const TESAmmo *);
  bool IsPlayable() const { return !((flags >> 1) & 1); }
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class TESObjectWEAP : public TESBoundObject {
public:
  class InstanceData : public TBO_InstanceData {
  public:
    char firingData[0x68 - sizeof(TBO_InstanceData)];
    TESAmmo *pAmmo;
    char attackData[0x110 - 0x70];
    unsigned uiFlags;
    char equipData[0x137 - 0x114];
    signed char eType;
    bool IsFlagSet(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
  };
  char modelData[0x198 - sizeof(TESBoundObject)];
  InstanceData WeaponData;
};
template <class T> class BGSObjectInstanceT {
public:
  T *pObject;
  TESObjectWEAP::InstanceData *spInstanceData;
  ~BGSObjectInstanceT() {
    TBO_InstanceData *data = spInstanceData;
    if (data && !_InterlockedDecrement(&data->refCount))
      delete data;
  }
  TESAmmo *GetAmmo() {
    const TESObjectWEAP::InstanceData *data =
        spInstanceData ? spInstanceData
                       : static_cast<const TESObjectWEAP::InstanceData *>(
                             pObject->GetBaseInstanceData());
    return data ? data->pAmmo : pObject->WeaponData.pAmmo;
  }
  bool IsFlagSet(unsigned flag) {
    return (spInstanceData ? spInstanceData->IsFlagSet(flag)
                           : pObject->WeaponData.IsFlagSet(flag)) != 0;
  }
};
class TESObjectREFR : public TESForm {
public:
  unsigned GetInventoryObjectCount(const TESBoundObject *) const;
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x300 - sizeof(TESObjectREFR)];
  AIProcess *pCurrentProcess;
  BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex) const;
  TESAmmo *GetCurrentAmmo(BGSEquipIndex) const;
  unsigned GetCurrentAmmoCount(BGSEquipIndex) const;
};
extern Actor *pPlayer_2;
struct PlayerAmmoCounts {
  unsigned clip, reserve;
};
struct HUDExplosiveAmmoCounterData {
  unsigned type, count;
};
template <class E> class BSTValueEventSource {
public:
  void *eventSource;
  PlayerAmmoCounts storedValue;
  bool hasValue;
  BSSpinLock lock;
  bool HasValue() {
    BSAutoLock<BSSpinLock> guard(lock);
    return hasValue;
  }
  bool SetValueIfDifferent(const PlayerAmmoCounts &);
  void ClearValue();
};
template <class E> class BSTEventSource {
public:
  void Notify(const E &);
};
class EquippedItems;
extern BSSpinLock *AIProcess_GetEquippedItemArrayLock(const AIProcess *);
extern EquippedItems *AIProcess_GetEquippedItemArray(const AIProcess *);
struct HUDFindThrownWeaponFunctor {
  HUDExplosiveAmmoCounterData &data;
};
struct EquippedVisitor {
  const HUDFindThrownWeaponFunctor &functor;
};
struct EquippedDispatch {
  const unsigned char &type;
  const EquippedVisitor &visitor;
};
extern int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_2c0bdafe(const EquippedItems *, const EquippedDispatch &);
class BSTGlobalEvent {
public:
  class KillSDMEventSource {};
  template <class E> class EventSource {
    char sink[16];

  public:
    BSTEventSource<E> source;
    EventSource(KillSDMEventSource *);
  };
  char singleton[16];
  KillSDMEventSource killer;
};
typedef BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>
    ExplosiveEventSource;
extern BSTGlobalEvent *BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern ExplosiveEventSource *BSTSingletonSDMBase_pinstanceS_HUDExplosiveAmmoCounterData;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_HUDExplosiveAmmoCounterData[];
class HUDAmmoCountModel {
  BSTValueEventSource<PlayerAmmoCountEvent> NextAmmoCount;
  unsigned ExplosiveCount, ExplosiveType;
  void UpdateAmmoCount();
};
// src: PC_PDB_2019 0x140a19c00
void HUDAmmoCountModel::UpdateAmmoCount() {
  Actor *player = pPlayer_2;
  unsigned clip = 0, total = 0;
  BGSObjectInstanceT<TESObjectWEAP> currentWeapon =
      player->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
  TESAmmo *ammo = player->GetCurrentAmmo(BGSEquipIndex_DEFAULT);
  TESAmmo *baseAmmo = currentWeapon.pObject ? currentWeapon.GetAmmo() : 0;
  if (currentWeapon.pObject &&
      static_cast<unsigned>(currentWeapon.pObject->WeaponData.eType + 1) > 7 &&
      baseAmmo &&
      (baseAmmo->IsPlayable() || TESAmmo::GetReloadsWithAmmoRef(ammo))) {
    if (ammo) {
      clip = player->GetCurrentAmmoCount(BGSEquipIndex_DEFAULT);
      total = TESAmmo::GetReloadsWithAmmoRef(ammo)
                  ? clip
                  : player->GetInventoryObjectCount(ammo);
    }
    PlayerAmmoCounts nextAmmoCount;
    bool infinite = currentWeapon.IsFlagSet(20);
    if (infinite) {
      total = ~0u;
      nextAmmoCount.clip = total;
    } else
      nextAmmoCount.clip = clip;
    if (!infinite && (!ammo || !(ammo->uiHealth > 0)))
      total -= clip;
    nextAmmoCount.reserve = total;
    NextAmmoCount.SetValueIfDifferent(nextAmmoCount);
  } else if (NextAmmoCount.HasValue())
    NextAmmoCount.ClearValue();
  HUDExplosiveAmmoCounterData data = {1, 0};
  unsigned char weaponType = 43;
  HUDFindThrownWeaponFunctor functor = {data};
  AIProcess *process = pPlayer_2->pCurrentProcess;
  EquippedVisitor visitor = {functor};
  int result;
  {
    BSAutoLock<BSSpinLock> guard(AIProcess_GetEquippedItemArrayLock(process));
    EquippedItems *items = AIProcess_GetEquippedItemArray(process);
    if (items) {
      EquippedDispatch dispatch = {weaponType, visitor};
      result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_2c0bdafe(items, dispatch);
    } else
      result = 1;
  }
  bool found = result == 0;
  if ((!found && ExplosiveCount > 0) ||
      (found && (data.type != ExplosiveType || data.count != ExplosiveCount))) {
    if (!BSTSingletonSDMBase_pinstanceS_HUDExplosiveAmmoCounterData)
      BSTSingletonSDMBase_pinstanceS_HUDExplosiveAmmoCounterData =
          new (BSTSingletonSDMOpStaticBuffer_cBuffer_HUDExplosiveAmmoCounterData) ExplosiveEventSource(&BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->killer);
    BSTSingletonSDMBase_pinstanceS_HUDExplosiveAmmoCounterData->source.Notify(data);
    ExplosiveCount = data.count;
    ExplosiveType = data.type;
  }
}
}   // namespace ns_HUDAmmoCountModel_UpdateAmmoCount

// @f4 0x140a1a800  shared/tesforms/world/TESObjectREFR.h:1068
namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_a4cafb46 {
class TESBoundObject;


struct BSAutoReadLock
{
    BSReadWriteLock* pLock;

    BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock)
    {
        pLock->LockForRead();
    }

    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }
};

struct Stack
{
    uint64_t uiHeader00;
    uint64_t uiExtraData08;
    Stack* spNextStack;
    uint64_t spExtra;
    uint32_t uiCount;
};

struct BGSInventoryItem;
bool BGSInventoryItem_IsEquipped_uint(const BGSInventoryItem* apItem, uint32_t auiStackIndex);

struct BGSInventoryItem
{
    TESBoundObject* pObject;
    Stack* pStackData;

    bool IsEquipped(uint32_t auiStackIndex = 0) const
    {
        return BGSInventoryItem_IsEquipped_uint(this, auiStackIndex);
    }

    template <class F>
    void ForEachStack(const F& arFunc) const
    {
        const Stack* pStack = pStackData;
        bool bContinue = true;
        while (bContinue)
        {
            if (pStack)
            {
                arFunc(*pStack);
                pStack = pStack->spNextStack;
            }
            else
            {
                bContinue = false;
            }
        }
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        const T* p;
        const_iterator(const T* ap = 0) : p(ap) {}
        const T& operator*() const { return *p; }
        const T* operator->() const { return p; }
        const_iterator& operator++() { ++p; return *this; }
        bool operator!=(const const_iterator& o) const { return p != o.p; }
    };
};

struct BGSInventoryItemRange
{
    const BGSInventoryItem* pEnd;
    const BGSInventoryItem* pCur;

    BGSInventoryItemRange() : pEnd(0), pCur(0) {}
};

struct BGSInventoryList
{
    uint64_t uiField00;
    uint64_t uiField08;
    uint64_t uiField10;
    uint64_t uiField18;
    uint64_t uiField20;
    uint64_t uiField28;
    uint64_t uiField30;
    uint64_t uiField38;
    uint64_t uiField40;
    uint64_t uiField48;
    uint64_t uiField50;
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> kData;
    uint64_t uiField70;
    BSReadWriteLock rwLock;
};

struct HUDAmmoCountState
{
    uint32_t uiField00;
    uint32_t uiTotalCount;
};

struct AddStackCountFunctor
{
    HUDAmmoCountState* pState;

    AddStackCountFunctor(HUDAmmoCountState* apState) : pState(apState) {}

    void operator()(const Stack& arStack) const
    {
        pState->uiTotalCount += arStack.uiCount;
    }
};

struct EquippedAmmoCountFunctor
{
    TESBoundObject* const* ppTargetForm;
    HUDAmmoCountState* pState;

    void operator()(const BGSInventoryItem& arItem) const
    {
        if (arItem.pObject == *ppTargetForm)
        {
            arItem.ForEachStack(AddStackCountFunctor(pState));
        }
    }
};

// src: PC_PDB_2019 0x140a1a800
class TESObjectREFR
{
public:
    uint64_t uiBase00;
    uint64_t uiBase08;
    uint64_t uiBase10;
    uint64_t uiBase18;
    uint64_t uiBase20;
    uint64_t uiBase28;
    uint64_t uiBase30;
    uint64_t uiBase38;
    uint64_t uiBase40;
    uint64_t uiBase48;
    uint64_t uiBase50;
    uint64_t uiBase58;
    uint64_t uiBase60;
    uint64_t uiBase68;
    uint64_t uiBase70;
    uint64_t uiBase78;
    uint64_t uiBase80;
    uint64_t uiBase88;
    uint64_t uiBase90;
    uint64_t uiBase98;
    uint64_t uiBaseA0;
    uint64_t uiBaseA8;
    uint64_t uiBaseB0;
    uint64_t uiBaseB8;
    uint64_t uiBaseC0;
    uint64_t uiBaseC8;
    uint64_t uiBaseD0;
    uint64_t uiBaseD8;
    uint64_t uiBaseE0;
    uint64_t uiBaseE8;
    uint64_t uiBaseF0;
    BGSInventoryList* pInventoryList;

    template <class Functor>
    void ForEachEquippedItem(const Functor& arFunctor) const;
};

// src: PC_PDB_2019 0x140a1a800
template <>
void TESObjectREFR::ForEachEquippedItem<EquippedAmmoCountFunctor>(const EquippedAmmoCountFunctor& arFunctor) const
{
    BGSInventoryList* pList = pInventoryList;
    if (!pList)
        return;

    BSAutoReadLock kLock(pList->rwLock);

    BGSInventoryItemRange kRange;
    if (pList->kData.size)
    {
        kRange.pCur = static_cast<const BGSInventoryItem*>(pList->kData.data);
        kRange.pEnd = kRange.pCur + pList->kData.size;
    }

    for (BSTArray<BGSInventoryItem>::const_iterator it(kRange.pCur), itEnd(kRange.pEnd); it != itEnd; ++it)
    {
        if (it->IsEquipped(0))
            arFunctor(*it);
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_a4cafb46

// @f4 0x140a1ac80  bscore/BSTValueEvent.h:412
namespace ns_BSTValueEventSource_PlayerAmmoCountEvent_BroadcastEvent {
struct AmmoCount {
    uint32_t current;
    uint32_t total;
};

class PlayerAmmoCountEvent {
public:
    PlayerAmmoCountEvent() : hasValue(false) {}
    explicit PlayerAmmoCountEvent(const AmmoCount& a_count) : count(a_count), hasValue(true) {}

    AmmoCount count;
    bool hasValue;
};

template <class T>
class BSTEventSource {
public:
    void Notify(const T& a_event);
};

namespace BSTGlobalEvent {
template <class T>
class EventSource {
public:
    explicit EventSource(void* a_owner);
    void* operator new(size_t, void* a_where) { return a_where; }
    void operator delete(void*, void*) {}

    uint8_t unk00[0x10];
    BSTEventSource<T> source;   // +0x10
};
}

extern BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerAmmoCountEvent[];
extern uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

inline BSTEventSource<PlayerAmmoCountEvent>* GetEventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent = new (BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerAmmoCountEvent) BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
    }
    return &BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent->source;
}

template <class T>
class BSTValueEventSource {
public:
    void BroadcastEvent();

    uint64_t unk00;
    AmmoCount value;   // +0x08
    bool hasValue;               // +0x10
    uint8_t pad11[3];
    BSSpinLock lock;             // +0x14
};

// src: PC_PDB_2019 0x140a1ac80
// Sends the current value (or "no value") to the global listeners, under the lock.
template <>
void BSTValueEventSource<PlayerAmmoCountEvent>::BroadcastEvent()
{
    BSAutoLock<BSSpinLock> guard(lock);
    if (hasValue) {
        GetEventSource()->Notify(PlayerAmmoCountEvent(value));
    } else {
        GetEventSource()->Notify(PlayerAmmoCountEvent());
    }
}
}   // namespace ns_BSTValueEventSource_PlayerAmmoCountEvent_BroadcastEvent

// @f4 0x140a1b500  bscore/BSTValueEvent.h:353
namespace ns_BSTValueEventSource_PlayerAmmoCountEvent_SetValueIfDifferent {
template <class T>
struct BSTValueOptional {
    bool operator==(const T& a_value) const { return hasValue && value == a_value; }
    BSTValueOptional& operator=(const T& a_value)
    {
        if (hasValue) {
            value = a_value;
        } else {
            value = a_value;
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};


struct PlayerAmmoCounts {
    bool operator==(const PlayerAmmoCounts& a_rhs) const { return ClipAmmo == a_rhs.ClipAmmo && ReserveAmmo == a_rhs.ReserveAmmo; }

    uint32_t ClipAmmo;      // +0x00
    uint32_t ReserveAmmo;   // +0x04
};

template <class E>
class BSTValueEventSource {
public:
    void BroadcastEvent();
    bool SetValueIfDifferent(const PlayerAmmoCounts& arValue);

    uint64_t unk00;
    BSTValueOptional<PlayerAmmoCounts> value;   // +0x08
    BSSpinLock lock;                            // +0x14
};

// src: PC_PDB_2019 0x140a1b500
// Stores the new value and broadcasts it when it differs from the current one; returns whether it changed.
template <>
bool BSTValueEventSource<PlayerAmmoCountEvent>::SetValueIfDifferent(const PlayerAmmoCounts& arValue)
{
    BSAutoLock<BSSpinLock> guard(lock);
    const bool changed = !(value == arValue);
    if (changed & changed) {
        value = arValue;
        BroadcastEvent();
    }
    return changed;
}
}   // namespace ns_BSTValueEventSource_PlayerAmmoCountEvent_SetValueIfDifferent
