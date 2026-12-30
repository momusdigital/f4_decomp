// Functions of game/ai/combat/CombatInventory in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSTArray_inst.h"
#include "Actor.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include <new>
#include "NiRefObject.h"
#include "BSPointerHandle.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <string.h>
#include <stdint.h>
#include "shared/AlwaysMatch.h"
#include "shared/BSTIteratorBase.h"
#include "NiPointer.h"
#include "shared/SmartPtr.h"
#include "shared/BGSObjectInstance.h"
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "shared/BGSObjectInstanceT.h"
#include "TESObjectREFR.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "WEAPON_STATE.h"
#include "types/BGSEquipSlot.h"
#include "types/CombatController.h"
#include "types/TBO_InstanceData.h"
#include "BSExtraData.h"
#include "types/BSLight.h"
#include "shared/RefObj.h"
#include "types/BaseExtraList.h"
#include "types/TESRace.h"
#include "enums/BSContainer.h"

// @f4 0x14103e0a0  game/ai/combat/CombatInventory.cpp:329
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatInventory_ctor {
#define BSTARRAY_SPECIAL_MEMBERS


class CombatController;
class CombatInventoryItem;
struct EquipSlotData;
struct CombatEquippedItem {
  CombatInventoryItem *pItem;
  void *pSlot;
};

extern float AITimer_fTimer;
struct AITimer {
  float fStartTime;
  float fTargetTime;
  AITimer(float afTargetTime)
      : fStartTime(AITimer_fTimer), fTargetTime(afTargetTime) {}
};

struct BSReadWriteLock {
  unsigned uiWriterThread;
  volatile unsigned uiLock;
  BSReadWriteLock() throw();
};

struct CombatEquipment {
  BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator> ItemArray;
  float fEquipmentScore;
  float fEquipmentMaxRange;
  float fEquipmentOptimalRange;
  float fEquipmentMinimumRange;
  unsigned short usUsedSlots;
  CombatEquipment() throw();
};

extern const unsigned char BSTScatterTableKernel_deadbeef_BGSObjectInstance_uint[];
struct CombatInventoryItemDataMap {
  unsigned char pad00[0xc];
  unsigned _capacity;
  unsigned _freeIdx;
  unsigned _freeCount;
  const void *_sentinel;
  void *pad20;
  void *_entries;
  CombatInventoryItemDataMap()
      : _capacity(0), _freeIdx(0), _freeCount(0), _sentinel(BSTScatterTableKernel_deadbeef_BGSObjectInstance_uint),
        _entries(0) {}
};

class CombatInventory {
public:
  CombatController *pCombatController;
  BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>
      InventoryArray[7];
  BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> PrimaryItemArray;
  BSTArray<TESForm *, BSTArrayHeapAllocator> SecondaryItemArray;
  const BSTArray<EquipSlotData, BSTArrayHeapAllocator> *pEquipSlotArray;
  CombatInventoryItemDataMap ItemDataMap;
  BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> DefaultEquipmentArray;
  CombatEquipment DesiredEquipment;
  CombatEquipment CurrentEquipment;
  BSTArray<CombatEquippedItem, BSTArrayHeapAllocator> EquippedItemArray;
  AITimer UpdateTimer;
  float fMaxRange;
  float fOptimalMinRange;
  float fOptimalMaxRange;
  float fActorExtents;
  float fActorCollisionExtents;
  float fEffectiveDistanceMin;
  float fEffectiveDistanceMax;
  float fMaximumOffensiveRange;
  float fMaximumOptimalOffensiveRange;
  float fMinimumRange;
  float fOptimalRangeMult;
  float fDetectionRange;
  unsigned uiItemRestrictions;
  unsigned short usAvailableEquipSlots;
  unsigned short usDefaultEquipmentSlots;
  short Flags;
  BSReadWriteLock Lock;
  CombatInventory(CombatController *apCombatController);
};

// src: PC_PDB_2019 0x14103e0a0
CombatInventory::CombatInventory(CombatController *apCombatController)
    : pCombatController(apCombatController), pEquipSlotArray(0),
      UpdateTimer(1.0f), fMaxRange(0.0f), fOptimalMinRange(0.0f),
      fOptimalMaxRange(0.0f), fActorExtents(0.0f),
      fEffectiveDistanceMin(0.0f), fEffectiveDistanceMax(0.0f),
      fMaximumOffensiveRange(0.0f), fMaximumOptimalOffensiveRange(0.0f),
      fMinimumRange(0.0f), fOptimalRangeMult(0.0f), uiItemRestrictions(0),
      usAvailableEquipSlots(0), usDefaultEquipmentSlots(0), Flags(0),
      Lock(BSReadWriteLock()) {}
}   // namespace ns_CombatInventory_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14103e680  game/ai/combat/CombatInventory.cpp:495
namespace ns_CombatInventory_Update {
extern float AITimer_fTimer;


struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* l) throw() : lock(l) { lock->LockForWrite(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct AITimer
{
    float fLastUpdate;      // 0x1a8
    float fInterval;        // 0x1ac
};

class CombatInventory
{
public:
    void Update();

protected:
    void UpdateInventory();
    void UpdateItemScores();
    void DetermineEquipment();
    void VerifyEquippedItems();

    char pad000[0x1a8];
    AITimer UpdateTimer;            // 0x1a8
    char pad1b0[0x1e8 - 0x1b0];
    short Flags;                    // 0x1e8
    char pad1ea[2];
    BSReadWriteLock Lock;           // 0x1ec
};

// src: PC_PDB_2019 0x14103e680
void CombatInventory::Update()
{
    BSAutoWriteLock guard(&Lock);
    if (Flags & 1)
    {
        UpdateInventory();
        Flags &= ~1;
        UpdateTimer.fInterval = -1.0f;
    }
    if (AITimer_fTimer - UpdateTimer.fLastUpdate >= UpdateTimer.fInterval)
    {
        UpdateItemScores();
        VerifyEquippedItems();
        DetermineEquipment();
        UpdateTimer.fLastUpdate = AITimer_fTimer;
        UpdateTimer.fInterval = 1.0f;
    }
}
}   // namespace ns_CombatInventory_Update

// @f4 0x14103e860  game/ai/combat/CombatInventory.cpp:1672
namespace ns_CombatInventory_CanEquip {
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
  unsigned : 11;
  unsigned reanimating : 1;  // 134
  unsigned weaponState : 3;
  bool CanEquip() const throw();
  int GetWeaponState() const throw() { return weaponState; }
  bool GetWeaponMagicDrawn() const throw() { return GetWeaponState() >= 3; }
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

class CombatController;
class CombatInventoryItem {
public:
  virtual ~CombatInventoryItem();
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
  virtual bool CheckShouldEquip(CombatController *apCombatController) const;
  bool CheckShouldEquipNoThrow(CombatController *apCombatController) const throw() {
    return CheckShouldEquip(apCombatController);
  }
  float GetMinEquipTime() const throw();
  char pad08[0x24 - 0x8];
  int iFlags;               // 24
  char pad28[0x8];
  unsigned short usEquipSlots;   // 30
  unsigned GetType() const throw() { return (iFlags >> 4) & 0xf; }
};

class CombatController {
public:
  char state[0x68];
  unsigned hAttacker, hTarget;     // 68
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;   // 178
  ActorSource Attacker() const throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
};

struct CombatEquippedItem {
  CombatInventoryItem *pItem;
  float fEquipTime;
};

template <class T> struct EquippedArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned i) { return data[i]; }
};

class CombatInventory {
public:
  CombatController *pCombatController;
  char pad08[0x190 - 0x8];
  EquippedArray<CombatEquippedItem> EquippedItemArray;   // 190
  char pad1a8[0x1e0 - 0x1a8];
  unsigned uiItemRestrictions;   // 1e0
  bool CanEquip(unsigned auiSlot, CombatInventoryItem *apItem);

protected:
  bool CheckMinimumRange(const CombatInventoryItem *apItem) const throw();
};

// src: PC_PDB_2019 0x14103e860
bool CombatInventory::CanEquip(unsigned auiSlot, CombatInventoryItem *apItem) {
  ActorRef spattacker(pCombatController->Attacker());
  bool bcanEquip = spattacker.actor->CanEquip();
  if (bcanEquip) {
    unsigned short usSlots = apItem ? apItem->usEquipSlots : 1 << auiSlot;

    for (unsigned i = 0; i < EquippedItemArray.size; ++i) {
      CombatEquippedItem *pequippedItems = static_cast<CombatEquippedItem *>(EquippedItemArray.data);

      if (pequippedItems[i].pItem == apItem)
        break;
      if (pequippedItems[i].pItem->usEquipSlots & usSlots) {
        if (spattacker.actor->GetWeaponMagicDrawn()) {
          if (AITimer_fTimer - pequippedItems[i].fEquipTime < pequippedItems[i].pItem->GetMinEquipTime() ||
              pequippedItems[i].pItem->CheckShouldEquipNoThrow(pCombatController)) {
            if ((uiItemRestrictions & (1 << pequippedItems[i].pItem->GetType())) <= 0 &&
                CheckMinimumRange(pequippedItems[i].pItem)) {
              bcanEquip = false;
              break;
            }
          }
        }
      }
    }
  }
  return bcanEquip;
}
}   // namespace ns_CombatInventory_CanEquip

// @f4 0x14103ec10  game/ai/combat/CombatInventory.cpp:466
namespace ns_CombatInventory_IsItemValid {

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long iRefCount;   // 0x8
};

class BGSObjectInstance {
public:
    BGSObjectInstance(const BGSObjectInstance& arOther);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = spInstanceData;
        if (pData && !_InterlockedDecrement(&pData->iRefCount))
            delete pData;
    }
    bool operator==(const BGSObjectInstance& arOther) const
    {
        return pObject == arOther.pObject && spInstanceData == arOther.spInstanceData;
    }

    TESForm* pObject;                    // 0x0
    TBO_InstanceData* spInstanceData;    // 0x8
};

class CombatInventoryItemSlot {
public:
    struct Slots {
        unsigned short usSlots;     // 0x0
        unsigned short usUnk02;     // 0x2
    };

    unsigned int GetSlotCount() const;
    bool CanEquip(unsigned short ausAvailableSlots) const
    {
        return kSlots.usUnk02 ? (kSlots.usUnk02 & ausAvailableSlots) == kSlots.usUnk02
                              : ((kSlots.usSlots & ausAvailableSlots) || GetSlotCount() == 1);
    }

    const BGSEquipSlot* pSlot;   // 0x0
    Slots kSlots;                // 0x8
};

class CombatInventoryItem {
public:
    void* pVtable;                   // 0x0
    unsigned int uiRefCount;         // 0x8
    unsigned int uiPad0C;            // 0xc
    BGSObjectInstance Item;          // 0x10
    float fScore;                    // 0x20
    unsigned int uiFlags;            // 0x24
    CombatInventoryItemSlot Slot;    // 0x28

    BGSObjectInstance GetItem() const { return Item; }
};

// BSTArray<T, Allocator>::operator[]
template <class T, class Allocator>
inline const T& ArrayAt(const BSTArray<T, Allocator>& arArray, uint32_t auiIndex)
{
    const T* pData = static_cast<const T*>(arArray.data);
    return pData[auiIndex];
}

