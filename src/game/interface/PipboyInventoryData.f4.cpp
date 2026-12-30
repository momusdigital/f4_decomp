// Functions of game/interface/PipboyInventoryData in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "BaseFormComponent.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include <Windows.h>
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "TESForm.h"
#include <windows.h>
#include "BSFixedString.h"
#include "ENUM_FORM_ID.h"
#include "MemoryManager.h"
#include <string.h>
#include "Setting.h"
#include "shared/BSTListHeapAllocator.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/PipboyValue.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BGSLocalizedString.h"
#include "BSTEventSource.h"
#include "shared/FixedString.h"
#include "BSScrapArray.h"
#include "types/ScrapHeap.h"
#include "types/BSBinarySerializer.h"
#include "types/EffectItem.h"
#include "types/TBO_InstanceData.h"
#include "types/TESFullName.h"
#include "types/BGSInventoryItem.h"
#include "types/TESObject.h"
#include "types/BGSTransform.h"
#include "types/BGSKeyword.h"
#include "types/BGSPreviewTransform.h"
#include "types/BGSSoundTagComponent.h"
#include "types/BGSKeywordForm.h"
#include "enums/BSContainer.h"

// @f4 0x140c0b4a0  game/interface/PipboyInventoryData.cpp:2124
namespace ns_PipboyInventoryUtils_GetEquipState {
class TESForm {
public:
    enum FormType { kArmor = 0x1D, kWeapon = 0x2B };

    char unmodeledBeforeFormType[0x1A];
    uint8_t formType;
};

class TESBoundObject : public TESForm {};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    volatile long refCount;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* object, TBO_InstanceData* instanceData);
    BGSObjectInstance& operator=(const BGSObjectInstance& other);

    ~BGSObjectInstance()
    {
        TBO_InstanceData* const data = instanceData;
        if (data && _InterlockedDecrement(&data->refCount) == 0)
            delete data;
    }

    TESForm* object;
    TBO_InstanceData* instanceData;
};

class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
};

class BGSInventoryItem {
public:
    class Stack {
    public:
        enum Flag { kEquippedMask = 7, kFavorite = 1 << 3, kEquippedArmor = 1 << 4 };

        char unmodeledBeforeExtraData[0x18];
        ExtraDataList* extraData;
        uint32_t count;
        uint16_t flags;
    };

    TESBoundObject* object;
};

class BGSEquipSlot {
public:
    bool HasMultipleSlots() const { return (flags & kAllowMultipleSlots) != 0 && numSlots > 1; }

private:
    enum Flag { kAllowMultipleSlots = 1 };
    char unmodeledBeforeSlotCount[0x30];
    uint32_t numSlots;
    uint32_t unmodeledBeforeFlags;
    uint8_t flags;
};


class BGSEquipType {
public:
    static BGSEquipType* GetFormAsEquipType(TESForm* object);

    virtual ~BGSEquipType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent* other);
    virtual void UnmodeledSlot4();
    virtual void UnmodeledSlot5();
    virtual void UnmodeledSlot6();
    virtual const BGSEquipSlot* GetEquipSlot(const TBO_InstanceData* instanceData) const;
};

struct InventoryEntry {
    enum EquipSlotMask { kPrimarySlotMask = 1 };

    InventoryEntry() : instance(0, 0), count(0), equipSlots(0), favorite(false), tagged(false) {}

    BGSObjectInstance instance;
    uint32_t count;
    uint32_t equipSlots;
    bool favorite;
    bool tagged;
};

enum EQUIP_TYPE {
    kNotEquipped,
    kEquipped,
    kAlternateWeaponSlot,
    kPrimaryWeaponSlot,
    kBothWeaponSlots,
    kEquippedArmor
};

static inline unsigned int CountEquippedSlots(unsigned int slots)
{
    unsigned int count = 0;
    for (; slots; slots &= slots - 1)
        ++count;
    return count;
}

namespace PipboyInventoryUtils {
// src: PC_PDB_2019 0x140c0b4a0
EQUIP_TYPE GetEquipState(const BGSInventoryItem* apInventoryItem, const BGSInventoryItem::Stack* apStack)
{
    if (!apStack)
        return kNotEquipped;

    InventoryEntry equippedItemData;
    equippedItemData.instance = BGSObjectInstance(apInventoryItem->object, apStack->extraData->GetInstanceData());
    const uint32_t count = apStack->count;
    const uint16_t flags = apStack->flags;
    TESForm* const object = equippedItemData.instance.object;
    equippedItemData.count = count;
    equippedItemData.equipSlots = flags & BGSInventoryItem::Stack::kEquippedMask;
    equippedItemData.favorite = (flags & BGSInventoryItem::Stack::kFavorite) != 0;

    const unsigned int formType = object->formType;
    if (formType != TESForm::kArmor) {
        if (formType == TESForm::kWeapon) {
            if (!equippedItemData.equipSlots)
                return kNotEquipped;

            if (CountEquippedSlots(equippedItemData.equipSlots) > 1)
                return kBothWeaponSlots;
            // The slot mask occupies the low byte of the inventory entry's equip flags.
            if (!(reinterpret_cast<const uint8_t&>(equippedItemData.equipSlots) & InventoryEntry::kPrimarySlotMask))
                return kAlternateWeaponSlot;

            const BGSEquipType* equipType = BGSEquipType::GetFormAsEquipType(object);
            const BGSEquipSlot* slot = equipType ? equipType->GetEquipSlot(equippedItemData.instance.instanceData) : 0;
            if (slot) {
                const bool hasMultipleSlots = slot->HasMultipleSlots();
                return static_cast<EQUIP_TYPE>(kPrimaryWeaponSlot + (hasMultipleSlots ? 1 : 0));
            }
            return kNotEquipped;
        }
    } else {
        const bool armorEquipped = (flags & BGSInventoryItem::Stack::kEquippedArmor) != 0;
        if (armorEquipped)
            return kEquippedArmor;
    }
    return static_cast<EQUIP_TYPE>(equippedItemData.equipSlots != 0);
}
}
}   // namespace ns_PipboyInventoryUtils_GetEquipState

// @f4 0x140c0b920  game/interface/PipboyInventoryData.cpp:555
namespace ns_PipboyInventoryData_Populate {
// src: RTTI (PipboyInventoryData, slot 1). Registers the inventory data with
// its event sources, fills the Pipboy object with its default members, then
// adds the data to the inventory event list and refreshes it.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

// member names (BSFixedString)
extern char PipboyInventoryData_UnderwearTypeKeySC;
extern char PipboyInventoryData_InventoryComponentsKeySC;
extern char PipboyInventoryData_HolotapeKeySC;
extern char PipboyInventoryData_SortedIDSKeySC;
extern char PipboyInventoryData_VersionKeySC;
extern char PipboyInventoryData_StimpakIDKeySC;
extern char PipboyInventoryData_RadawayIDKeySC;
extern char PipboyInventoryData_StimpakIDIsValidKeySC;
extern char PipboyInventoryData_RadawayIDIsValidKeySC;
extern char PipboyInventoryData_SortModeKeySC;

class PipboyObject;

class PipboyValue_ctor_
{
public:
    PipboyValue_ctor_(PipboyObject* parent);
    virtual ~PipboyValue_ctor_();

    uint64_t unk08[2];
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue_ctor_
{
public:
    PipboyPrimitiveValue(PipboyObject* parent, T v) : PipboyValue_ctor_(parent), value(v) {}
    virtual ~PipboyPrimitiveValue();

    T value;                     // +0x18
};

struct EventSink
{
    void* vtbl;
};

struct PipboyInventoryData
{
    void*         vtbl;
    uint64_t      unk08[18];
    EventSink     sink98;        // +0x98
    EventSink     sinkA0;        // +0xA0
    EventSink     sinkA8;        // +0xA8
    EventSink     sinkB0;        // +0xB0
    EventSink     sinkB8;        // +0xB8
    EventSink     sinkC0;        // +0xC0
    EventSink     sinkC8;        // +0xC8
    EventSink     sinkD0;        // +0xD0
    EventSink     sinkD8;        // +0xD8
    EventSink     sinkE0;        // +0xE0
    PipboyObject* object;        // +0xE8
};

struct SpinLock_PipboyInventoryData_Populate { uint32_t pad[2]; };
void BSReadWriteLock_LockForRead(SpinLock_PipboyInventoryData_Populate* lock);
void BSReadWriteLock_UnlockRead(SpinLock_PipboyInventoryData_Populate* lock);

struct LockGuard_PipboyInventoryData_Populate
{
    explicit LockGuard_PipboyInventoryData_Populate(SpinLock_PipboyInventoryData_Populate* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    void Release() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    SpinLock_PipboyInventoryData_Populate* lock;
};

struct InventoryList
{
    uint8_t                pad00[0x58];
    uint8_t                list[0x20];   // +0x58
    SpinLock_PipboyInventoryData_Populate lock;         // +0x78
};

struct InventorySources
{
    uint8_t        pad00[0x60];
    uint8_t        source60[0x98];       // +0x60
    InventoryList* list;                 // +0xF8
    uint8_t        padF8[0xC8];
    uint8_t        source1C8[0x58];      // +0x1C8
    uint8_t        source220[8];         // +0x220
};

struct PendingAdd
{
    void*                  owner;
    PipboyInventoryData* const* data;
};


extern InventorySources* pPlayer_2;
extern uint8_t* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
extern uint8_t* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern uint8_t* BSTSingletonSDMBase_pinstanceS_FavoritesManager;
extern void* UnarmedPlayerWeapon_DO_pForm;

void TESObjectREFR_RegisterInventoryEventSink(InventorySources* source, EventSink* sink);
void BSTEventSource_ActorValueEvents_ActorValueChangedEvent_RegisterSink(void* source, EventSink* sink);
void BSTEventSource_ActorEquipManagerEvent_Event_RegisterSink(void* source, EventSink* sink);
void BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_RegisterSink(void* source, EventSink* sink);
void BSTEventSource_PerkValueEvents_PerkValueChangedEvent_RegisterSink(void* source, EventSink* sink);
void BSTEventSource_InventoryInterface_FavoriteChangedEvent_RegisterSink(void* source, EventSink* sink);
void HolotapeStateChanged_RegisterSink(EventSink* sink);
void BGSInventoryItemEvent_RegisterSink(EventSink* sink);
void PlayerDifficultySettingChanged_RegisterSink(EventSink* sink);
void BSTEventSource_FavoriteMgr_Events_ComponentFavoriteEvent_RegisterSink(void* source, EventSink* sink);
PipboyValue_ctor_* PipboyArray_ctor(void* memory, PipboyObject* parent);
void PipboyObject_AddMember(PipboyObject* object, void* name, PipboyValue_ctor_* value);
uint32_t PipboyInventoryUtils_GetPlayerUnderwearType();
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_54ba5e51(void* list, PipboyInventoryData* const* data);
void* TESObjectREFR_HasContainer(InventorySources* sources);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_3689ff35(void* manager, PendingAdd* add);
void BGSInventoryItem_ctor_ExtraDataList(BGSInventoryItem* handle, void* source, int unk, int flag);
void PipboyInventoryData_AddItemToData(PipboyInventoryData* data, BGSInventoryItem* handle, int unk1, int unk2);
void BGSInventoryItem_dtor(BGSInventoryItem* handle);
void PipboyInventoryData_PopulateComparisonInfoForSection(PipboyInventoryData* data, uint32_t kind);
void FavoritesManager_PreloadFavoritesGeometry(void* manager);

inline void AddItem(InventorySources* sources, PipboyInventoryData* const& item)
{
    InventoryList* target = sources->list;
    if (target)
    {
        LockGuard_PipboyInventoryData_Populate guard(&target->lock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_54ba5e51(target->list, &item);
        guard.Release();
    }
    else
    {
        void* manager = TESObjectREFR_HasContainer(sources);
        if (manager)
        {
            PendingAdd add;
            add.owner = BGSInventoryItem_GetScratchItem();
            add.data = &item;
            TESContainer_ForEachContainerObject_lambda_3689ff35(manager, &add);
        }
    }
}
void PipboyInventoryData_Populate(PipboyInventoryData* data)
{
    TESObjectREFR_RegisterInventoryEventSink(pPlayer_2, data ? &data->sink98 : 0);
    BSTEventSource_ActorValueEvents_ActorValueChangedEvent_RegisterSink(pPlayer_2->source60, data ? &data->sinkA8 : 0);
    BSTEventSource_ActorEquipManagerEvent_Event_RegisterSink(BSTSingletonSDMBase_pinstanceS_ActorEquipManager + 8, data ? &data->sinkA0 : 0);
    BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_RegisterSink(pPlayer_2->source220, data ? &data->sinkB0 : 0);
    BSTEventSource_PerkValueEvents_PerkValueChangedEvent_RegisterSink(pPlayer_2->source1C8, data ? &data->sinkB8 : 0);
    BSTEventSource_InventoryInterface_FavoriteChangedEvent_RegisterSink(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface + 0x60, data ? &data->sinkC0 : 0);
    HolotapeStateChanged_RegisterSink(data ? &data->sinkC8 : 0);
    BGSInventoryItemEvent_RegisterSink(data ? &data->sinkD0 : 0);
    PlayerDifficultySettingChanged_RegisterSink(data ? &data->sinkE0 : 0);
    BSTEventSource_FavoriteMgr_Events_ComponentFavoriteEvent_RegisterSink(BSTSingletonSDMBase_pinstanceS_FavoritesManager + 0x38, data ? &data->sinkD8 : 0);

    {
        PipboyObject* object = data->object;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x80, 0, false);
        PipboyValue_ctor_* array;
        if (memory)
            array = PipboyArray_ctor(memory, object);
        else
            array = 0;
        PipboyObject_AddMember(object, &PipboyInventoryData_InventoryComponentsKeySC, array);
    }
    {
        uint32_t count = PipboyInventoryUtils_GetPlayerUnderwearType();
        PipboyObject* object = data->object;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
        PipboyPrimitiveValue<uint32_t>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<uint32_t>(object, count);
        else
            value = 0;
        PipboyObject_AddMember(object, &PipboyInventoryData_UnderwearTypeKeySC, value);
    }
    {
        PipboyObject* object = data->object;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
        PipboyPrimitiveValue<bool>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<bool>(object, false);
        else
            value = 0;
        PipboyObject_AddMember(object, &PipboyInventoryData_HolotapeKeySC, value);
    }
    {
        PipboyObject* object = data->object;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x80, 0, false);
        PipboyValue_ctor_* array;
        if (memory)
            array = PipboyArray_ctor(memory, object);
        else
            array = 0;
        PipboyObject_AddMember(object, &PipboyInventoryData_SortedIDSKeySC, array);
    }
    {
        PipboyObject* object = data->object;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
        PipboyPrimitiveValue<int>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<int>(object, 0);
        else
            value = 0;
        PipboyObject_AddMember(object, &PipboyInventoryData_SortModeKeySC, value);
    }
    {
        PipboyObject* object = data->object;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
        PipboyPrimitiveValue<uint32_t>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<uint32_t>(object, 0);
        else
            value = 0;
        PipboyObject_AddMember(object, &PipboyInventoryData_VersionKeySC, value);
    }
    {
        PipboyObject* object = data->object;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
        PipboyPrimitiveValue<uint32_t>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<uint32_t>(object, 0);
        else
            value = 0;
        PipboyObject_AddMember(object, &PipboyInventoryData_StimpakIDKeySC, value);
    }
    {
        PipboyObject* object = data->object;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
        PipboyPrimitiveValue<uint32_t>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<uint32_t>(object, 0);
        else
            value = 0;
        PipboyObject_AddMember(object, &PipboyInventoryData_RadawayIDKeySC, value);
    }
    {
        PipboyObject* object = data->object;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
        PipboyPrimitiveValue<bool>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<bool>(object, false);
        else
            value = 0;
        PipboyObject_AddMember(object, &PipboyInventoryData_StimpakIDIsValidKeySC, value);
    }
    {
        PipboyObject* object = data->object;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
        PipboyPrimitiveValue<bool>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<bool>(object, false);
        else
            value = 0;
        PipboyObject_AddMember(object, &PipboyInventoryData_RadawayIDIsValidKeySC, value);
    }

    // the list takes the data by reference to a temporary copy
    AddItem(pPlayer_2, data + 0);

    if (UnarmedPlayerWeapon_DO_pForm)
    {
        BGSInventoryItem tempUnarmed;
        BGSInventoryItem_ctor_ExtraDataList(&tempUnarmed, UnarmedPlayerWeapon_DO_pForm, 0, 1);
        PipboyInventoryData_AddItemToData(data, &tempUnarmed, 0, 0);
        BGSInventoryItem_dtor(&tempUnarmed);
    }
    PipboyInventoryData_PopulateComparisonInfoForSection(data, WEAP_ID);
    PipboyInventoryData_PopulateComparisonInfoForSection(data, ARMO_ID);
    FavoritesManager_PreloadFavoritesGeometry(BSTSingletonSDMBase_pinstanceS_FavoritesManager);
}
}   // namespace ns_PipboyInventoryData_Populate

// @f4 0x140c0c100  game/interface/PipboyInventoryData.cpp:1282
namespace ns_PipboyInventoryData_SortItems {
class BSFixedString {
public:
    uintptr_t InternedKey() const { return reinterpret_cast<uintptr_t>(entry); }
    bool operator==(const BSFixedString& other) const { return entry == other.entry; }
private:
    const char* entry;
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

class BSBinarySerializer;
namespace Json { class Value; }
class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize(Json::Value&) const;
    virtual void SerializeChanges(BSBinarySerializer&, bool);
    virtual uint8_t GetType() const;
    virtual void OnValueChanged();
private:
    uint32_t id;
    bool dirtyToGame;
    bool dirtyToPipboy;
    PipboyValue* parent;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    void SetValue(const T& newValue)
    {
        if (value != newValue) {
            value = newValue;
            OnValueChanged();
        }
    }
private:
    T value;
};

class PipboyObject : public PipboyValue {
private:
    struct MemberEntry {
        BSFixedString key;
        PipboyValue* value;
        MemberEntry* next;
    };

