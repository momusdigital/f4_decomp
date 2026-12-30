// Functions of game/misc/BGSCreatedObjectManager in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <string.h>
#include "BSTArray.h"
#include "shared/BSIntToType.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/MapEntry.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSSaveLoadGame.h"
#include "types/EffectSetting.h"
#include "shared/EffectItemData.h"
#include "shared/TESCondition.h"
#include "types/EffectItem.h"
#include "TESForm.h"

// @f4 0x140d14a80  game/misc/BGSCreatedObjectManager.cpp:654
namespace ns_BGSCreatedObjectManager_IncrementRef {
// src: PC_PDB_2019 0x140d14a80

namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint32_t val, uint32_t seed);
}

namespace BGSCreatedObjectManager {
struct CreatedMagicItemData {
    uint64_t m_unk00;
    uint32_t m_count;
    uint32_t m_pad0C;
};
}

template <class T> struct BSTScatterTableDefaultHashPolicy {};

template <class K, class V, class S>
struct BSTScatterTableEntry {
    K key;
    uint32_t pad04;
    V val;
    BSTScatterTableEntry* next;
};

template <class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits {};

typedef BSTScatterTableTraits<
    unsigned int,
    BGSCreatedObjectManager::CreatedMagicItemData,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<
        BSTScatterTableEntry<unsigned int, BGSCreatedObjectManager::CreatedMagicItemData, BSTScatterTableDefaultKVStorage>
    >,
    8
> CreatedMagicItemTraits;

typedef BSTScatterTableEntry<unsigned int, BGSCreatedObjectManager::CreatedMagicItemData, BSTScatterTableDefaultKVStorage> CreatedMagicItemEntry;

template <class Traits>
class BSTScatterTableBase {
private:
    void Rehash();
public:
    uint8_t m_unk00[0x28];
    void DoRehash() { Rehash(); }
};

template <class Traits>
class BSTScatterTableKernel {
public:
    struct NoOpPreviousValueFunctor {};

    template <class F>
    bool SetAt(CreatedMagicItemEntry* entries, unsigned int hash, const unsigned int& key, const BGSCreatedObjectManager::CreatedMagicItemData& val, F& functor);

    uint32_t m_unk00;
    uint32_t m_capacity;
    uint32_t m_freeCount;
    uint32_t m_pad0C;
    CreatedMagicItemEntry* m_sentinel;
    uint64_t m_unk18;
    CreatedMagicItemEntry* m_entries;