template <class T, class Allocator>
inline uint32_t Find(const BSTArray<T, Allocator>& arArray, const T& arItem, uint32_t auiStart)
{
    uint32_t uiIndex = 0xFFFFFFFF;
    const uint32_t uiSize = arArray.size;
    for (uint32_t i = auiStart; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (arItem == ArrayAt(arArray, i))
            uiIndex = i;
    }
    return uiIndex;
}

class CombatInventory {
public:
    bool IsItemValid(const CombatInventoryItem* apItem) const;

    CombatController* pCombatController;                                                    // 0x0
    BSTArray<void*, BSTArrayHeapAllocator> InventoryArray[7];                   // 0x8
    BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> PrimaryItemArray;        // 0xb0
    BSTArray<TESForm*, BSTArrayHeapAllocator> SecondaryItemArray;               // 0xc8
    const void* pEquipSlotArray;                                                // 0xe0
    uint64_t ItemDataMap[6];                                                    // 0xe8 (CombatInventoryItemDataMap, 0x30)
    BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> DefaultEquipmentArray;   // 0x118
    uint64_t DesiredEquipment[6];                                               // 0x130 (CombatEquipment, 0x30)
    uint64_t CurrentEquipment[6];                                               // 0x160 (CombatEquipment, 0x30)
    BSTArray<void*, BSTArrayHeapAllocator> EquippedItemArray;                   // 0x190
    uint64_t UpdateTimer;                                                       // 0x1a8 (AITimer)
    float fMaxRange;                                                            // 0x1b0
    float fOptimalMinRange;                                                     // 0x1b4
    float fOptimalMaxRange;                                                     // 0x1b8
    float fActorExtents;                                                        // 0x1bc
    float fActorCollisionExtents;                                               // 0x1c0
    float fEffectiveDistanceMin;                                                // 0x1c4
    float fEffectiveDistanceMax;                                                // 0x1c8
    float fMaximumOffensiveRange;                                               // 0x1cc
    float fMaximumOptimalOffensiveRange;                                        // 0x1d0
    float fMinimumRange;                                                        // 0x1d4
    float fOptimalRangeMult;                                                    // 0x1d8
    float fDetectionRange;                                                      // 0x1dc
    unsigned int uiItemRestrictions;                                            // 0x1e0
    unsigned short usAvailableEquipSlots;                                       // 0x1e4
    unsigned short usDefaultEquipmentSlots;                                     // 0x1e6
};

// src: PC_PDB_2019 0x14103ec10
bool CombatInventory::IsItemValid(const CombatInventoryItem* apItem) const
{
    return !(apItem->fScore <= 0.0f) && apItem->Slot.CanEquip(usAvailableEquipSlots)
        && (!(apItem->Slot.kSlots.usSlots & usDefaultEquipmentSlots)
            || Find(DefaultEquipmentArray, apItem->GetItem(), 0) != 0xFFFFFFFF);
}
}   // namespace ns_CombatInventory_IsItemValid

// @f4 0x14103efd0  game/ai/combat/CombatInventory.cpp:1524
namespace ns_CombatInventory_CalculateMaximumDPS {

void BSReadWriteLock_LockForWrite(BSReadWriteLock* apLock);   // LockForWrite
void BSReadWriteLock_LockForRead(BSReadWriteLock* apLock);   // LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* apLock);   // UnlockRead
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* apLock);   // UnlockWrite

class BSAutoWriteLock
{
public:
    BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { BSReadWriteLock_LockForWrite(pLock); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            BSReadWriteLock_UnlockWrite(pLock);
    }

    BSReadWriteLock* pLock;
};

class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { BSReadWriteLock_LockForRead(pLock); }
    ~BSAutoReadLock()
    {
        if (pLock)
            BSReadWriteLock_UnlockRead(pLock);
    }

    BSReadWriteLock* pLock;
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
        if (m_pObject != apObject) {
            if (apObject)
                apObject->IncRefCount();
            T* pPrevious = m_pObject;
            m_pObject = apObject;
            if (pPrevious)
                pPrevious->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

// The table of live handles.
struct HandleEntry
{
    unsigned int uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x140023870
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                                                 NiPointer<T>& arSmartPointer)
{
    unsigned int uiBits = arHandle.iBits;
    if (uiBits) {
        unsigned int uiIndex = uiBits & 0x1fffff;
        unsigned int uiAge = uiBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arSmartPointer = static_cast<T*>(rEntry.pObject);
        unsigned int uiEntryBits = rEntry.uiBits;
        if (!(uiEntryBits & 0x4000000) || (uiEntryBits & 0x3e00000) != uiAge
            || arSmartPointer.m_pObject->m_uiRefCount >> 11 != uiIndex)
            arSmartPointer = 0;
    } else {
        arSmartPointer = 0;
    }
    return arSmartPointer != 0;
}

extern ActorHandle BSUntypedPointerHandle_21_5_hNull;   // the empty handle

class TBO_InstanceData
{
public:
    virtual void DeleteThis(unsigned int auiFlags);   // slot 0: the deleting destructor

    long iRefCount;   // 0x8

    void DecRef()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
            DeleteThis(1);
    }
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(const BGSObjectInstance& arOther);
    ~BGSObjectInstance()
    {
        if (pInstanceData)
            pInstanceData->DecRef();
    }

    TESForm* pObject;                  // 0x0
    TBO_InstanceData* pInstanceData;   // 0x8
};

class CombatController
{
public:
    unsigned char unk000[0x68];
    ActorHandle hAttacker;      // 0x68
    unsigned char unk06c[0x10c];
    Actor* pCachedAttacker;     // 0x178
};

struct CachedActor
{
    CachedActor(Actor* apActor, ActorHandle ahActor) : pActor(apActor), hActor(apActor ? BSUntypedPointerHandle_21_5_hNull : ahActor) {}

    Actor* pActor;
    ActorHandle hActor;
};

struct ActorPointer
{
    Actor* operator->() const { return pActor; }
    operator Actor*() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

inline ActorPointer GetAttacker(const CombatController* apController)
{
    CachedActor kAttacker(apController->pCachedAttacker, apController->hAttacker);
    ActorPointer kResult;
    if (kAttacker.hActor.iBits) {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(kAttacker.hActor, kResult.spActor);
        kResult.pActor = kResult.spActor;
    } else {
        kResult.pActor = kAttacker.pActor;
    }
    return kResult;
}

class CombatInventoryItem
{
public:
    enum CATEGORY
    {
    };

    unsigned char unk00[0x10];
    BGSObjectInstance kInstance;   // 0x10
    unsigned char unk20[0x4];
    unsigned int uiFlags;          // 0x24: the low 4 bits of the second byte are the item type
    unsigned char unk28[0x10];
    TESForm* pAmmo;                // 0x38: for ranged items

    BGSObjectInstance GetObjectInstance() const { return kInstance; }
    TESForm* GetAmmo() const { if ((uiFlags & 0xf0) == 0x20) return pAmmo; return 0; }
};

class CombatUtilities
{
public:
    static float CalculateItemDPS(Actor* apActor, const BGSObjectInstance& arObjInstance, TESForm* apAmmo, Actor* apTarget);
};

class CombatInventory
{
public:
    float CalculateMaximumDPS(Actor* apTarget) const;
    CombatInventoryItem* FindCurrentMaximumScoreItem(CombatInventoryItem::CATEGORY aeCategory) const;

    CombatController* pCombatController;   // 0x0
    unsigned char unk008[0x1e4];
    mutable BSReadWriteLock Lock;          // 0x1ec
};

// src: PC_PDB_2019 0x14103efd0
float CombatInventory::CalculateMaximumDPS(Actor* apTarget) const
{
    BSAutoReadLock lock(Lock);
    CombatInventoryItem* pItem = FindCurrentMaximumScoreItem(CombatInventoryItem::CATEGORY(0));
    return pItem ? CombatUtilities::CalculateItemDPS(GetAttacker(pCombatController), pItem->GetObjectInstance(), pItem->GetAmmo(), apTarget) : 0.0f;
}
}   // namespace ns_CombatInventory_CalculateMaximumDPS

// @f4 0x14103f210  game/ai/combat/CombatInventory.cpp:1556
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatInventory_FindCurrentMaximumRangeItem {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

extern float fCombatInventoryResourceCurrentRequiredMult_uValue_str; // the required-amount multiplier of the resource manager
extern float fCombatInventoryResourceRegenTime_uValue_str; // the regeneration time of the resource manager

class ActorValueInfo;
class CombatController;
class CombatInventory;


// ours: a placeholder for the form header, its size and virtual table only, so the handle-reference base sits at the game's offset in the actor stand-in
class TESFormBase {
public:
    virtual ~TESFormBase();
    uint8_t unknown008[0x18];
};


// src: PDB 1.10.155 (class template NiPointer: the member, the constructor, the destructor, the assignment of a pointer and the conversion)
template <class T>
class NiPointer {
public:
    T* pObject;

    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject) {
            pObject->DecRefCount();
        }
    }
    NiPointer& operator=(T* apObject)
    {
        if (pObject != apObject) {
            T* pOld = pObject;
            if (apObject) {
                apObject->IncRefCount();
            }
            pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
    operator T*() const { return pObject; }
};

// src: PDB 1.10.155 (the handle bits and the null handle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}

    static const BSUntypedPointerHandle hNull;

    uint32_t iBits;
};

// src: PDB 1.10.155 (class template BSPointerHandle: the wrapped handle member; the PDB class derives from the untyped handle)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle kHandle;
};

typedef BSPointerHandle<Actor> ActorHandle;

// ours: one entry of the pointer-handle table, the bits and the object pointer
struct HandleTableEntry {
    uint32_t iBits;
    BSHandleRefObject* pObject;
};

extern HandleTableEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[]; // the pointer-handle table

// src: PDB 1.10.155 (class template BSPointerHandleManagerInterface: the static GetSmartPointer, its body is the text's own)
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        const uint32_t iBits = aHandle.kHandle.iBits;
        if (iBits) {
            const uint32_t uiIndex = iBits & 0x1FFFFF;
            const uint32_t uiAge = iBits & 0x3E00000;
            HandleTableEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            spSmartPointerOut = rEntry.pObject ? static_cast<T*>(rEntry.pObject) : 0;
            if (!(rEntry.iBits & 0x4000000) || (rEntry.iBits & 0x3E00000) != uiAge
                || (static_cast<uint32_t>(spSmartPointerOut.pObject->m_uiRefCount) >> 11) != uiIndex) {
                spSmartPointerOut = 0;
            }
        } else {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// ours (the PDB has CombatHandlePtrProxy for this pairing): a cached actor pointer paired with the handle that is only needed when the cache is empty.
class CombatCachedActor {
public:
    CombatCachedActor(Actor* apCached, const ActorHandle& arHandle)
        : pCached(apCached)
        , hHandle(apCached ? reinterpret_cast<const ActorHandle&>(BSUntypedPointerHandle<21, 5>::hNull) : arHandle)
    {
    }

    Actor* pCached;
    ActorHandle hHandle;
};

// src: PDB 1.10.155 (class template CombatHandlePtr: the smart pointer and the raw pointer members and the conversion; the constructor from the cached pair is the text's own)
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(const CombatCachedActor& arCached)
    {
        if (arCached.hHandle.kHandle.iBits != 0) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arCached.hHandle, spActor);
            pActor = spActor.pObject;
        } else {
            pActor = arCached.pCached;
        }
    }

    operator T*() const { return pActor; }

    NiPointer<T> spActor;
    T* pActor;
};