    MemberEntry* FindMember(const BSFixedString& key)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, key.InternedKey(), 0);
        MemberEntry* match = nullptr;
        if (entries) {
            MemberEntry* entry = &entries[(capacity - 1) & hash];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        match = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != chainEnd);
            }
        }
        return match;
    }

    char objectState[0xC];
    uint32_t capacity;
    uint32_t freeEntries;
    uint32_t freeIndex;
    MemberEntry* chainEnd;
    uint64_t allocatorState;
    MemberEntry* entries;

public:
    template <class T>
    PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& key)
    {
        PipboyPrimitiveValue<T>* value = nullptr;
        MemberEntry* entry = FindMember(key);
        if (entry)
            value = static_cast<PipboyPrimitiveValue<T>*>(entry->value);
        return value;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    uint32_t size() const { return elements.size; }
private:
    Allocator allocator;
    BSTArrayBase elements;
};

class BSScopedCriticalSection {
public:
    explicit BSScopedCriticalSection(CRITICAL_SECTION* section) : lock(section)
    {
        EnterCriticalSection(lock);
    }
    ~BSScopedCriticalSection()
    {
        if (lock)
            LeaveCriticalSection(lock);
    }
private:
    CRITICAL_SECTION* lock;
};

class PipboyInventoryData {
public:
    enum SORT_ON_FIELD : int;
    void SortItems(SORT_ON_FIELD field);
private:
    void RepopulateSortedIds();
    char dataSource[0x60];
    CRITICAL_SECTION lock;
    char inventoryState[0x60];
    PipboyObject* inventory;
    char itemState[0x60];
    BSTArray<PipboyObject*> itemEntries;
};

struct ItemEntrySorter {
    PipboyInventoryData::SORT_ON_FIELD field;
};

extern "C" ItemEntrySorter ItemSorter_G;
extern "C" BSFixedString PipboyInventoryData_SortModeKeySC;
extern "C" uint32_t ArrayPartitionRecursive_PipboyObject(BSTArray<PipboyObject*>& items, const ItemEntrySorter& sorter, uint32_t first, uint32_t last);
extern "C" void ArrayQuickSortRecursive_PipboyObject(BSTArray<PipboyObject*>& items, const ItemEntrySorter& sorter, uint32_t first, uint32_t last);

static inline void SortRange(BSTArray<PipboyObject*>& items, const ItemEntrySorter& sorter, uint32_t first, uint32_t last)
{
    if (first < last) {
        const uint32_t pivot = ArrayPartitionRecursive_PipboyObject(items, sorter, first, last);
        if (pivot != 0)
            ArrayQuickSortRecursive_PipboyObject(items, sorter, first, pivot - 1);
        if (pivot < items.size() - 1)
            ArrayQuickSortRecursive_PipboyObject(items, sorter, pivot + 1, last);
    }
}

static inline void SortArray(BSTArray<PipboyObject*>& items, const ItemEntrySorter& sorter)
{
    const uint32_t count = items.size();
    if (count > 1)
        SortRange(items, sorter, 0, count - 1);
}

// src: PC_PDB_2019 0x140c0c100
void PipboyInventoryData::SortItems(SORT_ON_FIELD aSortType)
{
    ItemSorter_G.field = aSortType;
    SortArray(itemEntries, ItemSorter_G);

    BSScopedCriticalSection guard(&lock);
    inventory->GetPrimitiveMember<int>(PipboyInventoryData_SortModeKeySC)->SetValue(static_cast<int>(aSortType));
    RepopulateSortedIds();
}
}   // namespace ns_PipboyInventoryData_SortItems

// @f4 0x140c0c4a0  game/interface/PipboyInventoryData.cpp:1388
namespace ns_PipboyInventoryData_GetItemIconID {
// PipboyInventoryData_GetItemIconID: sorts an object into a display category from its form type and keywords
// (reasoned; the address is kept as the name).

struct Keyword;

struct TBO_InstanceData
{
    virtual ~TBO_InstanceData();
    long uiRefCount;
};

struct InstancePtr
{
    TBO_InstanceData* ptr;
    ~InstancePtr()
    {
        TBO_InstanceData* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
};

struct MagicItem
{
    virtual void V00();
    virtual bool HasKeyword(const Keyword* keyword, const TBO_InstanceData* data);
};

struct TESForm
{
    virtual void V00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void V05();
    virtual void V06();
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
    virtual void V32();
    virtual void V33();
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
    virtual void V4e();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void V52();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual TBO_InstanceData* GetBaseInstanceData();
    char pad08[0x12];
    unsigned char cFormType;
};

struct ArmorForm : TESForm { char pad[0x210 - sizeof(TESForm)]; MagicItem keywords; bool HasKeyword(const Keyword* keyword) { return keywords.HasKeyword(keyword, 0); } };
struct WeaponForm : TESForm { char pad[0x158 - sizeof(TESForm)]; MagicItem keywords; bool HasKeyword(const Keyword* keyword, const TBO_InstanceData* data) { return keywords.HasKeyword(keyword, data); } };
struct AlchemyForm : TESForm { char pad[0x80 - sizeof(TESForm)]; MagicItem keywords; bool HasKeyword(const Keyword* keyword) { return keywords.HasKeyword(keyword, 0); } };
struct MiscForm : TESForm { char pad[0x130 - sizeof(TESForm)]; MagicItem keywords; bool HasKeyword(const Keyword* keyword) { return keywords.HasKeyword(keyword, 0); } };

struct ObjectInstance
{
    TESForm* object;
    InstancePtr data;
};

struct Stack
{
    char pad[0x18];
    void* spExtra;
};

struct DefaultObjects
{
    char pad[0xc20];
    Keyword* kwC20;
    Keyword* kwC28;
    Keyword* kwC30;
    Keyword* kwC38;
    Keyword* kwC40;
    Keyword* kwC48;
    Keyword* kwC50;
    Keyword* kwC58;
    Keyword* kwC60;
    Keyword* kwC68;
};

DefaultObjects* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
TBO_InstanceData* ExtraDataList_GetInstanceData(void*);
ObjectInstance BGSObjectInstance_ctor_TESForm(TESForm*, TBO_InstanceData*);

extern Keyword* HardcoreSleepEffectKeyword_DO_pForm;
extern Keyword* HardcoreHungerEffectKeyword_DO_pForm;
extern Keyword* HardcoreThirstEffectKeyword_DO_pForm;
extern Keyword* HardcoreDiseaseEffectKeyword_DO_pForm;
extern Keyword* HardcoreAdrenalineEffectKeyword_DO_pForm;
extern TESForm* StimpakObject_pForm;
extern TESForm* SuperStimpakObject_pForm;
extern TESForm* StealthBoyObject_pForm;
extern Keyword* KeywordBasicPistol_DO_pForm;
extern Keyword* KeywordLaserType_DO_pForm;
extern Keyword* KeywordPlasmaType_DO_pForm;
extern Keyword* KeywordShotgun_DO_pForm;
extern Keyword* KeywordBasicRifle_DO_pForm;
extern Keyword* KeywordAssaultRifle_DO_pForm;
extern Keyword* KeywordGaussRifle_DO_pForm;
extern Keyword* KeywordLaserMusket_DO_pForm;
extern Keyword* Keyword1HMeleeWeap_DO_pForm;
extern Keyword* Keyword2HMeleeWeap_DO_pForm;
extern Keyword* KeywordH2HWeap_DO_pForm;
extern Keyword* KeywordMissileLauncher_DO_pForm;
extern Keyword* KeywordFatman_DO_pForm;
extern Keyword* KeywordMinigun_DO_pForm;
extern Keyword* KeywordGatlingLaser_DO_pForm;
extern Keyword* KeywordCryolator_DO_pForm;
extern Keyword* KeywordFlamer_DO_pForm;
extern Keyword* KeywordFlareGun_DO_pForm;
extern Keyword* KeywordGammaGun_DO_pForm;
extern Keyword* KeywordJunkJet_DO_pForm;
extern Keyword* KeywordRailwayRifle_DO_pForm;
extern Keyword* KeywordSyringer_DO_pForm;
extern Keyword* KeywordBroadsider_DO_pForm;
extern Keyword* KeywordAlienBlaster_DO_pForm;
extern Keyword* KeywordRipper_DO_pForm;
extern Keyword* KeywordShishkebab_DO_pForm;
extern Keyword* KeywordBottlecapMine_DO_pForm;
extern Keyword* KeywordCryoGrenade_DO_pForm;
extern Keyword* KeywordCryoMine_DO_pForm;
extern Keyword* KeywordPulseGrenade_DO_pForm;
extern Keyword* KeywordPulseMine_DO_pForm;
extern Keyword* KeywordPlasmaGrenade_DO_pForm;
extern Keyword* KeywordPlasmaMine_DO_pForm;
extern Keyword* KeywordMolotovCocktail_DO_pForm;
extern Keyword* KeywordNukaGrenade_DO_pForm;

int PipboyInventoryData_GetItemIconID(TESForm* apForm, Stack* apStack)
{
    int result = 0x3b;
    if (apForm) {
        switch (apForm->cFormType) {
        case 0x2b: {
            WeaponForm* weapon = apForm->cFormType == 0x2b ? static_cast<WeaponForm*>(apForm) : 0;
            ObjectInstance itemInstance = BGSObjectInstance_ctor_TESForm(weapon, apStack ? ExtraDataList_GetInstanceData(apStack->spExtra) : 0);
            ObjectInstance weapInstance = BGSObjectInstance_ctor_TESForm(itemInstance.object, itemInstance.data.ptr);
            TBO_InstanceData* data = weapInstance.data.ptr;
            if (!data)
                data = weapInstance.object ? weapInstance.object->GetBaseInstanceData() : 0;
            if (weapon->HasKeyword(KeywordMissileLauncher_DO_pForm, data))
                result = 0xf;
            else if (weapon->HasKeyword(KeywordFatman_DO_pForm, data))
                result = 0x10;
            else if (weapon->HasKeyword(KeywordMinigun_DO_pForm, data))
                result = 0x11;
            else if (weapon->HasKeyword(KeywordGatlingLaser_DO_pForm, data))
                result = 0x12;
            else if (weapon->HasKeyword(KeywordCryolator_DO_pForm, data))
                result = 0x13;
            else if (weapon->HasKeyword(KeywordFlamer_DO_pForm, data))
                result = 0x14;
            else if (weapon->HasKeyword(KeywordFlareGun_DO_pForm, data))
                result = 0x15;
            else if (weapon->HasKeyword(KeywordGammaGun_DO_pForm, data))
                result = 0x16;
            else if (weapon->HasKeyword(KeywordJunkJet_DO_pForm, data))
                result = 0x17;
            else if (weapon->HasKeyword(KeywordRailwayRifle_DO_pForm, data))
                result = 0x18;
            else if (weapon->HasKeyword(KeywordSyringer_DO_pForm, data))
                result = 0x19;
            else if (weapon->HasKeyword(KeywordBroadsider_DO_pForm, data))
                result = 0x1a;
            else if (weapon->HasKeyword(KeywordAlienBlaster_DO_pForm, data))
                result = 0x1b;
            else if (weapon->HasKeyword(KeywordRipper_DO_pForm, data))
                result = 0x1c;
            else if (weapon->HasKeyword(KeywordShishkebab_DO_pForm, data))
                result = 0x1d;
            else if (weapon->HasKeyword(KeywordBottlecapMine_DO_pForm, data))
                result = 0x20;
            else if (weapon->HasKeyword(KeywordCryoGrenade_DO_pForm, data))
                result = 0x22;
            else if (weapon->HasKeyword(KeywordCryoMine_DO_pForm, data))
                result = 0x21;
            else if (weapon->HasKeyword(KeywordPulseGrenade_DO_pForm, data))
                result = 0x26;
            else if (weapon->HasKeyword(KeywordPulseMine_DO_pForm, data))
                result = 0x25;
            else if (weapon->HasKeyword(KeywordPlasmaGrenade_DO_pForm, data))
                result = 0x24;
            else if (weapon->HasKeyword(KeywordPlasmaMine_DO_pForm, data))
                result = 0x23;
            else if (weapon->HasKeyword(KeywordMolotovCocktail_DO_pForm, data))
                result = 0x27;
            else if (weapon->HasKeyword(KeywordNukaGrenade_DO_pForm, data))
                result = 0x28;
            else if (weapon->HasKeyword(KeywordShotgun_DO_pForm, data))
                result = 0x5;
            else if (weapon->HasKeyword(KeywordAssaultRifle_DO_pForm, data))
                result = 0x7;
            else if (weapon->HasKeyword(KeywordGaussRifle_DO_pForm, data))
                result = 0x8;
            else if (weapon->HasKeyword(KeywordLaserMusket_DO_pForm, data))
                result = 0x9;
            else if (weapon->HasKeyword(KeywordLaserType_DO_pForm, data))
                result = weapon->HasKeyword(KeywordBasicRifle_DO_pForm, data) ? 10 : 3;
            else if (weapon->HasKeyword(KeywordPlasmaType_DO_pForm, data))
                result = weapon->HasKeyword(KeywordBasicRifle_DO_pForm, data) ? 11 : 4;
            else if (weapon->HasKeyword(Keyword1HMeleeWeap_DO_pForm, data))
                result = 0xc;
            else if (weapon->HasKeyword(Keyword2HMeleeWeap_DO_pForm, data))
                result = 0xd;
            else if (weapon->HasKeyword(KeywordH2HWeap_DO_pForm, data))
                result = 0xe;
            else if (weapon->HasKeyword(KeywordBasicPistol_DO_pForm, data))
                result = 0x2;
            else if (weapon->HasKeyword(KeywordBasicRifle_DO_pForm, data))
                result = 0x6;
            else if (weapon->HasKeyword(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->kwC20, data))
                result = 0x1f;
            else
                result = weapon->HasKeyword(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->kwC28, data) ? 0x1e : 2;
            break;
        }
        case 0x1d: {
            ArmorForm* armor = apForm->cFormType == 0x1d ? static_cast<ArmorForm*>(apForm) : 0;
            if (armor->HasKeyword(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->kwC58))
                result = 0x2c;
            else if (armor->HasKeyword(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->kwC60))
                result = 0x2d;
            else
                result = armor->HasKeyword(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->kwC68) ? 0x2f : 0x2b;
            break;
        }
        case 0x44:
            result = 0x1e;
            break;
        case 0x30: {
            AlchemyForm* alch = apForm->cFormType == 0x30 ? static_cast<AlchemyForm*>(apForm) : 0;
            if (apForm == SuperStimpakObject_pForm || apForm == StimpakObject_pForm)
                result = 0x37;
            else if (apForm == StealthBoyObject_pForm)
                result = 0x3a;
            else if (alch->HasKeyword(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->kwC30))
                result = 0x36;
            else if (alch->HasKeyword(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->kwC38))
                result = 0x39;
            else if (alch->HasKeyword(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->kwC40))
                result = 0x38;
            else if (alch->HasKeyword(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->kwC50))
                result = 0x2a;
            else if (alch->HasKeyword(HardcoreDiseaseEffectKeyword_DO_pForm))
                result = 0x32;
            else if (alch->HasKeyword(HardcoreHungerEffectKeyword_DO_pForm))
                result = 0x34;
            else if (alch->HasKeyword(HardcoreSleepEffectKeyword_DO_pForm))
                result = 0x33;
            else if (alch->HasKeyword(HardcoreThirstEffectKeyword_DO_pForm))
                result = 0x35;
            else
                result = alch->HasKeyword(HardcoreAdrenalineEffectKeyword_DO_pForm) ? 0x31 : 0x36;
            break;
        }
        case 0x1e:
            result = 0x2e;
            break;
        case 0x2c:
            result = 0x30;
            break;
        case 0x23: {
            MiscForm* misc = apForm->cFormType == 0x23 ? static_cast<MiscForm*>(apForm) : 0;
            if (misc->HasKeyword(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->kwC48))
                result = 0x29;
            break;
        }
        }
    }
    return result;
}
}   // namespace ns_PipboyInventoryData_GetItemIconID

// @f4 0x140c0d460  game/interface/PipboyInventoryData.cpp:2553
namespace ns_PipboyInventoryData_ProcessEvent_FavoriteMgr_Events {
// src: PC_PDB_2019 0x140c0d460
// Game/Interface/PipboyInventoryData.cpp

// What an event handler tells its source
enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue = 0   // src: reasoned (the answer this handler gives)
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// Writes formatted text into a buffer of a given size
int BSsprintf(char* apchBuffer, unsigned __int64 auiSize, const char* apchFormat, ...);


inline bool operator==(const BSFixedString& arLeft, const BSFixedString& arRight)
{
    return arLeft.pData == arRight.pData;
}

// A bound object of the game
class TESBoundObject : public TESForm
{
};


namespace FavoriteMgr_Events
{
    // A component was favorited or unfavorited.  src: PC_PDB_2019 (layout, size 16)
    struct ComponentFavoriteEvent
    {
        const TESBoundObject* pComponent;   // 0x00
        bool IsFavorited;   // 0x08
    };
}

// The other events the inventory listens to
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace ActorEquipManagerEvent
{
    struct Event;
}
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}
namespace PerkValueEvents
{
    struct PerkEntryUpdatedEvent;
    struct PerkValueChangedEvent;
}
namespace InventoryInterface
{
    struct FavoriteChangedEvent;
}
namespace HolotapeStateChanged
{
    struct Event;
}
namespace BGSInventoryItemEvent
{
    struct Event;
}
namespace PlayerDifficultySettingChanged
{
    struct Event;
}

// One primitive value of a pipboy object.  src: PC_PDB_2019 (slots)
class PipboyValue
{
public:
    virtual ~PipboyValue();
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    virtual ~PipboyPrimitiveValue();
    virtual void unresolved_vfunc_1();   // 0x08
    virtual void unresolved_vfunc_2();   // 0x10
    virtual void unresolved_vfunc_3();   // 0x18
    virtual void unresolved_vfunc_4();   // 0x20
    virtual void ValueChanged();         // 0x28