    bool FindEntry(uint32_t key, CreatedMagicItemEntry*& out) const {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        CreatedMagicItemEntry* found = 0;
        if (m_entries) {
            CreatedMagicItemEntry* cur = &m_entries[crc & (m_capacity - 1)];
            if (cur && cur->next) {
                do {
                    if (cur->key == key) {
                        found = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != m_sentinel);
            }
        }
        bool ok = (found != 0);
        if (ok) {
            out = found;
        }
        return ok;
    }

    void InsertOrUpdate(uint32_t key, const BGSCreatedObjectManager::CreatedMagicItemData& val) {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        uint32_t hash = crc;
        NoOpPreviousValueFunctor functor;
        if (!SetAt(m_entries, hash, key, val, functor)) {
            do {
                reinterpret_cast<BSTScatterTableBase<Traits>*>(this)->DoRehash();
            } while (!SetAt(m_entries, hash, key, val, functor));
        }
    }
};

struct TableWrapper {
    uint64_t m_unk00;
    BSTScatterTableKernel<CreatedMagicItemTraits> m_base;
};

class TESForm {
public:
    virtual ~TESForm();
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void vf05(); virtual void vf06(); virtual void InitializeData(); virtual void ClearData();
    virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm();
    virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast(); virtual void CheckSaveGame();
    virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame();
    virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim();
    virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous();
    virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject(); virtual void GetOnLocalMap();
    virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete();
    virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem();
    virtual void IsWater(); virtual void vf50(); virtual void vf51(); virtual void GetRefCount();
    virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup(); virtual void CreateGroupData();
    virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID(); virtual void IsParentForm();
    virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate();
    virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl();
    virtual void GetDesirability(); virtual void IsBoundAnimObject(); virtual void GetWaterType(); virtual void IsAutoCalc();
    virtual void SetAutoCalc(); virtual void vf78(); virtual void UnClone3D(); virtual void IsMarker();
    virtual void IsOcclusionMarker(); virtual void vf82(); virtual void IncRef(); virtual void DecRef();
    virtual void LoadGraphics(); virtual void CreateInstanceData(); virtual void GetBaseInstanceData(); virtual void GetAttachedMarkersVisible();
    virtual void SetAttachedMarkersVisible(); virtual void QSupportsCountPerInstance(); virtual void SetObjectVoiceType(); virtual void GetObjectVoiceType();
    virtual void GetSoundForTag(); virtual void vf94(); virtual void vf95(); virtual void GetActivateText();
    virtual void CalculateDoFavor(); virtual void HandleRemoveItemFromContainer(); virtual void OnRemove3D(); virtual void OnCheckModels();
    virtual void OnCopyReference(); virtual void OnFinishScale(); virtual void GetSpellType(); virtual void SetCastingType();
    virtual void GetCastingType(); virtual void SetDelivery(); virtual void GetDelivery(); virtual void IsValidDelivery();
    virtual void GetFixedCastDuration(); virtual void GetRange(); virtual void IgnoreResistance(); virtual void IgnoreLOS();
    virtual void IsFood(); virtual void GetNoAbsorb(); virtual void GetNoDualCastModifications(); virtual void GetSkillUsageData();
    virtual bool IsEnchantment();
    uint8_t m_unk08[0x14 - 0x08];
    uint32_t m_formID;
};

class CreatedObjectManager {
public:
    void IncrementRef(TESForm* form);

    uint8_t m_unk00[0x38];
    TableWrapper m_tableA;
    TableWrapper m_tableB;
    uint8_t m_unk98[0xc8 - 0x98];
    BSSpinLock m_lock;
};

void CreatedObjectManager::IncrementRef(TESForm* apAlchItem) {
    if (!apAlchItem) {
        return;
    }
    BSAutoLock<BSSpinLock> guard(m_lock);
    TableWrapper* wrapper = apAlchItem->IsEnchantment() ? &m_tableB : &m_tableA;
    BSTScatterTableKernel<CreatedMagicItemTraits>* table = &wrapper->m_base;
    CreatedMagicItemEntry* found;
    if (table->FindEntry(apAlchItem->m_formID, found)) {
        BGSCreatedObjectManager::CreatedMagicItemData createdData = found->val;
        ++createdData.m_count;
        table->InsertOrUpdate(apAlchItem->m_formID, createdData);
    }
}
}   // namespace ns_BGSCreatedObjectManager_IncrementRef

// @f4 0x140d14c30  game/misc/BGSCreatedObjectManager.cpp:677
namespace ns_BGSCreatedObjectManager_DecrementRef {
class MagicItem;
class TESBoundObject;

extern void BSCRC32_GenerateCRC_2(unsigned int &aiCRC, unsigned int auiData, unsigned int aInitialValue);
extern void DeferredDeleter_Add_TESBoundObject(TESBoundObject *apObject);

struct CreatedMagicItemData {
  MagicItem *createdItem;
  union {
    unsigned int count;
    unsigned long long tail;
  };
};
struct MapEntry {
  unsigned int key;
  CreatedMagicItemData value;
  MapEntry *next;
};
struct MapKernel {
  unsigned int flags, capacity, freeCount, freeIndex;
  MapEntry *sentinel;
  void *allocator;
  MapEntry *entries;
};
extern bool BSTScatterTableKernel_SetAt_BGSCreatedObjectManager_CreatedMagicItemData_NoOpPreviousValueFunctor(MapKernel *self, MapEntry *apTable, unsigned int auiHashValue, unsigned int const &aKey, CreatedMagicItemData const &aValue, NoOpPreviousValueFunctor &arPreviousValueHandler);
extern void BSTScatterTableBase_Rehash_BGSCreatedObjectManager(MapKernel *self);

struct MapTable {
  void *pad;
  MapKernel kernel;
};

struct AlchemyItem {
  void **vtbl;
  char pad[0xc];
  unsigned int formID;
  bool IsPoison() { return ((bool (*)(AlchemyItem *))vtbl[0x3a8 / 8])(this); }
};

class BGSCreatedObjectManager {
public:
  void *singleton;
  char arrays[0x30];
  MapTable Potions;
  MapTable Poisons;
  char QueuedDeleteMagicItems[0x30];
  BSSpinLock DataLock;