// src: PDB 1.10.155 (class CombatController: the attacker handle, the cached attacker and the handle accessor; flat otherwise)
class CombatController {
public:
    ActorHandle QAttackerHandle() const { return hAttacker; }

    uint8_t unknown000[0x68];
    ActorHandle hAttacker;
    uint32_t hTarget_iBits;
    uint8_t unknown070[0x108];
    NiPointer<Actor> spCachedAttacker;
};

// src: PDB 1.10.155 (the small-buffer allocator core and its union over the extension; members and accessors)
// The small-buffer allocator: a core (size, local-buffer flag, the heap pointer or the first local bytes) overlaid with
// the rest of the local buffer.
class BSTSmallArrayHeapAllocatorCore {
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }
    uint32_t QAllocSize() const { return uiAllocSize; }
    void Deallocate();
    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    const void* QBuffer() const
    {
        return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal;
    }

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (class template BSTSmallArrayHeapAllocator: the union over the core and the extension, the constructor and the accessors)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    uint32_t QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }

    union {
        BSTSmallArrayHeapAllocatorCore Core;
        unsigned char BufferSpaceExtension[N + 8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (the array members used here: accessors, insertion, item construction, clear)
template <class T, class TArrayAllocator = BSTArrayHeapAllocator>
class BSTArray : public TArrayAllocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    T& operator[](uint32_t aiIndex) { return static_cast<T*>(TArrayAllocator::QBuffer())[aiIndex]; }
    const T& operator[](uint32_t aiIndex) const { return static_cast<const T*>(TArrayAllocator::QBuffer())[aiIndex]; }
    uint32_t GetSize() const { return size; }

    void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        T* pItems = static_cast<T*>(TArrayAllocator::QBuffer()) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i) {
            pItems[i].~T();
        }
    }

    void Clear(bool abFreeMemory)
    {
        if (TArrayAllocator::QBuffer()) {
            DestructItems(0, size);
            if (abFreeMemory) {
                TArrayAllocator::Deallocate();
            }
            size = 0;
        }
    }

    template <class TConstructArg>
    void ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, TConstructArg aArg)
    {
        T* pItem = static_cast<T*>(TArrayAllocator::QBuffer()) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i) {
            new (pItem) T(aArg);
            ++pItem;
        }
    }

    bool InsertUninitialized(uint32_t aiIndex)
    {
        return BSTArrayBase::InsertUninitialized(BSTArrayAllocatorFunctor<TArrayAllocator>(this), TArrayAllocator::QBuffer(),
            TArrayAllocator::QAllocSize(), aiIndex, sizeof(T));
    }

    bool Insert(uint32_t aiIndex, const T& aValue)
    {
        const bool bInserted = InsertUninitialized(aiIndex);
        if (bInserted) {
            ConstructItems<const T&>(aiIndex, 1, aValue);
        }
        return bInserted;
    }
};

// An array whose first N items live inside the object.
template <class T, uint32_t N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {
};

// src: PDB 1.10.155 (the pair type: members and constructors)
template <class TFirst, class TSecond>
struct BSTTuple {
    BSTTuple() {}
    BSTTuple(const TFirst& arFirst, const TSecond& arSecond) : First(arFirst), Second(arSecond) {}
    BSTTuple(const BSTTuple& arOtherPair) : First(arOtherPair.First), Second(arOtherPair.Second) {}

    TFirst First;
    TSecond Second;
};

namespace TupleUtils {
// Orders pairs by their first member: 1 when the left one is greater, -1 when it is smaller, else 0.
// src: PDB 1.10.155 (the first-member comparison functor)
template <class TFirst, class TSecond>
struct FirstObjectSortingFunctor {
    int operator()(const BSTTuple<TFirst, TSecond>& arP0, const BSTTuple<TFirst, TSecond>& arP1) const
    {
        int iResult = 0;
        if (arP0.First > arP1.First) {
            iResult = 1;
        } else if (arP1.First > arP0.First) {
            iResult = -1;
        }
        return iResult;
    }
};
}

// src: PDB 1.10.155 (the sorted-array search and insertion templates)
// Binary search of a sorted array: the index of an equal item (arbFoundExact set), else where the value goes.
template <class T, class TOrderFunctor, class TArrayAllocator, class TSearchValue>
inline uint32_t FindFirstGreaterEqualSorted(const BSTArray<T, TArrayAllocator>& arArray, const TSearchValue& arValue,
    const TOrderFunctor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    uint32_t uiIndex = 0xFFFFFFFFu;
    if (arArray.GetSize() == 0) {
        uiIndex = 0;
    } else {
        int32_t iHigh = static_cast<int32_t>(arArray.GetSize()) - 1;
        int32_t iLow = 0;
        while (iLow <= iHigh && uiIndex == 0xFFFFFFFFu) {
            const int32_t iMid = iLow + ((iHigh - iLow) >> 1);
            const int iCompare = arFunctor(arValue, arArray[static_cast<uint32_t>(iMid)]);
            if (iCompare > 0) {
                iLow = iMid + 1;
            } else if (iCompare < 0) {
                iHigh = iMid - 1;
            } else {
                uiIndex = static_cast<uint32_t>(iMid);
                arbFoundExact = true;
            }
        }
        if (uiIndex == 0xFFFFFFFFu) {
            uiIndex = static_cast<uint32_t>(iLow);
        }
    }
    return uiIndex;
}

// src: PDB 1.10.155 (the three-argument search)
template <class T, class TOrderFunctor, class TArrayAllocator, class TSearchValue>
inline uint32_t FindFirstGreaterEqualSorted(const BSTArray<T, TArrayAllocator>& arArray, const TSearchValue& arValue,
    const TOrderFunctor& arFunctor)
{
    bool bFoundExact;
    return FindFirstGreaterEqualSorted(arArray, arValue, arFunctor, bFoundExact);
}

// Inserts a value into a sorted array; returns its index.
// src: PDB 1.10.155 (the sorted insertion)
template <class T, class TOrderFunctor, class TArrayAllocator>
inline uint32_t SortedInsert(BSTArray<T, TArrayAllocator>& arArray, const T& arValue, const TOrderFunctor& arFunctor)
{
    const uint32_t uiIndex = FindFirstGreaterEqualSorted(arArray, arValue, arFunctor);
    if (uiIndex != 0xFFFFFFFFu) {
        arArray.Insert(uiIndex, arValue);
    }
    return uiIndex;
}

// ours: a flat view of the game's heap array (data, capacity, size) for the inventory arrays; the PDB type is BSTArray of NiPointer<CombatInventoryItem>
template <class T>
class BSTHeapArray {
public:
    T* data;
    uint32_t capacity;
    uint32_t unknown00c;
    uint32_t size;
    uint32_t unknown014;
};

// ours: the resource request an item returns, the actor value and the amount
struct CombatItemResource {
    CombatItemResource() : pActorValue(0), fAmount(0.0f) {}

    float GetAmount() const { return fAmount; }

    const ActorValueInfo* pActorValue;
    float fAmount;
};

class CombatInventoryResourceManager;

// src: PDB 1.10.155 (class CombatInventoryItem: the virtual functions by slot, the category enumeration; unnamed slots are named by their offset)
class CombatInventoryItem {
public:
    enum CATEGORY {};

    virtual void unknown000();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void GetMinRange();
    virtual float GetMaxRange() const; // src: PDB 1.10.155 (CombatInventoryItem virtual)
    virtual void GetOptimalRange();
    virtual void GetEquipRange();
    virtual void CalculateScore();
    virtual void Clone();
    virtual void CheckBusy();
    virtual bool CheckShouldEquip(CombatController* apController) const;
    virtual bool GetResource(CombatController* apController, CombatItemResource& arResource) const;

};

// src: PDB 1.10.155 (class CombatInventory: the combat controller pointer, the inventory arrays, the item validity test and the target function; flat otherwise)
class CombatInventory {
public:
    bool IsItemValid(const CombatInventoryItem* apItem) const;
    CombatController* GetCombatController() const { return pCombatController; }
    CombatInventoryItem* FindCurrentMaximumRangeItem(CombatInventoryItem::CATEGORY aeCategory) const;

    CombatController* pCombatController;
    BSTHeapArray<CombatInventoryItem*> InventoryArray[7];
};

// src: PDB 1.10.155 (class CombatInventoryResourceManager: the array, the owner, the inventory and the two multipliers, the constructor and CheckResource)
class CombatInventoryResourceManager {
public:
    struct ActorValueEntry {
        const ActorValueInfo* pActorValue;
        uint32_t unknown008;
        float fAvailable;
        float fMaximum;
    };

    CombatInventoryResourceManager(Actor* apOwner, const CombatInventory* apInventory, float afRequiredMult,
        float afRegenTime)
        : pOwner(apOwner)
        , pInventory(apInventory)
        , fRequiredMult(afRequiredMult)
        , fRegenTime(afRegenTime)
    {
    }

    ActorValueEntry& GetActorValueEntry(CombatInventoryItem* apItem, const ActorValueInfo* apActorValue);


    bool CheckResource(CombatInventoryItem* apItem)
    {
        CombatItemResource resource;
        if (apItem->GetResource(pInventory->GetCombatController(), resource)) {
            ActorValueEntry& rEntry = GetActorValueEntry(apItem, resource.pActorValue);
            const float fAmount = resource.GetAmount();
            if (fAmount * fRequiredMult >= rEntry.fAvailable && fAmount >= fRegenTime * rEntry.fMaximum) {
                return false;
            }
            rEntry.fAvailable -= fAmount;
        }
        return true;
    }

    BSTArray<ActorValueEntry, BSScrapArrayAllocator> ActorValueArray;
    Actor* pOwner;
    const CombatInventory* pInventory;
    float fRequiredMult;
    float fRegenTime;
};

// src: PC_PDB_2019 0x14103f210
CombatInventoryItem* CombatInventory::FindCurrentMaximumRangeItem(CombatInventoryItem::CATEGORY aeCategory) const
{
    CombatInventoryItem* pResult = 0;
    if (InventoryArray[aeCategory].size != 0) {
        BSTSmallArray<BSTTuple<float, CombatInventoryItem*>, 128> sortedItemArray;
        for (uint32_t uiIndex = 0; uiIndex < InventoryArray[aeCategory].size; ++uiIndex) {
            CombatInventoryItem* pItem = InventoryArray[aeCategory].data[uiIndex];
            if (IsItemValid(pItem)) {
                float fRange = pItem->GetMaxRange();
                if (fRange > 0.0f) {
                    SortedInsert(sortedItemArray, BSTTuple<float, CombatInventoryItem*>(fRange, pItem),
                        TupleUtils::FirstObjectSortingFunctor<float, CombatInventoryItem*>());
                }
            }
        }

        CombatHandlePtr<Actor> spattacker(
            CombatCachedActor(pCombatController->spCachedAttacker, pCombatController->QAttackerHandle()));
        CombatInventoryResourceManager resourceManager(spattacker, this, fCombatInventoryResourceCurrentRequiredMult_uValue_str, fCombatInventoryResourceRegenTime_uValue_str);
        for (int32_t iIndex = static_cast<int32_t>(sortedItemArray.GetSize()) - 1; iIndex >= 0; --iIndex) {
            CombatInventoryItem* pItem = sortedItemArray[iIndex].Second;
            if (pItem->CheckShouldEquip(pCombatController)) {
                if (resourceManager.CheckResource(pItem)) {
                    pResult = pItem;
                    break;
                }
            }
        }
    }
    return pResult;
}
}   // namespace ns_CombatInventory_FindCurrentMaximumRangeItem
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14103f760  game/ai/combat/CombatInventory.cpp:1626
namespace ns_CombatInventory_CalculateItemScore {
class MagicItem;
class TESAmmo;
class TESObjectLIGH;
class TESObjectARMO;

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};