    void* unk08;
    void* unk10;
    T value;   // 0x18
};

// A list of values shown by the pipboy.  src: PC_PDB_2019 (layout, size 0x80; a struct, as the registry spells it)
struct PipboyArray : public PipboyValue
{
public:
    unsigned int GetSize() const;

    // The value at an index
    PipboyValue* GetAt(unsigned int auiIndex) const { return Elements_pBuffer[auiIndex]; }

    void* unk008;   // 0x008
    PipboyValue* pParentValue;   // 0x010
    PipboyValue** Elements_pBuffer;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* AddedElementsIds_pTerminator;   // 0x048
    void* unk050;   // 0x050
    void* AddedElementsIds_pTable;   // 0x058
    void* RemovedElementIds_pBuffer;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
};

// The hash of a key is the CRC of its raw value
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64&)kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, rValue); }

protected:
    const entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, V& rValue) const
    {
        const entry_type* pEntry = FindImpl(kKey, typename Traits::hash_policy()(kKey));
        if (pEntry)
            rValue = pEntry->kValue;
        return pEntry != 0;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

// The table a hash map keeps by default
template <class Key, class Value>
struct BSTDefaultScatterTable
{
    typedef BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
                                  BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                  8> Traits;
};

// The table object sits at +8, after the two empty bases
template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTScatterTableDefaultKVStorage, public BSTScatterTableDefaultHashPolicy<Key>,
                   public BSTScatterTableBase<typename Table<Key, Value>::Traits>
{
};

// An object shown by the pipboy; its values are looked up by name.  src: PC_PDB_2019 (layout, size 0x98)
class PipboyObject : public PipboyValue
{
public:
    // The member stored under a name
    template <class T>
    T* GetMember(const BSFixedString& arName)
    {
        PipboyValue* apValue = 0;
        unk018.GetValue(arName, apValue);
        return static_cast<T*>(apValue);
    }

    void* unk008;   // 0x008
    PipboyValue* pParentValue;   // 0x010
    BSTHashMap<BSFixedString, PipboyValue*> unk018;   // 0x018
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* AddedMemberIds_pTerminator;   // 0x060
    void* unk068;   // 0x068
    void* AddedMemberIds_pTable;   // 0x070
    void* RemovedMemberIds_pBuffer;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
};

// The data every pipboy screen shares.  src: PC_PDB_2019 (layout, size 0x98)
class PipboyDataGroup
{
public:
    virtual ~PipboyDataGroup();

    void* unk008;   // 0x008
    PipboyObject* pSinksA_pBuffer;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* pPendingRegistersA_pBuffer;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* pPendingUnregistersA_pBuffer;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    CRITICAL_SECTION lock;   // 0x60
    void* rThrottleManager;   // 0x088
    void* rRootValue;   // 0x090
};

// Goes through one list of the inventory for a component event.  src: PC_PDB_2019 (name of the call operator)
struct lambda_c2c85e48c587e3423afd91b2ce165a49
{
    // Q14: noalias keeps the closure object out of the frame, as the game's code has it
    void __declspec(noalias) operator()(PipboyArray* apArray) const;

    const FavoriteMgr_Events::ComponentFavoriteEvent* m_arEvent;   // 0x00
};

// The inventory of the pipboy.  src: PC_PDB_2019 (layout, size 408)
class PipboyInventoryData : public PipboyDataGroup,
                            public BSTEventSink<BGSInventoryListEvent::Event>,
                            public BSTEventSink<ActorEquipManagerEvent::Event>,
                            public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,
                            public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>,
                            public BSTEventSink<PerkValueEvents::PerkValueChangedEvent>,
                            public BSTEventSink<InventoryInterface::FavoriteChangedEvent>,
                            public BSTEventSink<HolotapeStateChanged::Event>,
                            public BSTEventSink<BGSInventoryItemEvent::Event>,
                            public BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>,
                            public BSTEventSink<PlayerDifficultySettingChanged::Event>
{
protected:
    virtual BSEventNotifyControl ProcessEvent(const FavoriteMgr_Events::ComponentFavoriteEvent& arEvent,
                                              BSTEventSource<FavoriteMgr_Events::ComponentFavoriteEvent>* apSource);
};

// The names of the lists and values the inventory keeps for components
extern BSFixedString PipboyInventoryData_InventoryComponentsKeySC;
extern BSFixedString PipboyInventoryData_ComponentFormIDKeySC;
extern BSFixedString PipboyInventoryData_TaggedForSearchKeySC;
extern const char str_d;

// Stores a flag in its pipboy value when it changed
void SetPipboyValue(PipboyPrimitiveValue<bool>& arValue, bool abValue)
{
    if (arValue.value != abValue)
    {
        arValue.value = abValue;
        arValue.ValueChanged();
    }
}

BSEventNotifyControl PipboyInventoryData::ProcessEvent(const FavoriteMgr_Events::ComponentFavoriteEvent& arEvent,
                                                       BSTEventSource<FavoriteMgr_Events::ComponentFavoriteEvent>*)
{
    PipboyArray* pComponents = pSinksA_pBuffer->GetMember<PipboyArray>(PipboyInventoryData_InventoryComponentsKeySC);
    unsigned int uiIndex = 0;
    // Q14: the loop is left through its own end flag, so that its condition stays at its head
    bool bDone = false;
    while (!bDone)
    {
        if (uiIndex >= pComponents->GetSize())
        {
            bDone = true;
            break;
        }
        PipboyObject* pComponent = static_cast<PipboyObject*>(pComponents->GetAt(uiIndex));
        if (pComponent->GetMember<PipboyPrimitiveValue<unsigned int>>(PipboyInventoryData_ComponentFormIDKeySC)->value == arEvent.pComponent->iFormID)
        {
            SetPipboyValue(*pComponent->GetMember<PipboyPrimitiveValue<bool>>(PipboyInventoryData_TaggedForSearchKeySC), arEvent.IsFavorited);
        }
        ++uiIndex;
    }

    lambda_c2c85e48c587e3423afd91b2ce165a49 fnProcessPipboyArray = { &arEvent };
    char arrayKeyChar[10];
    BSsprintf(arrayKeyChar, 10, &str_d, 35);
    BSFixedString arrayKey(arrayKeyChar);
    fnProcessPipboyArray(pSinksA_pBuffer->GetMember<PipboyArray>(arrayKey));
    BSsprintf(arrayKeyChar, 10, &str_d, 48);
    arrayKey = arrayKeyChar;
    fnProcessPipboyArray(pSinksA_pBuffer->GetMember<PipboyArray>(arrayKey));
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_PipboyInventoryData_ProcessEvent_FavoriteMgr_Events

// @f4 0x140c0df50  game/interface/PipboyInventoryData.cpp:1345
namespace ns_PipboyInventoryData_InitializeItem {
class PipboyInventoryData;
// src: RTTI (PipboyPrimitiveValue<T>). Fills a Pipboy object with the members
// of one form entry (id, name, counts, flags), then adds the common members.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

// member names (BSFixedString)
extern char PipboyInventoryData_TextKeySC;
extern char PipboyInventoryData_FormIDKeySC;
extern char PipboyInventoryData_CountKeySC;
extern char PipboyInventoryData_EquipStateKeySC;
extern char PipboyInventoryData_FavoriteKeySC;
extern char PipboyInventoryData_TaggedForSearchKeySC;
extern char PipboyInventoryData_CanFavoriteKeySC;
extern char PipboyInventoryData_HandleIDKeySC;
extern char PipboyInventoryData_StackIDKeySC;
extern char PipboyInventoryData_FilterFlagKeySC;
extern char PipboyInventoryData_FavoriteIconTypeKeySC;
extern char PipboyInventoryData_IsLegendaryKeySC;
extern char PipboyInventoryData_IsPowerArmorItemKeySC;
extern const char* sInventoryPlayerMoneySingularList_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_FavoritesManager;

class PipboyObject;

class PipboyValue_ctor_
{
public:
    PipboyValue_ctor_(PipboyObject* parent);
    virtual ~PipboyValue_ctor_();

    uint64_t SourceFiles_pArray[2];
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue_ctor_
{
public:
    PipboyPrimitiveValue(PipboyObject* parent, T v) : PipboyValue_ctor_(parent), value(v) {}
    virtual ~PipboyPrimitiveValue();

    T value;                     // +0x18
};


struct TESForm
{
    void*    vtbl;
    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t formID;             // +0x14
};

struct BGSInventoryItem
{
    TESForm* pObject;
};

struct Stack
{
    uint64_t unk00[3];
    void*    spExtra;              // +0x18
    uint32_t uiCount;              // +0x20
};

bool        TESContainer_IsGold(TESForm* form);
void*       BGSKeywordForm_GetFormAsKeywordForm(TESForm* form);
const char* BGSInventoryItem_GetDisplayFullName_ExtraDataList(BGSInventoryItem* source, void* data);
FixedString* BSFixedStringCS_ctor_char(FixedString* text, const char* value);
void        BSFixedStringCS_dtor(FixedString* text);
void        PipboyObject_AddMember(PipboyObject* object, void* name, PipboyValue_ctor_* value);
void        PipboyObject_CreateMember_BSFixedStringCS(PipboyObject* object, void* name, FixedString* value);
void        PipboyObject_CreateMember_unsigned_int(PipboyObject* object, void* name, void* value);
uint32_t    PipboyInventoryUtils_GetEquipState(BGSInventoryItem* source, Stack* data);
uint32_t    PipboyInventoryUtils_GetFilterFlag(BGSInventoryItem* source, Stack* data);
uint32_t    PipboyInventoryData_GetItemIconID(TESForm* form, Stack* data);
bool        FavoritesManager_CanFavorite(void* manager, TESForm* form);
bool        FavoritesManager_DoesItemProvideComponentForFavoritedItem(void* manager, TESForm* form);
void*       ExtraDataList_GetLegendaryMod(void* data);
int8_t      ExtraDataList_GetQuickkeyIndex(void* data);
void*       PowerArmor_GetArmorKeyword();
bool        BGSInventoryItem_Stack_HasKeyword(Stack* data, void* actor, void* owner);
PipboyValue_ctor_* PipboyArray_ctor(void* memory, PipboyObject* parent);
void        PipboyArray_CreateElement_unsigned_int(PipboyValue_ctor_* array, uint32_t value);
void        PipboyInventoryData_PopulateItemCardInfo(void* owner, BGSInventoryItem* source, Stack* data, PipboyObject* object);

void PipboyInventoryData_InitializeItem(void* owner, BGSInventoryItem* source, Stack* apStack, PipboyObject* apData, void* arHandleID, uint32_t auiStackID)
{
    bool useDefaultName = TESContainer_IsGold(source->pObject);
    void* formOwner = source->pObject ? BGSKeywordForm_GetFormAsKeywordForm(source->pObject) : 0;

    {
        int id = source->pObject->formID;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
        PipboyPrimitiveValue<int>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<int>(apData, id);
        else
            value = 0;
        PipboyObject_AddMember(apData, &PipboyInventoryData_FormIDKeySC, value);
    }
    {
        FixedString name;
        PipboyObject_CreateMember_BSFixedStringCS(apData, &PipboyInventoryData_TextKeySC, BSFixedStringCS_ctor_char(&name, useDefaultName ? sInventoryPlayerMoneySingularList_uValue_str : BGSInventoryItem_GetDisplayFullName_ExtraDataList(source, apStack->spExtra)));
        BSFixedStringCS_dtor(&name);
    }
    {
        uint32_t count = apStack->uiCount;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
        PipboyPrimitiveValue<uint32_t>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<uint32_t>(apData, count);
        else
            value = 0;
        PipboyObject_AddMember(apData, &PipboyInventoryData_CountKeySC, value);
    }
    {
        uint32_t count = PipboyInventoryUtils_GetEquipState(source, apStack);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
        PipboyPrimitiveValue<uint32_t>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<uint32_t>(apData, count);
        else
            value = 0;
        PipboyObject_AddMember(apData, &PipboyInventoryData_EquipStateKeySC, value);
    }
    {
        uint32_t count = PipboyInventoryUtils_GetFilterFlag(source, apStack);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
        PipboyPrimitiveValue<uint32_t>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<uint32_t>(apData, count);
        else
            value = 0;
        PipboyObject_AddMember(apData, &PipboyInventoryData_FilterFlagKeySC, value);
    }
    PipboyObject_CreateMember_unsigned_int(apData, &PipboyInventoryData_HandleIDKeySC, arHandleID);

    {
        uint32_t count = PipboyInventoryData_GetItemIconID(source->pObject, apStack);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
        PipboyPrimitiveValue<uint32_t>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<uint32_t>(apData, count);
        else
            value = 0;
        PipboyObject_AddMember(apData, &PipboyInventoryData_FavoriteIconTypeKeySC, value);
    }
    {
        bool flag = FavoritesManager_CanFavorite(BSTSingletonSDMBase_pinstanceS_FavoritesManager, source->pObject);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
        PipboyPrimitiveValue<bool>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<bool>(apData, flag);
        else
            value = 0;
        PipboyObject_AddMember(apData, &PipboyInventoryData_CanFavoriteKeySC, value);
    }
    {
        bool flag = ExtraDataList_GetLegendaryMod(apStack->spExtra) != 0;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
        PipboyPrimitiveValue<bool>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<bool>(apData, flag);
        else
            value = 0;
        PipboyObject_AddMember(apData, &PipboyInventoryData_IsLegendaryKeySC, value);
    }
    {
        bool flag = BGSInventoryItem_Stack_HasKeyword(apStack, PowerArmor_GetArmorKeyword(), formOwner);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
        PipboyPrimitiveValue<bool>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<bool>(apData, flag);
        else
            value = 0;
        PipboyObject_AddMember(apData, &PipboyInventoryData_IsPowerArmorItemKeySC, value);
    }
    {
        int id = ExtraDataList_GetQuickkeyIndex(apStack->spExtra);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
        PipboyPrimitiveValue<int>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<int>(apData, id);
        else
            value = 0;
        PipboyObject_AddMember(apData, &PipboyInventoryData_FavoriteKeySC, value);
    }
    {
        bool flag = FavoritesManager_DoesItemProvideComponentForFavoritedItem(BSTSingletonSDMBase_pinstanceS_FavoritesManager, source->pObject);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
        PipboyPrimitiveValue<bool>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<bool>(apData, flag);
        else
            value = 0;
        PipboyObject_AddMember(apData, &PipboyInventoryData_TaggedForSearchKeySC, value);
    }
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x80, 0, false);
    PipboyValue_ctor_* array = 0;
    if (memory)
        array = PipboyArray_ctor(memory, apData);
    PipboyObject_AddMember(apData, &PipboyInventoryData_StackIDKeySC, array);
    PipboyArray_CreateElement_unsigned_int(array, auiStackID);

    PipboyInventoryData_PopulateItemCardInfo(owner, source, apStack, apData);
}
}   // namespace ns_PipboyInventoryData_InitializeItem

// @f4 0x140c0f690  game/interface/PipboyInventoryData.cpp:1904
namespace ns_PipboyInventoryData_AddItemCardInfoEntry_int {
class PipboyInventoryData;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

extern char PipboyInventoryData_ValueKeySC;
extern char PipboyInventoryData_ValueTypeKeySC;

class PipboyValue {
public:
    PipboyValue(uint64_t parent);
    virtual ~PipboyValue();

    uint64_t unk08[2];
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    PipboyPrimitiveValue(uint64_t parent, T v) : PipboyValue(parent), value(v) {}
    virtual ~PipboyPrimitiveValue();

    T value;
};

void* BSFixedStringCS_ctor_2(void* out);
void BSFixedStringCS_dtor(void* name);
uint64_t PipboyInventoryData_BaseAddItemCardInfoEntry(void* self, void* name, void* arg);
void PipboyObject_AddMember(uint64_t object, void* name, PipboyValue* value);

uint64_t PipboyInventoryData_AddItemCardInfoEntry_int(PipboyInventoryData* self, void* apString, int aValue, void* arItemCardSection)
{
    void* storage[1];
    uint64_t object = PipboyInventoryData_BaseAddItemCardInfoEntry(self, BSFixedStringCS_ctor_2(storage), arItemCardSection);
    BSFixedStringCS_dtor(storage);
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
        PipboyPrimitiveValue<int>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<int>(object, aValue);
        else
            value = 0;
        PipboyObject_AddMember(object, &PipboyInventoryData_ValueKeySC, value);
    }
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
        PipboyPrimitiveValue<uint32_t>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<uint32_t>(object, 0);
        else
            value = 0;
        PipboyObject_AddMember(object, &PipboyInventoryData_ValueTypeKeySC, value);
    }
    return object;
}
}   // namespace ns_PipboyInventoryData_AddItemCardInfoEntry_int