  void DecrementRef(AlchemyItem *apAlchItem);
};

static __forceinline bool Find(MapKernel *k, unsigned int key, CreatedMagicItemData &out) {
  unsigned int hash;
  BSCRC32_GenerateCRC_2(hash, key, 0);
  MapEntry *found = 0;
  if (k->entries) {
    MapEntry *e = k->entries + (hash & (k->capacity - 1));
    if (e && e->next) {
      do {
        if (e->key == key) {
          found = e;
          break;
        }
        e = e->next;
      } while (e && e != k->sentinel);
    }
  }
  bool valid = found != 0;
  if (valid)
    { unsigned long long t = found->value.tail; MagicItem *i = found->value.createdItem; out.tail = t; out.createdItem = i; }
  return valid;
}

static __forceinline void Remove(MapKernel *k, unsigned int key, CreatedMagicItemData &out, MagicItem *&item) {
  unsigned int hash;
  BSCRC32_GenerateCRC_2(hash, key, 0);
  if (!k->entries)
    return;
  MapEntry *e = k->entries + (hash & (k->capacity - 1));
  if (!e->next)
    return;
  MapEntry *prev = 0;
  do {
    if (e->key == key) {
      MapEntry *next = e->next;
      unsigned long long t = e->value.tail;
      MagicItem *i = e->value.createdItem;
      out.tail = t;
      out.createdItem = i;
      item = i;
      if (next == k->sentinel) {
        if (prev)
          prev->next = k->sentinel;
        e->next = 0;
        ++k->freeCount;
      } else {
        e->next = 0;
        memcpy_s(e, sizeof(MapEntry), next, sizeof(MapEntry));
        next->next = 0;
        ++k->freeCount;
      }
      return;
    }
    prev = e;
    e = e->next;
  } while (e != k->sentinel);
}

// src: PC_PDB_2019 0x140d14c30
void BGSCreatedObjectManager::DecrementRef(AlchemyItem *apAlchItem) {
  if (!apAlchItem)
    return;
  BSAutoLock<BSSpinLock> lock(DataLock);
  MapTable *table = apAlchItem->IsPoison() ? &Poisons : &Potions;
  MapKernel *kernel = &table->kernel;
  CreatedMagicItemData createdData;
  if (Find(kernel, apAlchItem->formID, createdData)) {
    MagicItem *item = createdData.createdItem;
    if (--createdData.count == 0) {
      Remove(kernel, apAlchItem->formID, createdData, item);
      DeferredDeleter_Add_TESBoundObject((TESBoundObject *)item);
    } else {
      unsigned int key = apAlchItem->formID;
      unsigned int hash;
      BSCRC32_GenerateCRC_2(hash, key, 0);
      unsigned int hashValue = hash;
      NoOpPreviousValueFunctor handler;
      while (!BSTScatterTableKernel_SetAt_BGSCreatedObjectManager_CreatedMagicItemData_NoOpPreviousValueFunctor(kernel, kernel->entries, hashValue, key, createdData, handler))
        BSTScatterTableBase_Rehash_BGSCreatedObjectManager(kernel);
    }
  }
}
}   // namespace ns_BGSCreatedObjectManager_DecrementRef

// @f4 0x140d15450  game/misc/BGSCreatedObjectManager.cpp:469
namespace ns_BGSCreatedObjectManager_LoadPotion {
class TESForm;
extern bool BGSLoadGameBuffer_LoadFormID(BGSLoadGameBuffer*, unsigned&);
extern void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer*, void*, unsigned, unsigned);
extern unsigned BGSLoadGameBuffer_LoadVariableSizedValue(BGSLoadGameBuffer*);