class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *aForm, TBO_InstanceData *aData);
  ~BGSObjectInstance() {
    TBO_InstanceData *p = spInstanceData;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
};


class TESObjectWEAP : public TESForm {
public:
  char pad[0xd0 - sizeof(TESForm)];
  MagicItem *pEnchanting;
  char pad2[0x2cf - 0xd8];
  char eType;
};

class CombatInventoryItem {
public:
  enum TYPE { TYPE_MAX };
};
class CombatInventoryItemMelee {
public:
  static float CalculateScore(CombatController *, const BGSObjectInstanceT<TESObjectWEAP> &);
};
class CombatInventoryItemRanged {
public:
  static float CalculateScore(CombatController *, const BGSObjectInstanceT<TESObjectWEAP> &, TESAmmo *);
};
class CombatInventoryItemShield {
public:
  static float CalculateScore(CombatController *, const BGSObjectInstanceT<TESObjectARMO> &);
};
class CombatInventoryItemTorch {
public:
  static float CalculateScore(CombatController *, TESObjectLIGH *);
};
class CombatInventoryItemMagic {
public:
  static float CalculateScore(CombatController *, MagicItem *, CombatInventoryItem::TYPE);
};

class CombatInventory {
public:
  CombatController *pCombatController;
  float CalculateItemScore(const BGSObjectInstance &arItem, TESForm *apSecondaryItem) const;
};

// src: PC_PDB_2019 0x14103f760
float CombatInventory::CalculateItemScore(const BGSObjectInstance &arItem, TESForm *apSecondaryItem) const {
  float fScore = 0.0f;
  TESForm *pObject = arItem.pObject;
  switch (pObject->cFormType) {
  case 0x2b: {
    const BGSObjectInstanceT<TESObjectWEAP> &weapon = reinterpret_cast<const BGSObjectInstanceT<TESObjectWEAP> &>(arItem);
    TESObjectWEAP *pWeapon = static_cast<TESObjectWEAP *>(pObject);
    int eType = pWeapon->eType;
    switch (eType) {
    case 7:
    case 9:
    case 10:
      fScore = CombatInventoryItemRanged::CalculateScore(pCombatController, weapon, reinterpret_cast<TESAmmo *>(apSecondaryItem));
      break;
    case 8:
      fScore = CombatInventoryItemMagic::CalculateScore(pCombatController, pWeapon->pEnchanting, static_cast<CombatInventoryItem::TYPE>(6));
      break;
    default:
      fScore = CombatInventoryItemMelee::CalculateScore(pCombatController, weapon);
      break;
    }
    break;
  }
  case 0x1d: {
    BGSObjectInstance instance(pObject, 0);
    fScore = CombatInventoryItemShield::CalculateScore(pCombatController, reinterpret_cast<const BGSObjectInstanceT<TESObjectARMO> &>(instance));
    break;
  }
  case 0x22:
    fScore = CombatInventoryItemTorch::CalculateScore(pCombatController, reinterpret_cast<TESObjectLIGH *>(pObject));
    break;
  case 0x19:
    fScore = CombatInventoryItemMagic::CalculateScore(pCombatController, reinterpret_cast<MagicItem *>(pObject), static_cast<CombatInventoryItem::TYPE>(4));
    break;
  case 0x30:
    fScore = CombatInventoryItemMagic::CalculateScore(pCombatController, reinterpret_cast<MagicItem *>(pObject), static_cast<CombatInventoryItem::TYPE>(7));
    break;
  case 0x1a:
    fScore = CombatInventoryItemMagic::CalculateScore(pCombatController, reinterpret_cast<MagicItem *>(pObject), static_cast<CombatInventoryItem::TYPE>(8));
    break;
  }
  return fScore;
}
}   // namespace ns_CombatInventory_CalculateItemScore

// @f4 0x141041540  game/ai/combat/CombatInventory.cpp:626
namespace ns_CombatInventory_AddItem_CombatInventoryItem {
class ActorValueInfo;



class CombatInventoryItemSlot {
public:
    struct Slots {
        Slots() : usSlots(0), usUnk02(0) {}
        unsigned short usSlots;
        unsigned short usUnk02;
    };

    CombatInventoryItemSlot() : pSlot(0) {}
    CombatInventoryItemSlot(const BGSEquipSlot* apSlot, const Slots& aSlots) : pSlot(apSlot), kSlots(aSlots) {}
    bool IsValid() const { return kSlots.usSlots != 0; }

    const BGSEquipSlot* pSlot;   // 0x0
    Slots kSlots;                // 0x8
};


class CombatFormObject : public NiRefObject {
public:
    virtual void GetObjectType() = 0;
};

class CombatInventoryItem : public CombatFormObject {
public:
    virtual void SaveGame(void*) const;
    virtual void LoadGame();
    virtual void GetMinRange();
    virtual void GetMaxRange();
    virtual void GetOptimalRange();
    virtual void GetEquipRange();
    virtual void CalculateScore() = 0;
    virtual CombatInventoryItem* Clone() const = 0;   // slot 10 (+0x50)

    void Initialize(const CombatInventoryItemSlot& arSlot);

    BGSObjectInstance Item;          // 0x10
    float fScore;                    // 0x20
    unsigned int uiFlags;            // 0x24
    CombatInventoryItemSlot Slot;    // 0x28
};

struct CombatItemHandle;
int CompareInventoryItems(const NiPointer<CombatInventoryItem>& arLeft, const NiPointer<CombatInventoryItem>& arRight);

class CombatInventory {
public:
    CombatInventoryItemSlot::Slots GetSlots(const BGSEquipSlot* apSlot) const;
protected:
    bool AddItem(CombatInventoryItem* apItem, const BGSEquipSlot* apSlot);
public:

    CombatController* pCombatController;                                          // 0x0
    BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator> InventoryArray[7];   // 0x8
};

// BSTArray<T, Allocator>::operator[]
template <class T, class Allocator>
inline const T& ArrayAt(const BSTArray<T, Allocator>& arArray, uint32_t auiIndex)
{
    const T* pData = static_cast<const T*>(arArray.data);
    return pData[auiIndex];
}

template <class T, class Compare, class Allocator, class Key>
inline uint32_t FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Key& aKey, Compare& aCompare)
{
    uint32_t uiIndex = 0xFFFFFFFF;
    if (!arArray.size)
        uiIndex = 0;
    else
    {
        int iHigh = arArray.size - 1;
        int iLow = 0;
        while (iLow <= iHigh && uiIndex == 0xFFFFFFFF)
        {
            const int iMid = iLow + ((iHigh - iLow) >> 1);
            const int iCompare = aCompare(aKey, ArrayAt(arArray, static_cast<uint32_t>(iMid)));
            if (iCompare > 0)
                iLow = iMid + 1;
            else if (iCompare < 0)
                iHigh = iMid - 1;
            else
            {
                uiIndex = iMid;
            }
        }
        if (uiIndex == 0xFFFFFFFF)
            uiIndex = iLow;
    }
    return uiIndex;
}

// BSTArray<T, Allocator>::Insert
template <class T, class Allocator>
inline bool ArrayInsert(BSTArray<T, Allocator>& arArray, uint32_t auiIndex, const T& arItem)
{
    BSTArrayAllocatorFunctor<Allocator> kFunctor(&arArray);
    const bool bResult = arArray.InsertUninitialized(kFunctor, arArray.data, arArray.capacity, auiIndex, sizeof(T));
    if (bResult)
        new (static_cast<T*>(arArray.data) + auiIndex) T(arItem);
    return bResult;
}

template <class T, class Compare, class Allocator>
inline uint32_t SortedInsert(BSTArray<T, Allocator>& arArray, const T& arItem, Compare& aCompare)
{
    uint32_t uiIndex = FindFirstGreaterEqualSorted(arArray, arItem, aCompare);
    if (uiIndex != 0xFFFFFFFF) {
        ArrayInsert(arArray, uiIndex, arItem);
    }
    return uiIndex;
}

// src: PC_PDB_2019 0x141041540
bool CombatInventory::AddItem(CombatInventoryItem* apItem, const BGSEquipSlot* apSlot)
{
    bool bResult = false;
    if (apItem) {
        NiPointer<CombatInventoryItem> spitem(apItem);
        if (!(apSlot->uiFlags & 1) && apSlot->ParentSlotA.size > 1) {
            const BGSEquipSlot* pFirst = ArrayAt(apSlot->ParentSlotA, 0);
            bResult = AddItem(spitem, pFirst);
            for (uint32_t i = 1; i < apSlot->ParentSlotA.size; ++i) {
                const BGSEquipSlot* pParent = ArrayAt(apSlot->ParentSlotA, i);
                if (AddItem(spitem->Clone(), pParent))
                    bResult = true;
            }
        } else {
            CombatInventoryItemSlot slot;
            const CombatInventoryItemSlot::Slots kSlots = GetSlots(apSlot);
            slot = CombatInventoryItemSlot(apSlot, kSlots);
            if (slot.IsValid()) {
                spitem->Initialize(slot);
                SortedInsert(InventoryArray[spitem->uiFlags & 0xF], spitem, CompareInventoryItems);
                bResult = true;
            }
        }
    }
    return bResult;
}
}   // namespace ns_CombatInventory_AddItem_CombatInventoryItem

// @f4 0x141042230  game/ai/combat/CombatInventory.cpp:883
namespace ns_CombatInventory_AddTorch {
class CombatController;

template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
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

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// BSPointerHandleManager<>::HandleEntry (0x10)
struct HandleEntry {
    unsigned int iBits;            // 0x0
    unsigned int uiPad04;          // 0x4
    BSHandleRefObject* pObject;    // 0x8
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& arHandle, NiPointer<Actor>& arSmartPointer)
{
    const unsigned int uiBits = arHandle.iBits;
    if (uiBits) {
        const unsigned int uiIndex = uiBits & 0x1FFFFF;
        const unsigned int uiAge = uiBits & 0x3E00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arSmartPointer = static_cast<Actor*>(rEntry.pObject);
        if (!(rEntry.iBits & 0x4000000) || (rEntry.iBits & 0x3E00000) != uiAge
            || (arSmartPointer.m_pObject->m_uiRefCount >> 11) != uiIndex)
            arSmartPointer = 0;
    } else {
        arSmartPointer = 0;
    }
    return arSmartPointer != 0;
}

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        return BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(arHandle, arSmartPointer);
    }
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long iRefCount;   // 0x8
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData = 0);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = spInstanceData;
        if (pData && !_InterlockedDecrement(&pData->iRefCount))
            delete pData;
    }

    TESForm* pObject;                    // 0x0
    TBO_InstanceData* spInstanceData;    // 0x8
};