// @f4 0x140c0f7c0  game/interface/PipboyInventoryData.cpp:1918
namespace ns_PipboyInventoryData_BaseAddItemCardInfoEntry {
class MemoryManager;
MemoryManager& GetMemoryManager();
class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
    friend MemoryManager& GetMemoryManager();
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
};
extern char MemoryManager_Instance_cbuffer[];       // MemoryManager singleton buffer
extern uint32_t MemoryManager_Instance_uiinitFence;     // MemoryManager init fence
inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

class BSFixedStringCS {
public:
    BSFixedStringCS(const BSFixedStringCS& arOther);
    ~BSFixedStringCS();
    void* pData;
};

extern const BSFixedString PipboyInventoryData_DifferenceKeySC;   // item card entry key (float value)
extern const BSFixedString PipboyInventoryData_DiffRatingKeySC;   // item card entry key (int value)
extern const BSFixedString PipboyInventoryData_TextKeySC;   // item card entry key (text)

class PipboyValue {
public:
    PipboyValue(uint64_t auiParent);
    virtual ~PipboyValue();
    static void* operator new(size_t auiSize) throw() { return GetMemoryManager().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory);
    uint64_t unk08;
    uint64_t pParentValue;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    PipboyPrimitiveValue(PipboyValue* apParent, T aValue) : PipboyValue(reinterpret_cast<uint64_t>(apParent)), Value(aValue) {}
    virtual ~PipboyPrimitiveValue();
    T Value;   // 18
};

class PipboyInventoryData;

class PipboyObject : public PipboyValue {
public:
    template <class T>
    PipboyPrimitiveValue<T>& CreateMember(const BSFixedString& arName, const T& arValue);
private:
    friend class PipboyInventoryData;
    void AddMember(const BSFixedString& arName, PipboyValue* apValue);
};

class PipboyArray : public PipboyValue {
public:
    template <class T>
    T& CreateElement();
};

class PipboyInventoryData {
public:
    PipboyObject& BaseAddItemCardInfoEntry(const BSFixedStringCS& apString, PipboyArray& arItemCardSection);
};

// src: PC_PDB_2019 0x140c0f7c0
PipboyObject& PipboyInventoryData::BaseAddItemCardInfoEntry(const BSFixedStringCS& apString, PipboyArray& arItemCardSection) {
    PipboyObject& rEntry = arItemCardSection.CreateElement<PipboyObject>();
    rEntry.AddMember(PipboyInventoryData_DifferenceKeySC, new PipboyPrimitiveValue<float>(&rEntry, 0.0f));
    rEntry.AddMember(PipboyInventoryData_DiffRatingKeySC, new PipboyPrimitiveValue<int>(&rEntry, 0));
    rEntry.CreateMember<BSFixedStringCS>(PipboyInventoryData_TextKeySC, BSFixedStringCS(apString));
    return rEntry;
}
}   // namespace ns_PipboyInventoryData_BaseAddItemCardInfoEntry

// @f4 0x140c0fcb0  game/interface/PipboyInventoryData.cpp:790
namespace ns_PipboyInventoryData_PopulateComparisonInfoForItem {
class PipboyObject;
// The block of a BSScrapArray (scrap-heap backed).  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() throw() : heap(0), data(0), capacity(0) {}
    void Deallocate();

    ScrapHeap* heap;             // 0x00
    void* data;             // 0x08
    uint32_t capacity;      // 0x10
};

class SizeBase_BSTArrayBase_dtor
{
public:
    ~SizeBase_BSTArrayBase_dtor() throw();

    uint32_t size;
};

void BSTArrayBase_ctor(void* base) throw();

class ScrapArray : public BSScrapArrayAllocator
{
public:
    ScrapArray() throw() { BSTArrayBase_ctor(&base); }

    SizeBase_BSTArrayBase_dtor base;    // 0x18
};

class PipboyInventoryData
{
public:
    void PipboyInventoryData_PopulateComparisonInfoForItem(uint32_t index, PipboyObject* value);
    void PipboyInventoryData_GetComparisonItems(uint32_t index, ScrapArray* array);
    void PipboyInventoryData_PopulateComparisonInfo(uint32_t index, void* value, ScrapArray* array);
};

void PipboyInventoryData::PipboyInventoryData_PopulateComparisonInfoForItem(uint32_t aItemTypeID, PipboyObject* apItemObj)
{
    ScrapArray comparisonItems;
    PipboyInventoryData_GetComparisonItems(aItemTypeID, &comparisonItems);
    PipboyInventoryData_PopulateComparisonInfo(aItemTypeID, apItemObj, &comparisonItems);
    if (comparisonItems.data)
    {
        comparisonItems.Deallocate();
        comparisonItems.base.size = 0;
    }
}
}   // namespace ns_PipboyInventoryData_PopulateComparisonInfoForItem

// @f4 0x140c0fd40  game/interface/PipboyInventoryData.cpp:799
namespace ns_PipboyInventoryData_GetComparisonItems {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];


// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSTArray on the scrap heap.  src: PC_PDB_2019 0x140c0fd40 (parameter type)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<T*>(data) + index) T(item);
        }
    }
};


// Holds a read lock for its scope.
class Unknown_ReadLock {
public:
    explicit Unknown_ReadLock(BSReadWriteLock* lock) : lock(lock) { lock->LockForRead(); }
    ~Unknown_ReadLock()
    {
        if (lock) {
            lock->UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};


// A form that has bounds; the TESForm header is all this function reads.  src: RTTI
class TESFileArray;
class TESBoundObject {
public:
    virtual ~TESBoundObject();

    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};


// One item of an inventory and its stacks.  src: PC_PDB_2019 BGSInventoryItem
class BGSInventoryItem {
public:
    // A stack of the item.  src: PC_PDB_2019 BGSInventoryItem::Stack
    class Stack;

    uint32_t GetEquippedStackID() const;
    const Stack* GetStackAt(uint32_t index) const;
    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    Stack* spStackData;
};

bool HasIndexedStackActivity(const void* item, uint32_t index);

// A position in the item array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(BGSInventoryItem* item) : item(item) {}
    BGSInventoryItem& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    BGSInventoryItem* item;
};

// The items of an inventory.  src: PC_PDB_2019 BGSInventoryList (DataA)
class Unknown_ItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        BGSInventoryItem* first = nullptr;
        if (size) {
            first = static_cast<BGSInventoryItem*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        BGSInventoryItem* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<BGSInventoryItem*>(data) + size;
        }
        return Unknown_Iterator(last);
    }
};

// The inventory of a reference.  src: PC_PDB_2019 BGSInventoryList
class BGSInventoryList {
public:
    // BSTEventSource<BGSInventoryListEvent::Event>: its lock, sink arrays and notify depth.
    uint32_t sourceLockThread;
    uint32_t sourceLockCount;
    Unknown_ItemArray sinks;
    Unknown_ItemArray pendingRegisters;
    Unknown_ItemArray pendingUnregisters;
    int8_t notifying;
    Unknown_ItemArray DataA;
    float fCachedWeight;
    uint32_t hOwner;
    BSReadWriteLock RWLock;
};

class TESContainer;

// A reference in the world.  src: RTTI
class TESObjectCELL;
class LOADED_REF_DATA;
class TESObjectREFR {
public:
    // TESForm
    const void* const* vtable;
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    // BSHandleRefObject
    const void* const* handleRefVtable;
    uint32_t handleRefCount;
    // event sinks and interfaces
    const void* const* activeGraphSinkVtable;
    const void* const* animationGraphSinkVtable;
    const void* const* inventoryListSinkVtable;
    const void* const* animationGraphHolderVtable;
    const void* const* keywordFormBaseVtable;
    const void* const* actorValueOwnerVtable;
    // BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
    uint32_t actorValueSourceLockThread;
    uint32_t actorValueSourceLockCount;
    Unknown_ItemArray actorValueSinks;
    Unknown_ItemArray actorValuePendingRegisters;
    Unknown_ItemArray actorValuePendingUnregisters;
    int8_t actorValueNotifying;
    TESObjectCELL* pParentCell;
    // OBJ_REFR
    float angleX;
    float angleY;
    float angleZ;
    float locationX;
    float locationY;
    float locationZ;
    void* objectReference;
    TESBoundObject* dataUnk20;
    void* dataUnk28;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
};

// TESObjectREFR::HasContainer.  src: PC_PDB_2019 0x1404011f0
TESContainer* TESObjectREFR_HasContainer(TESObjectREFR* reference);

// The player.
extern TESObjectREFR* pPlayer_2;

// The data of the Pipboy's inventory pages.  src: PC_PDB_2019 PipboyInventoryData
class PipboyInventoryData {
public:
    struct StackEntry;

private:
    void GetComparisonItems(ENUM_FORM_ID aItemTypeID, BSScrapArray<StackEntry*>& aComparisonItems);
    StackEntry* GetMergeableStackEntry(const BGSInventoryItem* apItem, const BGSInventoryItem::Stack* apStack);

    friend struct Unknown_Func;
};

// Adds the equipped stack of an item of the wanted type to the comparison items.
struct Unknown_Func {
    void operator()(const BGSInventoryItem& item) const
    {
        if (item.pObject->formType == *itemTypeID && HasIndexedStackActivity(&item, 0)) {
            PipboyInventoryData::StackEntry* entry = owner->GetMergeableStackEntry(&item, item.GetStackAt(item.GetEquippedStackID()));
            if (entry) {
                comparisonItems->Add(entry);
            }
        }
    }

    ENUM_FORM_ID* itemTypeID;
    PipboyInventoryData* owner;
    BSScrapArray<PipboyInventoryData::StackEntry*>* comparisonItems;
};

// Hands each container object to the function as the scratch item.
struct Unknown_Adapter {
    BGSInventoryItem* item;
    Unknown_Func* func;
};

// TESContainer::ForEachContainerObject for the adapter.  src: PC_PDB_2019 0x140c16420
void TESContainer_ForEachContainerObject_lambda_02fc1470(TESContainer* container, Unknown_Adapter& arFunc);

// Collects the player's equipped stacks of the item type, for the comparison display.
// src: PC_PDB_2019 0x140c0fd40
void PipboyInventoryData::GetComparisonItems(ENUM_FORM_ID aItemTypeID, BSScrapArray<StackEntry*>& aComparisonItems)
{
    aComparisonItems.Clear();
    Unknown_Func func;
    func.itemTypeID = &aItemTypeID;
    func.owner = this;
    func.comparisonItems = &aComparisonItems;
    BGSInventoryList* list = pPlayer_2->pInventoryList;
    if (list) {
        Unknown_ReadLock lock(&list->RWLock);
        for (auto& item : list->DataA) {
            func(item);
        }
    } else {
        TESContainer* container = TESObjectREFR_HasContainer(pPlayer_2);
        if (container) {
            Unknown_Adapter adapter;
            adapter.item = &BGSInventoryItem::GetScratchItem();
            adapter.func = &func;
            TESContainer_ForEachContainerObject_lambda_02fc1470(container, adapter);
        }
    }
}
}   // namespace ns_PipboyInventoryData_GetComparisonItems

// @f4 0x140c10240  game/interface/PipboyInventoryData.cpp:738
namespace ns_PipboyInventoryData_RetrievePipboyArrayFromItem {

class TESFileArray;

class TESForm : public BaseFormComponent {
public:
    uint8_t GetFormType() const { return formType; }

private:
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESBoundObject : public TESForm {};

class BGSInventoryItem {
public:
    TESBoundObject* object;
};

int FormatTextBuffer(char* buffer, size_t capacity, const char* format, ...);

class BSFixedString {
public:
    explicit BSFixedString(const char* text);
    ~BSFixedString();

    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* GetData() const { return data; }

private:
    const char* data;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* state);
};


template <class T>
class BSTArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

class PipboyArray : public PipboyValue {
public:
    explicit PipboyArray(PipboyValue* parent);

    static void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton()->Allocate(size, 0, false);
    }

private:
    struct AddedIdEntry {
        uint32_t id;
        AddedIdEntry* next;
    };

    struct AddedIdSet {
        uint32_t flags;
        uint32_t capacity;
        uint32_t freeEntries;
        uint32_t freeIndex;
        const AddedIdEntry* endOfChain;
        uint64_t allocatorState;
        AddedIdEntry* entries;
    };

    BSTArray<PipboyValue*> children;
    unsigned char arrayState[8];
    AddedIdSet addedIds;
    BSTArray<uint32_t> removedIds;
    bool orderChanged;
};

class PipboyMemberMap {
    struct MemberEntry {
        BSFixedString name;
        PipboyValue* value;
        MemberEntry* next;
    };

    MemberEntry* FindMember(const BSFixedString& name)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uintptr_t>(name.GetData()), 0);
        MemberEntry* match = nullptr;
        if (entries) {
            MemberEntry* entry = &entries[crc & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->name == name) {
                        match = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != endOfChain);
            }
        }
        return match;
    }

public:
    template <class T>
    bool GetAt(const BSFixedString& name, T*& value)
    {
        if (MemberEntry* entry = FindMember(name)) {
            value = static_cast<T*>(entry->value);
            return true;
        }
        return false;
    }

private:
    unsigned int flags;
    unsigned int capacity;
    unsigned int freeEntries;
    unsigned int freeIndex;
    MemberEntry* endOfChain;
    uint64_t allocatorState;
    MemberEntry* entries;
};

class PipboyObject : public PipboyValue {
    friend class PipboyInventoryData;

    void AddMember(const BSFixedString& name, PipboyValue* value);

public:
    template <class T>
    T* GetMember(const BSFixedString& name)
    {
        T* value = nullptr;
        memberMap.GetAt(name, value);
        return value;
    }

private:
    unsigned char memberState[8];
    PipboyMemberMap memberMap;
};

class PipboyInventoryData {
    PipboyArray* RetrievePipboyArrayFromItem(const BGSInventoryItem* item);

    unsigned char dataGroupState[0xe8];
    PipboyObject* inventory;
};

// src: PC_PDB_2019 0x140c10240
PipboyArray* PipboyInventoryData::RetrievePipboyArrayFromItem(const BGSInventoryItem* item)
{
    char arrayKeyChar[10];
    FormatTextBuffer(arrayKeyChar, sizeof(arrayKeyChar), "%d", item->object->GetFormType());
    const BSFixedString name(arrayKeyChar);
    PipboyArray* array = inventory->GetMember<PipboyArray>(name);
    if (array == nullptr) {
        PipboyObject* parent = inventory;
        array = new PipboyArray(parent);
        parent->AddMember(name, array);
    }
    return array;
}
}   // namespace ns_PipboyInventoryData_RetrievePipboyArrayFromItem