struct EffectItem {
    char effectData[16];
    EffectSetting* baseEffect;
    char conditions[16];
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
extern bool BSTArray_EffectItem_BSTArrayHeapAllocator_SetSize(void*, unsigned);
extern void EffectItem_LoadGame(EffectItem*, BGSLoadGameBuffer*);
extern void EffectItem_dtor(EffectItem*);
extern bool EffectItem_Compare(EffectItem const*, EffectItem const*);

struct EffectArray : BSTArrayHeapAllocator, BSTArrayBase {
    EffectArray() { BSTArrayHeapAllocator_ctor(this); BSTArrayBase_ctor(this); }
    EffectItem* items() const { return static_cast<EffectItem*>(data); }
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
    ~EffectArray() {
        EffectItem* item = items();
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
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct FormDispatch {
    void (*other[65])();
    void (*setFormID)(TESForm*, unsigned, bool);
};
class TESForm {
public:
    FormDispatch* methods;
    char record[12];
    unsigned formID;
    unsigned short flags;
    unsigned char formType;
};
class AlchemyItem : public TESForm {
public:
    char magicData[0x98 - 0x20];
    EffectItem** effects;
    unsigned __int64 allocation;
    unsigned effectCount;
    EffectItem* effect(unsigned index) const { return index < effectCount ? effects[index] : 0; }
};
extern TESForm* TESForm_GetFormByNumericID(unsigned);
extern void BSCRC32_GenerateCRC_uint64(unsigned&, unsigned __int64, unsigned);
extern void BSCRC32_GenerateCRC_2(unsigned&, unsigned, unsigned);
extern void BGSSaveLoadGame_ClearForm(BGSSaveLoadGame*, TESForm*);
extern void BGSSaveLoadGame_ClearChanges(BGSSaveLoadGame*, unsigned);
extern AlchemyItem* MagicItemCreationHelpers_CreateNewPotion(const EffectArray&, bool);
extern BGSSaveLoadGame* pSaveLoadGame;

struct CreatedMagicItemData {
    AlchemyItem* item;
    unsigned useCount;
};
struct MapKernel;
extern bool BSTScatterTableKernel_SetAt_BGSCreatedObjectManager_CreatedMagicItemData_NoOpPreviousValueFunctor(MapKernel*, MapEntry*, unsigned, unsigned const&, CreatedMagicItemData const&, NoOpPreviousValueFunctor&);
extern void BSTScatterTableBase_Rehash_BGSCreatedObjectManager(MapKernel*);
struct MapKernel {
    unsigned flags, capacity, freeCount, freeIndex;
    MapEntry* sentinel;
    void* allocator;
    MapEntry* entries;
    __forceinline void set(const unsigned& key, const CreatedMagicItemData& value) {
        unsigned crc;
        BSCRC32_GenerateCRC_2(crc, key, 0);
        unsigned hash = crc;
        NoOpPreviousValueFunctor handler;
        while (!BSTScatterTableKernel_SetAt_BGSCreatedObjectManager_CreatedMagicItemData_NoOpPreviousValueFunctor(this, entries, hash, key, value, handler))
            BSTScatterTableBase_Rehash_BGSCreatedObjectManager(this);
    }
};
struct SetEntry {
    TESForm* item;
    SetEntry* next;
};
struct DeleteSet {
    void* policy;
    unsigned flags, capacity, freeCount, freeIndex;
    SetEntry* sentinel;
    void* allocator;
    SetEntry* entries;
    __forceinline void remove(TESForm* form) {
        unsigned hash;
        BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<unsigned __int64>(form), 0);
        if (!entries)
            return;
        SetEntry* entry = entries + (hash & (capacity - 1));
        if (!entry->next)
            return;
        SetEntry* previous = 0;
        do {
            if (entry->item == form) {
                SetEntry* next = entry->next;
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
struct PotionTable {
    void* policy;
    MapKernel kernel;
};
class BGSCreatedObjectManager {
    char enchantmentArrays[0x38];
    PotionTable Potions, Poisons;
    DeleteSet QueuedDeleteMagicItems;
    __forceinline void remember(AlchemyItem* item, unsigned count, bool poison) {
        if (poison) {
            unsigned key = item->formID;
            CreatedMagicItemData value = {item, count};
            Poisons.kernel.set(key, value);
        } else {
            unsigned key = item->formID;
            CreatedMagicItemData value = {item, count};
            Potions.kernel.set(key, value);
        }
    }
protected:
    void LoadPotion(BGSLoadGameBuffer* apLoadGameBuffer, bool abPoison);
};

// src: PC_PDB_2019 0x140d15450
void BGSCreatedObjectManager::LoadPotion(BGSLoadGameBuffer* apLoadGameBuffer, bool abPoison) {
    unsigned iid = 0, uiusecount = 0;
    EffectArray effectdataA;
    BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, iid);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &uiusecount, sizeof(uiusecount), sizeof(uiusecount));
    unsigned count = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    BSTArray_EffectItem_BSTArrayHeapAllocator_SetSize(&effectdataA, count);
    for (unsigned i = 0; i < count; ++i) {
        EffectItem_LoadGame(effectdataA.items() + i, apLoadGameBuffer);
        if (!effectdataA.items()[i].baseEffect) {
            effectdataA.erase(i);
            --i;
            --count;
        }
    }
    TESForm* form = TESForm_GetFormByNumericID(iid);
    if (form) {
        if (form->formType == 0x30) {
            AlchemyItem* potion = static_cast<AlchemyItem*>(form);
            if (effectdataA.size == potion->effectCount) {
                bool equal = true;
                for (unsigned i = 0; i < effectdataA.size && equal; ++i)
                    equal = !EffectItem_Compare(effectdataA.items() + i, potion->effect(i));
                if (equal) {
                    QueuedDeleteMagicItems.remove(potion);
                    remember(potion, uiusecount, abPoison);
                    return;
                }
            }
        }
        BGSSaveLoadGame_ClearForm(pSaveLoadGame, form);
    }
    BGSSaveLoadGame_ClearChanges(pSaveLoadGame, iid);
    AlchemyItem* potion = MagicItemCreationHelpers_CreateNewPotion(effectdataA, abPoison);
    potion->methods->setFormID(potion, iid, true);
    remember(potion, uiusecount, abPoison);
}
}   // namespace ns_BGSCreatedObjectManager_LoadPotion

// @f4 0x140d15db0  game/misc/BGSCreatedObjectManager.cpp:332
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_MagicItemCreationHelpers_AddCreatedItem {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140d15db0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method and layout names of the stand-in types; untouched ranges are gaps named by their offset)






template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    T GetAt(unsigned int auiIndex) const { return auiIndex < size ? static_cast<const T*>(this->QBuffer())[auiIndex] : T(); }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }
    T& operator[](unsigned int auiIndex) { return this->QBuffer()[auiIndex]; }
};

class MagicItem : public TESForm
{
public:
    unsigned char unknown020[0x78];
    BSTArray<EffectItem*, BSTArrayHeapAllocator> listOfEffects;
    unsigned char unknown0b0[0x20];
};

class AlchemyItem : public MagicItem
{
public:
    unsigned char unknown0d0[0x110];
};

class BGSCreatedObjectManager;

extern BGSCreatedObjectManager* BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;  // the created-object manager instance pointer (src: PDB 1.10.155, pinstanceS of the singleton's QInstancePtr)

// src: PDB 1.10.155 (class BGSCreatedObjectManager: the nested data, the smart-pointer policy and the reference members)
class BGSCreatedObjectManager
{
public:
    struct CreatedMagicItemData
    {
        CreatedMagicItemData(MagicItem* apCreatedItem, unsigned int auiCount) : pCreatedItem(apCreatedItem), uiCount(auiCount) {}
        CreatedMagicItemData() : pCreatedItem(0), uiCount(0) {}