class BGSEquipType {
public:
    static BGSEquipSlot* GetEquipSlotForForm(TESForm* aapTorch, const TBO_InstanceData* apInstanceData);
};

class CombatUtilities {
public:
    static float CalculateItemMaxRange(Actor* apActor, const BGSObjectInstance& arInstance, TESForm* apAmmo);
};

class TESObjectLIGH : public TESForm {
};

class CombatInventoryItem {
public:
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void* pVtable;                   // 0x0
    unsigned int uiRefCount;         // 0x8
    unsigned int uiPad0C;            // 0xc
    void* pItemObject;               // 0x10
    void* pItemInstanceData;         // 0x18
    float fScore;                    // 0x20
    unsigned int uiFlags;            // 0x24
    void* pSlotEquipSlot;            // 0x28
    unsigned int uiSlotSlots;        // 0x30
};

class CombatInventoryItemTorch : public CombatInventoryItem {
public:
    CombatInventoryItemTorch(TESForm* aapTorch, float afScore, float afMaxRange);
    static float CalculateScore(CombatController* apCombatController, TESObjectLIGH* apTorch);

    float fMaxRange;                 // 0x38
};

extern ActorHandle BSUntypedPointerHandle_21_5_hNull;

template <class T>
class CombatHandlePtrProxy {
public:
    CombatHandlePtrProxy(T* apPtr, ActorHandle ahHandle) : pPtr(apPtr)
    {
        hHandle.iBits = (apPtr ? BSUntypedPointerHandle_21_5_hNull : ahHandle).iBits;
    }

    T* pPtr;                // 0x0
    ActorHandle hHandle;    // 0x8
};

template <class T>
class CombatHandleSmartPtr {
public:
    explicit CombatHandleSmartPtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPtr);
            pPtr = spPtr;
        } else {
            pPtr = arProxy.pPtr;
        }
    }
    operator T*() const { return pPtr; }

    NiPointer<T> spPtr;     // 0x0
    T* pPtr;                // 0x8
};

class CombatController {
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(pCachedAttacker, hAttacker); }

    uint64_t uiUnk00;   // 0x0
    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t uiUnk20;   // 0x20
    uint64_t uiUnk28;   // 0x28
    uint64_t uiUnk30;   // 0x30
    uint64_t uiUnk38;   // 0x38
    uint64_t uiUnk40;   // 0x40
    uint64_t uiUnk48;   // 0x48
    uint64_t uiUnk50;   // 0x50
    uint64_t uiUnk58;   // 0x58
    uint64_t uiUnk60;   // 0x60
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;   // 0x68
    unsigned int uiUnk6C;   // 0x6c
    uint64_t uiUnk70;   // 0x70
    uint64_t uiUnk78;   // 0x78
    uint64_t uiUnk80;   // 0x80
    uint64_t uiUnk88;   // 0x88
    uint64_t uiUnk90;   // 0x90
    uint64_t uiUnk98;   // 0x98
    uint64_t uiUnkA0;   // 0xa0
    uint64_t uiUnkA8;   // 0xa8
    uint64_t uiUnkB0;   // 0xb0
    uint64_t uiUnkB8;   // 0xb8
    uint64_t uiUnkC0;   // 0xc0
    uint64_t uiUnkC8;   // 0xc8
    uint64_t uiUnkD0;   // 0xd0
    uint64_t uiUnkD8;   // 0xd8
    uint64_t uiUnkE0;   // 0xe0
    uint64_t uiUnkE8;   // 0xe8
    uint64_t uiUnkF0;   // 0xf0
    uint64_t uiUnkF8;   // 0xf8
    uint64_t uiUnk100;   // 0x100
    uint64_t uiUnk108;   // 0x108
    uint64_t uiUnk110;   // 0x110
    uint64_t uiUnk118;   // 0x118
    uint64_t uiUnk120;   // 0x120
    uint64_t uiUnk128;   // 0x128
    uint64_t uiUnk130;   // 0x130
    uint64_t uiUnk138;   // 0x138
    uint64_t uiUnk140;   // 0x140
    uint64_t uiUnk148;   // 0x148
    uint64_t uiUnk150;   // 0x150
    uint64_t uiUnk158;   // 0x158
    uint64_t uiUnk160;   // 0x160
    uint64_t uiUnk168;   // 0x168
    uint64_t uiUnk170;   // 0x170
    Actor* pCachedAttacker;   // 0x178
};


class CombatInventory {
public:
    bool CheckSlot(const BGSEquipSlot* apSlot) const;
protected:
    bool AddItem(CombatInventoryItem* apItem, const BGSEquipSlot* apSlot);
    bool AddTorch(TESObjectLIGH* apTorch);
public:
    CombatController* pCombatController;   // 0x0
};

// src: PC_PDB_2019 0x141042230
bool CombatInventory::AddTorch(TESObjectLIGH* apTorch)
{
    bool bResult = false;
    const BGSEquipSlot* pSlot = BGSEquipType::GetEquipSlotForForm(apTorch, 0);
    if (CheckSlot(pSlot)) {
        CombatHandleSmartPtr<Actor> spattacker(pCombatController->GetAttacker());
        Actor* pAttacker = spattacker;
        const float fScore = CombatInventoryItemTorch::CalculateScore(pCombatController, apTorch);
        const float fMaxRange = CombatUtilities::CalculateItemMaxRange(pAttacker, apTorch, 0);
        bResult = AddItem(new CombatInventoryItemTorch(apTorch, fScore, fMaxRange), pSlot);
    }
    return bResult;
}
}   // namespace ns_CombatInventory_AddTorch

// @f4 0x141042400  game/ai/combat/CombatInventory.cpp:904
namespace ns_CombatInventory_AddSpell {
// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t uiRefCount;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

// src: RTTI (BaseFormComponent)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFile;

// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESForm : public BaseFormComponent {
public:
    TESFile** pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t iInGameFormFlags;
    uint8_t cFormType;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR {
};

// A spell, enchantment or potion; the virtual functions before GetSpellType are not named here.  src: RTTI (MagicItem)
class MagicItem : public TESForm {
public:
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk005();
    virtual void Unk006();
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
    virtual void Unk032();
    virtual void Unk033();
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
    virtual void Unk04E();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void Unk052();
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
    virtual void Unk05E();
    virtual void Unk05F();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    // src: SpellItem vtable slot 0x338
    virtual int GetSpellType() const;
};

// src: PC_PDB_2019 (SpellItem)
class SpellItem : public MagicItem {
};

class TBO_InstanceData;

// src: PC_PDB_2019 BGSEquipType
class BGSEquipType {
public:
    static BGSEquipSlot* GetEquipSlotForForm(TESForm* apForm, const TBO_InstanceData* apInstanceData);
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

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    // Handles are copied as plain bit patterns.
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aHandle) : iBits(aHandle.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
};

// The handle that names no object.
extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;


// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<Actor,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut);
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
struct BSPointerHandleManagerEntry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManagerEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870 (Actor)
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManagerEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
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

// A cached object pointer, or a handle when no pointer is cached.  src: PC_PDB_2019 CombatHandlePtrProxy<Actor>
template <class T>
struct CombatHandlePtrProxy {
    T* pObject;
    BSPointerHandle<T> hObject;

    CombatHandlePtrProxy(T* apObject, const BSPointerHandle<T>& ahObject)
        : pObject(apObject)
        , hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject) {}
};

// Holds the object of a proxy alive for its lifetime.  src: PC_PDB_2019 CombatHandlePtr<Actor>
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject.m_pObject;
        } else {
            pObject = arProxy.pObject;
        }
    }

    operator T*() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

// src: PC_PDB_2019 CombatController
class CombatController {
public:
    BSPointerHandle<Actor> GetAttackerHandle() const { return hAttacker; }
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(pCachedAttacker, GetAttackerHandle()); }

    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t Map_pTerminator;
    uint64_t unk20;
    uint64_t Map_pTable;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t pCombatGroup;
    uint64_t pCombatState;
    uint64_t pCombatInventory;
    uint64_t pCombatBlackboard;
    uint64_t pBehaviorController;
    BSPointerHandle<Actor> hAttacker;  // +0x68
    uint32_t hTarget_iBits;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pCurrentCombatStyle;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t AimControllerArray_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t pActiveAimController;
    uint64_t pCurrentAimController;
    uint64_t ViewControllerArray_pBuffer;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t pActiveViewController;
    uint64_t CombatAreaArray_pBuffer;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t pActiveCombatArea;
    uint64_t TargetSelectorArray_pBuffer;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t spDefaultTargetSelector_m_pObject;
    uint64_t pActiveTargetSelector;
    uint64_t CombatObjectArray_pBuffer;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t BehaviorTreeMap_pTerminator;
    uint64_t unk160;
    uint64_t BehaviorTreeMap_pTable;
    uint64_t unk170;
    Actor* pCachedAttacker;  // +0x178
};

// Walks the effects of a magic item.  src: RTTI (MagicItemTraversalFunctor)
class MagicItemTraversalFunctor {
public:
    virtual ~MagicItemTraversalFunctor() {}

    uint64_t result;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

// Checks whether an actor is skilled enough to use a magic item.  src: PC_PDB_2019 CombatMagicItemSkillChecker
class CombatMagicItemSkillChecker : public MagicItemTraversalFunctor {
public:
    CombatMagicItemSkillChecker(Actor* apActor, const MagicItem* apMagicItem);
    bool CheckValid();
};

// src: PC_PDB_2019 CombatInventoryItem
class CombatInventoryItem {
public:
    enum TYPE {};
};

// src: PC_PDB_2019 CombatInventoryItemMagic
class CombatInventoryItemMagic : public CombatInventoryItem {
};

// src: PC_PDB_2019 CombatInventory
class CombatInventory {
public:
    bool CheckSlot(const BGSEquipSlot* apSlot) const;

protected:
    bool AddItem(CombatInventoryItem* apItem, const BGSEquipSlot* apSlot);
    CombatInventoryItemMagic* CreateMagicInventoryItem(CombatInventoryItem::TYPE aeType, TESForm* apForm, MagicItem* apMagicItem) const;
    bool AddSpell(SpellItem* apSpell);

public:
    CombatController* pCombatController;  // +0x0
};

// Adds a spell the actor can cast; only spells and type 5 items are taken.
// src: PC_PDB_2019 0x141042400
bool CombatInventory::AddSpell(SpellItem* apSpell)
{
    bool bAdded = false;
    const int eType = apSpell->GetSpellType();
    if (eType == 0 || eType == 5) {
        const BGSEquipSlot* pSlot = BGSEquipType::GetEquipSlotForForm(apSpell, nullptr);
        if (CheckSlot(pSlot)) {
            CombatHandlePtr<Actor> spattacker(pCombatController->GetAttacker());
            CombatMagicItemSkillChecker skillChecker(spattacker, apSpell);
            if (skillChecker.CheckValid()) {
                bAdded = AddItem(CreateMagicInventoryItem(static_cast<CombatInventoryItem::TYPE>(4), apSpell, apSpell), pSlot);
            }
        }
    }
    return bAdded;
}
}   // namespace ns_CombatInventory_AddSpell

// @f4 0x1410425e0  game/ai/combat/CombatInventory.cpp:951
namespace ns_CombatInventory_AddStaff {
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


// src: PC_PDB_2019 (BSTSmartPointer with the intrusive reference count)
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
            delete pOld;
    }

    T* pObject;
};