// @f4 0x140c105b0  game/interface/PipboyInventoryData.cpp:1949
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_PipboyInventoryData_RepopulateItemCardOnSection {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
struct PipboyUInt : PipboyValue {
  unsigned value;
};
extern void BSCRC32_GenerateCRC_uint64(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
struct MemberMapStorage {
  struct Entry {
    BSFixedString key;
    PipboyValue *value;
    Entry *next;
  };
  void *tableState;
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline Entry *Find(const BSFixedString &key) const {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, (unsigned __int64)key.pData, 0);
    Entry *match = 0;
    if (entries) {
      Entry *e = entries + ((capacity - 1) & hash);
      if (e && e->next) {
        do {
          if (e->key.pData == key.pData) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  __forceinline bool GetAt(const BSFixedString &key, PipboyValue *&output) const {
    Entry *e = Find(key);
    bool hit = e != 0;
    if (hit)
      output = e->value;
    return hit;
  }
};
struct PipboyObject : PipboyValue {
  MemberMapStorage MemberMap;
  template <class T> __forceinline T *Get(const BSFixedString &key) const {
    PipboyValue *value = 0;
    MemberMap.GetAt(key, value);
    return static_cast<T *>(value);
  }
};
struct PipboyArray : PipboyValue {
  PipboyValue **data;
  PipboyObject *GetObject(unsigned index) const { return static_cast<PipboyObject *>(data[index]); }
};

struct StackEntry {
  PipboyObject *object;
};
struct StackNode {
  StackNode *next, *prev;
  StackEntry *entry;
};
struct ItemEntry {
  struct Iterator {
    StackNode *node;
    Iterator(StackNode *n) : node(n) {}
    StackEntry *operator*() const { return node->entry; }
    bool operator!=(const Iterator &other) const { return node != other.node; }
    Iterator &operator++() {
      node = node->next;
      return *this;
    }
  };
  StackNode *head;
  Iterator begin() const { return head ? head->next : 0; }
  Iterator end() const { return head; }
};
struct ItemSlot {
  int key;
  ItemEntry *value;
  ItemSlot *next;
};

extern void BSCRC32_GenerateCRC_2(unsigned &, unsigned, unsigned);
class ItemKernel {
public:
  unsigned flags, capacity, freeCount, lastFree;
  ItemSlot *sentinel;
  void *allocator;
  ItemSlot *entries;
  __forceinline ItemSlot *Find(int key) const {
    unsigned hash;
    BSCRC32_GenerateCRC_2(hash, key, 0);
    ItemSlot *match = 0;
    if (entries) {
      ItemSlot *slot = entries + (hash & (capacity - 1));
      if (slot && slot->next) {
        do {
          if (slot->key == key) {
            match = slot;
            break;
          }
          slot = slot->next;
        } while (slot && slot != sentinel);
      }
    }
    return match;
  }
  __forceinline bool GetAt(int id, ItemEntry *&entry) const {
    ItemSlot *slot = Find(id);
    if (slot)
      entry = slot->value;
    return slot != 0;
  }
};
class TESBoundObject;
class BGSInventoryItem {
public:
  class Stack;
  TESBoundObject* object;
  Stack *stackData;
};
typedef const BGSInventoryItem::Stack *StackPtr;
struct UpdatedCardSlot {
  StackPtr key;
  UpdatedCardSlot *next;
};
extern UpdatedCardSlot BSTScatterTableKernel_deadbeef_BGSInventoryItem;
struct UpdatedCards;

extern void BSTScatterTableBase_dtor_BGSInventoryItem(UpdatedCards *);
extern void BSTScatterTableBase_Rehash_BGSInventoryItem(UpdatedCards *);
struct UpdatedCards {

  unsigned flags, capacity, freeCount, lastFree;
  UpdatedCardSlot *sentinel;
  void *allocator;
  UpdatedCardSlot *entries;
  UpdatedCards() : capacity(0), freeCount(0), lastFree(0), sentinel(&BSTScatterTableKernel_deadbeef_BGSInventoryItem), entries(0) {}
  ~UpdatedCards() { BSTScatterTableBase_dtor_BGSInventoryItem(this); }
  static __forceinline unsigned Hash(StackPtr stack) {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, (unsigned __int64)stack, 0);
    return hash;
  }
  __forceinline bool Contains(StackPtr stack) const {
    unsigned h = Hash(stack);
    if (entries) {
      UpdatedCardSlot *slot = entries + (h & (capacity - 1));
      if (slot && slot->next) {
        do {
          if (slot->key == stack)
            return true;
          slot = slot->next;
        } while (slot && slot != sentinel);
      }
    }
    return false;
  }
  __forceinline void Add(StackPtr stack) {
    size_t h = Hash(stack);
    for (;;) {
      if (entries) {
        unsigned mask = capacity - 1;
        UpdatedCardSlot *slot = entries + (h & mask);
        if (!slot->next) {
          --freeCount;
          slot->key = stack;
          slot->next = sentinel;
          return;
        }
        UpdatedCardSlot *probe = slot;
        do {
          if (probe->key == stack)
            return;
          probe = probe->next;
        } while (probe != sentinel);
        UpdatedCardSlot *spare = 0;
        if (freeCount) {
          unsigned cursor = lastFree;
          while (!spare) {
            cursor = (cursor - 1) & mask;
            UpdatedCardSlot *candidate = entries + cursor;
            if (!candidate->next)
              spare = candidate;
          }
          lastFree = cursor;
          --freeCount;
          UpdatedCardSlot *home = entries + (Hash(slot->key) & (capacity - 1));
          if (slot == home) {
            UpdatedCardSlot *next = slot->next;
            spare->key = stack;
            spare->next = next;
            slot->next = spare;
          } else {
            while (home->next != slot)
              home = home->next;
            memcpy_s(spare, sizeof(*spare), slot, sizeof(*slot));
            home->next = spare;
            slot->key = stack;
            slot->next = sentinel;
          }
          return;
        }
      }
      BSTScatterTableBase_Rehash_BGSInventoryItem(this);
    }
  }
};

// The table pointer, hash and occupied entry follow the receiver.
// @f4-second-body 0x140c1c6c0
bool BSTScatterTableKernel_SetAt_BGSInventoryItem_Stack_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(UpdatedCards *set, UpdatedCardSlot *entries, unsigned hash,
                   UpdatedCardSlot *entry) {
  bool inserted = false;
  if (entries) {
    unsigned index = hash & (set->capacity - 1);
    UpdatedCardSlot *slot = entries + index;
    if (!slot->next) {
      memcpy_s(slot, sizeof(*slot), entry, sizeof(*entry));
      slot->next = set->sentinel;
      --set->freeCount;
      inserted = true;
    } else {
      UpdatedCardSlot *spare = 0;
      // Growth doubles the capacity, so a displaced entry always has room.
      if (set->freeCount) {
        while (!spare) {
          set->lastFree = (set->lastFree - 1) & (set->capacity - 1);
          UpdatedCardSlot *candidate = entries + set->lastFree;
          if (!candidate->next)
            spare = candidate;
        }
        --set->freeCount;
      }
      UpdatedCardSlot *home = entries + (UpdatedCards::Hash(slot->key) & (set->capacity - 1));
      if (slot == home) {
        memcpy_s(spare, sizeof(*spare), entry, sizeof(*entry));
        spare->next = slot->next;
        slot->next = spare;
      } else {
        while (home->next != slot)
          home = home->next;
        memcpy_s(spare, sizeof(*spare), slot, sizeof(*slot));
        home->next = spare;
        memcpy_s(slot, sizeof(*slot), entry, sizeof(*entry));
        slot->next = set->sentinel;
      }
      inserted = true;
    }
  }
  return inserted;
}

// The receiver supplies the old table and its capacity.
// @f4-second-body 0x140c1ba90
void BSTScatterTableBase_Rehash_BGSInventoryItem(UpdatedCards *set) {
  unsigned count = set->capacity;
  UpdatedCardSlot *old = set->entries;
  unsigned capacity = count ? count * 2 : 8;
  UpdatedCardSlot *entries = static_cast<UpdatedCardSlot *>(
      MemoryManager::Instance().Allocate(sizeof(UpdatedCardSlot) * capacity, 0, false));
  set->entries = entries;
  set->capacity = capacity;
  set->freeCount = capacity;
  set->lastFree = capacity;
  if (entries) {
    for (unsigned n = capacity; n; --n, ++entries)
      entries->next = 0;
  }
  if (old) {
    UpdatedCardSlot *slot = old;
    while (count--) {
      if (slot->next) {
        unsigned hash = UpdatedCards::Hash(slot->key);
        BSTScatterTableKernel_SetAt_BGSInventoryItem_Stack_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(set, set->entries, hash, slot);
      }
      ++slot;
    }
    MemoryManager::Instance().Deallocate(old, false);
  }
}

// The entry cleanup receives the same slot for the key and value.
extern void BSTScatterTableKernel_NoOpFunctor_BGSInventoryItem(UpdatedCardSlot *, UpdatedCardSlot *);

// Occupied slots release their entries before the table storage is freed.
// @f4-second-body 0x140c188d0
void BSTScatterTableBase_dtor_BGSInventoryItem(UpdatedCards *set) {
  UpdatedCardSlot *slot = set->entries;
  if (slot) {
    unsigned count = set->capacity;
    while (count--) {
      if (slot->next) {
        BSTScatterTableKernel_NoOpFunctor_BGSInventoryItem(slot, slot);
        slot->next = 0;
      }
      ++slot;
    }
    UpdatedCardSlot *storage = set->entries;
    MemoryManager::Instance().Deallocate(storage, false);
    set->capacity = 0;
    set->freeCount = 0;
    set->entries = 0;
    set->lastFree = 0;
  } else {
    set->capacity = 0;
    set->freeCount = 0;
    set->lastFree = 0;
  }
}

struct CardSet {
  void *tableState;
  UpdatedCards kernel;
};
class BGSInventoryInterface;
extern const BGSInventoryItem *BGSInventoryInterface_RequestInventoryItem(const BGSInventoryInterface *, const unsigned &);
extern StackPtr BGSInventoryItem_GetStackAt(const BGSInventoryItem *, unsigned);
extern BGSInventoryInterface *BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern BSFixedString PipboyInventoryData_FormIDKeySC, PipboyInventoryData_HandleIDKeySC, PipboyInventoryData_StackIDKeySC, PipboyInventoryData_ItemCardInfoKeySC, PipboyInventoryData_ComponentsKeySC;
extern const char str_d[];
extern int BSsprintf_char_uint64(char *, size_t, const char *, ...);
extern unsigned PipboyArray_GetSize(const PipboyArray *);
extern void PipboyObject_RemoveMember(PipboyObject *, const BSFixedString &);
class PipboyInventoryData;

extern void PipboyInventoryData_PopulateItemCardInfo(PipboyInventoryData *, const BGSInventoryItem *, StackPtr,
                          PipboyObject *);
extern void PipboyInventoryData_PopulateComparisonInfoForSection(PipboyInventoryData *, ENUM_FORM_ID);
class PipboyInventoryData {
  char dataGroupAndSinks[0xe8];
  PipboyObject &rInventoryObject;
  void *itemMapState;
  ItemKernel ItemEntries;
  void RepopulateItemCardOnSection(ENUM_FORM_ID aiItemtypeID);
};
// src: PC_PDB_2019 0x140c105b0
void PipboyInventoryData::RepopulateItemCardOnSection(ENUM_FORM_ID aiItemtypeID) {
  CardSet updatedItemCards;
  char arrayKeyChar[10];
  BSsprintf_char_uint64(arrayKeyChar, sizeof(arrayKeyChar), str_d, aiItemtypeID);
  BSFixedString arrayKey(arrayKeyChar);
  PipboyArray *items = rInventoryObject.Get<PipboyArray>(arrayKey);
  if (items) {
    for (unsigned i = 0; i < PipboyArray_GetSize(items); ++i) {
      int id = items->GetObject(i)->Get<PipboyUInt>(PipboyInventoryData_FormIDKeySC)->value;
      if (!ItemEntries.Find(id))
        continue;
      // The first lookup established the key. No map mutation occurs between lookups.
      ItemEntry *pitemEntry;
      ItemEntries.GetAt(id, pitemEntry);
      for (ItemEntry::Iterator n = pitemEntry->begin(); n != pitemEntry->end(); ++n) {
        PipboyObject *object = (*n)->object;
        PipboyUInt *handleValue = object->Get<PipboyUInt>(PipboyInventoryData_HandleIDKeySC);
        PipboyArray *indices = object->Get<PipboyArray>(PipboyInventoryData_StackIDKeySC);
        unsigned stackID = static_cast<PipboyUInt *>(indices->data[0])->value;
        unsigned handle = handleValue->value;
        const BGSInventoryItem *inventoryItem = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, handle);
        if (inventoryItem && inventoryItem->stackData) {
          StackPtr stack = BGSInventoryItem_GetStackAt(inventoryItem, stackID);
          if (stack && !updatedItemCards.kernel.Contains(stack)) {
            PipboyObject_RemoveMember(object, PipboyInventoryData_ItemCardInfoKeySC);
            PipboyObject_RemoveMember(object, PipboyInventoryData_ComponentsKeySC);
            PipboyInventoryData_PopulateItemCardInfo(this, inventoryItem, stack, object);
            updatedItemCards.kernel.Add(stack);
          }
        }
      }
    }
  }
  PipboyInventoryData_PopulateComparisonInfoForSection(this, aiItemtypeID);
}
}   // namespace ns_PipboyInventoryData_RepopulateItemCardOnSection
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x140c11300  game/interface/PipboyInventoryData.cpp:2324
namespace ns_PipboyInventoryData_RemoveItem {

class TESFileArray;

class TESForm : public BaseFormComponent {
public:
    uint32_t GetFormID() const { return formID; }
    uint8_t GetFormType() const { return formType; }

private:
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESBoundObject : public TESForm {};

class BGSInventoryItem {
public:
    TESBoundObject* object;
};

int FormatTextBuffer(char* buffer, size_t capacity, const char* format, ...);

class BSFixedString {
public:
    explicit BSFixedString(const char* text);
    ~BSFixedString();

    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* GetData() const { return data; }

private:
    const char* data;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    void Deallocate(void* block, bool aligned);

    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* state);
};

struct TableId;
void TableId_Lookup(TableId*);

struct TableId {
    ~TableId() { TableId_Lookup(this); }

    uint32_t index;
    uint32_t generation;
};

namespace InventoryInterface {
class Handle {
    TableId id;
};
}

namespace Json {
class Value;
}

class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize(Json::Value&) const;
    virtual void SerializeChanges(BSBinarySerializer&, bool);
    virtual uint8_t GetType() const;

private:
    unsigned int uiId;
    bool isDirtyToGame;
    bool isDirtyToCompanion;
    PipboyValue* parentValue;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    T GetValue() const { return value; }

    void SetValue(const T& newValue)
    {
        if (value != newValue) {
            value = newValue;
            OnValueChanged();
        }
    }

protected:
    virtual void OnValueChanged();

private:
    T value;
};

class PipboyArray : public PipboyValue {
public:
    unsigned int GetSize() const;
    void RemoveElement(unsigned int index);

    PipboyValue* operator[](unsigned int index) const { return static_cast<PipboyValue**>(elements.data)[index]; }

private:
    BSTArrayHeapAllocator elements;
    BSTArrayBase elementCount;
};

template <class Key>
struct BSTScatterTableHash;

template <>
struct BSTScatterTableHash<int> {
    static void Generate(unsigned int& crc, int key) { BSCRC32::GenerateCRC(crc, static_cast<unsigned int>(key), 0); }
};

template <>
struct BSTScatterTableHash<BSFixedString> {
    static void Generate(unsigned int& crc, const BSFixedString& key)
    {
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uintptr_t>(key.GetData()), 0);
    }
};

template <class Key, class Value>
class BSTScatterTable {
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    const Entry* Find(const Entry* buckets, unsigned int crc, const Key& key) const
    {
        const Entry* match = nullptr;
        if (buckets) {
            const Entry* entry = &buckets[crc & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        match = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return match;
    }

public:
    template <class T>
    bool GetAt(const Key& key, T*& value) const
    {
        unsigned int crc;
        BSTScatterTableHash<Key>::Generate(crc, key);
        return GetAt(key, crc, value);
    }

    template <class T>
    bool GetAt(const Key& key, unsigned int crc, T*& value) const
    {
        const Entry* entry = Find(entries, crc, key);
        const bool found = entry != nullptr;
        if (found)
            value = static_cast<T*>(entry->value);
        return found;
    }

    void RemoveAt(unsigned int crc, const Key& key)
    {
        if (!entries)
            return;

        Entry* entry = entries + ((capacity - 1) & static_cast<uint64_t>(crc));
        if (!entry->next)
            return;

        Entry* previous = nullptr;
        do {
            if (entry->key == key) {
                Entry* next = entry->next;
                if (next == sentinel) {
                    if (previous)
                        previous->next = sentinel;
                    entry->next = nullptr;
                } else {
                    entry->next = nullptr;
                    memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                    next->next = nullptr;
                }
                ++freeCount;
                return;
            }
            previous = entry;
            entry = entry->next;
        } while (entry != sentinel);
    }

private:
    unsigned int flags;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    Entry* sentinel;
    uint64_t allocatorState;
    Entry* entries;
};

class PipboyObject : public PipboyValue {
public:
    template <class T>
    T* GetMember(const BSFixedString& name)
    {
        T* value = nullptr;
        members.GetAt(name, value);
        return value;
    }

private:
    unsigned char memberState[8];
    BSTScatterTable<BSFixedString, PipboyValue*> members;
};

template <class T, class Allocator>
class BSTList {
    struct Node {
        Node* next;
        Node* prev;
        T value;
    };

public:
    class Iterator {
    public:
        explicit Iterator(Node* node) : node(node) {}
        ~Iterator() {}

        bool operator!=(const Iterator& other) const { return node != other.node; }
        const T& operator*() const { return node->value; }
        Iterator& operator++()
        {
            node = node->next;
            return *this;
        }

    private:
        Node* node;
    };

    Iterator begin() const { return Iterator(sentinel ? sentinel->next : nullptr); }
    Iterator end() const { return Iterator(sentinel); }

    unsigned int GetSize() const
    {
        unsigned int size = 0;
        if (sentinel) {
            for (Node* node = sentinel->next; node != sentinel; node = node->next)
                ++size;
        }
        return size;
    }

    void Clear();

    ~BSTList()
    {
        Clear();
        if (Node* head = sentinel) {
            MemoryManager::GetSingleton()->Deallocate(head, false);
            sentinel = nullptr;
        }
    }

private:
    Node* sentinel;
};

extern const BSFixedString formIdKey_PipboyInventoryData_FormIDKeySC;
extern const BSFixedString hasStimpakKey_PipboyInventoryData_StimpakIDIsValidKeySC;
extern const BSFixedString hasRadAwayKey_PipboyInventoryData_RadawayIDIsValidKeySC;
extern TESBoundObject* stimpak_StimpakObject_pForm;
extern TESBoundObject* radAway_RadAwayObject_pForm;

class PipboyInventoryData {
    struct StackEntry {
        PipboyObject* object;
        InventoryInterface::Handle handle;

        static void operator delete(void* storage)
        {
            MemoryManager::GetSingleton()->Deallocate(storage, false);
        }
    };

    struct ItemEntry {
        BSTList<StackEntry*, BSTListHeapAllocator> stacks;

        static void operator delete(void* storage)
        {
            MemoryManager::GetSingleton()->Deallocate(storage, false);
        }
    };

    void RemoveItem(const BGSInventoryItem* item);
    void RemoveComponents(const BGSInventoryItem* item);
    void RemoveObjectFromSortData(PipboyObject* object);
    void IncrementVersion();

    unsigned char dataGroupState[0xe8];
    PipboyObject* inventory;
    uint64_t inventoryState;
    BSTScatterTable<int, ItemEntry*> itemEntries;
};

// src: PC_PDB_2019 0x140c11300
void PipboyInventoryData::RemoveItem(const BGSInventoryItem* apInventoryItem)
{
    const int formId = apInventoryItem->object->GetFormID();
    ItemEntry* entry = nullptr;
    if (!itemEntries.GetAt(formId, entry))
        return;

    for (auto stack = entry->stacks.begin(); stack != entry->stacks.end() && entry->stacks.GetSize(); ++stack) {
        if (*stack) {
            RemoveObjectFromSortData((*stack)->object);
            delete *stack;
        }
        RemoveComponents(apInventoryItem);
    }
    {
        unsigned int crc;
        BSTScatterTableHash<int>::Generate(crc, formId);
        itemEntries.RemoveAt(crc, formId);
    }
    delete entry;

    char arrayKeyChar[10];
    FormatTextBuffer(arrayKeyChar, sizeof(arrayKeyChar), "%d", apInventoryItem->object->GetFormType());
    const BSFixedString arrayKey(arrayKeyChar);
    PipboyArray* array = inventory->GetMember<PipboyArray>(arrayKey);
    if (array) {
        for (unsigned int index = 0; index < array->GetSize(); ++index) {
            PipboyObject* object = static_cast<PipboyObject*>((*array)[index]);
            if (object->GetMember<PipboyPrimitiveValue<unsigned int>>(formIdKey_PipboyInventoryData_FormIDKeySC)->GetValue() ==
                static_cast<unsigned int>(formId))
                array->RemoveElement(index);
        }
    }

    if (apInventoryItem->object->GetFormID() == stimpak_StimpakObject_pForm->GetFormID())
        inventory->GetMember<PipboyPrimitiveValue<bool>>(hasStimpakKey_PipboyInventoryData_StimpakIDIsValidKeySC)->SetValue(false);
    if (apInventoryItem->object->GetFormID() == radAway_RadAwayObject_pForm->GetFormID())
        inventory->GetMember<PipboyPrimitiveValue<bool>>(hasRadAwayKey_PipboyInventoryData_RadawayIDIsValidKeySC)->SetValue(false);
    IncrementVersion();
}
}   // namespace ns_PipboyInventoryData_RemoveItem

// @f4 0x140c11df0  game/interface/PipboyInventoryData.cpp:2763
namespace ns_PipboyInventoryData_ClearAllItemsOnSection {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

int FormatTextBuffer(char* apBuffer, unsigned __int64 auiSize, const char* apFormat, ...);


extern "C" const char str_d[];

class PipboyValue
{
public:
};

class PipboyArray : public PipboyValue
{
public:
    void Clear();
};

struct PipboyMemberMap
{
    struct Entry
    {
        BSFixedString Key;
        PipboyValue* pValue;
        Entry* pNext;
    };

    Entry* Find(const BSFixedString& arName, unsigned int auiHash) const
    {
        Entry* pResult = 0;
        if (pEntries) {
            Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key.pData == arName.pData) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    void GetAt(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arName.pData, 0);
        Entry* pEntry = Find(arName, uiHash);
        if (pEntry) {
            arpValue = pEntry->pValue;
        }
    }

    char pad00[0x0c];
    unsigned int uiCapacity;   // +0x0c
    char pad10[0x8];
    Entry* pSentinel;          // +0x18
    char pad20[0x8];
    Entry* pEntries;           // +0x28
};

class PipboyObject : public PipboyValue
{
public:
    void GetMember(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        Members.GetAt(arName, arpValue);
    }

    char pad00[0x18];
    PipboyMemberMap Members;   // +0x18
};


class PipboyInventoryData
{
private:
    void ClearAllItemsOnSection(ENUM_FORM_ID aiItemtypeID);

    char pad00[0xe8];
    PipboyObject* pSections;   // +E8
};

// src: PC_PDB_2019 0x140c11df0
void PipboyInventoryData::ClearAllItemsOnSection(ENUM_FORM_ID aiItemtypeID)
{
    char arrayKeyChar[10];
    FormatTextBuffer(arrayKeyChar, 10, str_d, aiItemtypeID);
    BSFixedString arrayKey(arrayKeyChar);
    PipboyValue* pValue = 0;
    pSections->GetMember(arrayKey, pValue);
    if (pValue)
        static_cast<PipboyArray*>(pValue)->Clear();
}
}   // namespace ns_PipboyInventoryData_ClearAllItemsOnSection

// @f4 0x140c11fb0  game/interface/PipboyInventoryData.cpp:379
namespace ns_PipboyInventoryData_lambda_fd9100b3_operator_call {
// A reference-counted object released through a virtual call.
struct TBO_InstanceData {
    virtual void DeleteThis(uint32_t flags);

    long uiRefCount;
};

// A 16-byte local built from the actor; it holds a counted reference.
struct ActorRef {
    ~ActorRef()
    {
        TBO_InstanceData* object = ref;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0) {
            object->DeleteThis(1);
        }
    }

    uint64_t unk00;
    TBO_InstanceData* ref;
};

struct Manager {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    void* unkA8;
};

struct Actor {
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

// One entry of the value table: a key and the amount accumulated for it.
struct KeyedValue {
    uint32_t key;
    float value;
};

struct KeyedValueTable {
    uint64_t unk00;
    BSTArrayHeapAllocator items;
    BSTArrayBase count;
};

// The values the callback captures.
struct AccumulateCaptures {
    uint64_t* source;
    float* scale;
    float* bonus;
    KeyedValueTable* table;
};

extern void* pPlayer_2;
extern float real_3f800000;

void BGSObjectInstance_ctor_TESForm(ActorRef* out, Actor* actor, int flags);
bool BGSEntryPoint_HandleEntryPoint(int id, void* form, uint64_t* source, ActorRef* target, void* extra, float* value);
Manager* BSTSingletonImplicit_ActorValue_QInstance();
uint32_t InventoryUserUIUtils_GetDamageTypePosition_BGSDamageType(Actor* actor);

int PipboyInventoryData_lambda_fd9100b3_operator_call(AccumulateCaptures* captures, Actor* apForm, int amount)
{
    ActorRef damageTypeInstance;
    BGSObjectInstance_ctor_TESForm(&damageTypeInstance, apForm, 0);

    float modifier = real_3f800000;
    BGSEntryPoint_HandleEntryPoint(0x5d, pPlayer_2, captures->source, &damageTypeInstance, 0, &modifier);

    float value = (float)amount * *captures->scale * modifier;
    void* location = apForm->unk20;
    if (location == BSTSingletonImplicit_ActorValue_QInstance()->unkA8) {
        value += *captures->bonus;
    }

    uint32_t key = InventoryUserUIUtils_GetDamageTypePosition_BGSDamageType(apForm);
    KeyedValueTable* table = captures->table;
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < table->count.size && index == 0xFFFFFFFF; ++i) {
        if (key == static_cast<KeyedValue*>(table->items.data)[i].key) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        static_cast<KeyedValue*>(table->items.data)[index].value += value;
    }
    return BSContainer::Continue;
}
}   // namespace ns_PipboyInventoryData_lambda_fd9100b3_operator_call

// @f4 0x140c120f0  game/interface/PipboyInventoryData.cpp:401
namespace ns_PipboyInventoryData_lambda_ecc0a0cc_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        kAbort = 0,
        kContinue = 1
    };
}



