// Functions of game/misc/BGSCreatedObjectManager in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include "BSSpinLock.h"
#include "TESForm.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>
#include "Setting.h"
#include <stdint.h>
#include <cstdint>
#include "shared/BGSSaveLoadBuffer.h"
#include "shared/Counts.h"
#include "shared/HashMap.h"
#include "shared/ManagedObject.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/RemovedEntry.h"
#include "shared/ScatterTable.h"
#include "shared/TESDataHandler.h"
#include "BSTSingletonImplicit.h"
#include "shared/EffectItemData.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSSaveLoadGame.h"
#include "types/TESConditionItem.h"
#include "types/EffectItem.h"
#include "types/EffectSetting.h"
#include "enums/BSContainer.h"

// @f4 0x140d139b0  game/misc/BGSCreatedObjectManager.cpp:146
namespace ns_BGSCreatedObjectManager_ctor {
// src: PC_PDB_2019 0x140d139b0
void BSTArrayHeapAllocator_ctor(void* allocator); // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayBase_ctor(void* base);      // BSTArrayBase::BSTArrayBase

class BGSCreatedObjectManager;
extern BGSCreatedObjectManager* BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager; // BSTSingletonSDM<BGSCreatedObjectManager>::pinstanceS
extern unsigned int BSTScatterTableKernel_deadbeef_MagicItem_BSTSetKeyValuePolicy; // scatter table sentinel (0xdeadbeef)
extern unsigned int BSTScatterTableKernel_deadbeef_BGSCreatedObjectManager; // scatter table sentinel (0xdeadbeef)

struct ScatterTable
{
    char pad00[0x0c];
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    void* pSentinel;
    void* pAllocator;
    void* pEntries;
    ScatterTable(void* apSentinel) : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(apSentinel), pEntries(0) {}
};

struct Array
{
    void* pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;
    Array()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(&uiSize);
    }
};

template <class T> class BSTSingletonSDM
{
public:
    BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager = (T*)this; }
    char pad[8];
};

struct SpinLock : BSSpinLock
{
    SpinLock() { owningThread = 0; lockCount = 0; }
};

class BGSCreatedObjectManager : public BSTSingletonSDM<BGSCreatedObjectManager>
{
public:
    BGSCreatedObjectManager();
    Array kArrayA;          // +0x08
    Array kArrayB;          // +0x20
    ScatterTable kTableA;   // +0x38
    ScatterTable kTableB;   // +0x68
    ScatterTable kTableC;   // +0x98
    SpinLock kLock;         // +0xc8
};

BGSCreatedObjectManager::BGSCreatedObjectManager()
    : kTableA(&BSTScatterTableKernel_deadbeef_BGSCreatedObjectManager), kTableB(&BSTScatterTableKernel_deadbeef_BGSCreatedObjectManager), kTableC(&BSTScatterTableKernel_deadbeef_MagicItem_BSTSetKeyValuePolicy)
{
}
}   // namespace ns_BGSCreatedObjectManager_ctor

// @f4 0x140d13a60  game/misc/BGSCreatedObjectManager.cpp:151
namespace ns_BGSCreatedObjectManager_dtor {
class BGSCreatedObjectManager;
extern BGSCreatedObjectManager* BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;

class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

class MagicItemDataArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~MagicItemDataArray() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

struct BSTScatterTableBase_dtor_BGSCreatedObjectManager_ { ~BSTScatterTableBase_dtor_BGSCreatedObjectManager_() throw(); };
struct BSTScatterTableBase_dtor_MagicItem_BSTSetKeyValuePolicy_ { ~BSTScatterTableBase_dtor_MagicItem_BSTSetKeyValuePolicy_() throw(); };

struct MagicItemDataMap
{
    char pad00[8];
    BSTScatterTableBase_dtor_BGSCreatedObjectManager_ table;
    char pad08[0x30 - 8 - 1];
};

struct MagicItemSet
{
    char pad00[8];
    BSTScatterTableBase_dtor_MagicItem_BSTSetKeyValuePolicy_ table;
    char pad08[0x30 - 8 - 1];
};

template <class T>
class BSTSingletonSDM
{
public:
    ~BSTSingletonSDM() throw() { BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager = 0; }
};

class BGSCreatedObjectManager : public BSTSingletonSDM<BGSCreatedObjectManager>
{
public:
    ~BGSCreatedObjectManager() throw();
    void ClearAllData() throw();

    char pad00[8];
    MagicItemDataArray WeaponEnchantmentsA;     // 0x08
    MagicItemDataArray ArmorEnchantmentsA;      // 0x20
    MagicItemDataMap Potions;                   // 0x38
    MagicItemDataMap Poisons;                   // 0x68
    MagicItemSet QueuedDeleteMagicItems;        // 0x98
    char pad[8];
};

// src: PC_PDB_2019 0x140d13a60
BGSCreatedObjectManager::~BGSCreatedObjectManager() throw()
{
    ClearAllData();
}
}   // namespace ns_BGSCreatedObjectManager_dtor

// @f4 0x140d13b00  game/misc/BGSCreatedObjectManager.cpp:157
namespace ns_BGSCreatedObjectManager_ClearAllData {
class MagicItem : public TESForm {};
class TESDataHandler {
public:
  void ReleaseForm(TESForm *);
};
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
extern void FreeFunc_RunOn_BSTSet_MagicItem_BSTScatterTableDefaultHashPolicy(void *, void *);
extern void BSTScatterTableBase_ForEachImpl_BGSCreatedObjectManager(void *, void *);

class BGSCreatedObjectManager {
  struct CreatedMagicItemData {
    MagicItem *pCreatedItem;
    unsigned uiCount;
  };
  struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    CreatedMagicItemData *begin() const {
      return empty() ? 0 : static_cast<CreatedMagicItemData *>(data);
    }
    CreatedMagicItemData *end() const {
      return empty() ? 0 : static_cast<CreatedMagicItemData *>(data) + size;
    }
  };
  struct FreeFunc {
    void operator()(CreatedMagicItemData &item) {
      MagicItem *form = item.pCreatedItem;
      BSTSingletonSDMBase_pinstanceS_TESDataHandler->ReleaseForm(form);
      delete form;
      item.pCreatedItem = 0;
    }
  };
  struct MapEntry {
    unsigned key;
    CreatedMagicItemData value;
    MapEntry *next;
  };
  struct ScatterKernel {
    char kernelState[4];
    unsigned uiSize, uiFree, uiLastFree;
    MapEntry *pTerminator;
  };
  struct HeapAllocator {};
  struct ScatterTable : ScatterKernel, HeapAllocator {
    char allocatorState[8];
    MapEntry *pTable;
    void clear(FreeFunc &freefunc, bool releaseMemory) {
      BSTScatterTableBase_ForEachImpl_BGSCreatedObjectManager(this, &freefunc);
      if (pTable) {
        MapEntry *slot = pTable;
        for (unsigned i = uiSize; i; ++slot) {
          --i;
          if (slot->next) {
            extern void BSTScatterTableKernel_NoOpFunctor_BGSCreatedObjectManager(unsigned const &,
                                      CreatedMagicItemData const &);
            BSTScatterTableKernel_NoOpFunctor_BGSCreatedObjectManager(slot->key, slot->value);
            slot->next = 0;
          }
        }
        if (releaseMemory) {
          void *buffer = pTable;
          if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
          MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer),
                        buffer, false);
          pTable = 0;
          uiSize = 0;
        }
      } else {
        uiSize = 0;
      }
      uiFree = uiLastFree = uiSize;
    }
  };
  struct MapBase {
    char mapState[8];
  };
  struct ItemMap : MapBase, ScatterTable {};
  char singleton;
  ItemArray WeaponEnchantmentsA, ArmorEnchantmentsA;
  ItemMap Potions, Poisons;
  char QueuedDeleteMagicItems[48];
  BSSpinLock DataLock;

public:
  void ClearAllData();
};

// src: PC_PDB_2019 0x140d13b00
void BGSCreatedObjectManager::ClearAllData() {
  FreeFunc freefunc;
  FreeFunc_RunOn_BSTSet_MagicItem_BSTScatterTableDefaultHashPolicy(&freefunc, QueuedDeleteMagicItems);
  for (auto &item : WeaponEnchantmentsA)
    freefunc(item);
  if (WeaponEnchantmentsA.data) {
    WeaponEnchantmentsA.Deallocate();
    WeaponEnchantmentsA.size = 0;
  }
  for (auto &item : ArmorEnchantmentsA)
    freefunc(item);
  if (ArmorEnchantmentsA.data) {
    ArmorEnchantmentsA.Deallocate();
    ArmorEnchantmentsA.size = 0;
  }
  Potions.clear(freefunc, true);
  Poisons.clear(freefunc, true);
}
}   // namespace ns_BGSCreatedObjectManager_ClearAllData

// @f4 0x140d13d30  game/misc/BGSCreatedObjectManager.cpp:359
namespace ns_BGSCreatedObjectManager_SaveGame {
// src: PC_PDB_2019 0x140d13d30

class BGSCreatedObjectManager;
class BGSSaveGameBuffer;
class EffectItem;

class MagicItem : public TESForm {
public:
    uint8_t pad20[0x78];
    BSTArray<EffectItem*, BSTArrayHeapAllocator> EffectListA;
};

class EffectItem {
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveVariableSizedValue(uint32_t auiValue);

protected:
    void ExpandBuffer(uint32_t auiMinSize);

public:
    template <class T>
    void SaveBufferValue(T aValue) {
        uint32_t uiNewPos = iBufferPosition + static_cast<uint32_t>(sizeof(T));
        if (uiNewPos > iBufferSize) {
            ExpandBuffer(uiNewPos);
        }
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aValue;
        iBufferPosition = uiNewPos;
    }

    BGSSaveLoadBuffer Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

template <class T, template <class, class> class Allocator>
class BSTSingletonSDMBase {};



template <class Key, class Value>
struct BSTDefaultScatterTable {
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    struct ConstIterator {
        const Entry* cur;
        const Entry* end;

        ConstIterator(const Entry* aCur, const Entry* aEnd) : cur(aCur), end(aEnd) {}

        ConstIterator& operator++() {
            do {
                ++cur;
            } while (cur < end && !cur->next);
            return *this;
        }

        bool operator!=(const ConstIterator& aOther) const {
            return cur != aOther.cur;
        }

        bool GetValue(Value& aOut) const {
            if (!cur) {
                return false;
            }
            const uint64_t* pSrc = reinterpret_cast<const uint64_t*>(&cur->value);
            uint64_t uiLo = pSrc[0];
            uint64_t uiHi = pSrc[1];
            uint64_t* pDst = reinterpret_cast<uint64_t*>(&aOut);
            pDst[0] = uiLo;
            pDst[1] = uiHi;
            return true;
        }
    };

    uint8_t pad00[0x08];
    uint32_t uiUnknown08;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFreeIndex;
    void* pSentinel;
    void* pUnknown20;
    Entry* pEntries;

    uint32_t size() const {
        return uiSize - uiFreeCount;
    }

    ConstIterator begin() const {
        const Entry* cur = 0;
        const Entry* endPtr = 0;
        if (pEntries) {
            endPtr = pEntries + uiSize;
            cur = pEntries;
            while ((cur < endPtr) ? !cur->next : false) {
                ++cur;
            }
        }
        return ConstIterator(cur, endPtr);
    }