// src: PC_PDB_2019 (BGSObjectInstance: a form and its instance data)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apForm, TBO_InstanceData* apInstanceData);

    TESForm* pObject;                                  // 0x00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;  // 0x08
};

// src: PC_PDB_2019 (BGSObjectInstanceT<T>)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

class MagicItem;

// src: PC_PDB_2019 (TESObjectWEAP: its enchantment at 0xd0)
class TESObjectWEAP : public TESForm
{
public:
    char cData20[0xb0];
    MagicItem* pEnchantment;   // 0xd0 (name assumed)
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    bool CanUseWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, bool abCheckEquipped) const;
};


// src: PC_PDB_2019 (BGSEquipType)
class BGSEquipType
{
public:
    static BGSEquipSlot* GetEquipSlotForForm(TESForm* apForm, const TBO_InstanceData* apInstanceData);
};

// src: PC_PDB_2019 (CombatInventoryItem)
class CombatInventoryItem
{
public:
    enum TYPE
    {
        TYPE_STAFF = 6,
    };
};

class CombatInventoryItemMagic;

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

// src: PC_PDB_2019 (CombatInventory: pCombatController 0x00)
class CombatInventory
{
public:
    bool CheckSlot(const BGSEquipSlot* apSlot) const;

protected:
    bool AddStaff(TESObjectWEAP* apStaff);
    CombatInventoryItemMagic* CreateMagicInventoryItem(CombatInventoryItem::TYPE aeType, TESForm* apForm, MagicItem* apMagicItem) const;
    bool AddItem(CombatInventoryItem* apItem, const BGSEquipSlot* apSlot);

public:
    CombatController* pCombatController;   // 0x00
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
};

// Adds an enchanted weapon the attacker can use as a staff in a free equip slot.
// src: PC_PDB_2019 0x1410425e0
bool CombatInventory::AddStaff(TESObjectWEAP* apStaff)
{
    bool bAdded = false;
    CombatActorPtr spattacker(pCombatController->GetAttackerRef());
    const bool bUsable = spattacker->CanUseWeapon(BGSObjectInstanceT<TESObjectWEAP>(apStaff, 0), true) && apStaff->pEnchantment;
    if (bUsable)
    {
        BGSEquipSlot* pSlot = BGSEquipType::GetEquipSlotForForm(apStaff, 0);
        if (CheckSlot(pSlot))
            bAdded = AddItem(CreateMagicInventoryItem(CombatInventoryItem::TYPE_STAFF, apStaff, apStaff->pEnchantment), pSlot);
    }
    return bAdded;
}
}   // namespace ns_CombatInventory_AddStaff

// @f4 0x1410427d0  game/ai/combat/CombatInventory.cpp:1032
namespace ns_CombatInventory_CreateMagicInventoryItem {
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();  // name is a guess

    unsigned int uiRefCount;  // +08 (name is a guess)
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



class ActorValueInfo;

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo) const;
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner
{
};

class Actor : public TESObjectREFR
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

// Partial layout: the event map at +0x00 is not modelled.
class CombatEventSource
{
public:
    uint64_t uiUnknown00;  // Map (BSTHashMap), not used here
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    BSSpinLock Lock;                  // +0x30
    unsigned int uiRegisteredEvents;  // +0x38
    unsigned int uiModifiedCount;     // +0x3C
};

class CombatAimController;
class CombatViewController;
class CombatArea;
class CombatTargetSelector;

class CombatController : public CombatEventSource
{
public:
    enum COMBAT_STANCE : int {};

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
    uint64_t uiUnknown88;                          // UpdateTimer (AITimer), not modelled
    float fLowMovementDelta;                       // +0x90
    uint64_t uiUnknown98;                          // AimControllerArray (BSTArray), not modelled
    uint64_t uiUnknownA0;
    uint64_t uiUnknownA8;
    CombatAimController* pActiveAimController;     // +0xB0
    CombatAimController* pCurrentAimController;    // +0xB8
    uint64_t uiUnknownC0;                          // ViewControllerArray (BSTArray), not modelled
    uint64_t uiUnknownC8;
    uint64_t uiUnknownD0;
    CombatViewController* pActiveViewController;   // +0xD8
    uint64_t uiUnknownE0;                          // CombatAreaArray (BSTArray), not modelled
    uint64_t uiUnknownE8;
    uint64_t uiUnknownF0;
    CombatArea* pActiveCombatArea;                 // +0xF8
    uint64_t uiUnknown100;                         // TargetSelectorArray (BSTArray), not modelled
    uint64_t uiUnknown108;
    uint64_t uiUnknown110;
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;  // +0x118
    CombatTargetSelector* pActiveTargetSelector;   // +0x120
    uint64_t uiUnknown128;                         // CombatObjectArray (BSTArray), not modelled
    uint64_t uiUnknown130;
    uint64_t uiUnknown138;
    uint64_t uiUnknown140;                         // BehaviorTreeMap (BSTHashMap), not modelled
    uint64_t uiUnknown148;
    uint64_t uiUnknown150;
    uint64_t uiUnknown158;
    uint64_t uiUnknown160;
    uint64_t uiUnknown168;
    unsigned int uiCacheCount;                     // +0x170
    NiPointer<Actor> spCachedAttacker;             // +0x178
    NiPointer<Actor> spCachedTarget;               // +0x180
    bool bFirstUpdate;                             // +0x188
    bool bStopCombat;                              // +0x189
    bool bStoppingCombat;                          // +0x18A
    bool bPaused;                                  // +0x18B
    bool bInactive;                                // +0x18C
};

namespace ActorValue
{
    enum AVType : int {};
}

// Partial layout (pdb field names); only the type field is used here.
class ActorValueInfo
{
public:
    uint64_t uiUnknown000;  // TESForm, TESFullName and TESDescription bases, not modelled
    uint64_t uiUnknown008;
    uint64_t uiUnknown010;
    uint64_t uiUnknown018;
    uint64_t uiUnknown020;
    uint64_t uiUnknown028;
    uint64_t uiUnknown030;
    uint64_t uiUnknown038;
    uint64_t uiUnknown040;
    uint64_t uiUnknown048;  // pModifiedCallback (std::function), not modelled
    uint64_t uiUnknown050;
    uint64_t uiUnknown058;
    uint64_t uiUnknown060;
    uint64_t uiUnknown068;  // cFormEditorID (BSStringT), not modelled
    uint64_t uiUnknown070;
    const ActorValueInfo* pDependentActorValues[15];  // +0x78 (a real array in the pdb)
    uint64_t uiUnknown0F0;  // pDerivationFunction (std::function), not modelled
    uint64_t uiUnknown0F8;
    uint64_t uiUnknown100;
    uint64_t uiUnknown108;
    const char* sEnumNames[10];  // +0x110 (a real array in the pdb)
    uint64_t uiUnknown160;  // strAbbreviation (BGSLocalizedString), not modelled
    int iOldActorValue;          // +0x168
    unsigned int uFlags;         // +0x16C
    ActorValue::AVType eAVType;  // +0x170
};

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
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
    T* pPtr;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;                                  // +00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;  // +08
};

// The game passes a derived temporary here (its address is used, not the constructor's return value);
// the template argument is a guess.
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

class TESBoundObject : public TESForm
{
};

class MagicItem : public TESBoundObject
{
};

namespace MagicSystem
{
    enum CastingSource : int {};
}

namespace MagicUtilities
{
    const ActorValueInfo* GetAssociatedResource(const MagicItem* apMagicItem, MagicSystem::CastingSource aeSource);  // parameter names are guesses
}

class CombatRange
{
public:
    CombatRange() : fMinRange(0.0f), fMaxRange(0.0f) {}

    float fMinRange;  // +00
    float fMaxRange;  // +04
};

class CombatUtilities
{
public:
    static void CalculateItemRanges(Actor* apActor, const BGSObjectInstance& arItem, CombatRange& arRange, TESForm* apAmmo);  // parameter names are guesses
};

class BGSEquipSlot;

class CombatInventoryItemSlot
{
public:
    const BGSEquipSlot* pEquipSlot;
    unsigned short uiUnknown08;  // meaning unknown
    unsigned short uiUnknown0A;  // meaning unknown
};

class CombatInventoryItem : public NiRefObject
{
public:
    enum TYPE : int {};

    BGSObjectInstance object;      // +10
    float fUnknown20;              // meaning unknown
    unsigned int uiFlags;          // +24
    CombatInventoryItemSlot slot;  // +28
};

class EffectItem;

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    static float CalculateScoreMult(CombatController* apCombatController, MagicItem* apMagic, CombatInventoryItem::TYPE aeType, float afRange);  // parameter names are guesses

    EffectItem* pEffect;  // +38
    float fDuration;      // +40
    float fMagnitude;     // +44
    float fCost;          // +48
    CombatRange Range;    // +4C
};

namespace BSContainer
{
    enum ForEachResult : int {};
}

class MagicItemTraversalFunctor
{
public:
    virtual ~MagicItemTraversalFunctor() {}
    virtual BSContainer::ForEachResult operator()(EffectItem* apEffect) = 0;

    uint64_t uiUnknown08;  // meaning unknown
};

// Layout from the constructor at 0x141053b10 and the destructor at 0x14104a6b0.
class CombatMagicItemData : public MagicItemTraversalFunctor
{
public:
    CombatMagicItemData(const MagicItem* apMagicItem, CombatController* apCombatController);  // parameter names are guesses

    virtual BSContainer::ForEachResult operator()(EffectItem* apEffect);
    bool GatherData();
    float CalculateCost() const;
    CombatInventoryItemMagic* CreateMagicItem(CombatInventoryItem::TYPE aeType, TESForm* apItem, float afScore) const;  // parameter names are guesses

    const MagicItem* pMagicItem;            // +10
    CombatController* pCombatController;    // +18
    NiPointer<Actor> spUnknown20;           // meaning unknown
    NiPointer<Actor> spUnknown28;           // meaning unknown
    uint64_t uiUnknown30;                   // meaning unknown
    float fUnknown38;                       // meaning unknown (starts at -1)
    uint64_t uiUnknown40;                   // meaning unknown
    float fScoreMult;                       // +48 (name is a guess: scales the item score)
    bool bUnknown4C;                        // meaning unknown
    bool bUnknown4D;                        // meaning unknown
};

class CombatInventory
{
protected:
    CombatInventoryItemMagic* CreateMagicInventoryItem(CombatInventoryItem::TYPE aeType, TESForm* apItem, MagicItem* apMagic) const;

public:
    CombatController* pCombatController;  // +00
};