        MagicItem* pCreatedItem;
        unsigned int uiCount;
    };

    struct BSTCreatedObjectSmartPointerPolicy
    {
        static AlchemyItem* Acquire(AlchemyItem* apPtr)
        {
            if (apPtr && apPtr->IsCreated() && apPtr->cFormType == 0x30)
                BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager->IncrementRef(apPtr);
            return apPtr;
        }

        static void Release(AlchemyItem* apPtr)
        {
            if (apPtr && apPtr->IsCreated() && apPtr->cFormType == 0x30)
                BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager->DecrementRef(apPtr);
        }
    };

    void IncrementRef(AlchemyItem* apItem);
    void DecrementRef(AlchemyItem* apItem);

    unsigned char unknown000[0xd0];
};

// src: PDB 1.10.155 (class template BSTSmartPointer: the pointer, acquisition and release on assignment)
template <class T, class TPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(TPolicy::Acquire(apPtr)) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(TPolicy::Acquire(arOther.pPtr)) {}
    ~BSTSmartPointer() { TPolicy::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            TPolicy::Acquire(apPtr);
            pPtr = apPtr;
            TPolicy::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (this != &arOther)
        {
            T* pOldPtr = pPtr;
            pPtr = TPolicy::Acquire(arOther.pPtr);
            TPolicy::Release(pOldPtr);
        }
        return *this;
    }

    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    bool operator!() const { return !pPtr; }
    bool operator==(T* apPtr) const { return pPtr == apPtr; }
    bool operator!=(T* apPtr) const { return pPtr != apPtr; }
    void SetPtr(T* apPtr) { pPtr = apPtr; }