    ConstIterator end() const {
        const Entry* endPtr = pEntries ? pEntries + uiSize : 0;
        return ConstIterator(endPtr, endPtr);
    }
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public Table<Key, Value> {
};

template <class T>
struct BSTScatterTableDefaultHashPolicy {};

template <class Key, template <class> class HashPolicy = BSTScatterTableDefaultHashPolicy>
class BSTSet {
public:
    uint8_t pad00[0x30];
};

class BGSCreatedObjectManager : public BSTSingletonSDM<BGSCreatedObjectManager, BSTSingletonSDMOpStaticBuffer> {
public:
    struct CreatedMagicItemData {
        MagicItem* pItem;
        uint32_t uiRefCount;
    };

    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    BSTArray<CreatedMagicItemData, BSTArrayHeapAllocator> WeaponEnchantmentsA;
    BSTArray<CreatedMagicItemData, BSTArrayHeapAllocator> ArmorEnchantmentsA;
    BSTHashMap<unsigned int, CreatedMagicItemData, BSTDefaultScatterTable> Potions;
    BSTHashMap<unsigned int, CreatedMagicItemData, BSTDefaultScatterTable> Poisons;
    BSTSet<MagicItem*, BSTScatterTableDefaultHashPolicy> QueuedDeleteMagicItems;
    BSSpinLock DataLock;
};

namespace MagicItemCreationHelpers {
    void SaveCreatedItem(BGSSaveGameBuffer* apSaveGameBuffer, const BGSCreatedObjectManager::CreatedMagicItemData& aData);
}

static __forceinline void SaveCreatedItemInline(BGSSaveGameBuffer* apSaveGameBuffer, const BGSCreatedObjectManager::CreatedMagicItemData& aData) {
    if (aData.pItem) {
        apSaveGameBuffer->SaveFormID(aData.pItem, 0);
        apSaveGameBuffer->SaveBufferValue<uint32_t>(aData.uiRefCount);
        uint32_t uiEffectCount = aData.pItem->EffectListA.size;
        apSaveGameBuffer->SaveVariableSizedValue(uiEffectCount);
        for (uint32_t i = 0; i < uiEffectCount; ++i) {
            if (i < aData.pItem->EffectListA.size) {
                EffectItem* pEffect = static_cast<EffectItem* const*>(aData.pItem->EffectListA.data)[i];
                if (pEffect) {
                    pEffect->SaveGame(apSaveGameBuffer);
                }
            }
        }
    }
}

void BGSCreatedObjectManager::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const {
    uint32_t uiWeaponCount = WeaponEnchantmentsA.size;
    apSaveGameBuffer->SaveVariableSizedValue(uiWeaponCount);
    for (uint32_t i = 0; i < uiWeaponCount; ++i) {
        MagicItemCreationHelpers::SaveCreatedItem(
            apSaveGameBuffer,
            static_cast<const CreatedMagicItemData*>(WeaponEnchantmentsA.data)[i]);
    }

    uint32_t uiArmorCount = ArmorEnchantmentsA.size;
    apSaveGameBuffer->SaveVariableSizedValue(uiArmorCount);
    for (uint32_t i = 0; i < uiArmorCount; ++i) {
        MagicItemCreationHelpers::SaveCreatedItem(
            apSaveGameBuffer,
            static_cast<const CreatedMagicItemData*>(ArmorEnchantmentsA.data)[i]);
    }

    CreatedMagicItemData createdData;
    CreatedMagicItemData* apData[1] = { &createdData };
    apSaveGameBuffer->SaveVariableSizedValue(Potions.size());
    for (BSTHashMap<unsigned int, CreatedMagicItemData, BSTDefaultScatterTable>::ConstIterator it = Potions.begin();
         it != Potions.end();
         ++it) {
        if (it.GetValue(*apData[0])) {
            SaveCreatedItemInline(apSaveGameBuffer, *apData[0]);
        }
    }

    apSaveGameBuffer->SaveVariableSizedValue(Poisons.size());
    for (BSTHashMap<unsigned int, CreatedMagicItemData, BSTDefaultScatterTable>::ConstIterator it = Poisons.begin();
         it != Poisons.end();
         ++it) {
        if (it.GetValue(*apData[0])) {
            SaveCreatedItemInline(apSaveGameBuffer, *apData[0]);
        }
    }
}
}   // namespace ns_BGSCreatedObjectManager_SaveGame

// @f4 0x140d14030  game/misc/BGSCreatedObjectManager.cpp:538
namespace ns_BGSCreatedObjectManager_LoadGame {
class MagicItem;

namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

struct SetEntry {
  MagicItem *key;
  SetEntry *next;
  SetEntry(MagicItem *const &item, SetEntry *link) {
    key = item;
    next = link;
  }
};
struct SetKernel;
// Array insertion passes the same item address for the set key and value.
extern bool BSTScatterTableKernel_SetAt_MagicItem_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(SetKernel *self, SetEntry *apTable, unsigned int auiHashValue, MagicItem *const &aKey, MagicItem *const &aValue, NoOpPreviousValueFunctor &arPreviousValueHandler);
// Rehash takes the kernel immediately following the set policy.
extern void BSTScatterTableBase_Rehash_MagicItem_BSTSetKeyValuePolicy(SetKernel *self);
struct Availability {
  unsigned int freeCount, freeIndex;
};
static __forceinline unsigned Hash(MagicItem *item) {
  unsigned crc;
  BSCRC32::GenerateCRC(crc, (unsigned __int64)item, 0);
  return crc;
}
struct SetKernel {
  __forceinline void Add(MagicItem *const &key) {
    unsigned crc;
    BSCRC32::GenerateCRC(crc, (unsigned __int64)key, 0);
    unsigned hashValue = crc;
    NoOpPreviousValueFunctor handler;
    while (!BSTScatterTableKernel_SetAt_MagicItem_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(this, entries, hashValue, key, key, handler))
      BSTScatterTableBase_Rehash_MagicItem_BSTSetKeyValuePolicy(this);
  }
  unsigned int flags, capacity;
  Availability availability;
  SetEntry *sentinel;
  void *allocator;
  SetEntry *entries;
  __forceinline SetEntry *FreeSlot(SetEntry *table, unsigned mask) {
    SetEntry *slot = 0;
    unsigned int free = availability.freeCount;
    if (!free)
      return 0;
    do {
      const unsigned previous = --availability.freeIndex;
      availability.freeIndex = previous & mask;
      SetEntry *candidate = table + availability.freeIndex;
      if (!candidate->next)
        slot = candidate;
    } while (!slot);
    availability.freeCount = free - 1;
    return slot;
  }
  // Q14: The two map walks use different widths for the initial bucket mask.
  template<class Index>
  __forceinline bool SetAt(SetEntry *table, unsigned int hashValue, MagicItem *const &key) {
    if (!table)
      return false;
    const Index &mask = capacity - 1;
    SetEntry *entry = table + (hashValue & mask);
    if (!entry->next) {
      new (entry) SetEntry(key, sentinel);
      --availability.freeCount;
      return true;
    }
    SetEntry *item = entry;
    do {
      if (item->key == key)
        return true;
      item = item->next;
    } while (item != sentinel);
    SetEntry *slot = FreeSlot(table, capacity - 1);
    if (!slot) return false;
    const unsigned &home = Hash(entry->key);
    unsigned homeMask = capacity - 1;
    const size_t &index = home & homeMask;
    SetEntry *homeEntry = table + index;
    if (entry == homeEntry) {
      new (slot) SetEntry(key, entry->next);
      entry->next = slot;
    } else {
      while (homeEntry->next != entry)
        homeEntry = homeEntry->next;
      memcpy_s(slot, sizeof(SetEntry), entry, sizeof(SetEntry));
      homeEntry->next = slot;
      new (entry) SetEntry(key, sentinel);
    }
    return true;
  }
  template<class Index>
  __forceinline void Insert(MagicItem *const &key) {
    unsigned crc;
    BSCRC32::GenerateCRC(crc, (unsigned __int64)key, 0);
    unsigned hashValue = crc;
    while (!SetAt<Index>(entries, hashValue, key))
      BSTScatterTableBase_Rehash_MagicItem_BSTSetKeyValuePolicy(this);
  }
};
struct MagicItemSet {
  void *policy;
  SetKernel kernel;
};

struct CreatedMagicItemData {
  MagicItem *pCreatedItem;
  unsigned uiCount;
};
struct MapEntry {
  unsigned int key;
  CreatedMagicItemData value;
  MapEntry *next;
};
struct MapKernel {
  unsigned int flags, capacity;
  unsigned __int64 availability;  // Free count and search index clear together.
  void *sentinel;
  void *allocator;
  MapEntry *entries;
  struct Iterator {
    bool IsEmpty() const { return entry < last && !entry->next; }
    MapEntry *entry, *last;
    __forceinline void Next() {
      do {
        ++entry;
      } while (IsEmpty());
    }
  };
  __forceinline Iterator Begin() {
    Iterator it = {0, 0};
    if (entries) {
      it.entry = entries;
      it.last = entries + capacity;
      while (it.IsEmpty())
        ++it.entry;
    }
    return it;
  }
  __forceinline MapEntry *End() { return entries ? entries + capacity : 0; }
};
// The map visitor passes the key and mapped record to this shared no-op.
extern void BSTScatterTableKernel_NoOpFunctor_BGSCreatedObjectManager(const unsigned int &key, const CreatedMagicItemData &value);

struct CreatedMapTable {
  void *policy;
  MapKernel kernel;
};

struct MagicArray : BSTArrayHeapAllocator, BSTArrayBase {
  __forceinline void Clear() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};

class BGSCreatedObjectManager : public BSTSingletonSDM<BGSCreatedObjectManager, BSTSingletonSDMOpStaticBuffer> {
public:
  MagicArray WeaponEnchantmentsA;
  MagicArray ArmorEnchantmentsA;
  CreatedMapTable Potions;
  CreatedMapTable Poisons;
  MagicItemSet QueuedDeleteMagicItems;
  BSSpinLock DataLock;

protected:
  void LoadEnchantment(BGSLoadGameBuffer *apLoadGameBuffer, bool abWeapon);
  void LoadPotion(BGSLoadGameBuffer *apLoadGameBuffer, bool abPoison);
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
};

// src: PC_PDB_2019 0x140d14030
void BGSCreatedObjectManager::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  unsigned int weaponCount = WeaponEnchantmentsA.size;
  for (unsigned int i = 0; i < weaponCount; ++i) {
    CreatedMagicItemData *data = (CreatedMagicItemData *)WeaponEnchantmentsA.data + i;
    QueuedDeleteMagicItems.kernel.Add(data->pCreatedItem);
  }
  WeaponEnchantmentsA.Clear();
  unsigned int armorCount = ArmorEnchantmentsA.size;
  for (unsigned int i = 0; i < armorCount; ++i) {
    CreatedMagicItemData *data = (CreatedMagicItemData *)ArmorEnchantmentsA.data + i;
    QueuedDeleteMagicItems.kernel.Add(data->pCreatedItem);
  }
  ArmorEnchantmentsA.Clear();
  {
    for (MapKernel::Iterator it = Potions.kernel.Begin(); it.entry != Potions.kernel.End(); it.Next()) {
      CreatedMagicItemData createdData = {0, 0};
      if (it.entry)
        createdData = it.entry->value;
      QueuedDeleteMagicItems.kernel.Insert<unsigned>(createdData.pCreatedItem);
    }
    MapEntry *entry = Potions.kernel.entries;
    if (entry) {
      for (unsigned int remaining = Potions.kernel.capacity; remaining--; ++entry) {
        if (entry->next) {
          BSTScatterTableKernel_NoOpFunctor_BGSCreatedObjectManager(entry->key, entry->value);
          entry->next = 0;
        }
      }
      MapEntry *table = Potions.kernel.entries;
      MemoryManager::Instance().Deallocate(table, false);
      Potions.kernel.entries = 0;
    }
    Potions.kernel.capacity = 0;
    Potions.kernel.availability = 0;
  }