// src: PC_PDB_2019 0x1410427d0
CombatInventoryItemMagic* CombatInventory::CreateMagicInventoryItem(CombatInventoryItem::TYPE aeType, TESForm* apItem, MagicItem* apMagic) const
{
    CombatInventoryItemMagic* pItem = 0;
    CombatMagicItemData itemData(apMagic, pCombatController);
    if (itemData.GatherData())
    {
        CombatHandlePtr<Actor> spattacker(CombatHandlePtrProxy<Actor>(pCombatController->spCachedAttacker, pCombatController->hAttacker));
        const ActorValueInfo* pResource = MagicUtilities::GetAssociatedResource(apMagic, MagicSystem::CastingSource(0));
        float fCost = itemData.CalculateCost();
        // Resource type 6: meaning unknown.
        bool bNeedsResource = fCost > 0.0f && pResource && pResource->eAVType != 6;
        if (!bNeedsResource || spattacker.pPointer->GetPermanentActorValue(*pResource) >= fCost)
        {
            float fScoreMult = itemData.fScoreMult;
            CombatRange range;
            CombatUtilities::CalculateItemRanges(spattacker.pPointer, BGSObjectInstanceT<TESBoundObject>(apMagic, 0), range, 0);
            float fScore = CombatInventoryItemMagic::CalculateScoreMult(pCombatController, apMagic, aeType, range.fMaxRange) * fScoreMult;
            pItem = itemData.CreateMagicItem(aeType, apItem, fScore);
            pItem->fCost = fCost;
            pItem->Range = range;
        }
    }
    return pItem;
}
}   // namespace ns_CombatInventory_CreateMagicInventoryItem

// @f4 0x141044c00  game/ai/combat/CombatInventory.cpp:1794
namespace ns_CombatInventory_CalculateAvailableEquipSlots {
class ActorValueInfo;
struct ArrayIteratorBase { ~ArrayIteratorBase() {} };
template<class T> struct ArrayIterator : ArrayIteratorBase {
    T* current;
    explicit ArrayIterator(T* value = 0) : current(value) {}
    T& operator*() const { return *current; }
    ArrayIterator& operator++() { ++current; return *this; }
    bool operator!=(const ArrayIterator& rhs) const { return current != rhs.current; }
};
template<class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* entries() const { return static_cast<T*>(this->data); }
    ArrayIterator<T> begin() const { T* first = 0; if (size) first = entries(); return ArrayIterator<T>(first); }
    ArrayIterator<T> end() const { return ArrayIterator<T>(!size ? 0 : entries() + size); }
};
class ExtraDataList {
    void* referenceState;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
public:
    bool HasExtra(unsigned char type) {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(ExtraRWLock);
        return ExtraData.HasExtra(type);
    }
};
class BSHandleRefObject : public NiRefObject {
public:
    void Release() {
        long count = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (!(count & 0x3ff)) DeleteThis();
    }
};
class Actor : public TESForm, public BSHandleRefObject {
public:
    char referenceData[0xd0];
    ExtraDataList* spExtraList;
    char actorData[0x310];
    TESRace* pRace;
    bool IsCrippled(const ActorValueInfo*) const;
};
namespace ActorUtils { bool IsConditionDismembered(Actor&, const ActorValueInfo&); }

template<unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle { public: unsigned value; };
template<class T, class Handle> class BSPointerHandle : public Handle {
public:
    explicit BSPointerHandle(unsigned bits = 0) { this->value = bits; }
    BSPointerHandle(const BSPointerHandle& other) { this->value = other.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
template<class T> class NiPointer {
public:
    T* ptr;
    void Set(T* value) {
        T* old = ptr;
        if (old != value) {
            if (value) value->IncRefCount();
            ptr = value;
            if (old) old->Release();
        }
    }
    NiPointer() : ptr(0) {}
    ~NiPointer() { if (ptr) ptr->Release(); }
};
struct HandleEntry { unsigned bits; BSHandleRefObject* object; };
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template<class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21,5> >& handle,
                                NiPointer<T>& out) {
        if (handle.value) {
            const unsigned index = handle.value & 0x1fffff;
            const HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            out.Set(static_cast<T*>(entry.object));
            if (!(entry.bits & 0x4000000) || (entry.bits & 0x3e00000) != (handle.value & 0x3e00000)
                || (out.ptr->m_uiRefCount >> 11) != index)
                out.Set(0);
        } else
            out.Set(0);
        return out.ptr != 0;
    }
};
struct ActorSource {
    Actor* direct;
    ActorHandle handle;
    ActorSource(Actor* cached, ActorHandle id) : direct(cached), handle(cached ? BSUntypedPointerHandle_21_5_hNull : id) {}
};
struct ActorRef {
    NiPointer<Actor> held;
    Actor* actor;
    explicit ActorRef(const ActorSource& source) {
        if (source.handle.value) {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(source.handle, held);
            actor = held.ptr;
        } else {
            actor = source.direct;
        }
    }
};
class CombatController {
public:
    char controllerData[0x68];
    ActorHandle hAttacker, hTarget;
    char combatState[0x108];
    Actor* spCachedAttacker;
};
class BGSEquipSlot : public TESForm {
public:
    BSTArray<BGSEquipSlot*> ParentSlotA;
    unsigned uiFlags;
    ActorValueInfo* pConditionActorValue;
};
struct EquipSlotData { BGSEquipSlot* pEquipSlot; BSFixedString EquipSlotNode; };
class CombatInventoryItem {
public:
    char referenceState[0x10];
    BGSObjectInstance Item;
    float fScore;
    unsigned Flags;
    struct CombatInventoryItemSlot {
        const BGSEquipSlot* pEquipSlot;
        struct Slots { unsigned short usUsedSlots, usRequiredSlots; } Slot;
    } Slot;
};
struct lambda_559f23a03c6176983d45b17483ca12e3 {
    CombatInventoryItem*& item;
    const BGSObjectInstance* equipment;
};
class CombatInventory {
public:
    CombatController* pCombatController;
    BSTArray<CombatInventoryItem*> InventoryArray[7];
    BSTArray<BGSObjectInstance> PrimaryItemArray;
    BSTArray<TESForm*> SecondaryItemArray;
    const BSTArray<EquipSlotData>* pEquipSlotArray;
    char ItemDataMap[0x30];
    BSTArray<BGSObjectInstance> DefaultEquipmentArray;
    char equipmentState[0xb4];
    unsigned short usAvailableEquipSlots, usDefaultEquipmentSlots;
    int ForEachItem(const lambda_559f23a03c6176983d45b17483ca12e3&) const;
protected:
    void CalculateAvailableEquipSlots();
};
// src: PC_PDB_2019 0x141044c00
void CombatInventory::CalculateAvailableEquipSlots() {
    usAvailableEquipSlots = 0xffff;
    ActorRef spattacker(ActorSource(pCombatController->spCachedAttacker, pCombatController->hAttacker));
    Actor* actor = spattacker.actor;
    bool checkCrippled = !(actor->pRace->Data.uiFlags2 & (1u << 19));
    bool hasDismemberment = actor->spExtraList->HasExtra(0x5c);
    if (checkCrippled || hasDismemberment) {
        for (unsigned i = 0; i < pEquipSlotArray->size; ++i) {
            ActorValueInfo* condition = pEquipSlotArray->entries()[i].pEquipSlot->pConditionActorValue;
            if (condition && (checkCrippled ? actor->IsCrippled(condition) : ActorUtils::IsConditionDismembered(*actor, *condition)))
                usAvailableEquipSlots &= ~(static_cast<unsigned short>(1) << i);
        }
    }
    usDefaultEquipmentSlots = 0;
    auto it = DefaultEquipmentArray.begin();
    auto last = DefaultEquipmentArray.end();
    if (it != last) {
        CombatInventoryItem* item;
        lambda_559f23a03c6176983d45b17483ca12e3 findItem = {item, 0};
        do {
            item = 0;
            findItem.equipment = &*it;
            ForEachItem(findItem);
            usDefaultEquipmentSlots |= item ? item->Slot.Slot.usUsedSlots : 0;
            ++it;
        } while (it != last);
    }
}
}   // namespace ns_CombatInventory_CalculateAvailableEquipSlots

// @f4 0x141044e10  game/ai/combat/CombatInventory.cpp:1823
namespace ns_CombatInventory_SetupDefaultEquipment {
class CombatInventoryItem;
class TESBoundObject;

class BGSObjectInstance {
public:
    TESBoundObject* pObject;
    TBO_InstanceData* spInstanceData;
    bool operator==(const BGSObjectInstance& rhs) const {
        return pObject == rhs.pObject && spInstanceData == rhs.spInstanceData;
    }
};

struct ArrayIteratorBase { ~ArrayIteratorBase() {} };
template<class T> struct ArrayIterator : ArrayIteratorBase {
    T* current;
    explicit ArrayIterator(T* value = 0) : current(value) {}
    T& operator*() const { return *current; }
    ArrayIterator& operator++() { ++current; return *this; }
    bool operator!=(const ArrayIterator& rhs) const { return current != rhs.current; }
};

typedef BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> ObjectInstanceArray;

static inline BGSObjectInstance* Entries(const ObjectInstanceArray& a) {
    return static_cast<BGSObjectInstance*>(const_cast<void*>(a.data));
}
__forceinline ArrayIterator<BGSObjectInstance> Begin(const ObjectInstanceArray& a) {
    BGSObjectInstance* first = 0;
    if (a.size) first = Entries(a);
    return ArrayIterator<BGSObjectInstance>(first);
}
__forceinline ArrayIterator<BGSObjectInstance> End(const ObjectInstanceArray& a) {
    return ArrayIterator<BGSObjectInstance>(!a.size ? 0 : Entries(a) + a.size);
}
static inline int Find(const ObjectInstanceArray& a, const BGSObjectInstance& value) {
    int index = -1;
    for (unsigned i = 0; i < a.size && index == -1; ++i)
        if (value == Entries(a)[i]) index = i;
    return index;
}

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > ActorHandle;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer() : ptr(0) {}
};

template<class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21,5> >& arHandle, NiPointer<T>& arOut);
};

struct ActorSource {
    Actor* direct;
    ActorHandle handle;
    ActorSource(Actor* apCached, ActorHandle ahHandle) {
        handle = apCached ? BSUntypedPointerHandle_21_5_hNull : ahHandle;
        direct = apCached;
    }
};

// the TESObjectREFR virtual slots up to the one called here (the kit header does not emit them)
class TESObjectREFRVirtuals : public TESForm {
public:
    virtual void Predestroy(); virtual void PreModelLoaderQueueing(); virtual void v76(); virtual void v77(); virtual void IsTalking(); virtual void ForceEditorLocation();
    virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer(); virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage(); virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch(); virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter(); virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition(); virtual void UpdateRefLight(); virtual void RemoveItem();
    virtual void AddWornOutfitImpl(); virtual void AddWornItem(); virtual void v112(); virtual void v113();
    virtual void SetEquipStateLocked(TESBoundObject* apObject, bool abLock);
};

class CombatController {
public:
    char controllerData[0x68];
    ActorHandle hAttacker, hTarget;
    char combatState[0x108];
    Actor* spCachedAttacker;
};

// The attacker looked up from the controller: the cached pointer, else the handle resolved. The reference taken by
// the lookup is released at once and only the raw pointer is kept.
struct ActorRef {
    NiPointer<Actor> held;
    Actor* actor;
    __forceinline explicit ActorRef(const CombatController& arController) {
        ActorSource source(arController.spCachedAttacker, arController.hAttacker);
        if (source.handle.iBits) {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(source.handle, held);
            actor = held.ptr;
            if (held.ptr) held.ptr->DecRefCount();
        } else {
            actor = source.direct;
        }
    }
};

class CombatEquipment {
public:
    char equipmentData[0x30];
    bool AddItem(CombatInventoryItem* apItem);
};