template <class T>
class BSTSmartPointer
{
public:
    T* pObject;

    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* pObj = pObject;
        if (pObj && _InterlockedDecrement(&pObj->uiRefCount) == 0)
        {
            delete pObj;
        }
    }
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class EffectArrayIterator
{
public:
    EffectArrayIterator(T* apPtr) : pCurrent(apPtr) {}
    T& operator*() const { return *pCurrent; }
    EffectArrayIterator& operator++() { ++pCurrent; return *this; }
    bool operator!=(EffectArrayIterator aOther) const { return pCurrent != aOther.pCurrent; }

private:
    T* pCurrent;
};

template <class T, class Allocator>
class EffectArray : public Allocator, public BSTArrayBase
{
public:
    EffectArrayIterator<T> begin() const
    {
        if (!size)
            return 0;
        return static_cast<T*>(data);
    }

    EffectArrayIterator<T> end() const
    {
        return size ? static_cast<T*>(data) + size : 0;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& arFunctor) const
    {
        for (const auto& rItem : *this)
        {
            if (arFunctor(rItem) != BSContainer::kContinue)
                return BSContainer::kAbort;
        }
        return BSContainer::kContinue;
    }
};

class EnchantmentItem : public TESForm
{
public:
    uint64_t uiMagicItemData[15];
    EffectArray<EffectItem*, BSTArrayHeapAllocator> EffectList;
};

struct EffectItemVisitor
{
    BGSObjectInstance& rEnchantment;
    BGSObjectInstance& rUnknownTarget;
    void* pCollector;

    EffectItemVisitor(BGSObjectInstance& arEnch, BGSObjectInstance& arUnknownTarget, void* apCollector)
        : rEnchantment(arEnch), rUnknownTarget(arUnknownTarget), pCollector(apCollector)
    {
    }

    BSContainer::ForEachResult PipboyInventoryData_lambda_e2ac6d63_operator_call(EffectItem* apEffect) const;

    BSContainer::ForEachResult operator()(EffectItem* apEffect) const
    {
        return PipboyInventoryData_lambda_e2ac6d63_operator_call(apEffect);
    }
};

struct EnchantmentVisitor
{
    void* pCollector;

    BSContainer::ForEachResult operator()(EnchantmentItem* apEnch) const;
};

// src: PC_PDB_2019 0x140c120f0
BSContainer::ForEachResult EnchantmentVisitor::operator()(EnchantmentItem* apEnch) const
{
    BGSObjectInstance enchantment(apEnch, 0);
    BGSObjectInstance unknownTarget(0, 0);
    if (apEnch)
    {
        EffectItemVisitor kVisitor(enchantment, unknownTarget, pCollector);
        apEnch->EffectList.ForEach(kVisitor);
    }
    return BSContainer::kContinue;
}
}   // namespace ns_PipboyInventoryData_lambda_ecc0a0cc_operator_call

// @f4 0x140c12560  game/interface/PipboyInventoryData.cpp:644
namespace ns_PipboyInventoryData_lambda_7659d2c7_operator_call {
struct BSFixedString {
  const char *data;
};
struct BSFixedStringCS {
  const char *data;
  BSFixedStringCS *BSFixedStringCS_ctor_char(const char *);
  void BSFixedStringCS_dtor();
  ~BSFixedStringCS() { BSFixedStringCS_dtor(); }
};
class PipboyValue {
public:
  PipboyValue(unsigned __int64 parent);
  virtual ~PipboyValue();
  virtual void CleanDirtyToGame();
  virtual void Serialize(void *);
  virtual void SerializeChanges(void *, bool);
  virtual unsigned char GetType();
  virtual void ValueChanged();
  unsigned id;
  bool dirtyGame, dirtyCompanion;
  PipboyValue *parent;
};
template <class T> struct PipboyPrimitiveValue : PipboyValue {
  __forceinline PipboyPrimitiveValue(PipboyValue *owner, T initial)
      : PipboyValue((unsigned __int64)owner), value(initial) {}
  T value;
};
struct PipboyObject : PipboyValue {};
class PipboyArray : public PipboyValue {
public:
  PipboyArray(PipboyValue *owner);
};
struct BGSComponent {
  char formState[0x14];
  unsigned formID;
  char pad[0x68 - 0x18];
  TESFullName fullName;
};
struct FavoritesManager {};

extern void BSCRC32_GenerateCRC_uint64(unsigned &aiCRC, unsigned __int64 auiData,
                          unsigned aInitialValue);
extern PipboyArray *PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(PipboyObject *self,
                                  const BSFixedString &arName);
extern PipboyObject &PipboyArray_CreateElement_PipboyObject(PipboyArray *self);
extern void *PipboyObject_CreateMember_BSFixedStringCS(PipboyObject *self, const BSFixedString &arName,
                           const BSFixedStringCS &aValue);
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence);
extern void *PipboyObject_GetMember_PipboyPrimitiveValue_unsigned_int_PipboyInventoryData(PipboyObject *self, const BSFixedString &arName);
extern void PipboyObject_AddMember(PipboyObject *self, const BSFixedString &arName,
                          PipboyValue *apMember);
extern bool FavoritesManager_IsComponentFavorite(const FavoritesManager *self,
                          const BGSComponent *apComponent);
extern char const *BGSInventoryItem_GetDisplayFullName_uint(const BGSInventoryItem *self,
                                 unsigned auiStackID);

struct Entry {
  const void *key;
  PipboyObject *value;
  Entry *next;
};
struct Kernel;
extern bool BSTScatterTableKernel_SetAt_BGSComponent_PipboyObject_NoOpPreviousValueFunctor(Kernel *self, Entry *apTable, unsigned auiHashValue,
                          const BGSComponent *const &aKey,
                          PipboyObject *const &aValue,
                          NoOpPreviousValueFunctor &arPreviousValueHandler);
extern void BSTScatterTableBase_Rehash_BGSComponent(Kernel *self);
struct Kernel {
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline Entry *Find(const BGSComponent *key) {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, (unsigned __int64)key, 0);
    Entry *match = 0;
    if (entries) {
      Entry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == key) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  __forceinline void SetAt(const BGSComponent *hashKey, const BGSComponent *const &key, PipboyObject *const &value) {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, (unsigned __int64)hashKey, 0);
    unsigned hashValue = hash;
    NoOpPreviousValueFunctor handler;
    while (!BSTScatterTableKernel_SetAt_BGSComponent_PipboyObject_NoOpPreviousValueFunctor(this, entries, hashValue, key, value, handler))
      BSTScatterTableBase_Rehash_BGSComponent(this);
  }
};

struct MemberEntry {
  const char *key;
  PipboyValue *value;
  MemberEntry *next;
};
struct MemberMap {
  void *tableState;
  unsigned metadata, capacity, freeCount, freeIndex;
  MemberEntry *sentinel;
  void *allocator;
  MemberEntry *entries;
  __forceinline MemberEntry *Find(const BSFixedString &key) {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, (unsigned __int64)key.data, 0);
    MemberEntry *match = 0;
    if (entries) {
      MemberEntry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == key.data) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  __forceinline PipboyValue *Get(const BSFixedString &key) {
    PipboyValue *value = 0;
    MemberEntry *e = Find(key);
    bool hit = e != 0;
    if (hit)
      value = e->value;
    return value;
  }
};
struct PipboyObjectBody : PipboyObject {
  MemberMap members;
};

struct PipboyInventoryData {
  char pad0[0xe8];
  PipboyObject *root;
  char pad1[0x128 - 0xf0];
  Kernel components;
};

extern BSFixedString PipboyInventoryData_InventoryComponentsKeySC, PipboyInventoryData_TextKeySC, PipboyInventoryData_CountKeySC,
    PipboyInventoryData_ComponentFormIDKeySC, PipboyInventoryData_TaggedForSearchKeySC, PipboyInventoryData_ComponentOwnersKeySC;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern FavoritesManager *BSTSingletonSDMBase_pinstanceS_FavoritesManager;