  {
    for (MapKernel::Iterator it = Poisons.kernel.Begin(); it.entry != Poisons.kernel.End(); it.Next()) {
      CreatedMagicItemData createdData = {0, 0};
      if (it.entry)
        createdData = it.entry->value;
      QueuedDeleteMagicItems.kernel.Insert<size_t>(createdData.pCreatedItem);
    }
    MapEntry *entry = Poisons.kernel.entries;
    if (entry) {
      for (unsigned int remaining = Poisons.kernel.capacity; remaining--; ++entry) {
        if (entry->next) {
          BSTScatterTableKernel_NoOpFunctor_BGSCreatedObjectManager(entry->key, entry->value);
          entry->next = 0;
        }
      }
      MapEntry *table = Poisons.kernel.entries;
      MemoryManager::Instance().Deallocate(table, false);
      Poisons.kernel.entries = 0;
    }
    Poisons.kernel.capacity = 0;
    Poisons.kernel.availability = 0;
  }
  for (unsigned i = 0, count = apLoadGameBuffer->LoadVariableSizedValue(); i < count; ++i)
    LoadEnchantment(apLoadGameBuffer, true);
  for (unsigned i = 0, count = apLoadGameBuffer->LoadVariableSizedValue(); i < count; ++i)
    LoadEnchantment(apLoadGameBuffer, false);
  for (unsigned i = 0, count = apLoadGameBuffer->LoadVariableSizedValue(); i < count; ++i)
    LoadPotion(apLoadGameBuffer, false);
  for (unsigned i = 0, count = apLoadGameBuffer->LoadVariableSizedValue(); i < count; ++i)
    LoadPotion(apLoadGameBuffer, true);
}
}   // namespace ns_BGSCreatedObjectManager_LoadGame

// @f4 0x140d14740  game/misc/BGSCreatedObjectManager.cpp:596
namespace ns_BGSCreatedObjectManager_PerformQueuedDeletes {
void FreeFunc_RunOn_BSTSet_MagicItem_BSTScatterTableDefaultHashPolicy(uint64_t*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BGSCreatedObjectManager_PerformQueuedDeletes(char* self)
{
    uint64_t out1;
    FreeFunc_RunOn_BSTSet_MagicItem_BSTScatterTableDefaultHashPolicy(&out1, (self + 0x98));
}
}   // namespace ns_BGSCreatedObjectManager_PerformQueuedDeletes

// @f4 0x140d14760  game/misc/BGSCreatedObjectManager.cpp:605
namespace ns_BGSCreatedObjectManager_AddWeaponEnchantment {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct BGSCreatedObjectManager {
    uint8_t unk00[8];
    uint8_t sub8[0xc0];
    BSSpinLock lock;
    void* AddWeaponEnchantment(void* arg);
};

extern "C" {
void MagicItemCreationHelpers_CreateNewEnchantment();
void* MagicItemCreationHelpers_AddCreatedItem_EnchantmentItem(void* sub8, void* arg, void (*cb)(), uint8_t flag);
}

void* BGSCreatedObjectManager::AddWeaponEnchantment(void* arEffectDataA) {
    LockGuard guard(&lock);
    return MagicItemCreationHelpers_AddCreatedItem_EnchantmentItem(sub8, arEffectDataA, MagicItemCreationHelpers_CreateNewEnchantment, 1);
}
}   // namespace ns_BGSCreatedObjectManager_AddWeaponEnchantment

// @f4 0x140d147f0  game/misc/BGSCreatedObjectManager.cpp:614
namespace ns_BGSCreatedObjectManager_AddArmorEnchantment {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct BGSCreatedObjectManager {
    uint8_t unk00[0x20];
    uint8_t sub20[0xa8];
    BSSpinLock lock;
    void* AddArmorEnchantment(void* arg);
};

extern "C" {
void MagicItemCreationHelpers_CreateNewEnchantment();
void* MagicItemCreationHelpers_AddCreatedItem_EnchantmentItem(void* sub20, void* arg, void (*cb)(), uint8_t flag);
}

void* BGSCreatedObjectManager::AddArmorEnchantment(void* arEffectDataA) {
    LockGuard guard(&lock);
    return MagicItemCreationHelpers_AddCreatedItem_EnchantmentItem(sub20, arEffectDataA, MagicItemCreationHelpers_CreateNewEnchantment, 0);
}
}   // namespace ns_BGSCreatedObjectManager_AddArmorEnchantment

// @f4 0x140d14880  game/misc/BGSCreatedObjectManager.cpp:623
namespace ns_BGSCreatedObjectManager_AddPotion {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct BGSCreatedObjectManager {
    uint8_t unk00[0x38];
    uint8_t sub38[0x90];
    BSSpinLock lock;
    void AddPotion(void* aspCreatedItem, void* arEffectDataA);
};

extern "C" {
void MagicItemCreationHelpers_CreateNewPotion();
void MagicItemCreationHelpers_AddCreatedItem(void* arg1, void* sub38, void* arg2, void (*cb)(), bool flag);
}

void BGSCreatedObjectManager::AddPotion(void* aspCreatedItem, void* arEffectDataA) {
    LockGuard guard(&lock);
    MagicItemCreationHelpers_AddCreatedItem(aspCreatedItem, sub38, arEffectDataA, MagicItemCreationHelpers_CreateNewPotion, false);
}
}   // namespace ns_BGSCreatedObjectManager_AddPotion

// @f4 0x140d14910  game/misc/BGSCreatedObjectManager.cpp:632
namespace ns_BGSCreatedObjectManager_AddPoison {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct BGSCreatedObjectManager {
    uint8_t unk00[0x68];
    uint8_t sub68[0x60];
    BSSpinLock lock;
    void AddPoison(void* aspCreatedItem, void* arEffectDataA);
};

extern "C" {
void MagicItemCreationHelpers_CreateNewPotion();
void MagicItemCreationHelpers_AddCreatedItem(void* arg1, void* sub68, void* arg2, void (*cb)(), bool flag);
}

void BGSCreatedObjectManager::AddPoison(void* aspCreatedItem, void* arEffectDataA) {
    LockGuard guard(&lock);
    MagicItemCreationHelpers_AddCreatedItem(aspCreatedItem, sub68, arEffectDataA, MagicItemCreationHelpers_CreateNewPotion, true);
}
}   // namespace ns_BGSCreatedObjectManager_AddPoison

// @f4 0x140d149a0  game/misc/BGSCreatedObjectManager.cpp:641
namespace ns_BGSCreatedObjectManager_DestroyEnchantment {
class EnchantmentItem;
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Entry
{
    void* a;
    void* b;
};

struct EntryArray
{
    Entry* data;      // 0x0
    uint32_t capacity;          // 0x8
    uint32_t pad0c;
    uint32_t size;              // 0x10
};

bool CreatedEnchantmentFinder(Entry* entry, void* key) throw();
void MagicItemCreationHelpers_DestroyCreatedItem(EntryArray* array, uint32_t index) throw();

struct BGSCreatedObjectManager
{
    char pad00[8];
    EntryArray WeaponEnchantmentsA;     // 0x08
    EntryArray ArmorEnchantmentsA;    // 0x20
    char pad38[0xc8 - 0x38];
    BSSpinLock lock;                // 0xc8

    void BGSCreatedObjectManager_DestroyEnchantment(EnchantmentItem* key, bool useFirst);
};

void BGSCreatedObjectManager::BGSCreatedObjectManager_DestroyEnchantment(EnchantmentItem* apEnchantment, bool abWeapon)
{
    if (!apEnchantment)
        return;
    BSAutoLock guard(&lock);
    EntryArray* array = abWeapon ? &WeaponEnchantmentsA : &ArmorEnchantmentsA;
    uint32_t count = array->size;
    uint32_t found = 0xffffffff;
    for (uint32_t i = 0; i < count && found == 0xffffffff; ++i)
    {
        if (CreatedEnchantmentFinder(&array->data[i], apEnchantment))
            found = i;
    }
    MagicItemCreationHelpers_DestroyCreatedItem(array, found);
}
}   // namespace ns_BGSCreatedObjectManager_DestroyEnchantment

// @f4 0x140d14ea0  game/misc/BGSCreatedObjectManager.cpp:715
namespace ns_BGSCreatedObjectManager_InitEnchantment {
// Thread-local tag applied while a localized string is interned.
extern "C" __declspec(thread) int etMemContextS;

extern "C" void* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();  // BGSDefaultObjectManager::QInstance  // src: PDB 1.10.155

struct EffectItem;

// BSTArray<EffectItem *, BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct EffectItemArray : BSTArrayHeapAllocator, BSTArrayBase {};

extern "C" void BGSCreatedObjectManager_SetEffectItemData(const EffectItemArray* arEffectDataA, void* arEnchantment);  // BGSCreatedObjectManager::SetEffectItemData  // src: PDB 1.10.155
extern "C" void BGSLocalizedString_SetString(void* arString, const char* apText);                        // BGSLocalizedString::SetString  // src: PDB 1.10.155

// The default-object table of BGSDefaultObjectManager.  // src: PDB 1.10.155
struct BGSDefaultObjectManager {
    uint8_t pad00[0x20];        // TESForm
    void* pObjectArray[394];    // 0x20
};

// An effect's effect setting.  // src: PDB 1.10.155
struct EffectSetting {
    uint8_t pad00[0x20];
    void* fullNameVftable;          // 0x20  TESFullName
};

// An enchantment's effect entry.  // src: PDB 1.10.155
struct EffectItem {
    uint8_t pad00[0x10];
    EffectSetting* pEffectSetting;  // 0x10
};

// The enchantment being initialized; only the fields used here.  // src: PDB 1.10.155
struct EnchantmentItem {
    void* vftable;                  // 0x00
    uint8_t pad08[0x60];
    void* fullNameVftable;          // 0x68  TESFullName
    uint8_t strFullName[0x28];      // 0x70  BGSLocalizedString
    EffectItemArray listOfEffects;  // 0x98
    int iHostileCount;              // 0xb0
};

typedef void (*CopyFormFn)(void* self, void* apForm);
typedef void (*SetCastingFn)(void* self, int aeValue);
typedef unsigned int (*GetNameLengthFn)(void* self);
typedef const char* (*GetNameFn)(void* self);

// BGSCreatedObjectManager::InitEnchantment  // src: PDB 1.10.155
void BGSCreatedObjectManager_InitEnchantment(EnchantmentItem& arEnchantment, const EffectItemArray* arEffectDataA, bool abWeapon)
{
    void* pDefaultObjects = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
    void* pCastingForm = ((BGSDefaultObjectManager*)pDefaultObjects)->pObjectArray[240 + (abWeapon ? -1 : 0)];

    void** vtable = *(void***)&arEnchantment;
    if (pCastingForm != nullptr) {
        ((CopyFormFn)vtable[54])(&arEnchantment, pCastingForm);
    } else {
        int weapon = abWeapon != 0;
        ((SetCastingFn)vtable[104])(&arEnchantment, weapon);
        ((SetCastingFn)(*(void***)&arEnchantment)[106])(&arEnchantment, weapon);
    }

    if (arEffectDataA->size != 0) {
        BGSCreatedObjectManager_SetEffectItemData(arEffectDataA, &arEnchantment);
    }

    void** fullNameVtable = *(void***)&arEnchantment.fullNameVftable;
    unsigned int nameLength = ((GetNameLengthFn)fullNameVtable[7])(&arEnchantment.fullNameVftable);
    if (nameLength != 0) {
        return;
    }
    if (arEnchantment.listOfEffects.size <= nameLength) {
        return;
    }

    EffectItem* pFirstEffect = *(EffectItem**)arEnchantment.listOfEffects.data;
    if (pFirstEffect == nullptr) {
        return;
    }

    EffectSetting* pEffectSetting = pFirstEffect->pEffectSetting;
    void** effectNameVtable = *(void***)&pEffectSetting->fullNameVftable;
    const char* pName = ((GetNameFn)effectNameVtable[8])(&pEffectSetting->fullNameVftable);

    int savedTag = etMemContextS;
    etMemContextS = 98;
    BGSLocalizedString_SetString(arEnchantment.strFullName, pName);
    etMemContextS = savedTag;
}
}   // namespace ns_BGSCreatedObjectManager_InitEnchantment

// @f4 0x140d14fa0  game/misc/BGSCreatedObjectManager.cpp:742
namespace ns_BGSCreatedObjectManager_SetEffectItemData {

struct Source
{
    EffectItem* elements;
    uint64_t unk08;
    uint32_t count;
};

struct MagicItem
{
    uint8_t unk00[0x98];
    void** listOfEffects_pBuffer;
    uint64_t unkA0;
    uint32_t listOfEffects_iSize;
};

extern "C" {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
}

extern "C" {
void MemoryManager_UpdateInitState(void* allocator, void* state);
void EffectItem_Copy(void* item, EffectItem* element);
void* EffectItem_ctor(void* storage, EffectItem* element);
void EffectItem_SetConditions(void* item, int flags);
void MagicItem_AddEffect(MagicItem* destination, void* item);
void MagicItem_RemoveEffect(MagicItem* destination, void* item);
}

void BGSCreatedObjectManager_SetEffectItemData(Source* arEffectDataA, MagicItem& arCreatedItem)
{
    uint32_t index = 0;

    for (; index < arEffectDataA->count; ++index)
    {
        if (index < arCreatedItem.listOfEffects_iSize)
        {
            void* existing = arCreatedItem.listOfEffects_pBuffer[index];
            if (existing != 0)
            {
                EffectItem_Copy(existing, &arEffectDataA->elements[index]);
                continue;
            }
        }

        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        void* storage = MemoryManager_Instance_cbuffer.Allocate(0x28, 0, false);
        void* item;
        if (storage != 0)
        {
            EffectItem* base = arEffectDataA->elements;
            item = EffectItem_ctor(storage, &base[index]);
        }
        else
        {
            item = 0;
        }

        EffectItem_SetConditions(item, 0);
        MagicItem_AddEffect(&arCreatedItem, item);
    }

    for (; index < arCreatedItem.listOfEffects_iSize; ++index)
        MagicItem_RemoveEffect(&arCreatedItem, arCreatedItem.listOfEffects_pBuffer[index]);
}
}   // namespace ns_BGSCreatedObjectManager_SetEffectItemData

// @f4 0x140d150b0  game/misc/BGSCreatedObjectManager.cpp:399
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSCreatedObjectManager_LoadEnchantment {
#define BSTARRAY_SPECIAL_MEMBERS

extern bool BGSLoadGameBuffer_LoadFormID(BGSLoadGameBuffer *, unsigned &);
extern void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer *, void *, unsigned, unsigned);
extern unsigned BGSLoadGameBuffer_LoadVariableSizedValue(BGSLoadGameBuffer *);

extern bool BSTArray_EffectItem_BSTArrayHeapAllocator_SetSize(void *, unsigned);
extern void EffectItem_LoadGame(EffectItem *, BGSLoadGameBuffer *);
extern void EffectItem_dtor(EffectItem *);
extern bool EffectItem_Compare(EffectItem const *, EffectItem const *);

struct EffectArray : BSTArrayHeapAllocator, BSTArrayBase {
  EffectArray() throw() {}
  EffectItem *items() const { return static_cast<EffectItem *>(data); }
  void erase(unsigned i) {
    if (size == 1) {
      if (data) {
        EffectItem_dtor(items());
        size = 0;
      }
    } else {
      EffectItem_dtor(items() + i);
      MoveItems(data, i, i + 1, size - i - 1, sizeof(EffectItem));
      --size;
    }
  }
  ~EffectArray() throw() {
    EffectItem *item = items();
    if (item) {
      unsigned n = size;
      if (n) {
        size_t remaining = n;
        do {
          EffectItem_dtor(item++);
        } while (--remaining);
      }
      Deallocate();
      size = 0;
    }
  }
};

class EnchantmentItem : public TESForm {
public:
  EnchantmentItem() throw();
  static void *operator new(size_t n) throw() {
    return MemoryManager::Instance().Allocate(n, 0, false);
  }
  char magicData[0x98 - 0x20];
  EffectItem **effects;
  unsigned __int64 allocation;
  unsigned effectCount;
  char enchantmentData[0x100 - 0xac];
  EffectItem *effect(unsigned index) const {
    return index < effectCount ? effects[index] : 0;
  }
};
extern TESForm *TESForm_GetFormByNumericID(unsigned);
extern void BSCRC32_GenerateCRC_uint64(unsigned &, unsigned __int64, unsigned);
extern void BGSSaveLoadGame_ClearForm(BGSSaveLoadGame *, TESForm *);
extern void BGSSaveLoadGame_ClearChanges(BGSSaveLoadGame *, unsigned);
extern void BGSCreatedObjectManager_InitEnchantment(EnchantmentItem &, const EffectArray &, bool) throw();
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern bool TESDataHandler_AddFormToDataHandler(TESDataHandler *, TESForm *) throw();
extern BGSSaveLoadGame *pSaveLoadGame;

struct SetEntry {
  TESForm *item;
  SetEntry *next;
};
struct DeleteSet {
  void *policy;
  unsigned flags, capacity, freeCount, freeIndex;
  SetEntry *sentinel;
  void *allocator;
  SetEntry *entries;
  __forceinline void remove(TESForm *form) {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<unsigned __int64>(form), 0);
    if (!entries)
      return;
    SetEntry *entry = entries + (hash & (capacity - 1));
    if (!entry->next)
      return;
    SetEntry *previous = 0;
    do {
      if (entry->item == form) {
        SetEntry *next = entry->next;
        if (next == sentinel) {
          if (previous)
            previous->next = sentinel;
          entry->next = 0;
        } else {
          entry->next = 0;
          memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
          next->next = 0;
        }
        ++freeCount;
        return;
      }
      previous = entry;
      entry = entry->next;
    } while (entry != sentinel);
  }
};
class BGSCreatedObjectManager {
public:
  struct CreatedMagicItemData {
    EnchantmentItem *item;
    unsigned useCount;
    CreatedMagicItemData(EnchantmentItem *e, unsigned count)
        : item(e), useCount(count) {}
  };
  struct CreatedArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Append(EnchantmentItem *item, unsigned count) {
      BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
      unsigned i =
          AddUninitialized(allocator, capacity, sizeof(CreatedMagicItemData));
      if (i != -1)
        new (static_cast<CreatedMagicItemData *>(data) + i)
            CreatedMagicItemData(item, count);
    }
  };
  void *singleton;
  CreatedArray WeaponEnchantmentsA, ArmorEnchantmentsA;
  char potionAndPoisonMaps[96];
  DeleteSet QueuedDeleteMagicItems;

protected:
  void LoadEnchantment(BGSLoadGameBuffer *, bool) throw();
};
extern unsigned BSTArray_Add_BGSCreatedObjectManager_CreatedMagicItemData_EnchantmentItem_uint(BGSCreatedObjectManager::CreatedArray *,
                              EnchantmentItem *, unsigned) throw();