struct lambda_559f23a03c6176983d45b17483ca12e3 {
    CombatInventoryItem*& item;
    const BGSObjectInstance* equipment;
};

class CombatInventory {
public:
    CombatController* pCombatController;
    char InventoryArray[0xa8];
    ObjectInstanceArray PrimaryItemArray;
    char SecondaryItemArray[0x18];
    const void* pEquipSlotArray;
    char ItemDataMap[0x30];
    ObjectInstanceArray DefaultEquipmentArray;
    CombatEquipment DesiredEquipment;
    CombatEquipment CurrentEquipment;
    int ForEachItem(const lambda_559f23a03c6176983d45b17483ca12e3&) const;
protected:
    void SetupDefaultEquipment();
};

// src: PC_PDB_2019 0x141044e10
void CombatInventory::SetupDefaultEquipment() {
    auto it = Begin(DefaultEquipmentArray);
    auto last = End(DefaultEquipmentArray);
    if (it != last) {
        CombatInventoryItem* item;
        lambda_559f23a03c6176983d45b17483ca12e3 findItem = {item, 0};
        do {
            item = 0;
            findItem.equipment = &*it;
            ForEachItem(findItem);
            if (CombatInventoryItem* found = item) {
                DesiredEquipment.AddItem(found);
                CurrentEquipment.AddItem(found);
            } else if (Find(PrimaryItemArray, *it) != -1) {
                ActorRef attacker(*pCombatController);
                reinterpret_cast<TESObjectREFRVirtuals*>(attacker.actor)
                    ->SetEquipStateLocked((*it).pObject, false);
            }
            ++it;
        } while (it != last);
    }
}
}   // namespace ns_CombatInventory_SetupDefaultEquipment

// @f4 0x141045cf0  game/ai/combat/CombatInventory.cpp:587
namespace ns_CombatInventory_lambda_ed1b64a1_operator_call {

struct TBO_InstanceData {
    virtual void Destroy(uint32_t auiFlags);
    volatile long iRefCount;
};

struct BGSObjectInstance;
void BGSObjectInstance_ctor(BGSObjectInstance* apThis, const BGSObjectInstance& arOther);
void BGSObjectInstance_ctor_TESForm(BGSObjectInstance* apThis, TESForm* apForm, TBO_InstanceData* apData);

struct BGSObjectInstance {
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;

    BGSObjectInstance(const BGSObjectInstance& arOther) {
        BGSObjectInstance_ctor(this, arOther);
    }

    BGSObjectInstance(TESForm* apForm, TBO_InstanceData* apData = 0) {
        BGSObjectInstance_ctor_TESForm(this, apForm, apData);
    }

    ~BGSObjectInstance() {
        TBO_InstanceData* pData = pInstanceData;
        if (pData && _InterlockedDecrement(&pData->iRefCount) == 0) {
            pData->Destroy(1);
        }
    }
};

struct ObjectInstanceSet {
    bool BSTSetBase_GetIsElement_BGSObjectInstance(const BGSObjectInstance& arKey) const;
};

struct InventoryEntry {
    uint8_t ucPad00[0x10];
    BGSObjectInstance kInstance;
    uint32_t uiPad20;
    uint32_t uiFlags;
    uint8_t ucPad28[0x10];
    TESForm* pBaseForm;
};

struct FilterFunctor {
    const ObjectInstanceSet* pSet;

    int32_t CombatInventory_lambda_ed1b64a1_operator_call(InventoryEntry** appEntry, bool* apOutResult);
};

int32_t FilterFunctor::CombatInventory_lambda_ed1b64a1_operator_call(InventoryEntry** spitem, bool* arbRemove) {
    InventoryEntry* pEntry = *spitem;
    TESForm* pBase = ((pEntry->uiFlags & 0xf0u) == 0x20u) ? pEntry->pBaseForm : 0;
    *arbRemove = pSet->BSTSetBase_GetIsElement_BGSObjectInstance(BGSObjectInstance(pEntry->kInstance)) ||
                   (pBase != 0 && pSet->BSTSetBase_GetIsElement_BGSObjectInstance(pBase));
    return BSContainer::Continue;
}
}   // namespace ns_CombatInventory_lambda_ed1b64a1_operator_call

// @f4 0x141046d40  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_149f5a7c {

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    // The iterator to an index (null in an empty array).
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex)
    {
        if (!arArray.size)
            pEntry = 0;
        else
            pEntry = static_cast<T*>(arArray.data) + auiIndex;
    }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes items by moving as many of the last ones into their place.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMoveCount = auiCount;
        const uint32_t uiAvailable = size - auiIndex - auiCount;
        if (uiAvailable < uiMoveCount)
            uiMoveCount = uiAvailable;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(this->data)[auiIndex + i].~T();
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        RemoveFast(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes every item the functor marks, until it says stop.
    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast)
    {
        iterator curr = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (curr != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*curr, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    curr = RemoveFast(curr);
                else
                    curr = RemoveAt(curr);
            }
            else
            {
                ++curr;
            }
        }
    }

};


// One item a combat inventory holds (a NiRefObject); only its equip-slot bits are used here (field name inferred).
class CombatInventoryItem : public NiRefObject
{
public:
    uint8_t pad_0010[0x20];
    uint16_t usSlots;   // 0x30
};

// What the functor's second capture points at, taken to be the CombatInventory that owns the list; only its free
// equip-slot bits are used here (class reading and field name inferred).
class CombatInventory
{
public:
    uint8_t pad_0000[0x28];
    uint16_t usAvailableSlots;   // 0x28
};

// The functor that drops the items whose slots are taken and hands their slots back.  src: PC_PDB_2019
// (<lambda_149f5a7c4a9afa31f2bc9403329a990f>; capture names inferred)
struct lambda_149f5a7c4a9afa31f2bc9403329a990f
{
    BSContainer::ForEachResult operator()(const NiPointer<CombatInventoryItem>& arspItem, bool& abShouldDelete) const
    {
        if (rusSlots & arspItem->usSlots)
        {
            pInventory->usAvailableSlots &= ~arspItem->usSlots;
            abShouldDelete = true;
        }
        return BSContainer::kContinue;
    }

    const uint16_t& rusSlots;
    CombatInventory* pInventory;
};

// src: PC_PDB_2019 0x141046d40
template void BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::ConditionalRemove<const lambda_149f5a7c4a9afa31f2bc9403329a990f>(
    const lambda_149f5a7c4a9afa31f2bc9403329a990f& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_149f5a7c

// @f4 0x141046ec0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_ed1b64a1 {
class CombatInventoryItem;

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    // The iterator to an index (null in an empty array).
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex)
    {
        if (!arArray.size)
            pEntry = 0;
        else
            pEntry = static_cast<T*>(arArray.data) + auiIndex;
    }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes items by moving as many of the last ones into their place.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMoveCount = auiCount;
        const uint32_t uiAvailable = size - auiIndex - auiCount;
        if (uiAvailable < uiMoveCount)
            uiMoveCount = uiAvailable;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(this->data)[auiIndex + i].~T();
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        RemoveFast(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes every item the functor marks, until it says stop.
    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast)
    {
        iterator curr = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (curr != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*curr, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    curr = RemoveFast(curr);
                else
                    curr = RemoveAt(curr);
            }
            else
            {
                ++curr;
            }
        }
    }

};


// src: PC_PDB_2019 (CombatInventoryItem, a NiRefObject); only the reference count is used here
class CombatInventoryItem : public NiRefObject
{
};

// The functor the combat inventory hands to ConditionalRemove.  src: PC_PDB_2019 (<lambda_ed1b64a1a54e3b088e43d32fcdca70ed>)
struct lambda_ed1b64a1a54e3b088e43d32fcdca70ed
{
    BSContainer::ForEachResult operator()(const NiPointer<CombatInventoryItem>& arspItem, bool& abShouldDelete) const
    {
        return CombatInventory_lambda_ed1b64a1_operator_call(arspItem, abShouldDelete);
    }

    // The lambda's body, kept out of line (the map names it the lambda's operator() at this address).
    BSContainer::ForEachResult CombatInventory_lambda_ed1b64a1_operator_call(const NiPointer<CombatInventoryItem>& arspItem, bool& abShouldDelete) const;
};

// src: PC_PDB_2019 0x141046ec0
template void BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::ConditionalRemove<const lambda_ed1b64a1a54e3b088e43d32fcdca70ed>(
    const lambda_ed1b64a1a54e3b088e43d32fcdca70ed& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_ed1b64a1

// @f4 0x141047090  bscore/BSTScatterTable.h:606


struct ObjInst {
    uint64_t form;
    SmartPtr data;
};

struct ScatterEntry {
    ObjInst key;
    ScatterEntry* next;
    __forceinline ~ScatterEntry() { next = 0; }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const ObjInst* key, AlwaysMatch* pred);
};

// src: PC_PDB_2019 0x141047090
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const ObjInst* key, AlwaysMatch* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry* prev = 0;
            do {
                if (key->form == cur->key.form && key->data.ptr == cur->key.data.ptr) {
                    ScatterEntry* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) prev->next = sentinel;
                        cur->~ScatterEntry();
                    } else {
                        cur->~ScatterEntry();
                        memcpy_s(cur, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}

// @f4 0x141048330  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_a09df840 {
struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_a09df840(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_53770f84(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_a09df840(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_53770f84(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_a09df840

// @f4 0x14104bb00  game/ai/combat/CombatInventory.h:149
namespace ns_CombatInventory_GetItem_CombatInventoryItem {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : object(0) {}
    NiPointer(T* p)
    {
        if (p)
            _InterlockedIncrement(&p->refCount);
        object = p;
    }
    NiPointer(const NiPointer& other) : object(other.object)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    ~NiPointer()
    {
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis();
    }
    operator T*() const { return object; }

    T* object;
};

struct ObjectArray
{
    NiRefObject** data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;
    uint32_t unk14;
};

struct CombatInventory
{
    CombatController* pCombatController;
    ObjectArray arrays[4];

    NiRefObject* CombatInventory_GetItem_CombatInventoryItem(int32_t type, uint32_t index);
};

// Returns the object at index in the array for type, or null when out of range.
NiRefObject* CombatInventory::CombatInventory_GetItem_CombatInventoryItem(int32_t aeCategory, uint32_t auiIndex)
{
    const ObjectArray& array = arrays[aeCategory];
    return array.size > auiIndex ? NiPointer<NiRefObject>(array.data[auiIndex]) : NiPointer<NiRefObject>();
}
}   // namespace ns_CombatInventory_GetItem_CombatInventoryItem

// @f4 0x14104bcb0  shared/extradata/ExtraDataList.h:1643
namespace ns_ExtraDataList_HasDismembermentExtra {
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
bool BaseExtraList_HasExtra(void* object, uint8_t key);

class BSExtraData;
struct ExtraDataList {
    uint8_t unk00[8];
    BSExtraData* ExtraData_pHead;
    uint8_t unk10[0x10];
    uint8_t lock[8];
    bool HasDismembermentExtra();
};

struct ReadGuard {
    void* lock;
    explicit ReadGuard(void* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~ReadGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

bool ExtraDataList::HasDismembermentExtra()
{
    ReadGuard guard(lock);
    return BaseExtraList_HasExtra(&ExtraData_pHead, 0x5c);
}
}   // namespace ns_ExtraDataList_HasDismembermentExtra