static inline void *AllocateValue(unsigned __int64 size) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState((char *)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

struct lambda_7659d2c78939f22cee978fc47b83666e {
  PipboyInventoryData *self;
  const unsigned *count;
  const BGSInventoryItem *const *item;
  int operator()(const BGSComponent *apForm, unsigned aCount) const;
};

// src: PC_PDB_2019 0x140c12560
int lambda_7659d2c78939f22cee978fc47b83666e::operator()(
    const BGSComponent *apForm, unsigned aCount) const {
  const BGSComponent *key = apForm;
  Entry *pcomponentEntry = self->components.Find(apForm);
  PipboyObject *pcomponent = pcomponentEntry ? pcomponentEntry->value : 0;
  if (pcomponent) {
    PipboyPrimitiveValue<unsigned> *countValue =
        (PipboyPrimitiveValue<unsigned> *)PipboyObject_GetMember_PipboyPrimitiveValue_unsigned_int_PipboyInventoryData(pcomponent,
                                                         PipboyInventoryData_CountKeySC);
    unsigned total = *count * aCount + countValue->value;
    if (countValue->value != total) {
      countValue->value = total;
      countValue->ValueChanged();
    }
  } else {
    PipboyArray *array = PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(self->root, PipboyInventoryData_InventoryComponentsKeySC);
    PipboyObject &created = PipboyArray_CreateElement_PipboyObject(array);
    pcomponent = &created;
    PipboyObject *stored = pcomponent;
    {
      BSFixedStringCS name;
      PipboyObject_CreateMember_BSFixedStringCS(pcomponent, PipboyInventoryData_TextKeySC,
                    *name.BSFixedStringCS_ctor_char(apForm->fullName.GetFullName()));
    }
    {
      unsigned formID = apForm->formID;
      void *mem = AllocateValue(0x20);
      PipboyValue *v =
          mem ? new (mem) PipboyPrimitiveValue<unsigned>(pcomponent, formID)
              : 0;
      PipboyObject_AddMember(pcomponent, PipboyInventoryData_ComponentFormIDKeySC, v);
    }
    {
      unsigned total = *count * aCount;
      void *mem = AllocateValue(0x20);
      PipboyValue *v =
          mem ? new (mem) PipboyPrimitiveValue<unsigned>(pcomponent, total)
              : 0;
      PipboyObject_AddMember(pcomponent, PipboyInventoryData_CountKeySC, v);
    }
    {
      bool favorite = FavoritesManager_IsComponentFavorite(BSTSingletonSDMBase_pinstanceS_FavoritesManager, apForm);
      void *mem = AllocateValue(0x20);
      PipboyValue *v =
          mem ? new (mem) PipboyPrimitiveValue<bool>(pcomponent, favorite)
              : 0;
      PipboyObject_AddMember(pcomponent, PipboyInventoryData_TaggedForSearchKeySC, v);
    }
    {
      void *mem = AllocateValue(0x80);
      PipboyValue *v = mem ? new (mem) PipboyArray(pcomponent) : 0;
      PipboyObject_AddMember(pcomponent, PipboyInventoryData_ComponentOwnersKeySC, v);
    }
    self->components.SetAt(apForm, key, stored);
  }
  PipboyObjectBody *body = static_cast<PipboyObjectBody *>(pcomponent);
  PipboyArray *components =
      (PipboyArray *)body->members.Get(PipboyInventoryData_ComponentOwnersKeySC);
  PipboyObject &entry = PipboyArray_CreateElement_PipboyObject(components);
  {
    BSFixedStringCS label;
    PipboyObject_CreateMember_BSFixedStringCS(&entry, PipboyInventoryData_TextKeySC,
                  *label.BSFixedStringCS_ctor_char(BGSInventoryItem_GetDisplayFullName_uint(*item, 0)));
  }
  return 1;
}
}   // namespace ns_PipboyInventoryData_lambda_7659d2c7_operator_call

// @f4 0x140c129f0  game/interface/PipboyInventoryData.cpp:686
namespace ns_PipboyInventoryData_lambda_4ac3eecd_operator_call {
struct PipboyValue;
struct ValueMethods {
  void (*base[5])();
  void (*Changed)(PipboyValue *);
};
struct PipboyValue {
  ValueMethods *methods;
  char valueState[16];
};
struct PipboyUInt : PipboyValue {
  unsigned value;
  void Set(unsigned next) {
    if (value != next) {
      value = next;
      methods->Changed(this);
    }
  }
};
struct BSFixedStringCS {
  const char *data;
  void BSFixedStringCS_ctor_2(const BSFixedStringCS &);
  BSFixedStringCS *BSFixedStringCS_ctor_char(const char *);
  void BSFixedStringCS_dtor();
  ~BSFixedStringCS() { BSFixedStringCS_dtor(); }
};
struct PipboyString : PipboyValue {
  BSFixedStringCS value;
};
extern void BSCRC32_GenerateCRC_uint64(unsigned &aiCRC, unsigned __int64 auiData,
                          unsigned aInitialValue);
struct BSFixedString {
  const char *data;
};
struct MemberMapStorage {
  struct Entry {
    BSFixedString key;
    PipboyValue *value;
    Entry *next;
  };
  void *tableState;
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline Entry *Find(const BSFixedString &key) const {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, (unsigned __int64)key.data, 0);
    Entry *match = 0;
    if (entries) {
      Entry *e = entries + ((capacity - 1) & hash);
      if (e && e->next) {
        do {
          if (e->key.data == key.data) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  __forceinline bool GetAt(const BSFixedString &key,
                           PipboyValue *&output) const {
    Entry *e = Find(key);
    bool hit = e != 0;
    if (hit)
      output = e->value;
    return hit;
  }
};
struct PipboyObject : PipboyValue {
  MemberMapStorage MemberMap;
  template <class T> __forceinline T *Get(const BSFixedString &key) const {
    PipboyValue *value = 0;
    MemberMap.GetAt(key, value);
    return static_cast<T *>(value);
  }
};
struct PipboyArray : PipboyValue {
  PipboyValue **data;
};
extern void *PipboyObject_GetMember_PipboyPrimitiveValue_unsigned_int_PipboyInventoryData(PipboyObject *self, const BSFixedString &arName);
extern PipboyArray *PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(PipboyObject *self,
                                  const BSFixedString &arName);
extern unsigned PipboyArray_GetSize(const PipboyArray *self);
extern void PipboyArray_RemoveElement(PipboyArray *self, unsigned aiIndex);
extern char const *BGSInventoryItem_GetDisplayFullName_uint(const BGSInventoryItem *self,
                                 unsigned auiStackID);
extern "C" __declspec(dllimport) int memcpy_s(void *, unsigned __int64, const void *, unsigned __int64);

struct Entry {
  const void *key;
  PipboyObject *value;
  Entry *next;
};
struct Kernel {
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline Entry *Find(const void *key) {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, (unsigned __int64)key, 0);
    Entry *match = 0;
    if (entries) {
      Entry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == key) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  __forceinline void Remove(const void *key) {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, (unsigned __int64)key, 0);
    if (entries) {
      Entry *e = &entries[hash & (capacity - 1)];
      if (e->next) {
        Entry *prev = 0;
        do {
          if (e->key == key) {
            Entry *next = e->next;
            if (next == sentinel) {
              if (prev)
                prev->next = sentinel;
              e->next = 0;
            } else {
              e->next = 0;
              memcpy_s(e, 0x18, next, 0x18);
              next->next = 0;
            }
            ++freeCount;
            break;
          }
          prev = e;
          e = e->next;
        } while (e != sentinel);
      }
    }
  }
};
struct PipboyInventoryData {
  char pad0[0xe8];
  PipboyObject *root;
  char pad1[0x128 - 0xf0];
  Kernel components;
};

extern BSFixedString PipboyInventoryData_InventoryComponentsKeySC, PipboyInventoryData_TextKeySC, PipboyInventoryData_CountKeySC,
    PipboyInventoryData_ComponentOwnersKeySC;

struct lambda_4ac3eecd5200524db0fa507f046e3eae {
  PipboyInventoryData *self;
  const unsigned *count;
  const BGSInventoryItem *const *item;
  int operator()(const void *apForm, unsigned aCount) const;
};

// src: PC_PDB_2019 0x140c129f0
int lambda_4ac3eecd5200524db0fa507f046e3eae::operator()(const void *apForm,
                                                        unsigned aCount) const {
  const void *key = apForm;
  Entry *entry = self->components.Find(key);
  PipboyObject *pcomponent = entry ? entry->value : 0;
  if (pcomponent) {
    PipboyUInt *countValue =
        (PipboyUInt *)PipboyObject_GetMember_PipboyPrimitiveValue_unsigned_int_PipboyInventoryData(pcomponent, PipboyInventoryData_CountKeySC);
    countValue->Set(countValue->value - *count * aCount);
    PipboyArray *components = PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(pcomponent, PipboyInventoryData_ComponentOwnersKeySC);
    bool removed = false;
    for (unsigned i = 0; !removed && i < PipboyArray_GetSize(components); ++i) {
      PipboyObject *component = static_cast<PipboyObject *>(components->data[i]);
      bool same;
      {
        BSFixedStringCS name;
        name.BSFixedStringCS_ctor_2(component->Get<PipboyString>(PipboyInventoryData_TextKeySC)->value);
        BSFixedStringCS label;
        same = label.BSFixedStringCS_ctor_char(BGSInventoryItem_GetDisplayFullName_uint(*item, 0))->data == name.data;
      }
      if (same) {
        PipboyArray_RemoveElement(components, i);
        removed = true;
      }
    }
    if (PipboyArray_GetSize(components) == 0) {
      PipboyArray *array = self->root->Get<PipboyArray>(PipboyInventoryData_InventoryComponentsKeySC);
      bool done = false;
      for (unsigned i = 0; !done && i < PipboyArray_GetSize(array); ++i) {
        if (pcomponent == array->data[i]) {
          PipboyArray_RemoveElement(array, i);
          done = true;
        }
      }
      self->components.Remove(key);
    }
  }
  return 1;
}
}   // namespace ns_PipboyInventoryData_lambda_4ac3eecd_operator_call

// @f4 0x140c12e60  game/interface/PipboyInventoryData.cpp:823
namespace ns_GetItemCardEntry {
// Pipboy value layouts as in the submitted siblings 0x140c142f0 and 0x140c129f0 (PipboyInventoryData.obj).
class BSFixedStringCS {
public:
    BSFixedStringCS(const BSFixedStringCS& arString);   // out of line in the listing
    BSFixedStringCS(BSFixedStringCS&& arString);        // out of line in the listing
    ~BSFixedStringCS();                                 // out of line in the listing
    bool operator==(const BSFixedStringCS& arString) const { return data == arString.data; }
    const char* data;
};
struct BSFixedString {
    const char* data;
    bool operator==(const BSFixedString& rhs) const { return data == rhs.data; }
};
extern void BSCRC32_GenerateCRC_uint64(unsigned& aiCRC, unsigned __int64 auiData, unsigned aInitialValue);   // BSCRC32::GenerateCRC

template <class T> struct PipboyPrimitiveValue : PipboyValue {
    T Value;   // 0x18
    operator T() const { return Value; }
};
struct MemberMapStorage {
    struct Entry {
        BSFixedString key;
        PipboyValue* value;
        Entry* next;
    };
    void* tableState;
    unsigned metadata, capacity, freeCount, freeIndex;
    Entry* sentinel;
    void* allocator;
    Entry* entries;
    Entry* Find(const BSFixedString& key) const {
        unsigned hash;
        BSCRC32_GenerateCRC_uint64(hash, (unsigned __int64)key.data, 0);
        Entry* match = 0;
        if (entries) {
            Entry* e = entries + ((capacity - 1) & hash);
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        match = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return match;
    }
    bool GetAt(const BSFixedString& key, PipboyValue*& output) const {
        Entry* e = Find(key);
        bool hit = e != 0;
        if (hit)
            output = e->value;
        return hit;
    }
};
struct PipboyObject : PipboyValue {
    MemberMapStorage MemberMap;   // 0x18
    template <class T> T* GetMember(const BSFixedString& arName) const {
        PipboyValue* value = 0;
        MemberMap.GetAt(arName, value);
        return static_cast<T*>(value);
    }
};
struct PipboyArray : PipboyValue {
    PipboyValue** data;   // 0x18
};
// PipboyObject::GetMember<PipboyArray> and PipboyArray::GetSize, called out of line in the listing
extern PipboyArray* PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(PipboyObject* self, const BSFixedString& arName);
extern unsigned PipboyArray_GetSize(const PipboyArray* self);

extern BSFixedString PipboyInventoryData_ItemCardInfoKeySC, PipboyInventoryData_TextKeySC;

// src: PC_PDB_2019 0x140c12e60 (`anonymous namespace'::GetItemCardEntry; an unreferenced anonymous-namespace function
// is discarded by the compiler, so it is written under its address name)
PipboyObject* GetItemCardEntry(PipboyObject* apItemObj, const BSFixedStringCS& aValueID)
{
    PipboyObject* pResult = 0;
    if (apItemObj) {
        PipboyArray* pList = PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(apItemObj, PipboyInventoryData_ItemCardInfoKeySC);
        for (unsigned i = 0; !pResult && i < PipboyArray_GetSize(pList); ++i) {
            PipboyObject* pEntry = static_cast<PipboyObject*>(pList->data[i]);
            PipboyPrimitiveValue<BSFixedStringCS>* pValueID;
            if (pEntry && (pValueID = pEntry->GetMember<PipboyPrimitiveValue<BSFixedStringCS> >(PipboyInventoryData_TextKeySC)) != 0 &&
                BSFixedStringCS(*pValueID) == aValueID)
                pResult = pEntry;
        }
    }
    return pResult;
}
}   // namespace ns_GetItemCardEntry

// @f4 0x140c13930  game/interface/PipboyInventoryData.cpp:1671
namespace ns_PipboyInventoryData_lambda_9f7090dd_operator_call {
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() const { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() const { return iterator(size == 0 ? 0 : GetData() + size); }

    template <class Visitor>
    BSContainer::ForEachResult ForEach(Visitor& visit) const
    {
        iterator current = begin();
        iterator last = end();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (current != last) {
            result = visit(*current);
            if (result != BSContainer::kContinue)
                break;
            ++current;
        }
        return result;
    }
};







namespace BGSMod
{
    namespace Template
    {
        class Template;

        class Items : public BaseFormComponent
        {
        public:
            BSTArray<Template*> Templates;  // +08 guess
        };
    }
}



class TESBoundObject : public TESObject
{
public:
    struct BOUND_DATA
    {
        short sMinX;  // guess
        short sMinY;  // guess
        short sMinZ;  // guess
        short sMaxX;  // guess
        short sMaxY;  // guess
        short sMaxZ;  // guess
    };

    BOUND_DATA BoundData;                       // +20
    BGSMod::Template::Items ObjectTemplate;     // +30
    BGSPreviewTransform PreviewTransform;       // +50
    BGSSoundTagComponent SoundTagComponent;     // +60
};



class MagicItem : public TESBoundObject, public TESFullName, public BGSKeywordForm {
public:
    BSTArray<EffectItem*> listOfEffects;
};

class EnchantmentItem : public MagicItem {};
class PipboyInventoryData;
class PipboyArray;

// The capture names are inferred from the item-card callback.
struct lambda_9f7090dd335f61535d6a9f8f8742851e {
    PipboyInventoryData* inventory;
    PipboyArray& entries;
    BSContainer::ForEachResult operator()(const EnchantmentItem* apEnch) const;
};

struct lambda_2be16369557feea04d819a563e5dfc49;
BSContainer::ForEachResult PipboyInventoryData_lambda_2be16369_operator_call(const lambda_2be16369557feea04d819a563e5dfc49*, EffectItem*);

struct lambda_2be16369557feea04d819a563e5dfc49 {
    PipboyArray& entries;
    const lambda_9f7090dd335f61535d6a9f8f8742851e* enclosure;
    BSContainer::ForEachResult operator()(EffectItem* item) const { return PipboyInventoryData_lambda_2be16369_operator_call(this, item); }
};

// src: PC_PDB_2019 0x140c13930
BSContainer::ForEachResult lambda_9f7090dd335f61535d6a9f8f8742851e::operator()(const EnchantmentItem* apEnch) const
{
    if (apEnch) {
        lambda_2be16369557feea04d819a563e5dfc49 visitor = { entries, this };
        apEnch->listOfEffects.ForEach(visitor);
    }
    return BSContainer::kContinue;
}
}   // namespace ns_PipboyInventoryData_lambda_9f7090dd_operator_call

// @f4 0x140c142f0  game/interface/PipboyInventoryData.cpp:2568
namespace ns_PipboyInventoryData_lambda_c2c85e48_operator_call {
struct PipboyValue;
struct ValueMethods {
  void (*base[5])();
  void (*Changed)(PipboyValue *);
};
struct PipboyValue {
  ValueMethods *methods;
  char valueState[16];
};
struct PipboyBool : PipboyValue {
  bool value;
  void Set(bool flag) {
    if (value != flag) {
      value = flag;
      methods->Changed(this);
    }
  }
};
struct PipboyUInt : PipboyValue {
  unsigned value;
};
struct BSFixedStringCS {
  const char *data;
  void BSFixedStringCS_ctor_2(const BSFixedStringCS &);
  BSFixedStringCS *BSFixedStringCS_ctor_char(const char *);
  void BSFixedStringCS_dtor();
  ~BSFixedStringCS() { BSFixedStringCS_dtor(); }
};
struct PipboyString : PipboyValue {
  BSFixedStringCS value;
};
void BSCRC32_GenerateCRC_uint64(unsigned &, const char *, unsigned);
struct BSFixedString {
  const char *data;
  bool operator==(const BSFixedString &rhs) const { return data == rhs.data; }
};
struct MemberMapStorage {
  struct Entry {
    BSFixedString key;
    PipboyValue *value;
    Entry *next;
  };
  void *tableState;
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *Find(const BSFixedString &key) const {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, key.data, 0);
    Entry *match = 0;
    Entry *e = 0;
    if (entries) {
      e = entries + ((capacity - 1) & hash);
      if (e && e->next) {
        do {
          if (e->key == key) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  bool GetAt(const BSFixedString &key, PipboyValue *&output) const {
    Entry *e = Find(key);
    bool hit = e != 0;
    if (hit)
      output = e->value;
    return hit;
  }
};
struct PipboyObject : PipboyValue {
  MemberMapStorage MemberMap;
  template <class T> T *Get(const BSFixedString &key) const {
    PipboyValue *value = 0;
    MemberMap.GetAt(key, value);
    return static_cast<T *>(value);
  }
};
template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
};
struct PipboyArray : PipboyValue {
  BSTArray<PipboyValue *> Elements;
};
unsigned PipboyArray_GetSize(const PipboyArray *);
extern BSFixedString PipboyInventoryData_ComponentsKeySC;
extern BSFixedString PipboyInventoryData_TextKeySC;
extern BSFixedString PipboyInventoryData_TaggedForSearchKeySC;
extern BSFixedString PipboyInventoryData_HandleIDKeySC;
struct BGSInventoryItem {
  TESForm *object;
};
class BGSInventoryInterface {
public:
  BGSInventoryItem *RequestInventoryItem(const unsigned &);
};
class FavoritesManager {
public:
  bool DoesItemProvideComponentForFavoritedItem(TESForm *);
};
extern BGSInventoryInterface *BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern FavoritesManager *BSTSingletonSDMBase_pinstanceS_FavoritesManager;
struct NameSource;
struct NameMethods {
  void (*base[8])();
  const char *(*GetName)(NameSource *);
};
struct NameSource {
  NameMethods *methods;
};
struct Component {
  char formState[0x68];
  NameSource fullName;
};
struct ComponentEvent {
  Component *component;
  bool favorite;
};
struct lambda_c2c85e48c587e3423afd91b2ce165a49 {
  ComponentEvent *event;
  void operator()(PipboyArray *apArray) const;
};
// src: PC_PDB_2019 0x140c142f0
void lambda_c2c85e48c587e3423afd91b2ce165a49::operator()(
    PipboyArray *apArray) const {
  if (!apArray)
    return;
  for (unsigned i = 0; i < PipboyArray_GetSize(apArray); ++i) {
    PipboyObject *item = static_cast<PipboyObject *>(apArray->Elements[i]);
    if (!item)
      continue;
    PipboyArray *components = item->Get<PipboyArray>(PipboyInventoryData_ComponentsKeySC);
    if (components) {
      for (unsigned j = 0; j < PipboyArray_GetSize(components); ++j) {
        PipboyObject *component =
            static_cast<PipboyObject *>(components->Elements[j]);
        bool same;
        {
          BSFixedStringCS name;
          name.BSFixedStringCS_ctor_2(
              component->Get<PipboyString>(PipboyInventoryData_TextKeySC)->value);
          BSFixedStringCS label;
          NameSource &source = event->component->fullName;
          same = name.data ==
                 label.BSFixedStringCS_ctor_char(source.methods->GetName(&source))->data;
        }
        if (same)
          component->Get<PipboyBool>(PipboyInventoryData_TaggedForSearchKeySC)->Set(event->favorite);
      }
    }
    unsigned handle = item->Get<PipboyUInt>(PipboyInventoryData_HandleIDKeySC)->value;
    BGSInventoryItem *inventoryItem = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(handle);
    if (inventoryItem) {
      TESForm *form = inventoryItem->object;
      FavoritesManager *manager = BSTSingletonSDMBase_pinstanceS_FavoritesManager;
      PipboyBool *value = item->Get<PipboyBool>(PipboyInventoryData_TaggedForSearchKeySC);
      value->Set(manager->DoesItemProvideComponentForFavoritedItem(form));
    }
  }
}
}   // namespace ns_PipboyInventoryData_lambda_c2c85e48_operator_call

// @f4 0x140c15e70  bscore/BSTArray.h:700
namespace ns_BSTArray_PipboyObject_BSTArrayHeapAllocator_ForEach_lambda_88d973a9 {
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }

extern char MemoryManager_Instance_cbuffer[];       // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;  // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};
class PipboyArray;

class PipboyValue
{
public:
    PipboyValue(PipboyValue* apParent);
    unsigned int GetId() const;
    virtual ~PipboyValue();