// src: PC_PDB_2019 0x140d150b0
void BGSCreatedObjectManager::LoadEnchantment(
    BGSLoadGameBuffer *apLoadGameBuffer, bool abWeapon) throw() {
  unsigned iid = 0, uiusecount = 0;
  EffectArray effectdataA;
  BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, iid);
  BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &uiusecount, sizeof(uiusecount),
                sizeof(uiusecount));
  unsigned count = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
  BSTArray_EffectItem_BSTArrayHeapAllocator_SetSize(&effectdataA, count);
  for (unsigned i = 0; i < count; ++i) {
    EffectItem_LoadGame(effectdataA.items() + i, apLoadGameBuffer);
    if (!effectdataA.items()[i].pEffectSetting) {
      effectdataA.erase(i);
      --i;
      --count;
    }
  }
  TESForm *form = TESForm_GetFormByNumericID(iid);
  if (form) {
    if (form->cFormType == 0x18) {
      EnchantmentItem *enchantment = static_cast<EnchantmentItem *>(form);
      if (effectdataA.size == enchantment->effectCount) {
        bool equal = true;
        for (unsigned i = 0; i < effectdataA.size && equal; ++i)
          equal =
              !EffectItem_Compare(effectdataA.items() + i, enchantment->effect(i));
        if (equal) {
          QueuedDeleteMagicItems.remove(enchantment);
          if (abWeapon)
            BSTArray_Add_BGSCreatedObjectManager_CreatedMagicItemData_EnchantmentItem_uint(&WeaponEnchantmentsA, enchantment, uiusecount);
          else
            BSTArray_Add_BGSCreatedObjectManager_CreatedMagicItemData_EnchantmentItem_uint(&ArmorEnchantmentsA, enchantment, uiusecount);
          return;
        }
      }
    }
    BGSSaveLoadGame_ClearForm(pSaveLoadGame, form);
  }
  BGSSaveLoadGame_ClearChanges(pSaveLoadGame, iid);
  EnchantmentItem *enchantment = new EnchantmentItem;
  BGSCreatedObjectManager_InitEnchantment(*enchantment, effectdataA, abWeapon);
  TESDataHandler_AddFormToDataHandler(BSTSingletonSDMBase_pinstanceS_TESDataHandler, enchantment);
  enchantment->SetFormID(iid, true);
  if (abWeapon)
    WeaponEnchantmentsA.Append(enchantment, uiusecount);
  else
    ArmorEnchantmentsA.Append(enchantment, uiusecount);
}
}   // namespace ns_BGSCreatedObjectManager_LoadEnchantment
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140d158e0  game/misc/BGSCreatedObjectManager.cpp:75
namespace ns_MatchesHelper {
// addr: 0x140d158e0
// src: public PC_PDB_2019 0x140d158e0
struct EffectItemBase {};
struct EffectArray {
    EffectItem* data;
    unsigned int pad8;
    unsigned int pad12;
    unsigned int count;
};
struct ItemObj {
    char pad[0x98];
    EffectItem** data;
    unsigned int pad_a0;
    unsigned int pad_a4;
    unsigned int count;
};
bool MatchesHelper(ItemObj* apItem, EffectArray* arEffectDataA) {
    if (apItem && arEffectDataA->count == apItem->count) {
        bool ok = true;
        for (unsigned int i = 0; i < arEffectDataA->count && ok; ++i) {
            EffectItem* o = i < apItem->count ? apItem->data[i] : 0;
            EffectItem* d = arEffectDataA->data;
            ok = !d[i].Compare(o);
        }
        return ok;
    }
    return false;
}
}   // namespace ns_MatchesHelper

// @f4 0x140d15970  game/misc/BGSCreatedObjectManager.cpp:133
namespace ns_CreatedEnchantmentFinder {
// CreatedEnchantmentFinder: whether the pointer held at +0x00 is the given one.
// src: reasoned (name unknown)
struct Object {
    void* target;  // 00

    bool CreatedEnchantmentFinder(const void* a_target);
};

bool Object::CreatedEnchantmentFinder(const void* apEnchantment)
{
    return target == apEnchantment;
}
}   // namespace ns_CreatedEnchantmentFinder

// @f4 0x140d15980  game/misc/BGSCreatedObjectManager.cpp:139
namespace ns_CreatedAlchemyItemFinder {
bool CreatedAlchemyItemFinder(const unsigned __int64* arMagicItemData, unsigned __int64 apAlchItem)
{
    return *arMagicItemData == apAlchItem;
}
}   // namespace ns_CreatedAlchemyItemFinder

// @f4 0x140d15990  game/misc/BGSCreatedObjectManager.cpp:177
namespace ns_MagicItemCreationHelpers_SaveCreatedItem {
struct CreatedMagicItemData;
struct BGSSaveGameBuffer;
struct MagicItem;

struct CreatedMagicItemData
{
    MagicItem* m0;
    uint32_t m8;
};

struct BGSSaveGameBuffer
{
    void* m0;
    void* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

struct MagicItem
{
    void* m0[19];
    void** listOfEffects_pBuffer;
    void* ma0;
    uint32_t listOfEffects_iSize;
};

void EffectItem_SaveGame(void*, void*);
void BGSSaveGameBuffer_SaveFormID_TESForm(void*, void*, uint32_t);
void BGSSaveGameBuffer_SaveVariableSizedValue(void*, uint32_t);
void BGSSaveGameBuffer_ExpandBuffer(void*, uint32_t);

void MagicItemCreationHelpers_SaveCreatedItem(BGSSaveGameBuffer* apSaveGameBuffer, const CreatedMagicItemData& arData)
{
    if (arData.m0 != 0)
    {
        BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, arData.m0, 0);
        uint32_t value5 = apSaveGameBuffer->iBufferPosition + 4;
        uint32_t value6 = arData.m8;
        if (value5 > apSaveGameBuffer->iBufferSize)
        {
            BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, value5);
        }
        (*(uint32_t*)((uint8_t*)apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition)) = value6;
        apSaveGameBuffer->iBufferPosition = value5;
        uint32_t count = arData.m0->listOfEffects_iSize;
        BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, count);
        for (uint32_t i = 0; i < count; ++i)
        {
            MagicItem* obj = arData.m0;
            void* item = (i < obj->listOfEffects_iSize) ? obj->listOfEffects_pBuffer[i] : 0;
            if (item != 0)
            {
                EffectItem_SaveGame(item, apSaveGameBuffer);
            }
        }
    }
}
}   // namespace ns_MagicItemCreationHelpers_SaveCreatedItem

// @f4 0x140d15a60  game/misc/BGSCreatedObjectManager.cpp:203
namespace ns_MagicItemCreationHelpers_CreateNewEnchantment {
extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_TESDataHandler;
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 EnchantmentItem_ctor(unsigned __int64);
void BGSCreatedObjectManager_InitEnchantment(unsigned __int64, unsigned __int64, unsigned int);
void TESDataHandler_AddFormToDataHandler(unsigned __int64, unsigned __int64);

unsigned __int64 MagicItemCreationHelpers_CreateNewEnchantment(unsigned __int64 arEffectDataA, bool abWeapon)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r1 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x100, 0, false);
	unsigned __int64 v0;
	if (r1)
	{
	unsigned __int64 r2 = EnchantmentItem_ctor(r1);
	v0 = r2;
	}
	else
	{
	v0 = 0;
	}
	BGSCreatedObjectManager_InitEnchantment(v0, arEffectDataA, (unsigned char)((unsigned char)abWeapon));
	TESDataHandler_AddFormToDataHandler(BSTSingletonSDMBase_pinstanceS_TESDataHandler, v0);
	return v0;
}
}   // namespace ns_MagicItemCreationHelpers_CreateNewEnchantment

// @f4 0x140d15b00  game/misc/BGSCreatedObjectManager.cpp:219
namespace ns_MagicItemCreationHelpers_CreateNewPotion {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *apInstance, unsigned int *apuiInitFence) throw();

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T *GetData() const { return static_cast<T *>(this->data); }
};

extern SettingT<GameSettingCollection> sCreatedPotionNamePrefix;
extern SettingT<GameSettingCollection> sCreatedPoisonNamePrefix;

extern int FormatTextBuffer(char *apDest, unsigned __int64 auiSize, const char *apFormat, ...) throw();

class TESForm {
public:
  void **vtbl;
  void Copy(TESForm *apCopy) { ((void (*)(TESForm *, TESForm *))vtbl[0x1b0 / 8])(this, apCopy); }
};

class TESBoundObject : public TESForm {
public:
  void CopyBoundData(TESBoundObject *apCopy) throw();
};

class BGSLocalizedString {
public:
  void SetString(const char *apData) throw();
  void *data;
};

class TESFullName : public BaseFormComponent {
public:
  virtual unsigned int GetFullNameLength() const;
  virtual const char *GetFullName() const;
  BGSLocalizedString strFullName;
};

class EffectSetting;
class EffectItem {
public:
  char pad[0x10];
  EffectSetting *pEffectSetting;
};

class EffectSetting {
public:
  char form[0x20];
  TESFullName fullName;
};

class MagicItem : public TESBoundObject {
public:
  char pad[0x60];
  TESFullName fullName;
  char keywords[0x20];
  BSTArray<EffectItem *> listOfEffects;
  void SetCastingType(int aeType) { ((void (*)(MagicItem *, int))vtbl[0x340 / 8])(this, aeType); }
  void SetDelivery(int aeDelivery) { ((void (*)(MagicItem *, int))vtbl[0x350 / 8])(this, aeDelivery); }
  EffectItem *GetEffect(unsigned int i) const { return i < listOfEffects.size ? listOfEffects.GetData()[i] : 0; }
};

class AlchemyItem : public MagicItem {
public:
  AlchemyItem() throw();
  char rest[0x1e0 - 0xb0];
  static void *operator new(size_t n) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(n, 0, false);
  }
};

class BGSDefaultObjectManager {
public:
  TESForm *objectArray[400];
};

class TESDataHandler {
public:
  bool AddFormToDataHandler(TESForm *pNew) throw();
};
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;

class BGSCreatedObjectManager {
public:
  static void SetEffectItemData(const BSTArray<EffectItem> &arEffectDataA, MagicItem &arCreatedItem) throw();
};

struct MemoryContext {
  unsigned int previous;
  MemoryContext(unsigned int context) : previous(etMemContextS) { etMemContextS = context; }
  ~MemoryContext() { etMemContextS = previous; }
};