    T* pPtr;
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b107a0
    void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int auiInitialValue);
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the key and value and their accessors)
template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage
{
    const TLookup& QKey() const { return Key; }
    const TStored& QValue() const { return Value; }

private:
    TLookup Key;
    TStored Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage base and pNext)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};


// src: PDB 1.10.155 (namespace BSCRC32: the sized CRC helper)
namespace BSCRC32
{
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *&aData, aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<4>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *&aData, aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members and the nested functors; SetAt declared only, where the game's copy is)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct NoOpPreviousValueFunctor
    {
    };

    template <class TPrevFunc>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue, TPrevFunc& arPreviousValueHandler);

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the nested iterators, the table; Rehash declared only, where the game's copy is)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct ConstIterator
    {
        ConstIterator(EntryType* apTable, unsigned int auiSize) : pCurr(0), pEnd(0)
        {
            if (apTable)
            {
                pCurr = apTable;
                pEnd = apTable + auiSize;
                while (IsEmptySlot()) ++pCurr;
            }
        }
        ConstIterator(EntryType* apCurr, const EntryType* apEnd) : pCurr(apCurr), pEnd(apEnd) {}
        ~ConstIterator() {}
        bool IsEmptySlot() const { return pCurr < pEnd && pCurr->pNext == 0; }
        const EntryType* operator->() const { return pCurr; }
        bool operator!=(const ConstIterator& arOther) const { return pCurr != arOther.pCurr; }
        ConstIterator& operator++()
        {
            do { ++pCurr; } while (IsEmptySlot());
            return *this;
        }

        EntryType* pCurr;
        const EntryType* pEnd;
    };

    struct Iterator : public ConstIterator
    {
        Iterator(EntryType* apTable, unsigned int auiSize) : ConstIterator(apTable, auiSize) {}
        Iterator(EntryType* apCurr, const EntryType* apEnd) : ConstIterator(apCurr, apEnd) {}
        EntryType* operator->() const { return this->pCurr; }
        const Iterator& operator++()
        {
            ConstIterator::operator++();
            return *this;
        }
    };

    void GetValueImpl(const ConstIterator& arIter, ValueType& aValue) const
    {
        if (arIter.pCurr)
            aValue = arIter.pCurr->QValue();
    }

    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue)
    {
        unsigned int auiHashValue = this->Hash(aKey);
        typename BSTScatterTableKernel<TTraits>::NoOpPreviousValueFunctor aPreviousValueHandler;
        while (!this->SetAt(pTable, auiHashValue, aKey, aValue, aPreviousValueHandler))
        {
            Rehash();
        }
        return true;
    }