    static void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }

    unsigned long long uiUnknown08;  // meaning unknown
    unsigned long long uiUnknown10;  // meaning unknown
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    PipboyPrimitiveValue(T aValue, PipboyValue* apParent) : PipboyValue(apParent), kValue(aValue) {}
    T kValue;
};

class PipboyObject : public PipboyValue
{
};

class PipboyArray : public PipboyValue
{
public:
    template <class T>
    PipboyPrimitiveValue<T>& CreateElement(T aValue)
    {
        PipboyPrimitiveValue<T>* pElement = new PipboyPrimitiveValue<T>(aValue, this);
        AddElement(pElement);
        return *pElement;
    }

private:
    void AddElement(PipboyValue* apValue);
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() const { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() const { return iterator(size == 0 ? 0 : GetData() + size); }

    template <class Visitor>
    BSContainer::ForEachResult ForEach(const Visitor& functor)
    {
        iterator current = begin();
        iterator last = end();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (current != last) {
            result = functor(*current);
            if (result != BSContainer::kContinue)
                break;
            ++current;
        }
        return result;
    }
};

// The capture name is a guess.
class lambda_88d973a9abc28ee6f881faad85d12ae9 {
public:
    PipboyArray*& pArray;
    BSContainer::ForEachResult operator()(PipboyObject* apObject) const
    {
        pArray->CreateElement<unsigned int>(apObject->GetId());
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140c15e70
template BSContainer::ForEachResult BSTArray<PipboyObject*, BSTArrayHeapAllocator>::ForEach<lambda_88d973a9abc28ee6f881faad85d12ae9>(const lambda_88d973a9abc28ee6f881faad85d12ae9& functor);
}   // namespace ns_BSTArray_PipboyObject_BSTArrayHeapAllocator_ForEach_lambda_88d973a9

// @f4 0x140c16920  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_54ba5e51 {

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
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_54ba5e51(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_3689ff35(Manager* manager, Pair* pair);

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
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_54ba5e51(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_3689ff35(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_54ba5e51

// @f4 0x140c169b0  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_b561313f {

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
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b561313f(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_02fc1470(Manager* manager, Pair* pair);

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
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b561313f(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_02fc1470(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_b561313f

// @f4 0x140c18df0  game/interface/PipboyInventoryData.cpp:1177
namespace ns_ItemEntrySorter_operator_call {
class BSFixedStringCS {
public:
    BSFixedStringCS(const BSFixedStringCS& other);
    BSFixedStringCS(BSFixedStringCS&& other);
    ~BSFixedStringCS();
    const char* QString() const;

    const char* data;
};

struct TESBoundObject {
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t formID;
};

class BGSInventoryItem {
public:
    TESBoundObject* object;
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const uint32_t& handleId) const;
};


struct PipboyPrimitiveUInt32 : PipboyValue {
    uint32_t value;
};

struct PipboyPrimitiveFloat : PipboyValue {
    float value;
};

struct PipboyPrimitiveString : PipboyValue {
    BSFixedStringCS value;

    BSFixedStringCS GetValue() const {
        return value;
    }
};

struct PipboyArray : PipboyValue {
    PipboyPrimitiveUInt32** data;
};

struct PipboyObject {
    uint64_t unk00;
};

namespace InventoryUserUIUtils {
    uint32_t GetNumDamagePositions();
}

extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern uint64_t PipboyInventoryData_TextKeySC;
extern uint64_t PipboyInventoryData_HandleIDKeySC;
extern uint64_t PipboyInventoryData_StackIDKeySC;
extern uint64_t PipboyInventoryData_ValueKeySC;
extern uint64_t PipboyInventoryData_ItemCardWeightKeySC;
extern uint64_t PipboyInventoryData_ItemCardValueKeySC;
extern uint64_t PipboyInventoryData_ItemCardAccuracyKeySC;
extern uint64_t PipboyInventoryData_ItemCardRangeKeySC;
extern uint64_t PipboyInventoryData_ItemCardRoFKeySC;

PipboyPrimitiveUInt32* PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu(PipboyObject* obj, const uint64_t& key);
PipboyArray* PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(PipboyObject* obj, const uint64_t& key);
PipboyPrimitiveString* PipboyObject_GetPrimitiveMember_BSFixedStringCS_PipboyPerksMenu(PipboyObject* obj, const uint64_t& key);
PipboyPrimitiveFloat* PipboyObject_GetPrimitiveMember_float_PipboyRadioMenu(PipboyObject* obj, const uint64_t& key);
PipboyObject* GetItemCardDamageEntry(PipboyObject* obj, uint32_t index);

struct ItemEntrySorter {
    int32_t sortMode;

    int ItemEntrySorter_operator_call(PipboyObject* apP0, PipboyObject* apP1) const;
};

int ItemEntrySorter_HealthSorter(const ItemEntrySorter* self, const BGSInventoryItem* item0, uint32_t stack0,
                  const BGSInventoryItem* item1, uint32_t stack1);
int ItemEntrySorter_ItemCardValueSorter(const ItemEntrySorter* self, PipboyObject* apP0, PipboyObject* apP1, const uint64_t& key);
int ItemEntrySorter_StackCountSorter(const ItemEntrySorter* self, const BGSInventoryItem* item0, uint32_t stack0,
                  const BGSInventoryItem* item1, uint32_t stack1);

inline int ComparePtrPresence(const void* a, const void* b) {
    int res = 0;
    if (a && !b) {
        res = -1;
    } else if (!a && b) {
        res = 1;
    }
    return res;
}

inline int CompareFormID(const BGSInventoryItem* item0, const BGSInventoryItem* item1) {
    int res = 0;
    uint32_t formId0 = item0->object->formID;
    uint32_t formId1 = item1->object->formID;
    if (formId0 < formId1) {
        res = -1;
    } else if (formId0 > formId1) {
        res = 1;
    }
    return res;
}

// src: PC_PDB_2019 0x140c18df0
int ItemEntrySorter::ItemEntrySorter_operator_call(PipboyObject* apP0, PipboyObject* apP1) const
{
    int result = ComparePtrPresence(apP0, apP1);

    if (apP0 && apP1) {
        switch (sortMode) {
        case 6:
            result = ItemEntrySorter_ItemCardValueSorter(this, apP0, apP1, PipboyInventoryData_ItemCardWeightKeySC);
            break;
        case 5:
            result = ItemEntrySorter_ItemCardValueSorter(this, apP0, apP1, PipboyInventoryData_ItemCardValueKeySC);
            break;
        case 2:
            result = ItemEntrySorter_ItemCardValueSorter(this, apP0, apP1, PipboyInventoryData_ItemCardRoFKeySC);
            break;
        case 3:
            result = ItemEntrySorter_ItemCardValueSorter(this, apP0, apP1, PipboyInventoryData_ItemCardRangeKeySC);
            break;
        case 4:
            result = ItemEntrySorter_ItemCardValueSorter(this, apP0, apP1, PipboyInventoryData_ItemCardAccuracyKeySC);
            break;
        case 1:
            {
                float dmg0 = 0.0f;
                float dmg1 = 0.0f;
                for (uint32_t i = 0; i < InventoryUserUIUtils::GetNumDamagePositions(); ++i) {
                    PipboyObject* entry0 = GetItemCardDamageEntry(apP0, i + 1);
                    if (entry0) {
                        dmg0 += PipboyObject_GetPrimitiveMember_float_PipboyRadioMenu(entry0, PipboyInventoryData_ValueKeySC)->value;
                    }
                    PipboyObject* entry1 = GetItemCardDamageEntry(apP1, i + 1);
                    if (entry1) {
                        dmg1 += PipboyObject_GetPrimitiveMember_float_PipboyRadioMenu(entry1, PipboyInventoryData_ValueKeySC)->value;
                    }
                }
                if (!(dmg0 >= dmg1)) {
                    result = 1;
                } else if (dmg0 > dmg1) {
                    result = -1;
                }
            }
            break;
        default:
            break;
        }

        if (result == 0) {
            PipboyPrimitiveString* name0 = PipboyObject_GetPrimitiveMember_BSFixedStringCS_PipboyPerksMenu(apP0, PipboyInventoryData_TextKeySC);
            PipboyPrimitiveString* name1 = PipboyObject_GetPrimitiveMember_BSFixedStringCS_PipboyPerksMenu(apP1, PipboyInventoryData_TextKeySC);
            result = ComparePtrPresence(name0, name1);
            if (name0 && name1) {
                BSFixedStringCS s1 = name1->GetValue();
                BSFixedStringCS s0 = name0->GetValue();
                result = strcmp(BSFixedStringCS(static_cast<BSFixedStringCS&&>(s0)).QString(),
                                BSFixedStringCS(static_cast<BSFixedStringCS&&>(s1)).QString());
            }
        }

        if (result == 0) {
            result = ItemEntrySorter_ItemCardValueSorter(this, apP0, apP1, PipboyInventoryData_ItemCardValueKeySC);
        }
        if (result == 0) {
            result = ItemEntrySorter_ItemCardValueSorter(this, apP0, apP1, PipboyInventoryData_ItemCardValueKeySC);
        }

        if (result == 0) {
            PipboyPrimitiveUInt32* handle0 = PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu(apP0, PipboyInventoryData_HandleIDKeySC);
            PipboyPrimitiveUInt32* handle1 = PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu(apP1, PipboyInventoryData_HandleIDKeySC);
            PipboyArray* stackIds0 = PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(apP0, PipboyInventoryData_StackIDKeySC);
            PipboyPrimitiveUInt32* stackId0 = stackIds0->data[0];
            PipboyArray* stackIds1 = PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(apP1, PipboyInventoryData_StackIDKeySC);
            PipboyPrimitiveUInt32* stackId1 = stackIds1->data[0];

            uint32_t handleId = handle0->value;
            const BGSInventoryItem* item0 = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(handleId);
            handleId = handle1->value;
            const BGSInventoryItem* item1 = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(handleId);

            result = ItemEntrySorter_StackCountSorter(this, item0, stackId0->value, item1, stackId1->value);
            if (result == 0) {
                result = CompareFormID(item0, item1);
                if (result == 0) {
                    result = ItemEntrySorter_HealthSorter(this, item0, stackId0->value, item1, stackId1->value);
                }
            }
        }
    }

    return result;
}
}   // namespace ns_ItemEntrySorter_operator_call

// @f4 0x140c1ab10  shared/extradata/ExtraDataList.h:863
namespace ns_ExtraDataList_ItemsInList {
void BSReadWriteLock_LockForRead(void* lock); // LockForRead
void BSReadWriteLock_UnlockRead(void* lock); // UnlockRead
int  BaseExtraList_ItemsInList(void* list);

// Holds a read lock for its lifetime.
struct ReadLocker
{
    ReadLocker(void* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLocker()
    {
        if (lock)
        {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    void* lock;
};

struct ExtraDataList
{
    int ExtraDataList_ItemsInList();

    void*   unk00;
    uint8_t list[0x18]; // 0x08
    uint8_t lock[8];    // 0x20
};

int ExtraDataList::ExtraDataList_ItemsInList()
{
    ReadLocker locker(lock);
    return BaseExtraList_ItemsInList(list);
}
}   // namespace ns_ExtraDataList_ItemsInList

// @f4 0x142a8fab0  game/interface/PipboyInventoryData.cpp:60
namespace ns_init_uAmmoWeightPrecision {
// src: PC_PDB_2019 0x142a8fab0: uAmmoWeightPrecision. One definition, two functions: its dynamic initializer 0x142a8fab0 and its atexit
// destructor 0x142bd2ab0.
SettingT<INISettingCollection> uAmmoWeightPrecision("uAmmoWeightPrecision:Interface", 3u);
}   // namespace ns_init_uAmmoWeightPrecision

// @f4 0x142bd2930
// src: PC_PDB_2019 0x142a8f7b0: fItemCompare_Better1Ratio. One definition, two functions: its dynamic initializer 0x142a8f7b0 and its atexit
// destructor 0x142bd2930.
SettingT<GameSettingCollection> fItemCompare_Better1Ratio("fItemCompare_Better1Ratio", 1.0f);

// @f4 0x142bd2970
// src: PC_PDB_2019 0x142a8f820: fItemCompare_Better2Ratio. One definition, two functions: its dynamic initializer 0x142a8f820 and its atexit
// destructor 0x142bd2970.
SettingT<GameSettingCollection> fItemCompare_Better2Ratio("fItemCompare_Better2Ratio", 1.2f);

// @f4 0x142bd29b0
// src: PC_PDB_2019 0x142a8f890: fItemCompare_Better3Ratio. One definition, two functions: its dynamic initializer 0x142a8f890 and its atexit
// destructor 0x142bd29b0.
SettingT<GameSettingCollection> fItemCompare_Better3Ratio("fItemCompare_Better3Ratio", 1.4f);

// @f4 0x142bd29f0
// src: PC_PDB_2019 0x142a8f900: fItemCompare_Worse1Ratio. One definition, two functions: its dynamic initializer 0x142a8f900 and its atexit
// destructor 0x142bd29f0.
SettingT<GameSettingCollection> fItemCompare_Worse1Ratio("fItemCompare_Worse1Ratio", 1.0f);

// @f4 0x142bd2a30
// src: PC_PDB_2019 0x142a8f970: fItemCompare_Worse2Ratio. One definition, two functions: its dynamic initializer 0x142a8f970 and its atexit
// destructor 0x142bd2a30.
SettingT<GameSettingCollection> fItemCompare_Worse2Ratio("fItemCompare_Worse2Ratio", 0.8f);

// @f4 0x142bd2a70
// src: PC_PDB_2019 0x142a8f9e0: fItemCompare_Worse3Ratio. One definition, two functions: its dynamic initializer 0x142a8f9e0 and its atexit
// destructor 0x142bd2a70.
SettingT<GameSettingCollection> fItemCompare_Worse3Ratio("fItemCompare_Worse3Ratio", 0.6f);

// @f4 0x142bd2ab0
// src: PC_PDB_2019 0x142a8fab0: uAmmoWeightPrecision. One definition, two functions: its dynamic initializer 0x142a8fab0 and its atexit
// destructor 0x142bd2ab0.
SettingT<INISettingCollection> uAmmoWeightPrecision("uAmmoWeightPrecision:Interface", 3u);