namespace MagicItemCreationHelpers {
// src: PC_PDB_2019 0x140d15b00
AlchemyItem *CreateNewPotion(const BSTArray<EffectItem> &arEffectDataA, bool abPoison) {
  AlchemyItem *ptemp = new AlchemyItem;
  TESForm *pDefault = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().objectArray[abPoison ? 246 : 245];
  if (pDefault) {
    ptemp->Copy(pDefault);
    ptemp->CopyBoundData((TESBoundObject *)pDefault);
  } else {
    ptemp->SetCastingType(1);
    ptemp->SetDelivery(abPoison ? 1 : 0);
  }
  if (arEffectDataA.size)
    BGSCreatedObjectManager::SetEffectItemData(arEffectDataA, *ptemp);
  if (EffectItem *pEffect = ptemp->GetEffect(0)) {
    char buffer[260];
    FormatTextBuffer(buffer, 260, "%s%s", abPoison ? sCreatedPoisonNamePrefix.uValue.str : sCreatedPotionNamePrefix.uValue.str,
                     pEffect->pEffectSetting->fullName.GetFullName());
    MemoryContext context(98);
    ptemp->fullName.strFullName.SetString(buffer);
  }
  BSTSingletonSDMBase_pinstanceS_TESDataHandler->AddFormToDataHandler(ptemp);
  return ptemp;
}
}
}   // namespace ns_MagicItemCreationHelpers_CreateNewPotion

// @f4 0x140d15ce0  game/misc/BGSCreatedObjectManager.cpp:270
namespace ns_MagicItemCreationHelpers_DestroyCreatedItem {
class MagicItem
{
public:
    virtual ~MagicItem();
};

struct Entry
{
    MagicItem* object;
    int32_t refCount;
    int32_t pad0C;
};

extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
void TESDataHandler_ReleaseForm(void* registry, MagicItem* object);

template <class T>
struct Array : BSTArrayHeapAllocator, BSTArrayBase
{
    T& operator[](uint32_t index) { return ((T*)data)[index]; }
    void RemoveAt(uint32_t index)
    {
        uint32_t count = size - index - 1 < 1 ? size - index - 1 : 1;
        MoveItems(data, index, size - count, count, sizeof(T));
        --size;
    }
};

struct Owner
{
    Array<Entry> entries;

    void MagicItemCreationHelpers_DestroyCreatedItem(uint32_t index);
};

void Owner::MagicItemCreationHelpers_DestroyCreatedItem(uint32_t auiIndex)
{
    if (auiIndex < entries.size)
    {
        --entries[auiIndex].refCount;
        if (entries[auiIndex].refCount == 0)
        {
            TESDataHandler_ReleaseForm(BSTSingletonSDMBase_pinstanceS_TESDataHandler, entries[auiIndex].object);
            delete entries[auiIndex].object;
            entries[auiIndex].object = 0;
            entries.RemoveAt(auiIndex);
        }
    }
}
}   // namespace ns_MagicItemCreationHelpers_DestroyCreatedItem

// @f4 0x140d16020  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSCreatedObjectManager_lambda_e468f44f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSCreatedObjectManager_lambda_e468f44f_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSCreatedObjectManager_lambda_e468f44f_operator_call

// @f4 0x140d160a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSCreatedObjectManager_lambda_71d0c5a9_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSCreatedObjectManager_lambda_71d0c5a9_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSCreatedObjectManager_lambda_71d0c5a9_operator_call

// @f4 0x140d16130  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSCreatedObjectManager_lambda_8ddc2b65_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSCreatedObjectManager_lambda_8ddc2b65_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSCreatedObjectManager_lambda_8ddc2b65_operator_call

// @f4 0x140d16150  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSCreatedObjectManager_lambda_8ddc2b65_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSCreatedObjectManager_lambda_8ddc2b65_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_BGSCreatedObjectManager_lambda_8ddc2b65_helper_func_cdecl

// @f4 0x140d16180  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSCreatedObjectManager_lambda_892cd199_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSCreatedObjectManager_lambda_892cd199_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSCreatedObjectManager_lambda_892cd199_operator_call

// @f4 0x140d161d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSCreatedObjectManager_lambda_892cd199_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSCreatedObjectManager_lambda_892cd199_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSCreatedObjectManager_lambda_892cd199_helper_func_cdecl

// @f4 0x140d163f0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSCreatedObjectManager {
struct CreatedMagicItemData { uint64_t a; uint64_t b; };

struct ScatterEntry {
    uint32_t key;
    CreatedMagicItemData val;
    ScatterEntry* next;
};

struct OutFunctor {
    CreatedMagicItemData* outVal;
};

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterEntry* sentinel;

    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint32_t& key, OutFunctor& out);
};