protected:
    ConstIterator BeginImpl() const { return ConstIterator(pTable, this->uiSize); }
    ConstIterator EndImpl() const { return ConstIterator(pTable ? pTable + this->uiSize : 0, pTable ? pTable + this->uiSize : 0); }
    Iterator BeginImpl() { return Iterator(pTable, this->uiSize); }
    Iterator EndImpl() { return Iterator(pTable ? pTable + this->uiSize : 0, pTable ? pTable + this->uiSize : 0); }

private:
    void Rehash();

protected:
    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases, SetAt and the iterators)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::TableType::Iterator Iterator;
    typedef typename TTraits::TableType::ConstIterator ConstIterator;

    bool SetAt(const typename TTraits::KeyType& aKey, const typename TTraits::ValueType& aValue) { return this->SetAtImpl(aKey, aValue); }
    void GetValue(const ConstIterator& arIter, typename TTraits::ValueType& aValue) const { this->GetValueImpl(arIter, aValue); }
    ConstIterator Begin() const { return this->BeginImpl(); }
    ConstIterator End() const { return this->EndImpl(); }
    ConstIterator begin() const { return this->BeginImpl(); }
    ConstIterator end() const { return this->EndImpl(); }
    Iterator Begin() { return this->BeginImpl(); }
    Iterator End() { return this->EndImpl(); }
    Iterator begin() { return this->BeginImpl(); }
    Iterator end() { return this->EndImpl(); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

namespace MagicItemCreationHelpers
{
    // src: PC_PDB_2019 0x140d15db0
    void AddCreatedItem(BSTSmartPointer<AlchemyItem, BGSCreatedObjectManager::BSTCreatedObjectSmartPointerPolicy>& aspCreatedItem,
                        BSTHashMap<unsigned int, BGSCreatedObjectManager::CreatedMagicItemData, BSTDefaultScatterTable>& arTargetMap,
                        const BSTArray<EffectItem, BSTArrayHeapAllocator>& arEffectDataA,
                        AlchemyItem* (*CreationFunc)(const BSTArray<EffectItem, BSTArrayHeapAllocator>&, bool),
                        bool abCreatonFuncBoolParam)
    {
        const BSTArray<EffectItem, BSTArrayHeapAllocator>& kEffects = arEffectDataA;  // Q14: the effect array bound as a local reference, kept for the bytes (589 B with it, 591 B without; the PDB lists no such local)
        AlchemyItem* pFoundItem = 0;
        BGSCreatedObjectManager::CreatedMagicItemData entryData;
        for (BSTHashMap<unsigned int, BGSCreatedObjectManager::CreatedMagicItemData, BSTDefaultScatterTable>::Iterator iter = arTargetMap.begin();
             iter != arTargetMap.end() && !pFoundItem;
             ++iter)
        {
            arTargetMap.GetValue(iter, entryData);
            MagicItem* pItem = entryData.pCreatedItem;
            if (pItem && kEffects.size == pItem->listOfEffects.size)
            {
                bool bMatches = true;
                for (unsigned int uiIndex = 0; uiIndex < kEffects.size && bMatches; ++uiIndex)
                    bMatches = !kEffects[uiIndex].Compare(pItem->listOfEffects.GetAt(uiIndex));
                if (bMatches)
                    pFoundItem = static_cast<AlchemyItem*>(pItem);
            }
        }

        if (!pFoundItem)
        {
            pFoundItem = CreationFunc(kEffects, abCreatonFuncBoolParam);
            unsigned int uiFormID = pFoundItem->iFormID;  // Q14: the created item's form id, kept for the bytes (589 B with it, 583 B without; the PDB lists no such local)
            BGSCreatedObjectManager::CreatedMagicItemData createdData(pFoundItem, 0);
            arTargetMap.SetAt(uiFormID, createdData);
        }

        aspCreatedItem = pFoundItem;
    }
}
}   // namespace ns_MagicItemCreationHelpers_AddCreatedItem
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