// Removes a matching key from a scatter table bucket chain.
// src: PC_PDB_2019 0x140d163f0
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t& arKey, OutFunctor& arFunctor) {
    bool removed = false;
    if (apTable) {
        ScatterEntry* cur = &apTable[auiHashValue & (capacity - 1)];
        if (cur->next) {
            uint32_t k = arKey;
            ScatterEntry* prev = 0;
            do {
                if (cur->key == k) {
                    removed = true;
                    *arFunctor.outVal = cur->val;
                    ScatterEntry* next = cur->next;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->next = 0;
                    } else {
                        cur->next = 0;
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSCreatedObjectManager

// @f4 0x140d164d0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_MagicItem_BSTSetKeyValuePolicy {
struct ScatterTableEntry
{
    uint64_t key;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint64_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_MagicItem_BSTSetKeyValuePolicy

// @f4 0x140d165f0  bscore/bstarrayalg.h:197
namespace ns_Find_BGSCreatedObjectManager {
struct Entry
{
    uint8_t unknown000[0x10];
};

struct Object
{
    Entry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t Find_BGSCreatedObjectManager(Object* arArray, void** arValue, uint32_t aiStartIndex, bool (*arFunctor)(Entry*, void*))
{
    uint32_t count = arArray->count;
    uint32_t result = -1;
    for (uint32_t index = aiStartIndex; index < count && result == -1; ++index)
    {
        if (arFunctor(&arArray->entries[index], *arValue))
            result = index;
    }
    return result;
}
}   // namespace ns_Find_BGSCreatedObjectManager

// @f4 0x140d16660  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_BGSCreatedObjectManager {
struct TESForm {
    virtual void* Destroy(int flags);
};

struct Item {
    TESForm* obj;
    uint64_t other;
};

class ItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Item* begin() const { return empty() ? 0 : static_cast<Item*>(data); }
    Item* end() const { return empty() ? 0 : static_cast<Item*>(data) + size; }
};

extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
void TESDataHandler_ReleaseForm(void* a, void* b);

int BSTArray_ForEach_BGSCreatedObjectManager(ItemArray* arr)
{
    for (Item& it : *arr) {
        TESForm* o = it.obj;
        TESDataHandler_ReleaseForm(BSTSingletonSDMBase_pinstanceS_TESDataHandler, o);
        if (o) {
            o->Destroy(1);
        }
        it.obj = nullptr;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_BGSCreatedObjectManager

// @f4 0x140d166f0  bscore/bstset.h:95
namespace ns_BSTSetBase_ForEach_MagicItem {
void BSTScatterTableBase_ForEachImpl_MagicItem(void* self, void** value);

void BSTSetBase_ForEach_MagicItem(void* self, void* arFunctor)
{
    void* saved = arFunctor;
    BSTScatterTableBase_ForEachImpl_MagicItem((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_MagicItem

// @f4 0x140d16710  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_BGSCreatedObjectManager {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// A spell, enchantment or other magic item.  src: RTTI
class MagicItem : public TESForm {
};

// The data handler.  src: RTTI
class TESDataHandler {
public:
    // TESDataHandler::ReleaseForm  // src: modding community (Buffout 4 PDB)
    void TESDataHandler_ReleaseForm(TESForm* form);
};

// The TESDataHandler singleton.  src: reasoned
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// The data of a magic item the game made.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSCreatedObjectManager {
public:
    struct CreatedMagicItemData {
        MagicItem* item;
        uint32_t refCount;
    };
};

// A hash table: ids to the magic items the game made.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class CreatedItemTable {
public:
    struct Entry {
        uint32_t key;
        BGSCreatedObjectManager::CreatedMagicItemData value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<`anonymous_namespace'::FreeFunc>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_BGSCreatedObjectManager(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace {
// Releases and deletes each magic item the game made.  src: modding community (Buffout 4 PDB, name)
struct FreeFunc {
    void operator()(MagicItem* item)
    {
        BSTSingletonSDMBase_pinstanceS_TESDataHandler->TESDataHandler_ReleaseForm(item);
        delete item;
    }

    BSContainer::ForEachResult operator()(uint32_t& id, BGSCreatedObjectManager::CreatedMagicItemData& data)
    {
        MagicItem* item = data.item;
        BSTSingletonSDMBase_pinstanceS_TESDataHandler->TESDataHandler_ReleaseForm(item);
        delete item;
        return BSContainer::kContinue;
    }
};
}

// Calls the functor on each used entry until it says to stop.
template <>
void CreatedItemTable::BSTScatterTableBase_ForEachImpl_BGSCreatedObjectManager<FreeFunc>(FreeFunc& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BGSCreatedObjectManager

// @f4 0x140d167c0  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_MagicItem {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// A spell, enchantment or other magic item.  src: RTTI
class MagicItem : public TESForm {
};

// The data handler.  src: RTTI
class TESDataHandler {
public:
    // TESDataHandler::ReleaseForm  // src: modding community (Buffout 4 PDB)
    void TESDataHandler_ReleaseForm(TESForm* form);
};

// The TESDataHandler singleton.  src: reasoned
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// The data of a magic item the game made.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSCreatedObjectManager {
public:
    struct CreatedMagicItemData {
        MagicItem* item;
        uint32_t refCount;
    };
};

// A hash table: a set of magic items.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class MagicItemSet {
public:
    struct Entry {
        MagicItem* key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<MagicItem*,BSTScatterTableDefaultHashPolicy,BSTScatter  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_MagicItem(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace {
// Releases and deletes each magic item the game made.  src: modding community (Buffout 4 PDB, name)
struct FreeFunc {
    void operator()(MagicItem* item)
    {
        BSTSingletonSDMBase_pinstanceS_TESDataHandler->TESDataHandler_ReleaseForm(item);
        delete item;
    }

    BSContainer::ForEachResult operator()(uint32_t& id, BGSCreatedObjectManager::CreatedMagicItemData& data)
    {
        MagicItem* item = data.item;
        BSTSingletonSDMBase_pinstanceS_TESDataHandler->TESDataHandler_ReleaseForm(item);
        delete item;
        return BSContainer::kContinue;
    }
};
}

// BSTSetBase<...>::SetForEachShimFunctor: calls a set functor that returns nothing.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachShimFunctor {
    BSContainer::ForEachResult operator()(MagicItem*& key)
    {
        functor(key);
        return BSContainer::kContinue;
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void MagicItemSet::BSTScatterTableBase_ForEachImpl_MagicItem<SetForEachShimFunctor<FreeFunc>>(SetForEachShimFunctor<FreeFunc>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_MagicItem

// @f4 0x140d168d0  game/misc/BGSCreatedObjectManager.cpp:99
namespace ns_IndexForMatch {


extern "C" bool EffectItem_Compare(const EffectItem* apLeft, const EffectItem* apRight);

struct MagicItem
{
    uint8_t cBaseData[0x98];        // 0x00
    BSTArray<EffectItem*, BSTArrayHeapAllocator> EffectsA;  // 0x98

    const EffectItem* GetEffect(uint32_t auiIndex) const
    {
        return (auiIndex < EffectsA.size) ? static_cast<EffectItem* const*>(EffectsA.data)[auiIndex] : 0;
    }
};

namespace BGSCreatedObjectManager
{
    struct CreatedMagicItemData
    {
        MagicItem* pItem;           // 0x00
        void* pExtra;               // 0x08
    };
}

// Functor comparing a created magic item's effect list against the target effect array.
struct MatchEffectsLambda
{
    const BSTArray<EffectItem, BSTArrayHeapAllocator>& rEffects;

    bool operator()(const BGSCreatedObjectManager::CreatedMagicItemData& arData) const
    {
        MagicItem* pItem = arData.pItem;
        const BSTArray<EffectItem, BSTArrayHeapAllocator>& arEffects = rEffects;
        if (!pItem || arEffects.size != pItem->EffectsA.size)
            return false;
        bool bMatch = true;
        for (uint32_t i = 0; i < arEffects.size && bMatch; ++i)
        {
            const EffectItem* pOther = pItem->GetEffect(i);
            const EffectItem* pBase = static_cast<const EffectItem*>(arEffects.data);
            bMatch = !EffectItem_Compare(&pBase[i], pOther);
        }
        return bMatch;
    }
};

// src: PC_PDB_2019 0x140d168d0
unsigned int IndexForMatch(
    const BSTArray<BGSCreatedObjectManager::CreatedMagicItemData, BSTArrayHeapAllocator>& arArray,
    MatchEffectsLambda aFunc)
{
    uint32_t uiResult = 0xFFFFFFFFu;
    for (uint32_t i = 0; i < arArray.size; ++i)
    {
        if (aFunc(static_cast<const BGSCreatedObjectManager::CreatedMagicItemData*>(arArray.data)[i]))
        {
            uiResult = i;
            break;
        }
    }
    return uiResult;
}
}   // namespace ns_IndexForMatch

// @f4 0x140d169a0  bscore/BSTScatterTable.h:962
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSTScatterTableBase_KillTable_BGSCreatedObjectManager(uint8_t* self, void (*fn)(void*, void*), bool freeTable) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 24) != nullptr) {
                fn(table, table + 8);
                *reinterpret_cast<void**>(table + 24) = nullptr;
            }
            table += 32;
        }
        if (freeTable) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}

// @f4 0x140d16a60  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_MagicItem_BSTSetKeyValuePolicy {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t EntryPages_Root_pVoidPrev;
    uint64_t EntryPages_Root_pVoidNext;
    Entry* entries;
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_MagicItem_BSTSetKeyValuePolicy(EntryTable* table, void (*aFunctor)(Entry*, Entry*), bool abFreeMemory)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    aFunctor(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_MagicItem_BSTSetKeyValuePolicy

// @f4 0x140d16b20  game/misc/BGSCreatedObjectManager.cpp:64
namespace ns_FreeFunc_RunOn_BSTArray {
struct TemporaryArrayStorage
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern void BSTArray_ForEach_BGSCreatedObjectManager(TemporaryArrayStorage* array, void* owner);

// src: reasoned name; processes a temporary array and releases any remaining allocation.
void ProcessAndReleaseTemporaryArray(void* owner, TemporaryArrayStorage* arContainer)
{
    BSTArray_ForEach_BGSCreatedObjectManager(arContainer, owner);
    if (arContainer->allocator.data) {
        arContainer->allocator.Deallocate();
        arContainer->base.size = 0;
    }
}
}   // namespace ns_FreeFunc_RunOn_BSTArray

// @f4 0x140d16b50  game/misc/BGSCreatedObjectManager.cpp:64
#pragma push_macro("LocalMemoryManager")
namespace ns_FreeFunc_RunOn_BSTHashMap {
// addr: 0x140d16b50
// src: reasoned from PC_PDB_2019 0x140d16b50

#define LocalMemoryManager MemoryManager

class LocalMemoryManager;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern LocalMemoryManager MemoryManager_Instance_cbuffer;

class LocalMemoryManager
{
public:
    static LocalMemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer;
    }
    void Deallocate(void* apMemory, bool abAligned);


protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);
};

inline void Free(void* apMemory)
{
    LocalMemoryManager::GetSingleton().Deallocate(apMemory, false);
}

struct CreatedMagicItemData
{
    uint8_t unk00[0x10];
};

struct Entry
{
    uint32_t uiKey;
    uint32_t pad04;
    CreatedMagicItemData value;
    Entry* pNext;

    void BSTScatterTableKernel_NoOpFunctor_BGSCreatedObjectManager(CreatedMagicItemData* apValue);
};

struct FreeFunc;

struct ScatterTable
{
    void BSTScatterTableBase_ForEachImpl_BGSCreatedObjectManager(FreeFunc* apFunc);

    uint32_t pad00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint8_t unk10[0x20 - 0x10];
    Entry* pEntries;
};

struct HashMap
{
    uint8_t unk00[8];
    ScatterTable table;
};

struct FreeFunc
{
    void FreeFunc_RunOn(HashMap& arContainer);
};

void FreeFunc::FreeFunc_RunOn(HashMap& arContainer)
{
    ScatterTable& t = arContainer.table;
    t.BSTScatterTableBase_ForEachImpl_BGSCreatedObjectManager(this);
    if (t.pEntries)
    {
        uint32_t i = t.uiCapacity;
        Entry* p = t.pEntries;
        while (i)
        {
            --i;
            if (p->pNext)
            {
                p->BSTScatterTableKernel_NoOpFunctor_BGSCreatedObjectManager(&p->value);
                p->pNext = 0;
            }
            ++p;
        }
        Free(t.pEntries);
        t.pEntries = 0;
        t.uiCapacity = 0;
    }
    else
    {
        t.uiCapacity = 0;
    }
    t.uiFree = 0;
    t.uiLastFree = 0;
}
}   // namespace ns_FreeFunc_RunOn_BSTHashMap
#pragma pop_macro("LocalMemoryManager")

// @f4 0x140d16c00  game/misc/BGSCreatedObjectManager.cpp:64
namespace ns_FreeFunc_RunOn_BSTSet_MagicItem_BSTScatterTableDefaultHashPolicy {
extern "C" void BSTScatterTableBase_ForEachImpl_MagicItem(void* self, void* value);
extern "C" void BSTScatterTableKernel_NoOpFunctor_MagicItem_BSTSetKeyValuePolicy(void* self, void* value);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[4];
    uint32_t unk04;
    uint8_t unk08[4];
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* unk20;
};

extern "C" void FreeFunc_RunOn_BSTSet_MagicItem_BSTScatterTableDefaultHashPolicy(Cls* self, void* arContainer)
{
    uint8_t* rbp = reinterpret_cast<uint8_t*>(arContainer) + 8;
    void* local = self;
    BSTScatterTableBase_ForEachImpl_MagicItem(rbp, &local);
    void* rbx = *reinterpret_cast<void**>(rbp + 0x20);
    if (rbx != nullptr) {
        uint32_t edi = *reinterpret_cast<uint32_t*>(rbp + 4);
        if (edi != 0) {
            do {
                --edi;
                if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 8) != nullptr) {
                    BSTScatterTableKernel_NoOpFunctor_MagicItem_BSTSetKeyValuePolicy(rbx, rbx);
                    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 8) = nullptr;
                }
                rbx = reinterpret_cast<uint8_t*>(rbx) + 0x10;
            } while (edi != 0);
        }
        rbx = *reinterpret_cast<void**>(rbp + 0x20);
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
        *reinterpret_cast<void**>(rbp + 0x20) = nullptr;
    }
    *reinterpret_cast<uint64_t*>(rbp + 4) = 0;
    *reinterpret_cast<uint32_t*>(rbp + 0xc) = 0;
}
}   // namespace ns_FreeFunc_RunOn_BSTSet_MagicItem_BSTScatterTableDefaultHashPolicy

// @f4 0x140d16cc0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSCreatedObjectManager_CreatedMagicItemData_NoOpPreviousValueFunctor {
typedef uint32_t Key;
struct Val { uint64_t a; uint64_t b; };
struct Entry { Key key; uint32_t pad04; Val val; Entry* next; };

extern "C" {
    Entry* BSTScatterTableKernel_GetNewEntry_BGSCreatedObjectManager(void* table, Entry* entries);
    void BSCRC32_GenerateCRC_2(uint32_t* outHash, Key key, uint32_t seed);
}

static inline void FillEntry(Entry* dst, Key key, const Val& val, Entry* nxt) {
    dst->key = key;
    dst->val = val;
    dst->next = nxt;
}

struct Table {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry* sentinel;

    // Inserts key-value entry into scatter table, resolving bucket collisions via free-list.
    // src: reasoned name
    bool Insert(Entry* entries, uint32_t hash, const Key& key, const Val& val);
};

bool Table::Insert(Entry* entries, uint32_t auiHashValue, const Key& aKey, const Val& aValue) {
    bool inserted = false;
    if (entries) {
        Entry* slot = &entries[(capacity - 1) & auiHashValue];
        Key k = aKey;
        if (!slot->next) {
            FillEntry(slot, k, aValue, sentinel);
            --freeCount;
            inserted = true;
        } else {
            Entry* cur = slot;
            bool found = false;
            do {
                if (cur->key == k) {
                    cur->val = aValue;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                Entry* spare = BSTScatterTableKernel_GetNewEntry_BGSCreatedObjectManager(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC_2(&homeHash, slot->key, 0);
                    Entry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        FillEntry(spare, aKey, aValue, slot->next);
                        slot->next = spare;
                    } else {
                        Entry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(Entry), slot, sizeof(Entry));
                        prev->next = spare;
                        FillEntry(slot, aKey, aValue, sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSCreatedObjectManager_CreatedMagicItemData_NoOpPreviousValueFunctor

// @f4 0x140d16e60  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_MagicItem_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor {
struct ScatterEntry {
    uint64_t key;
    ScatterEntry* next;

    ScatterEntry(const uint64_t& newKey, ScatterEntry* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_MagicItem_BSTSetKeyValuePolicy(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert 8-byte key into scatter set without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint64_t* key);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_MagicItem_BSTSetKeyValuePolicy(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_MagicItem_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor

// @f4 0x140d16f90  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSCreatedObjectManager {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSCreatedObjectManager_CreatedMagicItemData_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BGSCreatedObjectManager(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BGSCreatedObjectManager(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSCreatedObjectManager_CreatedMagicItemData_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BGSCreatedObjectManager(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSCreatedObjectManager

// @f4 0x140d17020  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_MagicItem_BSTSetKeyValuePolicy_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_MagicItem_BSTSetKeyValuePolicy(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_MagicItem_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_MagicItem_BSTSetKeyValuePolicy_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_MagicItem_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_MagicItem_BSTSetKeyValuePolicy(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_MagicItem_BSTSetKeyValuePolicy_BSTScatterTableKernel

// @f4 0x140d170b0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BGSCreatedObjectManager {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BGSCreatedObjectManager(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BGSCreatedObjectManager

// @f4 0x140d170d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_ctor_BGSCreatedObjectManager {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_EffectItem_BSTArrayHeapAllocator_ctor_BGSCreatedObjectManager(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_ctor_BGSCreatedObjectManager

// @f4 0x140d173a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BGSCreatedObjectManager {
struct BGSCreatedObjectManager_CreatedMagicItemData;  // BGSCreatedObjectManager::CreatedMagicItemData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSCreatedObjectManager::CreatedMagicItemData, BSTArrayHeapAllocator>
struct BGSCreatedObjectManager_CreatedMagicItemDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BGSCreatedObjectManager();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSCreatedObjectManager_CreatedMagicItemDataArray::BSTArray_dtor_BGSCreatedObjectManager()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BGSCreatedObjectManager

// @f4 0x140d173e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_dtor_BGSCreatedObjectManager {
extern void EffectItem_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_EffectItem_BSTArrayHeapAllocator_dtor_BGSCreatedObjectManager(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                EffectItem_dtor(data);
                data += 0x28;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_dtor_BGSCreatedObjectManager

// @f4 0x140d174c0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSCreatedObjectManager {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor_BGSCreatedObjectManager(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void BSTScatterTableBase_dtor_BGSCreatedObjectManager(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 24)) {
                BSTScatterTableKernel_NoOpFunctor_BGSCreatedObjectManager(entries, entries + 8);
                *reinterpret_cast<void**>(entries + 24) = nullptr;
            }
            entries += 32;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSCreatedObjectManager

// @f4 0x140d17580  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_MagicItem_BSTSetKeyValuePolicy {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_MagicItem_BSTSetKeyValuePolicy(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_MagicItem_BSTSetKeyValuePolicy(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_MagicItem_BSTSetKeyValuePolicy(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_MagicItem_BSTSetKeyValuePolicy

// @f4 0x140d17730  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_AlchemyItem {
uint8_t TESForm_IsCreated(char*);
void BGSCreatedObjectManager_IncrementRef(char*, char*);
void BGSCreatedObjectManager_DecrementRef(char*, char*);
extern char* BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTSmartPointer_operator_assign_AlchemyItem(char* self, char* apRhs)
{
    char* value1 = *reinterpret_cast<char**>(self);
    if (apRhs != value1) {
        if (apRhs != 0) {
            uint8_t result2 = TESForm_IsCreated(apRhs);
            if (result2 != 0) {
                uint8_t value3 = *((apRhs + 0x1A));
                if (value3 == 0x30) {
                    char* value4 = BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;
                    BGSCreatedObjectManager_IncrementRef(value4, apRhs);
                }
            }
        }
        *reinterpret_cast<char**>(self) = apRhs;
        if (value1 != 0) {
            uint8_t result8 = TESForm_IsCreated(value1);
            if (result8 != 0) {
                uint8_t value9 = *((value1 + 0x1A));
                if (value9 == 0x30) {
                    char* value10 = BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;
                    BGSCreatedObjectManager_DecrementRef(value10, value1);
                }
            }
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_AlchemyItem

// @f4 0x140d178c0  bscore/bstset.h:136
namespace ns_BSTSetBase_SetForEachShimFunctor_FreeFunc_operator_call {
extern "C" void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern "C" void TESDataHandler_ReleaseForm(void* self, void* ptr);

extern "C" int32_t BSTSetBase_SetForEachShimFunctor_FreeFunc_operator_call(void* self, void** akKey)
{
    void* obj = *akKey;
    TESDataHandler_ReleaseForm(BSTSingletonSDMBase_pinstanceS_TESDataHandler, obj);
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*ReleaseFunc)(void*, int);
        ReleaseFunc release = reinterpret_cast<ReleaseFunc>(vtable[0]);
        release(obj, 1);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTSetBase_SetForEachShimFunctor_FreeFunc_operator_call

// @f4 0x140d17930  game/misc/BGSCreatedObjectManager.cpp:45
namespace ns_FreeFunc_operator_call_BGSCreatedObjectManager_CreatedMagicItemData {
extern "C" void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern "C" void TESDataHandler_ReleaseForm(void* self, void* ptr);

struct Cls {
    void* unk00;
};

extern "C" int FreeFunc_operator_call_BGSCreatedObjectManager_CreatedMagicItemData(Cls* self, void** arData)
{
    void* obj = *arData;
    void** saved = arData;
    TESDataHandler_ReleaseForm(BSTSingletonSDMBase_pinstanceS_TESDataHandler, obj);
    if (obj != nullptr) {
        typedef void (*Fn)(void*, int);
        delete reinterpret_cast<TESForm*>(obj);
    }
    *saved = nullptr;
    return BSContainer::Continue;
}
}   // namespace ns_FreeFunc_operator_call_BGSCreatedObjectManager_CreatedMagicItemData

// @f4 0x140d17980  game/misc/BGSCreatedObjectManager.cpp:53
namespace ns_FreeFunc_operator_call_uint {
extern "C" void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern "C" void TESDataHandler_ReleaseForm(void* a, void* b);

struct Cls {
    void* vtable;
};

extern "C" int FreeFunc_operator_call_uint(void* a, void* b, Cls** arData)
{
    Cls* obj = *arData;
    TESDataHandler_ReleaseForm(BSTSingletonSDMBase_pinstanceS_TESDataHandler, obj);
    if (obj != nullptr) {
        typedef void (*Fn)(void*, int);
        delete reinterpret_cast<TESForm*>(obj);
    }
    return BSContainer::Continue;
}
}   // namespace ns_FreeFunc_operator_call_uint

// @f4 0x140d179c0  game/misc/BGSCreatedObjectManager.cpp:36
namespace ns_FreeFunc_operator_call_TESForm {
extern "C" void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern "C" void TESDataHandler_ReleaseForm(void* self);

struct Vtbl {
    void (*fn00)(void* self, int flag);
};

struct Obj {
    Vtbl* vtable;
};

extern "C" int FreeFunc_operator_call_TESForm(void* a, Obj* apItem)
{
    TESDataHandler_ReleaseForm(BSTSingletonSDMBase_pinstanceS_TESDataHandler);
    if (apItem != nullptr) {
        Vtbl* vt = apItem->vtable;
        vt->fn00(apItem, 1);
    }
    return BSContainer::Continue;
}
}   // namespace ns_FreeFunc_operator_call_TESForm

// @f4 0x140d17a10
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSCreatedObjectManager {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field18;
};

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSCreatedObjectManager(Object* apObject, unsigned char apArg2)
{
    apObject->field18 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apObject, 0);
    }
    return apObject;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSCreatedObjectManager

// @f4 0x140d17a60
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_MagicItem_BSTSetKeyValuePolicy {
struct MemoryManager;

struct EventSink
{
    const void* dispatch;
    void* listener;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);

EventSink* BSTScatterTableEntry_scalar_deleting_dtor_MagicItem_BSTSetKeyValuePolicy(EventSink* sink, uint32_t deleteFlags)
{
    sink->listener = 0;
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, sink, false);
    }
    return sink;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_MagicItem_BSTSetKeyValuePolicy

// @f4 0x140d17ab0  game/misc/BGSCreatedObjectManager.h:48
extern "C" bool TESForm_IsCreated(void* self);
extern "C" void BGSCreatedObjectManager_IncrementRef(void* self, void* arg);
extern "C" void* BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;

extern "C" void* BGSCreatedObjectManager_BSTCreatedObjectSmartPointerPolicy_Acquire_AlchemyItem(void* self)
{
    if (self != nullptr) {
        if (TESForm_IsCreated(self)) {
            if (*(reinterpret_cast<uint8_t*>(self) + 0x1A) == 0x30) {
                BGSCreatedObjectManager_IncrementRef(BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager, self);
            }
        }
    }
    return self;
}

// @f4 0x140d17b40  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSCreatedObjectManager {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSCreatedObjectManager(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 32;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSCreatedObjectManager

// @f4 0x140d17b90  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_MagicItem_BSTSetKeyValuePolicy {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_MagicItem_BSTSetKeyValuePolicy(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_MagicItem_BSTSetKeyValuePolicy

// @f4 0x140d17d20  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BGSCreatedObjectManager {
struct BGSCreatedObjectManager_CreatedMagicItemData;  // BGSCreatedObjectManager::CreatedMagicItemData

// BSTArray<BGSCreatedObjectManager::CreatedMagicItemData, BSTArrayHeapAllocator>
struct BGSCreatedObjectManager_CreatedMagicItemDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSCreatedObjectManager_CreatedMagicItemDataArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BGSCreatedObjectManager

// @f4 0x140d17d50  bscore/BSTArray.inl:1188
namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_Clear_BGSCreatedObjectManager {
extern "C" void EffectItem_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_EffectItem_BSTArrayHeapAllocator_Clear(Arr* arr, bool abFreeMemory) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                EffectItem_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_Clear_BGSCreatedObjectManager

// @f4 0x140d17e20  bscore/BSTArray.inl:1313
namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_ConstructDefaultItems {
// EffectItem (40 bytes)
struct EffectItem {
    // EffectItem::EffectItem  // src: modding community (Buffout 4 PDB)
    void EffectItem_ctor_2();

    uint8_t bytes[40];
};

// BSTArray<EffectItem, BSTArrayHeapAllocator>
struct EffectItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t start, uint32_t count);  // BSTArray::ConstructDefaultItems  // src: modding community (Buffout 4 PDB)
};

// Default-constructs count items from start, in place (placement new: the address is tested for null first).
void EffectItemArray::ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    EffectItem* item = &static_cast<EffectItem*>(data)[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; i++) {
        if (item) {
            item->EffectItem_ctor_2();
        }
        ++item;
    }
}
}   // namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_ConstructDefaultItems

// @f4 0x140d17eb0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSCreatedObjectManager {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSCreatedObjectManager(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSCreatedObjectManager

// @f4 0x140d17ef0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_MagicItem_BSTSetKeyValuePolicy {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_MagicItem_BSTSetKeyValuePolicy(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_MagicItem_BSTSetKeyValuePolicy

// @f4 0x140d17f60  bscore/BSTArray.inl:1452
namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_DestructItems {
// EffectItem (40 bytes)
struct EffectItem {
    // EffectItem::~EffectItem  // src: modding community (Buffout 4 PDB)
    void EffectItem_dtor();

    uint8_t bytes[40];
};

// BSTArray<EffectItem, BSTArrayHeapAllocator>
struct EffectItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void EffectItemArray::DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    EffectItem* item = &static_cast<EffectItem*>(data)[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; i++) {
        item->EffectItem_dtor();
        ++item;
    }
}
}   // namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_DestructItems

// @f4 0x140d18150  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSCreatedObjectManager {
// Computes the hash of a 32-bit key into an out parameter.
extern void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);

// One slot of the hash table: a 4-byte key, a 16-byte value and the next
// slot in the same bucket.
struct HashEntry {
    uint32_t key;        // +0x00
    uint32_t hash;       // +0x04
    void*    first;      // +0x08
    void*    second;     // +0x10
    HashEntry* next;     // +0x18
};

struct HashTable {
    uint32_t size;       // +0x00
    uint32_t capacity;   // +0x04
    uint32_t freeCount;  // +0x08
    uint32_t unk0C;      // +0x0C
    HashEntry* end;      // +0x10
    uint32_t m_version;      // +0x18
    uint32_t m_mask;      // +0x1C
    HashEntry* entries;  // +0x20
};

struct CreatedMagicItemData {
    void* pCreatedItem;
    void* second;
};

bool BSTScatterTableBase_GetAtImpl_BGSCreatedObjectManager(HashTable* table, const uint32_t& aKey, CreatedMagicItemData* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->end);
        }
    }

    bool ok = found != 0;
    if (ok) {
        aValue->pCreatedItem = found->first;
        aValue->second = found->second;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSCreatedObjectManager

// @f4 0x140d181f0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSCreatedObjectManager {
struct Entry {
    uint64_t u0, u8, u10;
    Entry* next;
};
struct Table {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
};
Entry* BSTScatterTableKernel_GetNewEntry_BGSCreatedObjectManager(Table* t, Entry* apTable) {
    Entry* found = 0;
    if (t->freeCount) {
        uint32_t mask = t->cap - 1;
        do {
            t->cursor = (t->cursor - 1) & mask;
            Entry* e = &apTable[t->cursor];
            if (!e->next) {
                found = e;
            }
        } while (!found);
        t->freeCount--;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSCreatedObjectManager

// @f4 0x140d18240  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_MagicItem_BSTSetKeyValuePolicy {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_MagicItem_BSTSetKeyValuePolicy(HashTable* table, HashEntry* apTable)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &apTable[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_MagicItem_BSTSetKeyValuePolicy

// @f4 0x140d18290  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_BGSCreatedObjectManager {
// BSTScatterTableKernel_GetOccupied_BGSCreatedObjectManager: the first entry in [a_begin, a_end) whose pointer at +0x18 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_BGSCreatedObjectManager(Entry* apStart, Entry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BGSCreatedObjectManager

// @f4 0x140d182b0  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_MagicItem {
// BSTScatterTableKernel_GetOccupied_MagicItem: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_MagicItem(Entry* apStart, Entry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_MagicItem

// @f4 0x140d182d0  bscore/BSTScatterTable.h:217
namespace ns_BSTScatterTableKernel_HashToEntry_BGSCreatedObjectManager {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSCreatedObjectManager(TargetStruct* self, uint64_t apTable, uint32_t auiHashValue)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & auiHashValue);
    result <<= 5;
    result += apTable;

    return result;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BGSCreatedObjectManager

// @f4 0x140d182f0  bscore/BSTScatterTable.h:215
namespace ns_BSTScatterTableKernel_HashToEntry_BGSCreatedObjectManager_2 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSCreatedObjectManager_2(TargetStruct* self, uint64_t apTable, uint32_t auiHashValue)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & auiHashValue);
    result <<= 5;
    result += apTable;

    return result;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BGSCreatedObjectManager_2

// @f4 0x140d18310  bscore/BSTScatterTable.h:217
void *BSTScatterTableKernel_HashToEntry_MagicItem(const void *object, void *base, uint32_t mask) {
  const char *bytes = static_cast<const char *>(object);
  uint64_t index = (*reinterpret_cast<const uint32_t *>(bytes + 4) - 1) & mask;
  return static_cast<char *>(base) + index * 16;
}

// @f4 0x140d18330  bscore/BSTScatterTable.h:213
namespace ns_BSTScatterTableKernel_HashToIndex_BGSCreatedObjectManager {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BGSCreatedObjectManager(unsigned int* ring, unsigned int auiHashValue)
{
    return (ring[1] - 1) & auiHashValue;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_BGSCreatedObjectManager

// @f4 0x140d18340  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_MagicItem(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x140d18350  bscore/BSTScatterTable.h:701
struct Entry20
{
	void* pA;
	void* pB;
	void* pC;
	void* pD;
};

void BSTScatterTableKernel_InitializeTable_BGSCreatedObjectManager(char* apThis, Entry20* apEntries)
{
	if (!apEntries)
		return;
	for (int i = *reinterpret_cast<int*>(apThis + 4); i; --i, ++apEntries)
		apEntries->pD = 0;
}

// @f4 0x140d18370  bscore/BSTScatterTable.h:701
// One 0x10-byte slot of a BSTScatterTable: the stored value, then the chain link (null marks a free slot).
struct ScatterTableSlot16
{
    void* value;
    ScatterTableSlot16* next;
};

struct ScatterTableHeader
{
    unsigned int pad00;
    unsigned int capacity;
};

// src: reasoned name (marks every slot of a scatter table's entry block free)
void ScatterTable_ClearSlots(ScatterTableHeader* table, ScatterTableSlot16* slots)
{
    if (slots)
    {
        for (unsigned int i = table->capacity; i != 0; --i, ++slots)
            slots->next = 0;
    }
}

// @f4 0x140d18390  bscore/BSTArray.inl:1478
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize10(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(reinterpret_cast<BSTArrayHeapAllocator*>(array)->data, dest, source, count, 0x10);
}

// @f4 0x140d183c0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_MoveItems_BGSCreatedObjectManager {
struct EffectItem;  // EffectItem

// BSTArray<EffectItem, BSTArrayHeapAllocator>
struct EffectItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void EffectItemArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 40  /* sizeof(EffectItem) */);
}
}   // namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_MoveItems_BGSCreatedObjectManager

// @f4 0x140d183f0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSCreatedObjectManager {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSCreatedObjectManager()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSCreatedObjectManager

// @f4 0x140d18400  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_MagicItem_BSTSetKeyValuePolicy {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_MagicItem_BSTSetKeyValuePolicy()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_MagicItem_BSTSetKeyValuePolicy

// @f4 0x140d18410  bscore/BSTScatterTable.h:1615
namespace ns_BSTScatterTableDefaultKVStorage_QKey_BGSCreatedObjectManager {
// Identity accessor: hands the object pointer back unchanged.
void* BSTScatterTableDefaultKVStorage_QKey_BGSCreatedObjectManager(void* object)
{
    return object;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_BGSCreatedObjectManager

// @f4 0x140d18420  bscore/BSTScatterTable.h:77
// Identity accessor: hands the object pointer back unchanged.
void* BSTScatterTableEntry_QKey_BGSCreatedObjectManager(void* object)
{
    return object;
}

// @f4 0x140d18430  bscore/BSTScatterTable.h:77
namespace ns_BSTScatterTableEntry_MagicItem_MagicItem_BSTSetKeyValuePolicy_QKey {
// Identity accessor: hands the object pointer back unchanged.
void* BSTScatterTableEntry_MagicItem_MagicItem_BSTSetKeyValuePolicy_QKey(void* object)
{
    return object;
}
}   // namespace ns_BSTScatterTableEntry_MagicItem_MagicItem_BSTSetKeyValuePolicy_QKey

// @f4 0x140d18440  bscore/bstset.h:32
// Returns its argument unchanged; the identity accessor.
void* BSTSetKeyValuePolicy_MagicItem_MagicItem_QKey(void* object)
{
    return object;
}

// @f4 0x140d18450  bscore/bsthashmap.h:309
namespace ns_BSTHashMapBase_QSize_BGSCreatedObjectManager {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_BGSCreatedObjectManager(Obj* self) { return self->m_a - self->m_b; }
}   // namespace ns_BSTHashMapBase_QSize_BGSCreatedObjectManager

// @f4 0x140d18460  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_BGSCreatedObjectManager {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_BGSCreatedObjectManager(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_BGSCreatedObjectManager

// @f4 0x140d18470  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSCreatedObjectManager {
extern char BSTScatterTableKernel_deadbeef_BGSCreatedObjectManager;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BGSCreatedObjectManager() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BGSCreatedObjectManager() const
{
    return &BSTScatterTableKernel_deadbeef_BGSCreatedObjectManager;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSCreatedObjectManager

// @f4 0x140d18480  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_MagicItem {
extern char BSTScatterTableKernel_deadbeef_MagicItem_BSTSetKeyValuePolicy;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_MagicItem() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_MagicItem() const
{
    return &BSTScatterTableKernel_deadbeef_MagicItem_BSTSetKeyValuePolicy;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_MagicItem

// @f4 0x140d18490  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSCreatedObjectManager {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BGSCreatedObjectManager(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSCreatedObjectManager

// @f4 0x140d184a0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BGSCreatedObjectManager {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSCreatedObjectManager(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSCreatedObjectManager

// @f4 0x140d184b0  bscore/BSTScatterTable.h:78
// Returns its argument unchanged; the identity accessor.
void* BSTScatterTableEntry_MagicItem_MagicItem_BSTSetKeyValuePolicy_QValue(void* object)
{
    return object;
}

// @f4 0x140d184c0  bscore/bstset.h:33
void* BSTSetKeyValuePolicy_MagicItem_MagicItem_QValue(void* value)
{
    return value;
}

// @f4 0x140d184d0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSCreatedObjectManager {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_BGSCreatedObjectManager
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    void* value2;
    Entry_BSTScatterTableBase_Rehash_BGSCreatedObjectManager* next;
};

struct Table_BSTScatterTableBase_Rehash_BGSCreatedObjectManager
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_BGSCreatedObjectManager* entries;
};

void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSCreatedObjectManager(Table_BSTScatterTableBase_Rehash_BGSCreatedObjectManager* table, Entry_BSTScatterTableBase_Rehash_BGSCreatedObjectManager* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_BGSCreatedObjectManager* source);

void BSTScatterTableBase_Rehash_BGSCreatedObjectManager(Table_BSTScatterTableBase_Rehash_BGSCreatedObjectManager* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_BGSCreatedObjectManager* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_BGSCreatedObjectManager* entries = (Entry_BSTScatterTableBase_Rehash_BGSCreatedObjectManager*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BGSCreatedObjectManager), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_BGSCreatedObjectManager* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSCreatedObjectManager(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSCreatedObjectManager

// @f4 0x140d185e0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_MagicItem_BSTSetKeyValuePolicy {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_MagicItem_BSTSetKeyValuePolicy
{
    unsigned __int64 key;
    Entry_BSTScatterTableBase_Rehash_MagicItem_BSTSetKeyValuePolicy* next;
};

struct Table_BSTScatterTableBase_Rehash_MagicItem_BSTSetKeyValuePolicy
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_MagicItem_BSTSetKeyValuePolicy* entries;
};

void BSTScatterTableKernel_SetAt_MagicItem_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_MagicItem_BSTSetKeyValuePolicy* table, Entry_BSTScatterTableBase_Rehash_MagicItem_BSTSetKeyValuePolicy* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_MagicItem_BSTSetKeyValuePolicy* source);

void BSTScatterTableBase_Rehash_MagicItem_BSTSetKeyValuePolicy(Table_BSTScatterTableBase_Rehash_MagicItem_BSTSetKeyValuePolicy* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_MagicItem_BSTSetKeyValuePolicy* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_MagicItem_BSTSetKeyValuePolicy* entries = (Entry_BSTScatterTableBase_Rehash_MagicItem_BSTSetKeyValuePolicy*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_MagicItem_BSTSetKeyValuePolicy), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_MagicItem_BSTSetKeyValuePolicy* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_uint64(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_MagicItem_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_MagicItem_BSTSetKeyValuePolicy

// @f4 0x140d186f0  game/misc/BGSCreatedObjectManager.h:60
namespace ns_BGSCreatedObjectManager_BSTCreatedObjectSmartPointerPolicy_Release_AlchemyItem {
struct FormRegistry;

extern FormRegistry* BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;

bool TESForm_IsCreated(TESForm* form);
void BGSCreatedObjectManager_DecrementRef(FormRegistry* registry, TESForm* form);

// Hands a form of type 0x30 that passes the check to the registry.
void BGSCreatedObjectManager_BSTCreatedObjectSmartPointerPolicy_Release_AlchemyItem(TESForm* apPtr)
{
    if (apPtr && TESForm_IsCreated(apPtr) && apPtr->cFormType == 0x30)
        BGSCreatedObjectManager_DecrementRef(BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager, apPtr);
}
}   // namespace ns_BGSCreatedObjectManager_BSTCreatedObjectSmartPointerPolicy_Release_AlchemyItem

// @f4 0x140d18730  bscore/BSTArray.inl:1040
namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_Remove {
// BSTArray_EffectItem_BSTArrayHeapAllocator_Remove: removes `count` elements starting at `index` from an array of
// DualBufferContext.  This unit only needs the element size, not its fields.

struct DualBufferContext {
    uint8_t bytes[0x28];
};

void DestroyDualBufferContext(DualBufferContext* context);

struct DualBufferContextArray : BSTArrayHeapAllocator, BSTArrayBase {
};

void BSTArray_EffectItem_BSTArrayHeapAllocator_Remove(DualBufferContextArray* array, uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == array->size) {
        if (array->data) {
            DualBufferContext* item = static_cast<DualBufferContext*>(array->data);
            uint32_t n = array->size;
            for (uint32_t i = 0; i < n; ++i) {
                DestroyDualBufferContext(&item[i]);
            }
            array->size = 0;
        }
    } else {
        DualBufferContext* item = static_cast<DualBufferContext*>(array->data) + aiIndex;
        for (uint32_t i = 0; i < aiHowMany; ++i) {
            DestroyDualBufferContext(&item[i]);
        }
        array->MoveItems(array->data, aiIndex, aiIndex + aiHowMany, array->size - aiIndex - aiHowMany,
                         sizeof(DualBufferContext));
        array->size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_Remove

// @f4 0x140d187f0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_MagicItem {
struct ScatterTable64;
struct ScatterTableEntry64;

bool BSTScatterTableKernel_ConditionalRemoveAt_MagicItem_BSTSetKeyValuePolicy(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_MagicItem(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* aKey)
{
    RemovedEntry functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_MagicItem_BSTSetKeyValuePolicy(table, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_MagicItem

// @f4 0x140d18810  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_BGSCreatedObjectManager {
// BSTHashMapBase_RemoveAt_BGSCreatedObjectManager: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_BGSCreatedObjectManager(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_BGSCreatedObjectManager(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_BGSCreatedObjectManager(const uint32_t& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_BGSCreatedObjectManager(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_BGSCreatedObjectManager

// @f4 0x140d18870  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_BGSCreatedObjectManager {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_BGSCreatedObjectManager(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_BGSCreatedObjectManager(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_BGSCreatedObjectManager(a, apTable, auiHashValue, aKey, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_BGSCreatedObjectManager

// @f4 0x140d188a0  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSCreatedObjectManager {
// BSTScatterTableBase_RemoveAtImpl_BGSCreatedObjectManager: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_BGSCreatedObjectManager(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_BGSCreatedObjectManager(const uint32_t& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_BGSCreatedObjectManager(const uint32_t& aKey, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_BGSCreatedObjectManager(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSCreatedObjectManager

// @f4 0x140d18900  bscore/bstset.h:84
namespace ns_BSTSetBase_RemoveElement_MagicItem {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_MagicItem_BSTSetKeyValuePolicy(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTSetBase_RemoveElement_MagicItem(UnkOwner* owner, uint64_t* arElem)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *arElem, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_MagicItem_BSTSetKeyValuePolicy(table, table->unk20, hash, arElem, &result);
}
}   // namespace ns_BSTSetBase_RemoveElement_MagicItem

// @f4 0x140d18950  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BGSCreatedObjectManager(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 16);
    array->elements.size -= count;
}

// @f4 0x140d189b0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_MagicItem {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_MagicItem_BSTSetKeyValuePolicy(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_MagicItem(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_MagicItem_BSTSetKeyValuePolicy(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_MagicItem

// @f4 0x140d18a10  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSCreatedObjectManager {
struct SetEntry
{
    uint32_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSCreatedObjectManager(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSCreatedObjectManager

// @f4 0x140d18ba0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_MagicItem_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_MagicItem_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_MagicItem_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x140d18d40  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSCreatedObjectManager_2 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSCreatedObjectManager_CreatedMagicItemData_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BGSCreatedObjectManager(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BGSCreatedObjectManager_2(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BGSCreatedObjectManager_CreatedMagicItemData_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_BGSCreatedObjectManager(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSCreatedObjectManager_2

// @f4 0x140d18dd0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_MagicItem_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_MagicItem_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_MagicItem_BSTSetKeyValuePolicy(HashMap* map);

void BSTScatterTableBase_SetAtImpl_MagicItem_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_MagicItem_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_MagicItem_BSTSetKeyValuePolicy(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_MagicItem_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x140d18e60  bscore/BSTArray.inl:380
namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_SetSize {
// src: PC_PDB_2019 0x140d18e60


void EffectItem_dtor(EffectItem* apItem);
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiCount, uint32_t auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiMinCount, uint32_t auiFrontCount, uint32_t auiShiftCount, uint32_t auiBackCount, uint32_t auiItemSize);

template <class T, class Allocator>
class BSTArray;

void BSTArray_EffectItem_BSTArrayHeapAllocator_ConstructDefaultItems(BSTArray<EffectItem, BSTArrayHeapAllocator>* apArray, uint32_t auiStart, uint32_t auiCount);
void BSTArray_EffectItem_BSTArrayHeapAllocator_DestructItems(BSTArray<EffectItem, BSTArrayHeapAllocator>* apArray, uint32_t auiStart, uint32_t auiCount);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int aiNewSize);
};

template <>
bool BSTArray<EffectItem, BSTArrayHeapAllocator>::SetSize(unsigned int aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0)
    {
        EffectItem* items = static_cast<EffectItem*>(data);
        if (items)
        {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                EffectItem_dtor(&items[i]);
            size = 0;
        }
    }
    else if (aiNewSize == size)
    {
        bResult = true;
    }
    else if (aiNewSize > capacity)
    {
        if (capacity == 0)
            bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(EffectItem));
        else
            bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(EffectItem));
        if (bResult)
            BSTArray_EffectItem_BSTArrayHeapAllocator_ConstructDefaultItems(this, size, aiNewSize - size);
    }
    else if (aiNewSize < size)
    {
        BSTArray_EffectItem_BSTArrayHeapAllocator_DestructItems(this, aiNewSize, size - aiNewSize);
    }
    else
    {
        BSTArray_EffectItem_BSTArrayHeapAllocator_ConstructDefaultItems(this, size, aiNewSize - size);
    }
    if (bResult)
        size = aiNewSize;
    return bResult;
}
}   // namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_SetSize

// @f4 0x142a9e460  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSCreatedObjectManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSCreatedObjectManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSCreatedObjectManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSCreatedObjectManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSCreatedObjectManager

// @f4 0x142a9e470  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSCreatedObjectManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSCreatedObjectManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSCreatedObjectManager);
}

// @f4 0x142bd8e20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSCreatedObjectManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSCreatedObjectManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSCreatedObjectManager

// @f4 0x142bd8e30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSCreatedObjectManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSCreatedObjectManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSCreatedObjectManager
