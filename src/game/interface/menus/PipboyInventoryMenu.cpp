// Functions of game/interface/menus/PipboyInventoryMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <type_traits>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <utility>
#include "shared/BSTSmallArrayHeapAllocatorCore.h"
#include "shared/EntryManager.h"
#include "shared/FixedString.h"
#include "shared/Form.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/VtableObject.h"
#include "shared/PipboyPrimitiveValue.h"
#include "shared/PipboyValue.h"
#include "TESForm.h"
#include "fields/PipboyArray.h"
#include "types/BSFixedStringCS.h"
#include "types/ExtraDataList.h"
#include "AIProcess.h"
#include "Actor.h"
#include "enums/BSContainer.h"
#include "enums/DEFAULT_OBJECT.h"
#include "types/ActionInput.h"

// @f4 0x140b8d4f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyInventoryMenu_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PipboyInventoryMenu_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyInventoryMenu_lambda_3917b636_operator_call

// @f4 0x140b8d540  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyInventoryMenu_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool PipboyInventoryMenu_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_PipboyInventoryMenu_lambda_4b841932_operator_call

// @f4 0x140b8d590  game/interface/menus/PipboyInventoryMenu.cpp:121
extern char PipboyInventoryMenu_vftable;

void PipboySubMenu_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* PipboyInventoryMenu_ctor(VtableObject* object)
{
    PipboySubMenu_ctor(object);
    object->vtable = &PipboyInventoryMenu_vftable;
    return object;
}

// @f4 0x140b8e390  game/interface/menus/PipboyInventoryMenu.cpp:153
namespace ns_PipboyInventoryMenu_UpdateItem3D {
// addr: 0x140b8e390
// src: public symbol name, PC_PDB_2019 0x140b8e390
// PipboyInventoryMenu::UpdateItem3D

struct PipboyObject;
struct LocalBGSInventoryInterface;
struct LocalInventory3DManager;

// scatter table lookup on the pipboy object
extern "C" void* PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu_2(PipboyObject* owner, const uint64_t& key);

struct Iter
{
    PipboyObject** p;
    Iter(PipboyObject** q) : p(q) {}
    Iter(uint32_t n, PipboyObject** q) : p(!n ? 0 : q + n) {}
    ~Iter() {}
    bool operator!=(const Iter& o) const { return p != o.p; }
    Iter& operator++() { ++p; return *this; }
    PipboyObject* operator*() const { return *p; }
};

struct ObjectArray {
    PipboyObject** data;
    uint64_t capacity;
    uint32_t size;
};

struct PipboyDataManager {
    uint8_t pad000[0x4a8];
    ObjectArray inventoryObjects;
};

struct TESForm {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct BGSInventoryItem {
    TESForm* object;
};

struct InterfaceOwner {
    uint8_t pad00[0x40];
    uint8_t inventory3D[1];
};

struct PipboyInventoryMenu {
    uint8_t pad00[0x18];
    void PipboyInventoryMenu_UpdateItem3D(int aSelectedIndex);
};

// BGSInventoryInterface::RequestInventoryItem
extern "C" const BGSInventoryItem* BGSInventoryInterface_RequestInventoryItem(LocalBGSInventoryInterface* self, const uint32_t& handle);
// PipboyInventoryMenu::LoadCurrentItem3D
extern "C" void PipboyInventoryMenu_LoadCurrentItem3D(PipboyInventoryMenu* self, const PipboyObject* item);
// InterfaceStrings::QInventoryMenu
extern "C" const BSFixedString& InterfaceStrings_QInventoryMenu();
// Inventory3DManager::DisableRendering
extern "C" void Inventory3DManager_DisableRendering(LocalInventory3DManager* self, const BSFixedString& reason);

extern PipboyDataManager* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
extern LocalBGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern InterfaceOwner* BSTSingletonSDMBase_pinstanceS_PipboyManager;
extern uint64_t PipboyInventoryData_HandleIDKeySC;

void PipboyInventoryMenu::PipboyInventoryMenu_UpdateItem3D(int aSelectedIndex)
{
    PipboyObject* obj = 0;
    uint32_t index = 0;
    PipboyDataManager* mgr = BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
    for (Iter it(!mgr->inventoryObjects.size ? 0 : mgr->inventoryObjects.data); it != Iter(mgr->inventoryObjects.size, mgr->inventoryObjects.data); ++it) {
        if (index == aSelectedIndex) {
            obj = *it;
            break;
        }
        ++index;
    }
    const BGSInventoryItem* item = 0;
    if (obj) {
        uint32_t handle = *(uint32_t*)((uint8_t*)PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu_2(obj, PipboyInventoryData_HandleIDKeySC) + 0x18);
        item = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, handle);
    }
    if (item && item->object->formType != 0x1d)
        PipboyInventoryMenu_LoadCurrentItem3D(this, obj);
    else {
        LocalInventory3DManager* manager = (LocalInventory3DManager*)BSTSingletonSDMBase_pinstanceS_PipboyManager->inventory3D;
        Inventory3DManager_DisableRendering(manager, InterfaceStrings_QInventoryMenu());
    }
}
}   // namespace ns_PipboyInventoryMenu_UpdateItem3D

// @f4 0x140b8e470  game/interface/menus/PipboyInventoryMenu.cpp:424
namespace ns_PipboyInventoryMenu_OnSelectItem {
extern void* BSTSingletonSDMBase_pinstanceS_PlayerControls;

uint32_t PipboyInventoryMenu_DoSelectItem();
void PlayerControls_DoAction(void*, int, int);
void UIUtils_PlayPipboySound(const char*);

void PipboyInventoryMenu_OnSelectItem()
{
    if (PipboyInventoryMenu_DoSelectItem() != 0) {
        PlayerControls_DoAction(BSTSingletonSDMBase_pinstanceS_PlayerControls, DO_ACTION_PIPBOY_SELECT, ActionInput::AP_TRY);
        UIUtils_PlayPipboySound("UIPipBoyOKPress");
    }
}
}   // namespace ns_PipboyInventoryMenu_OnSelectItem

// @f4 0x140b8e920  game/interface/menus/PipboyInventoryMenu.cpp:594
namespace ns_PipboyInventoryMenu_OnNewTab {
class PipboyInventoryMenu;
extern uint32_t CurrFilterIndex;

void PipboyInventoryMenu_UpdatePageFilter(void*);
void PipboyInventoryMenu_UpdateStoredSelections(void*);
void PipboyInventoryMenu_SetItemSortingForTab(void*);

void PipboyInventoryMenu_OnNewTab(PipboyInventoryMenu* object, uint32_t auiStoredTabs)
{
    CurrFilterIndex = auiStoredTabs;
    PipboyInventoryMenu_UpdatePageFilter(object);
    PipboyInventoryMenu_SetItemSortingForTab(object);
    PipboyInventoryMenu_UpdateStoredSelections(object);
}
}   // namespace ns_PipboyInventoryMenu_OnNewTab

// @f4 0x140b8e950  game/interface/menus/PipboyInventoryMenu.cpp:603
namespace ns_PipboyInventoryMenu_DisableItem3D {
struct EventSink;

// Singleton whose event source sits at 0x40.
struct EventHub
{
    uint8_t header[0x40];
    uint8_t source[0x8];  // 0x40
};

extern EventHub* BSTSingletonSDMBase_pinstanceS_PipboyManager;

EventSink* InterfaceStrings_QInventoryMenu();
void Inventory3DManager_DisableRendering(void* source, EventSink* sink);

// Registers the sink with the hub's event source.
void PipboyInventoryMenu_DisableItem3D()
{
    EventHub* hub = BSTSingletonSDMBase_pinstanceS_PipboyManager;
    Inventory3DManager_DisableRendering(hub->source, InterfaceStrings_QInventoryMenu());
}
}   // namespace ns_PipboyInventoryMenu_DisableItem3D

// @f4 0x140b8e980  game/interface/menus/PipboyInventoryMenu.cpp:714
namespace ns_PipboyInventoryMenu_EnableItem3D {
char* InterfaceStrings_QInventoryMenu();
void Inventory3DManager_EnableRendering(char*, char*);
extern char* BSTSingletonSDMBase_pinstanceS_PipboyManager;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PipboyInventoryMenu_EnableItem3D()
{
    char* value1 = BSTSingletonSDMBase_pinstanceS_PipboyManager;
    char* result2 = InterfaceStrings_QInventoryMenu();
    Inventory3DManager_EnableRendering((value1 + 0x40), result2);
}
}   // namespace ns_PipboyInventoryMenu_EnableItem3D

// @f4 0x140b8e9b0  game/interface/menus/PipboyInventoryMenu.cpp:611
extern uint32_t TabFiltersC[7];

int PipboyInventoryMenu_GetTabByFilter(void* self, uint32_t key)
{
    int found = -1;
    uint32_t i = 0;
    do
    {
        if (i >= 7) break;
        if (TabFiltersC[i] == key) found = i;
        ++i;
    } while (found == -1);
    return found;
}

// @f4 0x140b8eb00  game/interface/menus/PipboyInventoryMenu.cpp:584
namespace ns_PipboyInventoryMenu_ClearStoredSelections {
extern uint64_t StoredSelections;
extern uint64_t StoredSelections_2;
extern uint64_t StoredSelections_4;
extern uint32_t StoredSelections_6;
extern uint32_t CurrFilterIndex;

void PipboyInventoryMenu_ClearStoredSelections()
{
    StoredSelections = 0xffffffffffffffffull;
    StoredSelections_2 = 0xffffffffffffffffull;
    StoredSelections_4 = 0xffffffffffffffffull;
    StoredSelections_6 = 0xffffffff;
    CurrFilterIndex = 0;
}
}   // namespace ns_PipboyInventoryMenu_ClearStoredSelections

// @f4 0x140b8eed0  game/interface/menus/PipboyInventoryMenu.cpp:625
namespace ns_PipboyInventoryMenu_HandleInventoryUpdate {
// The engine's global object; the member at +0x300 is the one this code drives.
// src: reasoned name

extern "C" Actor* pPlayer_2;

extern "C" uint16_t AIProcess_GetAll3DUpdateFlags(void* subsystem);
extern "C" void AIProcess_Set3DUpdateFlag(void* subsystem, uint32_t mode);
extern "C" void AIProcess_Update3dModel(void* subsystem, Actor* owner, bool flag);

// Flushes the subsystem when it still has pending work.  src: reasoned name
void PipboyInventoryMenu_HandleInventoryUpdate()
{
    void* subsystem = pPlayer_2->pCurrentProcess;
    if (AIProcess_GetAll3DUpdateFlags(subsystem) == 0)
        return;

    AIProcess_Set3DUpdateFlag(pPlayer_2->pCurrentProcess, 0x10);
    AIProcess_Update3dModel(pPlayer_2->pCurrentProcess, pPlayer_2, true);
}
}   // namespace ns_PipboyInventoryMenu_HandleInventoryUpdate

// @f4 0x140b8ef30  game/interface/menus/PipboyInventoryMenu.cpp:635
namespace ns_PipboyInventoryMenu_SetQuickkey {


class PipboyObject {
public:
    template <class T>
    const T* GetMember(const BSFixedString& key) const;

    template <class T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& key) const;
};

class PipboyArray {
public:
    uint32_t GetSize() const;

    std::aligned_storage<0x18, 8>::type valueMetadata;
    PipboyPrimitiveValue<uint32_t>** elements;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class const_iterator {
    public:
        explicit const_iterator(const T* entry) : entry(entry) {}
        bool operator!=(const const_iterator& other) const { return entry != other.entry; }
        const_iterator& operator++() { ++entry; return *this; }
        const T& operator*() const { return *entry; }

    private:
        const T* entry;
    };

    const_iterator begin() const
    {
        return const_iterator(this->size == 0 ? nullptr : static_cast<const T*>(this->data));
    }

    const_iterator end() const
    {
        return const_iterator(this->size == 0 ? nullptr : static_cast<const T*>(this->data) + this->size);
    }
};

class PipboyDataManager {
public:
    std::aligned_storage<0x4a8, 8>::type precedingData;
    BSTArray<PipboyObject*, BSTArrayHeapAllocator> inventoryItems;
};

class InventoryInterface {
public:
    class Handle {
    public:
        uint32_t id;
    };
};

class FavoritesManager {
public:
    void SetQuickkeyItem(const InventoryInterface::Handle& item,
                         const BSTArray<uint32_t, BSTArrayHeapAllocator>& stacks, int quickkey);
    void QueueBufferedGeometry(int quickkey);
};

namespace UIUtils {
void PlayPipboySound(const char* eventName);
}

extern PipboyDataManager* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
extern FavoritesManager* BSTSingletonSDMBase_pinstanceS_FavoritesManager;
extern const BSFixedString PipboyInventoryData_HandleIDKeySC;
extern const BSFixedString PipboyInventoryData_StackIDKeySC;
extern const BSFixedString PipboyInventoryData_FavoriteKeySC;

void InventoryInterface_Handle_ctor_uint(InventoryInterface::Handle* handle, const uint32_t& id);
void InventoryInterface_Handle_dtor(InventoryInterface::Handle* handle);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator*, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator*, uint32_t count, uint32_t frontCount,
                  uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
void BSTArrayBase_dtor(BSTArrayBase*);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

class PipboyInventoryMenu {
public:
    void SetQuickkey(int aSelectedIndex, int aQuickkeyIndex);
};

// src: PC_PDB_2019 0x140b8ef30
void PipboyInventoryMenu::SetQuickkey(int aSelectedIndex, int aQuickkeyIndex)
{
    const auto& items = BSTSingletonSDMBase_pinstanceS_PipboyDataManager->inventoryItems;
    int index = 0;
    for (auto entry = items.begin();
         entry != items.end();
         ++index, ++entry) {
        if (index != aSelectedIndex)
            continue;

        const PipboyObject* item = *entry;
        if (!item)
            return;

        uint32_t handleID = item->GetPrimitiveMember<uint32_t>(PipboyInventoryData_HandleIDKeySC)->value;
        const PipboyArray* stacks = item->GetMember<PipboyArray>(PipboyInventoryData_StackIDKeySC);
        BSTArray<uint32_t, BSTArrayHeapAllocator> stackArray;
        BSTArrayHeapAllocator_ctor(&stackArray);
        BSTArrayBase_ctor(&stackArray);
        if (stackArray.data) {
            stackArray.Deallocate();
            stackArray.size = 0;
        }

        const uint32_t count = stacks->GetSize();
        if (count == 0 || count == stackArray.size || count <= stackArray.capacity ||
            (stackArray.capacity == 0 ? BSTArrayHeapAllocator_Allocate(&stackArray, count, sizeof(uint32_t))
                                      : BSTArrayHeapAllocator_Reallocate(&stackArray, count, stackArray.size, 0, 0,
                                                     sizeof(uint32_t)))) {
            stackArray.size = count;
        }

        for (uint32_t stackIndex = 0; stackIndex < stacks->GetSize(); ++stackIndex) {
            const PipboyPrimitiveValue<uint32_t>* stack = stacks->elements[stackIndex];
            if (stack)
                static_cast<uint32_t*>(stackArray.data)[stackIndex] = stack->value;
        }

        const PipboyPrimitiveValue<int>* quickkey = item->GetPrimitiveMember<int>(PipboyInventoryData_FavoriteKeySC);
        int newQuickkey = aQuickkeyIndex;
        if (quickkey)
            newQuickkey = quickkey->value == aQuickkeyIndex ? -2 : aQuickkeyIndex;

        InventoryInterface::Handle handle;
        InventoryInterface_Handle_ctor_uint(&handle, handleID);
        BSTSingletonSDMBase_pinstanceS_FavoritesManager->SetQuickkeyItem(handle, stackArray, newQuickkey);
        InventoryInterface_Handle_dtor(&handle);
        BSTSingletonSDMBase_pinstanceS_FavoritesManager->QueueBufferedGeometry(aQuickkeyIndex);
        UIUtils::PlayPipboySound("UIPipBoyFavoriteMenuAssign");

        if (stackArray.data) {
            stackArray.Deallocate();
            stackArray.size = 0;
        }
        BSTArrayBase_dtor(&stackArray);
        BSTArrayHeapAllocator_dtor(&stackArray);
        return;
    }
}
}   // namespace ns_PipboyInventoryMenu_SetQuickkey

// @f4 0x140b8f140  game/interface/menus/PipboyInventoryMenu.cpp:662
namespace ns_PipboyInventoryMenu_ToggleComponentFavorite {
char* TESForm_GetFormByNumericID();
void FavoritesManager_ToggleComponentFavorite(char*, char*);
void UIUtils_PlayPipboySound(const char*);
extern char* BSTSingletonSDMBase_pinstanceS_FavoritesManager;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PipboyInventoryMenu_ToggleComponentFavorite()
{
    char* result1 = TESForm_GetFormByNumericID();
    if (result1 != 0) {
        uint8_t value2 = *((result1 + 0x1A));
        if (value2 == 8) {
            char* value3 = BSTSingletonSDMBase_pinstanceS_FavoritesManager;
            FavoritesManager_ToggleComponentFavorite(value3, result1);
            UIUtils_PlayPipboySound("UIPipBoyFavoriteMenuAssign");
        }
        return;
    }
}
}   // namespace ns_PipboyInventoryMenu_ToggleComponentFavorite

// @f4 0x140b8f180  game/interface/menus/PipboyInventoryMenu.cpp:397
namespace ns_PipboyInventoryMenu_UpdateConditionalDataEntry {
namespace Scaleform { namespace GFx { class Value; } }



class PipboyObject : public PipboyValue
{
public:
    template <typename T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& aKey) const;
};

class PipboySubMenu
{
public:
    template <typename T, typename U>
    static void UpdateSimpleDataEntry(PipboyObject* apDataSource, const BSFixedString& aKeyToUse,
                                      const BSFixedStringCS& aScaleformKeyToUse, Scaleform::GFx::Value& rValueToModify);
    static void UpdateCSStringDataEntryIfPresent(const PipboyObject* apDataSource, const BSFixedString& aKeyToUse,
                                                 const BSFixedStringCS& aScaleformKeyToUse, Scaleform::GFx::Value& rValueToModify);
};

class PipboyInventoryMenu : public PipboySubMenu
{
public:
    static void UpdateConditionalDataEntry(const PipboyObject* apDataSource, const BSFixedString& aKeyOfType,
                                           const BSFixedString& aKeyToUse, const BSFixedStringCS& aScaleformKeyToUse,
                                           Scaleform::GFx::Value& rValueToModify);
};

// src: PC_PDB_2019 0x140b8f180
void PipboyInventoryMenu::UpdateConditionalDataEntry(const PipboyObject* apDataSource, const BSFixedString& aKeyOfType,
                                                     const BSFixedString& aKeyToUse,
                                                     const BSFixedStringCS& aScaleformKeyToUse,
                                                     Scaleform::GFx::Value& rValueToModify)
{
    switch (apDataSource->GetPrimitiveMember<unsigned int>(aKeyOfType)->value) {
    case 0:
        UpdateSimpleDataEntry<long, int>(const_cast<PipboyObject*>(apDataSource), aKeyToUse, aScaleformKeyToUse, rValueToModify);
        break;
    case 1:
        UpdateCSStringDataEntryIfPresent(apDataSource, aKeyToUse, aScaleformKeyToUse, rValueToModify);
        break;
    case 2:
        UpdateSimpleDataEntry<double, float>(const_cast<PipboyObject*>(apDataSource), aKeyToUse, aScaleformKeyToUse, rValueToModify);
        break;
    }
}
}   // namespace ns_PipboyInventoryMenu_UpdateConditionalDataEntry

// @f4 0x140b8f520  game/interface/menus/PipboyInventoryMenu.cpp:485
namespace ns_PipboyInventoryMenu_SortItems {
extern "C" char* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
extern "C" char lambda_1472f570_operator_call_helper[];

extern "C" int PipboyInventoryData_QCurrentSort(char* ctx);
extern "C" void PipboyInventoryData_SortItems(char* ctx, int index);

void PipboyInventoryMenu_SortItems(uint32_t aFilterIndex)
{
    int result = PipboyInventoryData_QCurrentSort(BSTSingletonSDMBase_pinstanceS_PipboyDataManager + 0x358);
    uint32_t bits = *(uint32_t*)(lambda_1472f570_operator_call_helper + (size_t)aFilterIndex * 4 + 0x2d22928);
    int index = result;
    do {
        index = (index < 6) ? index + 1 : 0;
    } while ((bits & (1u << index)) == 0);
    PipboyInventoryData_SortItems(BSTSingletonSDMBase_pinstanceS_PipboyDataManager + 0x358, index);
    *(uint32_t*)(lambda_1472f570_operator_call_helper + (size_t)aFilterIndex * 4 + 0x5a68080) = (uint32_t)index;
}
}   // namespace ns_PipboyInventoryMenu_SortItems

// @f4 0x140b8f5b0  game/interface/menus/PipboyInventoryMenu.cpp:170
namespace ns_PipboyInventoryMenu_PopulateItemcard {
struct BSFixedString { const char* text; };
struct Value;
struct ObjectInterface { void* dispatch; void* movie; };
struct Value {
    ObjectInterface* objectInterface;
    enum Kind { Undefined, Boolean = 2, Int = 3, String = 6, UInt = 4, Number = 5, Display = 10, Managed = 0x40, Mask = 0x8f } type;
    union { void* object; bool boolean; const char* text; double number; uint32_t integer; } data;
    void* auxiliary;
    Value() : objectInterface(0), type(Undefined) {}
    Value(double number) : objectInterface(0), type(Number) { data.number = number; }
    Value(uint32_t number) : objectInterface(0), type(UInt) { data.integer = number; }
    Value(bool value) : objectInterface(0), type(Boolean) { data.boolean = value; }
    Value(int value) : objectInterface(0), type(Int) { data.integer = value; }
    Value(const char* value) : objectInterface(0), type(String) { data.text = value; }
    bool IsManaged() const { return (type & Managed) != 0; }
    bool IsDisplay() const { return (type & Mask) == Display; }
    void Release();
    void Set(BSFixedString& name, Value& input);
    bool Read(const char* name, Value& output);
    void ClearElements();
    void Append(Value& item);
};
const char* BSFixedStringCS_QString(BSFixedString*);
void Scaleform_GFx_Value_ObjectInterface_SetMember(ObjectInterface*, void*, const char*, Value*, bool);
bool Scaleform_GFx_Value_ObjectInterface_GetMember(ObjectInterface*, void*, const char*, Value*, bool);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface*, Value*, void*);
void Scaleform_GFx_Value_ObjectInterface_RemoveElements(ObjectInterface*, void*, unsigned, int);
void Scaleform_GFx_Value_ObjectInterface_PushBack(ObjectInterface*, void*, Value*);
void Scaleform_GFx_Movie_CreateObject(void*, Value*, const char*, Value*, unsigned);
void Scaleform_GFx_Movie_CreateArray(void*, Value*);

inline void Value::Release() {
    if (IsManaged()) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
        objectInterface = 0;
    }
    type = Undefined;
}
inline void Value::Set(BSFixedString& name, Value& input) {
    const char* text = BSFixedStringCS_QString(&name);
    Scaleform_GFx_Value_ObjectInterface_SetMember(objectInterface, data.object, text, &input, IsDisplay());
}
inline bool Value::Read(const char* name, Value& output) {
    return Scaleform_GFx_Value_ObjectInterface_GetMember(objectInterface, data.object, name, &output, IsDisplay());
}
inline void Value::ClearElements() { Scaleform_GFx_Value_ObjectInterface_RemoveElements(objectInterface, data.object, 0, -1); }
inline void Value::Append(Value& item) { Scaleform_GFx_Value_ObjectInterface_PushBack(objectInterface, data.object, &item); }

struct PipValue {
    void* dispatch;
    uint32_t id, flags;
    void* owner;
    union { float floating; uint32_t integer; bool boolean; int32_t signedInteger; BSFixedString string; } data;
};
struct PipCollection;
struct PipboyObject;
struct HashEntry { BSFixedString key; PipValue* value; HashEntry* next; };
void BSCRC32_GenerateCRC_uint64(uint32_t*, const char*, unsigned);
struct PipboyObject {
    PipValue base;
    uint32_t freeCount, capacity;
    uint32_t count, freeIndex;
    HashEntry* MemberMap_pTerminator;
    void* allocator;
    HashEntry* MemberMap_pTable;

    HashEntry* Find(const BSFixedString& key) const {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key.text, 0);
        HashEntry* found = 0;
        if (MemberMap_pTable) {
            HashEntry* entry = MemberMap_pTable + (hash & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key.text == key.text) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry) break;
                } while (entry != MemberMap_pTerminator);
            }
        }
        return found;
    }
    PipValue* Get(const BSFixedString& key) const {
        PipValue* value = 0;
        HashEntry* entry = Find(key);
        if (entry) value = entry->value;
        return value;
    }
};
struct PipCollection {
    void* dispatch;
    uint64_t id, owner;
    union { PipboyObject** objects; PipCollection** groups; } children;
};

void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(ObjectInterface*, Value*, void*);
void Scaleform_RefCountImpl_AddRef(void*);
void Scaleform_GFx_Movie_Release(void*);
bool Scaleform_GFx_Value_ObjectInterface_HasMember(ObjectInterface*, void*, const char*, bool);
PipCollection* PipboyObject_GetMember_PipboyArray_PipboyLogMenu(PipboyObject*, BSFixedString*);
unsigned PipboyArray_GetSize(PipCollection*);
void PipboySubMenu_UpdateCSStringDataEntry(PipboyObject*, BSFixedString*, BSFixedString*, Value*);
void PipboySubMenu_UpdateCSStringDataEntryIfPresent(PipboyObject*, BSFixedString*, BSFixedString*, Value*);
BSFixedString* BSFixedStringCS_ctor_2(BSFixedString*, const BSFixedString*);
BSFixedString* BSFixedStringCS_ctor_3(BSFixedString*, const BSFixedString*);
void BSFixedStringCS_dtor(BSFixedString*);
extern BSFixedString PipboyInventoryMenu_ScaleformTextKeySC;
extern BSFixedString PipboyInventoryMenu_ScaleformCountKeySC;
extern BSFixedString PipboyInventoryMenu_ScaleformTaggedForSearchKeySC;
extern BSFixedString PipboyInventoryMenu_ScaleformDifferenceKeySC;
extern BSFixedString PipboyInventoryMenu_ScaleformDiffRatingKeySC;
extern BSFixedString PipboyInventoryMenu_ScaleformDurationKeySC;
extern BSFixedString PipboyInventoryMenu_ScaleformValueKeySC;
extern BSFixedString PipboyInventoryMenu_ScaleformPrecisionKeySC;
extern BSFixedString PipboyInventoryMenu_ScaleformDamageTypeKeySC;
extern BSFixedString PipboyInventoryMenu_ScaleformComponentsKeySC;
extern BSFixedString PipboyInventoryMenu_ScaleformShowAsPercentKeySC;
extern BSFixedString PipboyInventoryMenu_ScaleformScaleWithDurationKeySC;
extern BSFixedString PipboyInventoryMenu_ScaleformShowAsDescriptionKeySC;
extern BSFixedString PipboyInventoryData_TextKeySC;
extern BSFixedString PipboyInventoryData_CountKeySC;
extern BSFixedString PipboyInventoryData_TaggedForSearchKeySC;
extern BSFixedString PipboyInventoryData_ItemCardInfoKeySC;
extern BSFixedString PipboyInventoryData_DifferenceKeySC;
extern BSFixedString PipboyInventoryData_DiffRatingKeySC;
extern BSFixedString PipboyInventoryData_DurationKeySC;
extern BSFixedString PipboyInventoryData_ValueKeySC;
extern BSFixedString PipboyInventoryData_PrecisionKeySC;
extern BSFixedString PipboyInventoryData_DamageTypeKeySC;
extern BSFixedString PipboyInventoryData_ComponentsKeySC;
extern BSFixedString PipboyInventoryData_ValueTypeKeySC;
extern BSFixedString PipboyInventoryData_ShowAsPercentKeySC;
extern BSFixedString PipboyInventoryData_ScaleWithDurationKeySC;
extern BSFixedString PipboyInventoryData_ShowAsDescriptionKeySC;

template<class T>
inline void SetProperty(Value& object, BSFixedString& key, T input) {
    Value value(input);
    object.Set(key, value);
    value.Release();
}

struct ItemView;
void PipboyInventoryMenu_PopulateItemcard(ItemView* view, PipboyObject* pitemDataEntry, Value* arItemInfoObj) {
    void* movie = arItemInfoObj->objectInterface->movie;
    if (movie) Scaleform_RefCountImpl_AddRef(movie);
    Value tempArray;
    tempArray.type = arItemInfoObj->type;
    tempArray.data = arItemInfoObj->data;
    tempArray.auxiliary = arItemInfoObj->auxiliary;
    if (tempArray.IsManaged()) {
        tempArray.objectInterface = arItemInfoObj->objectInterface;
        Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(tempArray.objectInterface, &tempArray, tempArray.data.object);
    }
    tempArray.ClearElements();
    if (pitemDataEntry) {
        PipCollection* entries = PipboyObject_GetMember_PipboyArray_PipboyLogMenu(pitemDataEntry, &PipboyInventoryData_ItemCardInfoKeySC);
        PipCollection* components = PipboyObject_GetMember_PipboyArray_PipboyLogMenu(pitemDataEntry, &PipboyInventoryData_ComponentsKeySC);
        if (components) {
            Value componentArray;
            if (arItemInfoObj->Read(BSFixedStringCS_QString(&PipboyInventoryMenu_ScaleformComponentsKeySC), componentArray))
                componentArray.ClearElements();
            else
                Scaleform_GFx_Movie_CreateArray(movie, &componentArray);
            for (unsigned i = 0; i < PipboyArray_GetSize(components); ++i) {
                PipboyObject* record = components->children.objects[i];
                Value item;
                Scaleform_GFx_Movie_CreateObject(movie, &item, 0, 0, 0);
                {
                    BSFixedString label, copy;
                    BSFixedStringCS_ctor_2(&label, &record->Get(PipboyInventoryData_TextKeySC)->data.string);
                    const char* text = BSFixedStringCS_QString(BSFixedStringCS_ctor_3(&copy, &label));
                    Value labelValue(text);
                    item.Set(PipboyInventoryMenu_ScaleformTextKeySC, labelValue);
                    labelValue.Release();
                    BSFixedStringCS_dtor(&copy);
                    BSFixedStringCS_dtor(&label);
                }
                if (PipValue* property = record->Get(PipboyInventoryData_CountKeySC))
                    SetProperty(item, PipboyInventoryMenu_ScaleformCountKeySC, property->data.integer);
                if (PipValue* property = record->Get(PipboyInventoryData_TaggedForSearchKeySC))
                    SetProperty(item, PipboyInventoryMenu_ScaleformTaggedForSearchKeySC, property->data.boolean);

                componentArray.Append(item);
                item.Release();
            }
            const char* groupName = BSFixedStringCS_QString(&PipboyInventoryMenu_ScaleformComponentsKeySC);
            if (Scaleform_GFx_Value_ObjectInterface_HasMember(arItemInfoObj->objectInterface, arItemInfoObj->data.object, groupName, arItemInfoObj->IsDisplay()))
                arItemInfoObj->Set(PipboyInventoryMenu_ScaleformComponentsKeySC, componentArray);
            else {
                Value item;
                Scaleform_GFx_Movie_CreateObject(movie, &item, 0, 0, 0);
                SetProperty(item, PipboyInventoryMenu_ScaleformDifferenceKeySC, 0.0);
                SetProperty(item, PipboyInventoryMenu_ScaleformTextKeySC, "");
                SetProperty(item, PipboyInventoryMenu_ScaleformValueKeySC, "");
                tempArray.Append(item);
                item.Set(PipboyInventoryMenu_ScaleformComponentsKeySC, componentArray);
                item.Release();
            }
            componentArray.Release();
        }
        for (unsigned i = 0; i < PipboyArray_GetSize(entries); ++i) {
            PipboyObject* record = entries->children.objects[i];
            Value item;
            Scaleform_GFx_Movie_CreateObject(movie, &item, 0, 0, 0);
            if (PipValue* property = record->Get(PipboyInventoryData_DamageTypeKeySC))
                SetProperty(item, PipboyInventoryMenu_ScaleformDamageTypeKeySC, property->data.integer);
            if (PipValue* property = record->Get(PipboyInventoryData_PrecisionKeySC))
                SetProperty(item, PipboyInventoryMenu_ScaleformPrecisionKeySC, property->data.integer);
            if (PipValue* property = record->Get(PipboyInventoryData_DurationKeySC))
                SetProperty(item, PipboyInventoryMenu_ScaleformDurationKeySC, property->data.floating);
            if (PipValue* property = record->Get(PipboyInventoryData_ShowAsPercentKeySC))
                SetProperty(item, PipboyInventoryMenu_ScaleformShowAsPercentKeySC, property->data.boolean);
            if (PipValue* property = record->Get(PipboyInventoryData_ScaleWithDurationKeySC))
                SetProperty(item, PipboyInventoryMenu_ScaleformScaleWithDurationKeySC, property->data.boolean);
            if (PipValue* property = record->Get(PipboyInventoryData_ShowAsDescriptionKeySC))
                SetProperty(item, PipboyInventoryMenu_ScaleformShowAsDescriptionKeySC, property->data.boolean);

            SetProperty(item, PipboyInventoryMenu_ScaleformDifferenceKeySC, record->Get(PipboyInventoryData_DifferenceKeySC)->data.floating);
            SetProperty(item, PipboyInventoryMenu_ScaleformDiffRatingKeySC, record->Get(PipboyInventoryData_DiffRatingKeySC)->data.signedInteger);
            switch (record->Get(PipboyInventoryData_ValueTypeKeySC)->data.signedInteger) {
            case 0: SetProperty(item, PipboyInventoryMenu_ScaleformValueKeySC, record->Get(PipboyInventoryData_ValueKeySC)->data.signedInteger); break;
            case 1: PipboySubMenu_UpdateCSStringDataEntryIfPresent(record, &PipboyInventoryData_ValueKeySC, &PipboyInventoryMenu_ScaleformValueKeySC, &item); break;
            case 2: SetProperty(item, PipboyInventoryMenu_ScaleformValueKeySC, record->Get(PipboyInventoryData_ValueKeySC)->data.floating); break;
            }
            PipboySubMenu_UpdateCSStringDataEntry(record, &PipboyInventoryData_TextKeySC, &PipboyInventoryMenu_ScaleformTextKeySC, &item);
            tempArray.Append(item);
            item.Release();
        }
    }
    tempArray.Release();
    if (movie) Scaleform_GFx_Movie_Release(movie);
}
}   // namespace ns_PipboyInventoryMenu_PopulateItemcard

// @f4 0x140b907d0  game/interface/menus/PipboyInventoryMenu.cpp:435
namespace ns_PipboyInventoryMenu_DoSelectItem {
enum MEM_CONTEXT
{
    MEM_CONTEXT_PIPBOY = 0x42
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PC_PDB_2019 constructor and the thread memory context it preserves
class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previous;
    }

private:
    MEM_CONTEXT previous;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed) throw();

    inline unsigned int HashKey(uint64_t key)
    {
        unsigned int crc;
        GenerateCRC(crc, key, 0);
        return crc;
    }
}

// src: PC_PDB_2019 symbols for the inventory menu
class PipboyInventoryMenu
{
public:
    static void UseItem(unsigned int itemId, unsigned int stackId, bool& bupdate, bool& bsuccess) throw();

private:
    static int UseSelectedStack(unsigned int itemId, unsigned int stackId)
    {
        bool bupdate = false;
        bool bsuccess;
        UseItem(itemId, stackId, bupdate, bsuccess);
        return bupdate;
    }

    int DoSelectItem(int aiSelectedIndex);
};


template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    T value;
};

class PipboyArray : public PipboyValue
{
public:
    BSTArrayHeapAllocator elements;
};

struct InventoryMember
{
    uint64_t key;
    PipboyValue* value;
    InventoryMember* next;
};

class PipboyObject : public PipboyValue
{
public:
    template <class T>
    T* GetMember(const uint64_t& key) const
    {
        T* value = 0;
        InventoryMember* entry = FindMember(key, BSCRC32::HashKey(key));
        if (entry)
            value = static_cast<T*>(entry->value);
        return value;
    }

private:
    InventoryMember* FindMember(const uint64_t& key, unsigned int crc) const
    {
        if (!entries)
            return 0;

        InventoryMember* entry = &entries[static_cast<size_t>(capacity - 1) & static_cast<size_t>(crc)];
        if (!entry || !entry->next)
            return 0;

        InventoryMember* found = 0;
        do
        {
            if (entry->key == key)
            {
                found = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != sentinel);
        return found;
    }

    uint64_t memberStorage;
    uint32_t memberFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    InventoryMember* sentinel;
    void* allocator;
    InventoryMember* entries;
};

class InventoryObjectArray : private BSTArrayHeapAllocator, private BSTArrayBase
{
public:
    const PipboyObject* At(int selectedIndex) const
    {
        int index = 0;
        for (Iterator it = GetIterator(0); it != GetIterator(size); ++it)
        {
            if (index == selectedIndex)
                return *it;
            ++index;
        }
        return 0;
    }

private:
    class Iterator
    {
    public:
        explicit Iterator(PipboyObject* const* entry = 0) : entry(entry) {}

        bool operator!=(const Iterator& rhs) const { return entry != rhs.entry; }
        PipboyObject* operator*() const { return *entry; }
        void operator++() { ++entry; }

    private:
        PipboyObject* const* entry;
    };

    Iterator GetIterator(unsigned int index) const
    {
        if (size == 0)
            return Iterator();
        return Iterator(static_cast<PipboyObject* const*>(data) + index);
    }
};

class PipboyDataManager
{
public:
    std::aligned_storage<0x4a8, 8>::type dataGroups;
    InventoryObjectArray sortedItems;
};

extern PipboyDataManager* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
extern uint64_t PipboyInventoryData_HandleIDKeySC;
extern uint64_t PipboyInventoryData_StackIDKeySC;

// src: PC_PDB_2019 0x140b907d0
int PipboyInventoryMenu::DoSelectItem(int aiSelectedIndex)
{
    AutoMemContext memoryContext(MEM_CONTEXT_PIPBOY);
    const PipboyObject* item = BSTSingletonSDMBase_pinstanceS_PipboyDataManager->sortedItems.At(aiSelectedIndex);

    unsigned int itemId = item->GetMember<PipboyPrimitiveValue<unsigned int> >(PipboyInventoryData_HandleIDKeySC)->value;
    const PipboyArray* stacks = item->GetMember<PipboyArray>(PipboyInventoryData_StackIDKeySC);
    const PipboyPrimitiveValue<unsigned int>* stack =
        static_cast<PipboyPrimitiveValue<unsigned int>* const*>(stacks->elements.data)[0];

    return UseSelectedStack(itemId, stack->value);
}
}   // namespace ns_PipboyInventoryMenu_DoSelectItem

// @f4 0x140b90b60  game/interface/menus/PipboyInventoryMenu.cpp:758
namespace ns_PipboyInventoryMenu_PlayHolotape {
class TESBoundObject;
struct GlobalState;

extern void* pPlayer_2;
extern GlobalState* BSTSingletonSDMBase_pinstanceS_PipboyManager;

bool PlayerCharacter_IsHolotapePlaying(void* manager, int arg);
void PlayerCharacter_PauseHolotape(void* manager, int arg);
void PlayerCharacter_StopHolotape(void* manager, int arg);
void PlayerCharacter_PlayHoloTapeSound(void* manager, int arg);
void PipboyManager_PlayPipboyLoadHolotapeAnim(void* manager, void* object, bool flag);

struct Manager {
    uint8_t unk000[0xa40];
    void* current;
};

void PipboyInventoryMenu_PlayHolotape(TESBoundObject* pobj)
{
    Manager* manager = (Manager*)pPlayer_2;
    void* current = manager->current;

    if (current == pobj) {
        if (PlayerCharacter_IsHolotapePlaying(manager, 0)) {
            manager = (Manager*)pPlayer_2;
            if (pobj == manager->current) {
                PlayerCharacter_PauseHolotape(manager, 0);
                return;
            }
            PlayerCharacter_StopHolotape(manager, 0);
            ((Manager*)pPlayer_2)->current = 0;
            return;
        }
        PipboyManager_PlayPipboyLoadHolotapeAnim(BSTSingletonSDMBase_pinstanceS_PipboyManager, pobj, true);
        return;
    }

    if (current) {
        PlayerCharacter_PlayHoloTapeSound(manager, 0);
        PlayerCharacter_StopHolotape(pPlayer_2, 0);
    }
    PipboyManager_PlayPipboyLoadHolotapeAnim(BSTSingletonSDMBase_pinstanceS_PipboyManager, pobj, false);
    ((Manager*)pPlayer_2)->current = pobj;
}
}   // namespace ns_PipboyInventoryMenu_PlayHolotape

// @f4 0x140b90c20  game/interface/menus/PipboyInventoryMenu.cpp:676
namespace ns_PipboyInventoryMenu_ShouldLoadItem3D {
template<class T> class PipboyPrimitiveValue {
public:
    const T& GetValue() const { return *reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + 0x18); }
};
class PipboyObject {
public:
    template<class T> const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString&) const;
};
class TESBoundObject {
public:
    unsigned char FormType() const { return *(reinterpret_cast<const unsigned char*>(this) + 0x1a); }
};
class BGSInventoryItem {
public:
    TESBoundObject* object;
};
class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned&) const;
};
extern "C" BSFixedString PipboyInventoryData_HandleIDKeySC;
extern "C" BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
class PipboyInventoryMenu {
    bool ShouldLoadItem3D(const PipboyObject* item);
};

// src: PC_PDB_2019 0x140b90c20
bool PipboyInventoryMenu::ShouldLoadItem3D(const PipboyObject* item)
{
    if (item) {
        const unsigned handle = item->GetPrimitiveMember<unsigned>(PipboyInventoryData_HandleIDKeySC)->GetValue();
        const BGSInventoryItem* entry = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(handle);
        return entry && entry->object->FormType() != 0x1d;
    }
    return false;
}
}   // namespace ns_PipboyInventoryMenu_ShouldLoadItem3D

// @f4 0x140b90c80  game/interface/menus/PipboyInventoryMenu.cpp:690
namespace ns_PipboyInventoryMenu_LoadCurrentItem3D {
class BSFixedString {
public:
    const char* data() const { return pData; }
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }

private:
    const char* pData;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t key, unsigned int seed);
}


template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    T Value;
};

class PipboyArray : public PipboyValue {
public:
    const PipboyValue* operator[](unsigned int index) const { return pValues[index]; }

private:
    PipboyValue** pValues;
};

class PipboyMemberTable {
    struct Entry {
        BSFixedString Key;
        PipboyValue* Value;
        Entry* pNext;
    };

    const Entry* Find(const BSFixedString& key) const {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key.data()), 0);
        const Entry* match = nullptr;
        if (pEntries) {
            const Entry* entry = &pEntries[crc & (Capacity - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->Key == key) {
                        match = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pSentinel);
            }
        }
        return match;
    }

    unsigned char TableState[0xc];
    unsigned int Capacity;
    unsigned char AllocatorState[8];
    const Entry* pSentinel;
    unsigned char PoolState[8];
    Entry* pEntries;

public:
    template <class T>
    bool GetAt(const BSFixedString& key, const T*& value) const {
        if (const Entry* entry = Find(key)) {
            value = static_cast<const T*>(entry->Value);
            return true;
        }
        return false;
    }
};

class PipboyObject : public PipboyValue {
public:
    template <class T>
    const T* GetMember(const BSFixedString& name) const {
        const T* value = nullptr;
        MemberMap.GetAt(name, value);
        return value;
    }

    template <class T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& name) const {
        return GetMember<PipboyPrimitiveValue<T>>(name);
    }

private:
    PipboyMemberTable MemberMap;
};


class BGSInventoryItem {
public:
    const ExtraDataList* GetExtraDataAt(unsigned int index) const;
    TESForm* pObject;
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& handle) const;
};

class Inventory3DManager {
public:
    void StoreModelXRotation();
    void EnableRendering(const BSFixedString& menu);
    void DisableRendering(const BSFixedString& menu);
    void LoadInventoryItem(TESForm* form, const ExtraDataList* extra, unsigned int count);
};

class PipboyManager {
    unsigned char MenuState[0x40];

public:
    Inventory3DManager Inventory3D;
};

namespace InterfaceStrings {
const BSFixedString& QInventoryMenu();
}

extern "C" BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern "C" PipboyManager* BSTSingletonSDMBase_pinstanceS_PipboyManager;
extern "C" const BSFixedString PipboyInventoryData_HandleIDKeySC;
extern "C" const BSFixedString PipboyInventoryData_StackIDKeySC;
extern "C" const BSFixedString PipboyInventoryData_CountKeySC;

class PipboyInventoryMenu {
    void LoadCurrentItem3D(const PipboyObject* apItemDataEntry);
};

// src: PC_PDB_2019 0x140b90c80
void PipboyInventoryMenu::LoadCurrentItem3D(const PipboyObject* apItemDataEntry) {
    const unsigned int handleID = apItemDataEntry->GetPrimitiveMember<unsigned int>(PipboyInventoryData_HandleIDKeySC)->Value;
    const PipboyArray* stacks = apItemDataEntry->GetMember<PipboyArray>(PipboyInventoryData_StackIDKeySC);
    const unsigned int stackIndex = static_cast<const PipboyPrimitiveValue<unsigned int>*>((*stacks)[0])->Value;
    const BGSInventoryItem* item = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(handleID);
    const PipboyPrimitiveValue<unsigned int>* count = apItemDataEntry->GetPrimitiveMember<unsigned int>(PipboyInventoryData_CountKeySC);
    if (item && item->GetExtraDataAt(stackIndex)) {
        BSTSingletonSDMBase_pinstanceS_PipboyManager->Inventory3D.StoreModelXRotation();
        PipboyManager* manager = BSTSingletonSDMBase_pinstanceS_PipboyManager;
        manager->Inventory3D.EnableRendering(InterfaceStrings::QInventoryMenu());
        const unsigned int itemCount = count->Value;
        TESForm* form = item->pObject;
        manager = BSTSingletonSDMBase_pinstanceS_PipboyManager;
        const ExtraDataList* extra = item->GetExtraDataAt(stackIndex);
        manager->Inventory3D.LoadInventoryItem(form, extra, itemCount);
    } else {
        Inventory3DManager& preview = BSTSingletonSDMBase_pinstanceS_PipboyManager->Inventory3D;
        preview.DisableRendering(InterfaceStrings::QInventoryMenu());
    }
}
}   // namespace ns_PipboyInventoryMenu_LoadCurrentItem3D

// @f4 0x140b90ea0  game/ai/AIProcess.h:1380
namespace ns_PipboyInventoryMenu_lambda_94c163ea_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int PipboyInventoryMenu_lambda_94c163ea_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_PipboyInventoryMenu_lambda_94c163ea_operator_call

// @f4 0x140b90ed0  game/ai/AIProcess.h:1395
namespace ns_PipboyInventoryMenu_lambda_566e73e7_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int PipboyInventoryMenu_lambda_566e73e7_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_PipboyInventoryMenu_lambda_566e73e7_operator_call

// @f4 0x140b90f10  game/interface/menus/PipboyInventoryMenu.cpp:281
namespace ns_PipboyInventoryMenu_lambda_c6399665_operator_call {
struct MovieInterface;

struct Value
{
    enum Type
    {
        UnsignedInteger = 4,
        String = 6,
        DisplayObject = 10,
        Managed = 0x40,
        TypeMask = 0x8f
    };

    MovieInterface* objectInterface;
    uint32_t type;
    union
    {
        void* object;
        const char* string;
        uint32_t integer;
        bool boolean;
        double number;
    } data;
    void* binding;

    bool IsDisplayObject() const
    {
        return (type & TypeMask) == DisplayObject;
    }
};

struct ArgumentValue
{
    unsigned char valueHeader[0x18];
    union
    {
        int32_t integer;
        bool boolean;
        float number;
        FixedString string;
        struct ArgumentTable** children;
    } data;
};

struct ArgumentEntry
{
    const char* key;
    ArgumentValue* value;
    ArgumentEntry* next;
};

struct ArgumentTable
{
    unsigned char tableHeader[0x20];
    uint32_t size;
    uint32_t capacity;
    uint32_t freeEntries;
    uint32_t freeHint;
    ArgumentEntry* sentinel;
    void* allocator;
    ArgumentEntry* entries;

    ArgumentValue* Find(const char* const& key, uint32_t& hash) const;
    ArgumentEntry* FindEntry(const char* key, uint32_t hash) const;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* key, bool ignoreCase);

inline ArgumentValue* ArgumentTable::Find(const char* const& key, uint32_t& hash) const
{
    ArgumentValue* result=0;
    BSCRC32_GenerateCRC_uint64(&hash,key,false);
    ArgumentEntry* entry=FindEntry(key,hash);
    if(entry) result=entry->value;
    return result;
}

inline ArgumentEntry* ArgumentTable::FindEntry(const char* key, uint32_t hash) const
{
    ArgumentEntry* found=0;
    if(entries) {
        ArgumentEntry* entry=entries+(static_cast<size_t>(capacity-1)&hash);
        if(entry && entry->next) {
            do {
                if(entry->key==key) { found=entry; break; }
                entry=entry->next;
            } while(entry && entry!=sentinel);
        }
    }
    return found;
}

struct Movie;
struct MovieOwner
{
    Movie* movie;
};

struct ResponseTransport;
struct ResponseState
{
    ResponseTransport* transport;
    void* binding;
    void* handler;
};

struct BindingRequest
{
    MovieOwner* owner;
    ResponseState* response;

    int* insertIndex;
    Value* items;

    uint32_t PipboyInventoryMenu_lambda_c6399665_operator_call(ArgumentTable* arguments);
};

extern FixedString PipboyInventoryData_FavoriteKeySC;
extern FixedString PipboyInventoryData_TextKeySC;
extern FixedString PipboyInventoryData_CountKeySC;
extern FixedString PipboyInventoryData_FavoriteIconTypeKeySC;
extern FixedString PipboyInventoryMenu_ScaleformTextKeySC;
extern FixedString PipboyInventoryMenu_ScaleformCountKeySC;
extern FixedString PipboyInventoryMenu_ScaleformFavIconTypeKeySC;
extern FixedString PipboyInventoryData_FilterFlagKeySC;
extern FixedString PipboyInventoryData_ItemCardInfoKeySC;
extern FixedString PipboyInventoryData_DamageTypeKeySC;
extern FixedString PipboyInventoryMenu_ScaleformAmmoTextKeySC;
extern FixedString PipboyInventoryData_ValueTypeKeySC;
extern FixedString PipboyInventoryData_ValueKeySC;
extern FixedString PipboyInventoryMenu_ScaleformAmmoCountKeySC;

void Scaleform_GFx_Movie_CreateObject(Movie* movie, Value* result, const char* className,
                   const Value* arguments, uint32_t argumentCount);
FixedString* BSFixedStringCS_ctor_2(FixedString* destination, const FixedString* source);
FixedString* BSFixedStringCS_ctor_3(FixedString* destination, FixedString* source);
void BSFixedStringCS_dtor(FixedString* string);
const char* BSFixedStringCS_QString(const FixedString* string);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(MovieInterface* objectInterface, void* object, const char* name,
                   Value* value, bool displayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(MovieInterface* objectInterface, Value* value, void* object);
ArgumentValue* PipboyObject_GetMember_PipboyPrimitiveValue_unsigned_int_PipboyInventoryMenu(ArgumentTable* table, const FixedString* key);
ArgumentValue* PipboyObject_GetMember_PipboyArray_PipboyLogMenu(ArgumentTable* table, const FixedString* key);
uint32_t PipboyArray_GetSize(ArgumentValue* list);
void PipboySubMenu_UpdateCSStringDataEntry(ArgumentTable* table, const FixedString* source, const FixedString* destination,
                   Value* value);
void Scaleform_GFx_Value_ObjectInterface_SetElement(ResponseTransport* transport, void* handler, int32_t requestID, Value* value);

inline void SetMember(const Value& object, const FixedString& member, Value& result)
{
    const char* name = BSFixedStringCS_QString(&member);
    Scaleform_GFx_Value_ObjectInterface_SetMember(object.objectInterface, object.data.object, name, &result, object.IsDisplayObject());
}

inline void ReleaseManaged(Value& value)
{
    if (static_cast<uint8_t>(value.type >> 6) & 1)
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value.objectInterface, &value, value.data.object);
}

void PipboySubMenu_UpdateCSStringDataEntryIfPresent(ArgumentTable*,const FixedString*,const FixedString*,Value*);
unsigned PipboyValue_GetId(ArgumentTable*);
void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(MovieInterface*,Value*,void*);
bool Scaleform_GFx_Value_ObjectInterface_Invoke(MovieInterface*,void*,Value*,const char*,Value*,size_t,bool);
extern FixedString PipboyInventoryData_FormIDKeySC;
extern FixedString PipboyInventoryData_EquipStateKeySC;
extern FixedString PipboyInventoryData_CanFavoriteKeySC;
extern FixedString PipboyInventoryData_IsLegendaryKeySC;
extern FixedString PipboyInventoryData_TaggedForSearchKeySC;
extern FixedString PipboyInventoryMenu_ScaleformFormIDKeySC;
extern FixedString PipboyInventoryMenu_ScaleformEquipStateKeySC;
extern FixedString PipboyInventoryMenu_ScaleformFilterFlagKeySC;
extern FixedString PipboyInventoryMenu_ScaleformCanFavoriteKeySC;
extern FixedString PipboyInventoryMenu_ScaleformIsLegendaryKeySC;
extern FixedString PipboyInventoryMenu_ScaleformTaggedForSearchKeySC;
extern FixedString PipboyInventoryMenu_ScaleformNodeIDKeySC;
extern FixedString PipboyInventoryMenu_ScaleformFavoriteKeySC;

uint32_t BindingRequest::PipboyInventoryMenu_lambda_c6399665_operator_call(ArgumentTable* arguments)
{
    Value value;
    Value newItemObj;
    newItemObj.objectInterface=0;
    newItemObj.type=0;
    Scaleform_GFx_Movie_CreateObject(owner->movie,&newItemObj,0,0,0);
    uint32_t hash;
    {
        ArgumentValue* argument=arguments->Find(PipboyInventoryData_FormIDKeySC.data, hash);
        uint32_t field=argument->data.integer;
        value.objectInterface=0;
        value.data.integer=field;
        value.type=3;
        SetMember(newItemObj,PipboyInventoryMenu_ScaleformFormIDKeySC,value);
        ReleaseManaged(value);
    }
    {
        ArgumentValue* argument=arguments->Find(PipboyInventoryData_CountKeySC.data, hash);
        uint32_t field=argument->data.integer;
        value.objectInterface=0;
        value.data.integer=field;
        value.type=4;
        SetMember(newItemObj,PipboyInventoryMenu_ScaleformCountKeySC,value);
        ReleaseManaged(value);
    }
    {
        ArgumentValue* argument=arguments->Find(PipboyInventoryData_EquipStateKeySC.data, hash);
        uint32_t field=argument->data.integer;
        value.objectInterface=0;
        value.data.integer=field;
        value.type=4;
        SetMember(newItemObj,PipboyInventoryMenu_ScaleformEquipStateKeySC,value);
        ReleaseManaged(value);
    }
    {
        ArgumentValue* argument=arguments->Find(PipboyInventoryData_FilterFlagKeySC.data, hash);
        uint32_t field=argument->data.integer;
        value.objectInterface=0;
        value.data.integer=field;
        value.type=4;
        SetMember(newItemObj,PipboyInventoryMenu_ScaleformFilterFlagKeySC,value);
        ReleaseManaged(value);
    }
    {
        ArgumentValue* argument=arguments->Find(PipboyInventoryData_CanFavoriteKeySC.data, hash);
        bool field=argument->data.boolean;
        value.objectInterface=0;
        value.data.boolean=field;
        value.type=2;
        SetMember(newItemObj,PipboyInventoryMenu_ScaleformCanFavoriteKeySC,value);
        ReleaseManaged(value);
    }
    {
        ArgumentValue* argument=arguments->Find(PipboyInventoryData_IsLegendaryKeySC.data, hash);
        bool field=argument->data.boolean;
        value.objectInterface=0;
        value.data.boolean=field;
        value.type=2;
        SetMember(newItemObj,PipboyInventoryMenu_ScaleformIsLegendaryKeySC,value);
        ReleaseManaged(value);
    }
    {
        ArgumentValue* argument=arguments->Find(PipboyInventoryData_TaggedForSearchKeySC.data, hash);
        bool field=argument->data.boolean;
        value.objectInterface=0;
        value.data.boolean=field;
        value.type=2;
        SetMember(newItemObj,PipboyInventoryMenu_ScaleformTaggedForSearchKeySC,value);
        ReleaseManaged(value);
    }
    {
        ArgumentValue* nameArgument = arguments->Find(PipboyInventoryData_TextKeySC.data, hash);
        FixedString nameCopy;
        FixedString name;
        BSFixedStringCS_ctor_2(&nameCopy, &nameArgument->data.string);
        FixedString* nameSource = BSFixedStringCS_ctor_3(&name, &nameCopy);
        Value nameValue;
        {
            const char* text = BSFixedStringCS_QString(nameSource);
            nameValue.objectInterface = 0;
            nameValue.data.string = text;
            nameValue.type = Value::String;
            SetMember(newItemObj, PipboyInventoryMenu_ScaleformTextKeySC, nameValue);
            if (static_cast<uint8_t>(nameValue.type >> 6) & 1)
            {
                Scaleform_GFx_Value_ObjectInterface_ObjectRelease(nameValue.objectInterface, &nameValue, nameValue.data.object);
                nameValue.objectInterface = 0;
            }
            nameValue.type = 0;
        }
        BSFixedStringCS_dtor(&name);
        BSFixedStringCS_dtor(&nameCopy);

    }
    {
        uint32_t count=PipboyValue_GetId(arguments);
        value.objectInterface=0;
        value.data.integer=count;
        value.type=4;
        SetMember(newItemObj,PipboyInventoryMenu_ScaleformNodeIDKeySC,value);
        ReleaseManaged(value);
    }
    ArgumentValue* request=arguments->Find(PipboyInventoryData_FavoriteKeySC.data,hash);
    if(request) {
        int requestID=request->data.integer;
        {
            value.objectInterface=0;
            value.data.boolean=requestID!=-2;
            value.type=2;
            SetMember(newItemObj,PipboyInventoryMenu_ScaleformFavoriteKeySC,value);
            ReleaseManaged(value);
        }
        if(requestID>=0) {
            Value result;
            result.objectInterface = 0;
            result.type = 0;
            Scaleform_GFx_Movie_CreateObject(owner->movie, &result, 0, 0, 0);

            {
                ArgumentValue* nameArgument = arguments->Find(PipboyInventoryData_TextKeySC.data, hash);
                FixedString nameCopy;
                FixedString name;
                BSFixedStringCS_ctor_2(&nameCopy, &nameArgument->data.string);
                FixedString* nameSource = BSFixedStringCS_ctor_3(&name, &nameCopy);

                {
                    const char* text = BSFixedStringCS_QString(nameSource);
                    value.objectInterface = 0;
                    value.data.string = text;
                    value.type = Value::String;
                    SetMember(result, PipboyInventoryMenu_ScaleformTextKeySC, value);
                    if (static_cast<uint8_t>(value.type >> 6) & 1)
                    {
                        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value.objectInterface, &value, value.data.object);
                        value.objectInterface = 0;
                    }
                    value.type = 0;
                }
                BSFixedStringCS_dtor(&name);
                BSFixedStringCS_dtor(&nameCopy);
            }

            {
                ArgumentValue* argument = arguments->Find(PipboyInventoryData_CountKeySC.data, hash);
                uint32_t field = argument->data.integer;
                value.objectInterface = 0;
                value.data.integer = field;
                value.type = Value::UnsignedInteger;
                SetMember(result, PipboyInventoryMenu_ScaleformCountKeySC, value);
                ReleaseManaged(value);
            }
            {
                ArgumentValue* argument = arguments->Find(PipboyInventoryData_FavoriteIconTypeKeySC.data, hash);
                uint32_t field = argument->data.integer;
                value.objectInterface = 0;
                value.data.integer = field;
                value.type = Value::UnsignedInteger;
                SetMember(result, PipboyInventoryMenu_ScaleformFavIconTypeKeySC, value);
                ReleaseManaged(value);
            }

            if (PipboyObject_GetMember_PipboyPrimitiveValue_unsigned_int_PipboyInventoryMenu(arguments, &PipboyInventoryData_FilterFlagKeySC)->data.integer & 2)
            {
                ArgumentValue* children = PipboyObject_GetMember_PipboyArray_PipboyLogMenu(arguments, &PipboyInventoryData_ItemCardInfoKeySC);
                uint32_t index = 0;
                bool found = false;
                do
                {
                    if (index >= PipboyArray_GetSize(children))
                        break;

                    ArgumentTable* child = children->data.children[index];
                    ArgumentValue* kind = PipboyObject_GetMember_PipboyPrimitiveValue_unsigned_int_PipboyInventoryMenu(child, &PipboyInventoryData_DamageTypeKeySC);
                    if (kind && kind->data.integer == 10)
                    {
                        PipboySubMenu_UpdateCSStringDataEntry(child, &PipboyInventoryData_TextKeySC, &PipboyInventoryMenu_ScaleformAmmoTextKeySC, &result);
                        ArgumentValue* format=child->Find(PipboyInventoryData_ValueTypeKeySC.data,hash);
                        switch(format->data.integer) {
                        case 0: {
                            uint32_t intHash;
                            int32_t number=child->Find(PipboyInventoryData_ValueKeySC.data,intHash)->data.integer;
                            value.type=3;
                            value.data.integer=number;
                            value.objectInterface=0;
                            SetMember(result,PipboyInventoryMenu_ScaleformAmmoCountKeySC,value);
                            ReleaseManaged(value);
                            break;
                        }
                        case 1:
                            PipboySubMenu_UpdateCSStringDataEntryIfPresent(child,&PipboyInventoryData_ValueKeySC,&PipboyInventoryMenu_ScaleformAmmoCountKeySC,&result);
                            break;
                        case 2: {
                            uint32_t floatHash;
                            float number=child->Find(PipboyInventoryData_ValueKeySC.data,floatHash)->data.number;
                            value.type=5;
                            value.data.number=number;
                            value.objectInterface=0;
                            SetMember(result,PipboyInventoryMenu_ScaleformAmmoCountKeySC,value);
                            ReleaseManaged(value);
                            break;
                        }
                        }
                        found = true;
                    }
                    ++index;
                } while (!found);
            }

            Scaleform_GFx_Value_ObjectInterface_SetElement(response->transport, response->handler, requestID, &result);
            ReleaseManaged(result);
        }
    }

    Value spliceParams[3];
    int position=*insertIndex;
    spliceParams[0].objectInterface=0;
    spliceParams[0].data.integer=position;
    spliceParams[0].type=3;
    spliceParams[1].objectInterface=0;
    spliceParams[1].type=4;
    spliceParams[1].data.integer=0;
    spliceParams[2].objectInterface=0;
    spliceParams[2].type=newItemObj.type;
    spliceParams[2].data=newItemObj.data;
    spliceParams[2].binding=newItemObj.binding;
    if(static_cast<uint8_t>(newItemObj.type>>6)&1) {
        spliceParams[2].objectInterface=newItemObj.objectInterface;
        Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(newItemObj.objectInterface,&spliceParams[2],spliceParams[2].data.object);
    }
    Scaleform_GFx_Value_ObjectInterface_Invoke(items->objectInterface,items->data.object,0,"splice",spliceParams,3,items->IsDisplayObject());
    ++*insertIndex;
    Value* end=spliceParams+3;
    int remaining=2;
    do {
        Value* value=--end;
        if(static_cast<uint8_t>(value->type>>6)&1) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value->objectInterface,value,value->data.object);
            value->objectInterface=0;
        }
        value->type=0;
    } while(--remaining>=0);
    ReleaseManaged(newItemObj);
    return BSContainer::Continue;
}
}   // namespace ns_PipboyInventoryMenu_lambda_c6399665_operator_call

// @f4 0x140b91e50  game/interface/menus/PipboyInventoryMenu.cpp:855
namespace ns_PipboyInventoryMenu_lambda_c9117b68_operator_call {
struct Target;
void BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int PipboyInventoryMenu_lambda_c9117b68_operator_call(Target** slot)
{
    BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_PipboyInventoryMenu_lambda_c9117b68_operator_call

// @f4 0x140b91e80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyInventoryMenu_lambda_7b706946_operator_call {
struct ResourceEntry;

struct ResourceQueue
{
    void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(ResourceEntry* entry, uint32_t priority);
};

struct ResourceManager
{
    ResourceQueue* PriorityQueue()
    {
        const size_t queueOffset = 0x200;
        return reinterpret_cast<ResourceQueue*>(reinterpret_cast<char*>(this) + queueOffset);
    }
};

extern ResourceManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

struct PriorityVisitor
{
    uint32_t priority;

    bool PipboyInventoryMenu_lambda_7b706946_operator_call(ResourceEntry* const& reference);
};

bool PriorityVisitor::PipboyInventoryMenu_lambda_7b706946_operator_call(ResourceEntry* const& aHandle)
{
    ResourceEntry* entry = aHandle;
    if (entry)
        BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->PriorityQueue()->BSResource_Streamer_RescheduleEntry_BSAnimationDBData(entry, priority);
    return false;
}
}   // namespace ns_PipboyInventoryMenu_lambda_7b706946_operator_call

// @f4 0x140b91f00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyInventoryMenu_lambda_d59a570e_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool PipboyInventoryMenu_lambda_d59a570e_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_PipboyInventoryMenu_lambda_d59a570e_operator_call

// @f4 0x140b91f80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyInventoryMenu_lambda_d30fe839_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool PipboyInventoryMenu_lambda_d30fe839_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyInventoryMenu_lambda_d30fe839_operator_call

// @f4 0x140b92000  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyInventoryMenu_lambda_ce097a8a_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool PipboyInventoryMenu_lambda_ce097a8a_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyInventoryMenu_lambda_ce097a8a_operator_call

// @f4 0x140b92080  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyInventoryMenu_lambda_6187567d_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool PipboyInventoryMenu_lambda_6187567d_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyInventoryMenu_lambda_6187567d_operator_call

// @f4 0x140b92110  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyInventoryMenu_lambda_f7036093_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool PipboyInventoryMenu_lambda_f7036093_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_PipboyInventoryMenu_lambda_f7036093_operator_call

// @f4 0x140b92160  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyInventoryMenu_lambda_f7036093_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyInventoryMenu_lambda_f7036093_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PipboyInventoryMenu_lambda_f7036093_helper_func_cdecl

// @f4 0x140b921c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyInventoryMenu_lambda_c04efd60_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyInventoryMenu_lambda_c04efd60_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyInventoryMenu_lambda_c04efd60_operator_call

// @f4 0x140b92210  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyInventoryMenu_lambda_c04efd60_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyInventoryMenu_lambda_c04efd60_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyInventoryMenu_lambda_c04efd60_helper_func_cdecl

// @f4 0x140b92270  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyInventoryMenu_lambda_11760930_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool PipboyInventoryMenu_lambda_11760930_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_PipboyInventoryMenu_lambda_11760930_operator_call

// @f4 0x140b92290  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyInventoryMenu_lambda_11760930_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PipboyInventoryMenu_lambda_11760930_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_PipboyInventoryMenu_lambda_11760930_helper_func_cdecl

// @f4 0x140b922c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyInventoryMenu_lambda_2d7a78de_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool PipboyInventoryMenu_lambda_2d7a78de_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_PipboyInventoryMenu_lambda_2d7a78de_operator_call

// @f4 0x140b922e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyInventoryMenu_lambda_2d7a78de_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PipboyInventoryMenu_lambda_2d7a78de_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_PipboyInventoryMenu_lambda_2d7a78de_helper_func_cdecl

// @f4 0x140b92330  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyInventoryMenu_lambda_6ed4ea95_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PipboyInventoryMenu_lambda_6ed4ea95_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboyInventoryMenu_lambda_6ed4ea95_operator_call

// @f4 0x140b92350  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyInventoryMenu_lambda_6ed4ea95_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PipboyInventoryMenu_lambda_6ed4ea95_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboyInventoryMenu_lambda_6ed4ea95_helper_func_cdecl

// @f4 0x140b923c0  game/ai/AIProcess.h:1441
namespace ns_PipboyInventoryMenu_lambda_28d687ca_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int PipboyInventoryMenu_lambda_28d687ca_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_PipboyInventoryMenu_lambda_28d687ca_operator_call

// @f4 0x140b92400  game/ai/AIProcess.h:1453
namespace ns_PipboyInventoryMenu_lambda_04407c21_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int PipboyInventoryMenu_lambda_04407c21_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_PipboyInventoryMenu_lambda_04407c21_operator_call

// @f4 0x140b92460  game/ai/AIProcess.h:1441
namespace ns_PipboyInventoryMenu_lambda_47259300_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int PipboyInventoryMenu_lambda_47259300_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_PipboyInventoryMenu_lambda_47259300_operator_call

// @f4 0x140b92490  game/interface/PipboyArray.h:209
struct ObjectWithValue28 {
    uint8_t unk00[0x18];
    uint32_t value;
};

uint32_t ReadValue28(const ObjectWithValue28* object);

void BSTArray_unsigned_int_BSTArrayHeapAllocator_SetSize(BSTArrayHeapAllocator* array, uint32_t count);

void PipboyArray_CopyPrimitivesTo_unsigned_int(ObjectWithValue28* object, BSTArrayHeapAllocator* array)
{
    if (array->data != 0)
    {
        array->Deallocate();
        *(uint32_t*)((char*)array + 0x10) = 0;
    }

    uint32_t count = ReadValue28(object);
    BSTArray_unsigned_int_BSTArrayHeapAllocator_SetSize(array, count);

    uint32_t index = 0;
    uint32_t limit = ReadValue28(object);
    if (limit != 0)
    {
        do
        {
            ObjectWithValue28** table = *(ObjectWithValue28** *)&((fields::PipboyArray *)object)->Elements_pBuffer;
            ObjectWithValue28* item = table[index];
            if (item != 0)
            {
                uint32_t* dest = (uint32_t*)array->data;
                dest[index] = item->value;
            }
            ++index;
            limit = ReadValue28(object);
        } while (index < limit);
    }
}

// @f4 0x140b92520  bscore/BSTArray.h:712
namespace ns_BSTArray_PipboyObject_BSTArrayHeapAllocator_ForEach_lambda_a277bddf {
class Item;

class ItemVisitor
{
public:
    uint32_t PipboyInventoryMenu_lambda_c6399665_operator_call(Item* item);
};

class Visitor
{
public:
    ItemVisitor* callback;
};

class ItemArray
{
public:
    uint32_t BSTArray_PipboyObject_BSTArrayHeapAllocator_ForEach_lambda_a277bddf(Visitor* visitor);

    Item** data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_PipboyObject_BSTArrayHeapAllocator_ForEach_lambda_a277bddf(Visitor* functor)
{
    uint32_t result = 1;
    Item** begin = count == 0 ? 0 : data;
    Item** end = count == 0 ? 0 : data + count;
    for (Item** element = begin; element != end; ++element)
    {
        Item* item = *element;
        result = functor->callback->PipboyInventoryMenu_lambda_c6399665_operator_call(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_PipboyObject_BSTArrayHeapAllocator_ForEach_lambda_a277bddf

// @f4 0x140b92590  bscore/BSTArray.h:700
namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_ForEach_lambda_c9117b68 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16> >.
class Unknown_SmallArray {
public:
    uint32_t* GetData()
    {
        uint32_t* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<uint32_t*>(&local);
        } else {
            pData = heap;
        }
        return pData;
    }

    void Add(const uint32_t& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(uint32_t));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (&GetData()[index]) uint32_t(item);
        }
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        uint32_t* heap;
        uint32_t local[4];
    };
    BSTArrayBase base;
};

// The lambda's capture: the array, by reference.
struct Unknown_Lambda {
    Unknown_SmallArray* items;
};

// BSContainer::ForEachResult
enum Unknown_Result {
    kStop = 0,
    kContinue = 1
};

// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(uint32_t* item) : item(item) {}
    uint32_t& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    uint32_t* item;
};

// A BSTArray<unsigned int, BSTArrayHeapAllocator>.  src: PC_PDB_2019 0x140b92590
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        uint32_t* first = nullptr;
        if (size) {
            first = static_cast<uint32_t*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        uint32_t* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<uint32_t*>(data) + size;
        }
        return Unknown_Iterator(last);
    }

    // BSTArray<unsigned int>::ForEach<lambda>  src: PC_PDB_2019 0x140b92590
    Unknown_Result BSTArray_unsigned_int_BSTArrayHeapAllocator_ForEach_lambda_c9117b68(const Unknown_Lambda& functor);
};

// Adds every item to the captured small array.
Unknown_Result Unknown_Array::BSTArray_unsigned_int_BSTArrayHeapAllocator_ForEach_lambda_c9117b68(const Unknown_Lambda& functor)
{
    for (auto& item : *this) {
        functor.items->Add(item);
    }
    return kContinue;
}
}   // namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_ForEach_lambda_c9117b68

// @f4 0x140b92660  game/interface/PipboyInventoryData.h:444
namespace ns_PipboyInventoryData_ForEachItem_lambda_c6399665 {
class Item;

class ItemVisitor
{
public:
    uint32_t PipboyInventoryMenu_lambda_c6399665_operator_call(Item* item);
};

class PipboyInventoryData
{
public:
    void PipboyInventoryData_ForEachItem_lambda_c6399665(ItemVisitor* visitor);

    uint8_t unknown000[0x150];
    Item** SortedItems_pBuffer;
    uint8_t unknown158[0x8];
    uint32_t SortedItems_iSize;
};

void PipboyInventoryData::PipboyInventoryData_ForEachItem_lambda_c6399665(ItemVisitor* arFunc)
{
    Item** begin = SortedItems_iSize == 0 ? 0 : SortedItems_pBuffer;
    Item** end = SortedItems_iSize == 0 ? 0 : SortedItems_pBuffer + SortedItems_iSize;
    for (Item** element = begin; element != end; ++element)
    {
        uint32_t result = arFunc->PipboyInventoryMenu_lambda_c6399665_operator_call(*element);
        if (result != 1)
            break;
    }
}
}   // namespace ns_PipboyInventoryData_ForEachItem_lambda_c6399665

// @f4 0x140b926e0  game/interface/PipboyObject.h:114
namespace ns_PipboyObject_GetMember_PipboyPrimitiveValue_unsigned_int_PipboyInventoryMenu {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry { uint64_t key; void* value; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x20];
    ScatterTable table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* self, const uint64_t& arName)
{
    void* value = 0;
    ScatterEntry* e = self->table.find(arName);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_PipboyObject_GetMember_PipboyPrimitiveValue_unsigned_int_PipboyInventoryMenu

// @f4 0x140b92770  game/interface/PipboyObject.h:114
namespace ns_PipboyObject_GetMember_PipboyPrimitiveValue_bool_PipboyInventoryMenu {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry { uint64_t key; void* value; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x20];
    ScatterTable table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* self, const uint64_t& arName)
{
    void* value = 0;
    ScatterEntry* e = self->table.find(arName);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_PipboyObject_GetMember_PipboyPrimitiveValue_bool_PipboyInventoryMenu

// @f4 0x140b92c10
namespace ns_PipboyInventoryMenu_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct PipboyValueChangedEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPipboyValueChangedEvent@@@@)
template <>
class BSTEventSink<PipboyValueChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVPipboySubMenu@@)
class PipboySubMenu : public BSTEventSink<PipboyValueChangedEvent> {
public:
    virtual ~PipboySubMenu() {}
};

// src: RTTI (.?AVPipboyInventoryMenu@@)
class PipboyInventoryMenu : public PipboySubMenu {
public:
    virtual ~PipboyInventoryMenu() {}
};

// src: RTTI (slot 0 of PipboyInventoryMenu's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyInventoryMenu* object, unsigned int flags)
{
    object->PipboyInventoryMenu::~PipboyInventoryMenu();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PipboyInventoryMenu_scalar_deleting_dtor

// @f4 0x140b92cf0  game/interface/menus/PipboySubMenu.h:114
namespace ns_PipboySubMenu_UpdateCSStringDataEntry {
class PipboyObject;

struct Source {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    BSFixedStringCS field18;
};

struct Value {
    void* movie;
    uint32_t flags;
    uint32_t unk0c;
    void* root;
};

struct MovieValue {
    void* objectInterface;
    uint32_t type;
    uint32_t unk0c;
    const char* string;
    uint64_t unk18;
    uint64_t unk20;
};

Source* PipboyObject_GetPrimitiveMember_BSFixedStringCS_PipboyLogMenu(void* context, void* key);
void BSFixedStringCS_ctor_2(BSFixedStringCS* destination, const BSFixedStringCS* source);
BSFixedStringCS* BSFixedStringCS_ctor_3(BSFixedStringCS* destination, const BSFixedStringCS* source);
const char* BSFixedStringCS_QString(const BSFixedStringCS* value);
void BSFixedStringCS_dtor(BSFixedStringCS* value);
void Scaleform_GFx_Value_ObjectInterface_SetMember(void* movie, void* root, const char* name, MovieValue* value, bool isDisplayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* objectInterface, MovieValue* value, const char* data);

void PipboySubMenu_UpdateCSStringDataEntry(void* apDataSource, void* aKeyToUse, const BSFixedStringCS* aScaleformKeyToUse, Value* menu)
{
    Source* source = PipboyObject_GetPrimitiveMember_BSFixedStringCS_PipboyLogMenu(apDataSource, aKeyToUse);

    BSFixedStringCS first;
    BSFixedStringCS_ctor_2(&first, &source->field18);

    BSFixedStringCS second;
    BSFixedStringCS* constructed = BSFixedStringCS_ctor_3(&second, &first);
    const char* valueString = BSFixedStringCS_QString(constructed);

    MovieValue value;
    value.objectInterface = 0;
    value.string = valueString;
    value.type = 6;

    const char* nameString = BSFixedStringCS_QString(aScaleformKeyToUse);
    Scaleform_GFx_Value_ObjectInterface_SetMember(menu->movie, menu->root, nameString, &value, (menu->flags & 0x8F) == 0xA);

    if ((uint8_t)(value.type >> 6) & 1) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value.objectInterface, &value, value.string);
        value.objectInterface = 0;
    }

    value.type = 0;
    BSFixedStringCS_dtor(&second);
    BSFixedStringCS_dtor(&first);
}
}   // namespace ns_PipboySubMenu_UpdateCSStringDataEntry

// @f4 0x140b92dd0  game/interface/menus/PipboySubMenu.h:74
namespace ns_PipboySubMenu_UpdateCSStringDataEntryIfPresent {
// src: PC_PDB_2019 0x140b92dd0
// static void PipboySubMenu::UpdateCSStringDataEntryIfPresent(const PipboyObject* apDataSource,
//     const BSFixedString& aKeyToUse, const BSFixedStringCS& aScaleformKeyToUse, Scaleform::GFx::Value& rValueToModify)
// (Game/Interface/Menus/PipboyInventoryMenu.cpp): when the Pipboy data object has a case-sensitive string member
// under aKeyToUse, copies it into the Scaleform object as member aScaleformKeyToUse.

namespace Scaleform {
namespace GFx {

// src: PC_PDB_2019 (Scaleform::GFx::Value, reduced)
class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f
    };

    // src: PC_PDB_2019 (Scaleform::GFx::Value::ObjectInterface)
    class ObjectInterface
    {
    public:
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj) throw();
        void ObjectRelease(Value* val, void* pobj) throw();
    };

    Value(const char* ps) : pObjectInterface(0), Type(VT_String) { mValue.pString = ps; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type >> 6) & 1; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    bool SetMember(const char* name, const Value& val)
    {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;  // 00
    unsigned Type;                      // 08
    union
    {
        const char* pString;
        void* pData;
    } mValue;                           // 10
};

}   // namespace GFx
}   // namespace Scaleform

// src: PC_PDB_2019 (BSFixedStringCS)
class BSFixedStringCS
{
public:
    BSFixedStringCS(const BSFixedStringCS& rhs) throw();
    BSFixedStringCS(BSFixedStringCS&& rhs) throw();
    ~BSFixedStringCS() throw();
    const char* QString() const throw();

    void* pData;    // 00
};


// src: PC_PDB_2019 (PipboyPrimitiveValue<T>, reduced)
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    T GetValue() const { return tValue; }

    T tValue;   // 18
};

// src: PC_PDB_2019 (PipboyObject, reduced)
class PipboyObject : public PipboyValue
{
public:
    template <class T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& aKey) const;
};

// src: PC_PDB_2019 (PipboySubMenu, reduced)
class PipboySubMenu
{
public:
    static void UpdateCSStringDataEntryIfPresent(const PipboyObject* apDataSource, const BSFixedString& aKeyToUse,
                                                 const BSFixedStringCS& aScaleformKeyToUse,
                                                 Scaleform::GFx::Value& rValueToModify);
};

void PipboySubMenu::UpdateCSStringDataEntryIfPresent(const PipboyObject* apDataSource, const BSFixedString& aKeyToUse,
                                                     const BSFixedStringCS& aScaleformKeyToUse,
                                                     Scaleform::GFx::Value& rValueToModify)
{
    const PipboyPrimitiveValue<BSFixedStringCS>* pValue = apDataSource->GetPrimitiveMember<BSFixedStringCS>(aKeyToUse);
    if (pValue)
    {
        BSFixedStringCS strValue(pValue->tValue);
        rValueToModify.SetMember(aScaleformKeyToUse.QString(), Scaleform::GFx::Value(BSFixedStringCS(std::move(strValue)).QString()));
    }
}
}   // namespace ns_PipboySubMenu_UpdateCSStringDataEntryIfPresent

// @f4 0x142a877e0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyInventoryMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyInventoryMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyInventoryMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyInventoryMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyInventoryMenu

// @f4 0x142a87810  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PipboyInventoryMenu()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a87820  bsresource/BSResourceEntryDB.h:534
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142a87870  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyInventoryMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyInventoryMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyInventoryMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyInventoryMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyInventoryMenu

// @f4 0x142a87880  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyInventoryMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyInventoryMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyInventoryMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyInventoryMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyInventoryMenu

// @f4 0x142a87890  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PipboyInventoryMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PipboyInventoryMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PipboyInventoryMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PipboyInventoryMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PipboyInventoryMenu

// @f4 0x142a878a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PipboyInventoryMenu {
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PipboyInventoryMenu;
void atexit_atonexit(void *object);

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PipboyInventoryMenu() { atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PipboyInventoryMenu); }
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PipboyInventoryMenu

// @f4 0x142a878b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PipboyInventoryMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PipboyInventoryMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PipboyInventoryMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PipboyInventoryMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PipboyInventoryMenu

// @f4 0x142a878c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PipboyInventoryMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PipboyInventoryMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PipboyInventoryMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PipboyInventoryMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PipboyInventoryMenu

// @f4 0x142a878d0  game/interface/menus/PipboyInventoryMenu.cpp:95
namespace ns_init_PipboyInventoryMenu_ScaleformAmmoCountKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformAmmoCountKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformAmmoCountKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "ammoCount" string and schedules its release.  src: STRING "ammoCount"
int init_PipboyInventoryMenu_ScaleformAmmoCountKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformAmmoCountKeySC, "ammoCount");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformAmmoCountKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformAmmoCountKeySC

// @f4 0x142a87900  game/interface/menus/PipboyInventoryMenu.cpp:94
namespace ns_init_PipboyInventoryMenu_ScaleformAmmoTextKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformAmmoTextKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformAmmoTextKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "ammoText" string and schedules its release.  src: STRING "ammoText"
int init_PipboyInventoryMenu_ScaleformAmmoTextKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformAmmoTextKeySC, "ammoText");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformAmmoTextKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformAmmoTextKeySC

// @f4 0x142a87930  game/interface/menus/PipboyInventoryMenu.cpp:91
namespace ns_init_PipboyInventoryMenu_ScaleformCanFavoriteKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformCanFavoriteKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformCanFavoriteKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "canFavorite" string and schedules its release.  src: STRING "canFavorite"
int init_PipboyInventoryMenu_ScaleformCanFavoriteKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformCanFavoriteKeySC, "canFavorite");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformCanFavoriteKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformCanFavoriteKeySC

// @f4 0x142a87960  game/interface/menus/PipboyInventoryMenu.cpp:84
namespace ns_init_PipboyInventoryMenu_ScaleformComponentFormIDKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformComponentFormIDKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformComponentFormIDKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "formID" string and schedules its release.  src: STRING "formID"
int init_PipboyInventoryMenu_ScaleformComponentFormIDKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformComponentFormIDKeySC, "formID");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformComponentFormIDKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformComponentFormIDKeySC

// @f4 0x142a87990  game/interface/menus/PipboyInventoryMenu.cpp:83
namespace ns_init_PipboyInventoryMenu_ScaleformComponentOwnersKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformComponentOwnersKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformComponentOwnersKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "componentOwners" string and schedules its release.  src: STRING "componentOwners"
int init_PipboyInventoryMenu_ScaleformComponentOwnersKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformComponentOwnersKeySC, "componentOwners");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformComponentOwnersKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformComponentOwnersKeySC

// @f4 0x142a879c0  game/interface/menus/PipboyInventoryMenu.cpp:68
namespace ns_init_PipboyInventoryMenu_ScaleformComponentsKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformComponentsKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformComponentsKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "components" string and schedules its release.  src: STRING "components"
int init_PipboyInventoryMenu_ScaleformComponentsKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformComponentsKeySC, "components");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformComponentsKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformComponentsKeySC

// @f4 0x142a879f0  game/interface/menus/PipboyInventoryMenu.cpp:57
namespace ns_init_PipboyInventoryMenu_ScaleformCountKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformCountKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformCountKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "count" string and schedules its release.  src: STRING "count"
int init_PipboyInventoryMenu_ScaleformCountKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformCountKeySC, "count");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformCountKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformCountKeySC

// @f4 0x142a87a20  game/interface/menus/PipboyInventoryMenu.cpp:66
namespace ns_init_PipboyInventoryMenu_ScaleformDamageTypeKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformDamageTypeKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformDamageTypeKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "damageType" string and schedules its release.  src: STRING "damageType"
int init_PipboyInventoryMenu_ScaleformDamageTypeKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformDamageTypeKeySC, "damageType");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformDamageTypeKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformDamageTypeKeySC

// @f4 0x142a87a50  game/interface/menus/PipboyInventoryMenu.cpp:62
namespace ns_init_PipboyInventoryMenu_ScaleformDiffRatingKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformDiffRatingKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformDiffRatingKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "diffRating" string and schedules its release.  src: STRING "diffRating"
int init_PipboyInventoryMenu_ScaleformDiffRatingKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformDiffRatingKeySC, "diffRating");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformDiffRatingKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformDiffRatingKeySC

// @f4 0x142a87a80  game/interface/menus/PipboyInventoryMenu.cpp:61
namespace ns_init_PipboyInventoryMenu_ScaleformDifferenceKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformDifferenceKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformDifferenceKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "difference" string and schedules its release.  src: STRING "difference"
int init_PipboyInventoryMenu_ScaleformDifferenceKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformDifferenceKeySC, "difference");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformDifferenceKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformDifferenceKeySC

// @f4 0x142a87ab0  game/interface/menus/PipboyInventoryMenu.cpp:63
namespace ns_init_PipboyInventoryMenu_ScaleformDurationKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformDurationKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformDurationKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "duration" string and schedules its release.  src: STRING "duration"
int init_PipboyInventoryMenu_ScaleformDurationKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformDurationKeySC, "duration");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformDurationKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformDurationKeySC

// @f4 0x142a87ae0  game/interface/menus/PipboyInventoryMenu.cpp:58
namespace ns_init_PipboyInventoryMenu_ScaleformEquipStateKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformEquipStateKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformEquipStateKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "equipState" string and schedules its release.  src: STRING "equipState"
int init_PipboyInventoryMenu_ScaleformEquipStateKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformEquipStateKeySC, "equipState");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformEquipStateKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformEquipStateKeySC

// @f4 0x142a87b10  game/interface/menus/PipboyInventoryMenu.cpp:90
namespace ns_init_PipboyInventoryMenu_ScaleformFavIconTypeKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformFavIconTypeKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformFavIconTypeKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "FavIconType" string and schedules its release.  src: STRING "FavIconType"
int init_PipboyInventoryMenu_ScaleformFavIconTypeKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformFavIconTypeKeySC, "FavIconType");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformFavIconTypeKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformFavIconTypeKeySC

// @f4 0x142a87b40  game/interface/menus/PipboyInventoryMenu.cpp:89
namespace ns_init_PipboyInventoryMenu_ScaleformFavoriteItemsKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformFavoriteItemsKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformFavoriteItemsKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "FavoritesList" string and schedules its release.  src: STRING "FavoritesList"
int init_PipboyInventoryMenu_ScaleformFavoriteItemsKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformFavoriteItemsKeySC, "FavoritesList");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformFavoriteItemsKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformFavoriteItemsKeySC

// @f4 0x142a87b70  game/interface/menus/PipboyInventoryMenu.cpp:59
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformFavoriteKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformFavoriteKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "favorite" string and schedules its release.  src: STRING "favorite"
int init_PipboyInventoryMenu_ScaleformFavoriteKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformFavoriteKeySC, "favorite");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformFavoriteKeySC);
}

// @f4 0x142a87ba0  game/interface/menus/PipboyInventoryMenu.cpp:67
namespace ns_init_PipboyInventoryMenu_ScaleformFilterFlagKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformFilterFlagKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformFilterFlagKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "filterFlag" string and schedules its release.  src: STRING "filterFlag"
int init_PipboyInventoryMenu_ScaleformFilterFlagKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformFilterFlagKeySC, "filterFlag");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformFilterFlagKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformFilterFlagKeySC

// @f4 0x142a87bd0  game/interface/menus/PipboyInventoryMenu.cpp:55
namespace ns_init_PipboyInventoryMenu_ScaleformFormIDKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformFormIDKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformFormIDKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "formID" string and schedules its release.  src: STRING "formID"
int init_PipboyInventoryMenu_ScaleformFormIDKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformFormIDKeySC, "formID");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformFormIDKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformFormIDKeySC

// @f4 0x142a87c00  game/interface/menus/PipboyInventoryMenu.cpp:86
namespace ns_init_PipboyInventoryMenu_ScaleformHPGainKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformHPGainKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformHPGainKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "SelectedItemHPGain" string and schedules its release.  src: STRING "SelectedItemHPGain"
int init_PipboyInventoryMenu_ScaleformHPGainKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformHPGainKeySC, "SelectedItemHPGain");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformHPGainKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformHPGainKeySC

// @f4 0x142a87c30  game/interface/menus/PipboyInventoryMenu.cpp:85
namespace ns_init_PipboyInventoryMenu_ScaleformHolotapeKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformHolotapeKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformHolotapeKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "HolotapePlaying" string and schedules its release.  src: STRING "HolotapePlaying"
int init_PipboyInventoryMenu_ScaleformHolotapeKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformHolotapeKeySC, "HolotapePlaying");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformHolotapeKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformHolotapeKeySC

// @f4 0x142a87c60  game/interface/menus/PipboyInventoryMenu.cpp:82
namespace ns_init_PipboyInventoryMenu_ScaleformInvComponentKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformInvComponentKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformInvComponentKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "InvComponents" string and schedules its release.  src: STRING "InvComponents"
int init_PipboyInventoryMenu_ScaleformInvComponentKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformInvComponentKeySC, "InvComponents");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformInvComponentKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformInvComponentKeySC

// @f4 0x142a87c90  game/interface/menus/PipboyInventoryMenu.cpp:51
namespace ns_init_PipboyInventoryMenu_ScaleformInvFilterNameSC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformInvFilterNameSC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformInvFilterNameSC();
int atexit_atonexit(void (*function)());

// Builds the global "InvFilter" string and schedules its release.  src: STRING "InvFilter"
int init_PipboyInventoryMenu_ScaleformInvFilterNameSC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformInvFilterNameSC, "InvFilter");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformInvFilterNameSC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformInvFilterNameSC

// @f4 0x142a87cc0  game/interface/menus/PipboyInventoryMenu.cpp:52
namespace ns_init_PipboyInventoryMenu_ScaleformInvSelectedItemSC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformInvSelectedItemSC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformInvSelectedItemSC();
int atexit_atonexit(void (*function)());

// Builds the global "InvSelectedItems" string and schedules its release.  src: STRING "InvSelectedItems"
int init_PipboyInventoryMenu_ScaleformInvSelectedItemSC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformInvSelectedItemSC, "InvSelectedItems");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformInvSelectedItemSC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformInvSelectedItemSC

// @f4 0x142a87cf0  game/interface/menus/PipboyInventoryMenu.cpp:50
namespace ns_init_PipboyInventoryMenu_ScaleformInventoryRootObjectNameSC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformInventoryRootObjectNameSC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformInventoryRootObjectNameSC();
int atexit_atonexit(void (*function)());

// Builds the global "InvItems" string and schedules its release.  src: STRING "InvItems"
int init_PipboyInventoryMenu_ScaleformInventoryRootObjectNameSC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformInventoryRootObjectNameSC, "InvItems");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformInventoryRootObjectNameSC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformInventoryRootObjectNameSC

// @f4 0x142a87d20  game/interface/menus/PipboyInventoryMenu.cpp:92
namespace ns_init_PipboyInventoryMenu_ScaleformIsLegendaryKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformIsLegendaryKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformIsLegendaryKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "isLegendary" string and schedules its release.  src: STRING "isLegendary"
int init_PipboyInventoryMenu_ScaleformIsLegendaryKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformIsLegendaryKeySC, "isLegendary");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformIsLegendaryKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformIsLegendaryKeySC

// @f4 0x142a87d50  game/interface/menus/PipboyInventoryMenu.cpp:71
namespace ns_init_PipboyInventoryMenu_ScaleformItemCardAccuracyKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformItemCardAccuracyKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformItemCardAccuracyKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "$acc" string and schedules its release.  src: STRING "$acc"
int init_PipboyInventoryMenu_ScaleformItemCardAccuracyKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformItemCardAccuracyKeySC, "$acc");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformItemCardAccuracyKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformItemCardAccuracyKeySC

// @f4 0x142a87d80  game/interface/menus/PipboyInventoryMenu.cpp:79
namespace ns_init_PipboyInventoryMenu_ScaleformItemCardChargeKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformItemCardChargeKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformItemCardChargeKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "$charge" string and schedules its release.  src: STRING "$charge"
int init_PipboyInventoryMenu_ScaleformItemCardChargeKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformItemCardChargeKeySC, "$charge");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformItemCardChargeKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformItemCardChargeKeySC

// @f4 0x142a87db0  game/interface/menus/PipboyInventoryMenu.cpp:74
namespace ns_init_PipboyInventoryMenu_ScaleformItemCardDamageKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformItemCardDamageKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformItemCardDamageKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "$dmg" string and schedules its release.  src: STRING "$dmg"
int init_PipboyInventoryMenu_ScaleformItemCardDamageKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformItemCardDamageKeySC, "$dmg");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformItemCardDamageKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformItemCardDamageKeySC

// @f4 0x142a87de0  game/interface/menus/PipboyInventoryMenu.cpp:78
namespace ns_init_PipboyInventoryMenu_ScaleformItemCardDefenseRatingKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformItemCardDefenseRatingKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformItemCardDefenseRatingKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "$dr" string and schedules its release.  src: STRING "$dr"
int init_PipboyInventoryMenu_ScaleformItemCardDefenseRatingKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformItemCardDefenseRatingKeySC, "$dr");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformItemCardDefenseRatingKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformItemCardDefenseRatingKeySC

// @f4 0x142a87e10  game/interface/menus/PipboyInventoryMenu.cpp:77
namespace ns_init_PipboyInventoryMenu_ScaleformItemCardHPKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformItemCardHPKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformItemCardHPKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "$HP" string and schedules its release.  src: STRING "$HP"
int init_PipboyInventoryMenu_ScaleformItemCardHPKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformItemCardHPKeySC, "$HP");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformItemCardHPKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformItemCardHPKeySC

// @f4 0x142a87e40  game/interface/menus/PipboyInventoryMenu.cpp:76
namespace ns_init_PipboyInventoryMenu_ScaleformItemCardHealthKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformItemCardHealthKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformItemCardHealthKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "$health" string and schedules its release.  src: STRING "$health"
int init_PipboyInventoryMenu_ScaleformItemCardHealthKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformItemCardHealthKeySC, "$health");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformItemCardHealthKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformItemCardHealthKeySC

// @f4 0x142a87e70  game/interface/menus/PipboyInventoryMenu.cpp:72
namespace ns_init_PipboyInventoryMenu_ScaleformItemCardRangeKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformItemCardRangeKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformItemCardRangeKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "$rng" string and schedules its release.  src: STRING "$rng"
int init_PipboyInventoryMenu_ScaleformItemCardRangeKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformItemCardRangeKeySC, "$rng");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformItemCardRangeKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformItemCardRangeKeySC

// @f4 0x142a87ea0  game/interface/menus/PipboyInventoryMenu.cpp:75
namespace ns_init_PipboyInventoryMenu_ScaleformItemCardRatioFormatSC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformItemCardRatioFormatSC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformItemCardRatioFormatSC();
int atexit_atonexit(void (*function)());

// Builds the global "%u/%u" string and schedules its release.  src: STRING "%u/%u"
int init_PipboyInventoryMenu_ScaleformItemCardRatioFormatSC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformItemCardRatioFormatSC, "%u/%u");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformItemCardRatioFormatSC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformItemCardRatioFormatSC

// @f4 0x142a87ed0  game/interface/menus/PipboyInventoryMenu.cpp:73
namespace ns_init_PipboyInventoryMenu_ScaleformItemCardRoFKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformItemCardRoFKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformItemCardRoFKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "$ROF" string and schedules its release.  src: STRING "$ROF"
int init_PipboyInventoryMenu_ScaleformItemCardRoFKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformItemCardRoFKeySC, "$ROF");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformItemCardRoFKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformItemCardRoFKeySC

// @f4 0x142a87f00  game/interface/menus/PipboyInventoryMenu.cpp:70
namespace ns_init_PipboyInventoryMenu_ScaleformItemCardValueKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformItemCardValueKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformItemCardValueKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "$val" string and schedules its release.  src: STRING "$val"
int init_PipboyInventoryMenu_ScaleformItemCardValueKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformItemCardValueKeySC, "$val");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformItemCardValueKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformItemCardValueKeySC

// @f4 0x142a87f30  game/interface/menus/PipboyInventoryMenu.cpp:69
namespace ns_init_PipboyInventoryMenu_ScaleformItemCardWeightKeySC {

extern FixedString PipboyInventoryMenu_ScaleformItemCardWeightKeySC;
FixedString* BSFixedStringCS_ctor_char(FixedString* destination, const char* text);
void atexit_PipboyInventoryMenu_ScaleformItemCardWeightKeySC();
void atexit_atonexit(void (*cleanup)());

void init_PipboyInventoryMenu_ScaleformItemCardWeightKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformItemCardWeightKeySC, "$wt");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformItemCardWeightKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformItemCardWeightKeySC

// @f4 0x142a87f60  game/interface/menus/PipboyInventoryMenu.cpp:56
namespace ns_init_PipboyInventoryMenu_ScaleformNodeIDKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformNodeIDKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformNodeIDKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "nodeID" string and schedules its release.  src: STRING "nodeID"
int init_PipboyInventoryMenu_ScaleformNodeIDKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformNodeIDKeySC, "nodeID");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformNodeIDKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformNodeIDKeySC

// @f4 0x142a87f90  game/interface/menus/PipboyInventoryMenu.cpp:80
namespace ns_init_PipboyInventoryMenu_ScaleformPaperdollKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformPaperdollKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformPaperdollKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "PaperdollSection" string and schedules its release.  src: STRING "PaperdollSection"
int init_PipboyInventoryMenu_ScaleformPaperdollKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformPaperdollKeySC, "PaperdollSection");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformPaperdollKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformPaperdollKeySC

// @f4 0x142a87fc0  game/interface/menus/PipboyInventoryMenu.cpp:65
namespace ns_init_PipboyInventoryMenu_ScaleformPrecisionKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformPrecisionKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformPrecisionKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "precision" string and schedules its release.  src: STRING "precision"
int init_PipboyInventoryMenu_ScaleformPrecisionKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformPrecisionKeySC, "precision");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformPrecisionKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformPrecisionKeySC

// @f4 0x142a87ff0  game/interface/menus/PipboyInventoryMenu.cpp:88
namespace ns_init_PipboyInventoryMenu_ScaleformScaleWithDurationKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformScaleWithDurationKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformScaleWithDurationKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "scaleWithDuration" string and schedules its release.  src: STRING "scaleWithDuration"
int init_PipboyInventoryMenu_ScaleformScaleWithDurationKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformScaleWithDurationKeySC, "scaleWithDuration");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformScaleWithDurationKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformScaleWithDurationKeySC

// @f4 0x142a88020  game/interface/menus/PipboyInventoryMenu.cpp:93
namespace ns_init_PipboyInventoryMenu_ScaleformShowAsDescriptionKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformShowAsDescriptionKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformShowAsDescriptionKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "showAsDescription" string and schedules its release.  src: STRING "showAsDescription"
int init_PipboyInventoryMenu_ScaleformShowAsDescriptionKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformShowAsDescriptionKeySC, "showAsDescription");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformShowAsDescriptionKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformShowAsDescriptionKeySC

// @f4 0x142a88050  game/interface/menus/PipboyInventoryMenu.cpp:87
namespace ns_init_PipboyInventoryMenu_ScaleformShowAsPercentKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformShowAsPercentKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformShowAsPercentKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "showAsPercent" string and schedules its release.  src: STRING "showAsPercent"
int init_PipboyInventoryMenu_ScaleformShowAsPercentKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformShowAsPercentKeySC, "showAsPercent");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformShowAsPercentKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformShowAsPercentKeySC

// @f4 0x142a88080  game/interface/menus/PipboyInventoryMenu.cpp:53
namespace ns_init_PipboyInventoryMenu_ScaleformSortModeSC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformSortModeSC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformSortModeSC();
int atexit_atonexit(void (*function)());

// Builds the global "SortMode" string and schedules its release.  src: STRING "SortMode"
int init_PipboyInventoryMenu_ScaleformSortModeSC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformSortModeSC, "SortMode");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformSortModeSC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformSortModeSC

// @f4 0x142a880b0  game/interface/menus/PipboyInventoryMenu.cpp:60
namespace ns_init_PipboyInventoryMenu_ScaleformTaggedForSearchKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformTaggedForSearchKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformTaggedForSearchKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "taggedForSearch" string and schedules its release.  src: STRING "taggedForSearch"
int init_PipboyInventoryMenu_ScaleformTaggedForSearchKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformTaggedForSearchKeySC, "taggedForSearch");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformTaggedForSearchKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformTaggedForSearchKeySC

// @f4 0x142a880e0  game/interface/menus/PipboyInventoryMenu.cpp:54
namespace ns_init_PipboyInventoryMenu_ScaleformTextKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformTextKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformTextKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "text" string and schedules its release.  src: STRING "text"
int init_PipboyInventoryMenu_ScaleformTextKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformTextKeySC, "text");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformTextKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformTextKeySC

// @f4 0x142a88110  game/interface/menus/PipboyInventoryMenu.cpp:81
namespace ns_init_PipboyInventoryMenu_ScaleformUnderwearKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformUnderwearKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformUnderwearKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "UnderwearType" string and schedules its release.  src: STRING "UnderwearType"
int init_PipboyInventoryMenu_ScaleformUnderwearKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformUnderwearKeySC, "UnderwearType");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformUnderwearKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformUnderwearKeySC

// @f4 0x142a88140  game/interface/menus/PipboyInventoryMenu.cpp:64
namespace ns_init_PipboyInventoryMenu_ScaleformValueKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryMenu_ScaleformValueKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryMenu_ScaleformValueKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "value" string and schedules its release.  src: STRING "value"
int init_PipboyInventoryMenu_ScaleformValueKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryMenu_ScaleformValueKeySC, "value");
    return atexit_atonexit(atexit_PipboyInventoryMenu_ScaleformValueKeySC);
}
}   // namespace ns_init_PipboyInventoryMenu_ScaleformValueKeySC

// @f4 0x142a88170  bscore/bscoremath.h:47
extern float DEG_1_PipboyInventoryMenu;
extern float DEG_15_PipboyInventoryMenu;

// Derives one global setting from another at startup.
void init_DEG_15_PipboyInventoryMenu()
{
    DEG_15_PipboyInventoryMenu = DEG_1_PipboyInventoryMenu * 15.0f;
}

// @f4 0x142a88190  bscore/bscoremath.h:44
namespace ns_init_DEG_1_PipboyInventoryMenu {
extern float DEG_TO_RAD_PipboyInventoryMenu;
extern float DEG_1_PipboyInventoryMenu;

void init_DEG_1_PipboyInventoryMenu()
{
    DEG_1_PipboyInventoryMenu = DEG_TO_RAD_PipboyInventoryMenu;
}
}   // namespace ns_init_DEG_1_PipboyInventoryMenu

// @f4 0x142a881b0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PipboyInventoryMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PipboyInventoryMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PipboyInventoryMenu, 0);
}

// @f4 0x142a881c0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyInventoryMenu {
extern float fHk2BSScaleSC_PipboyInventoryMenu;
extern float fBS2HkScaleSC_PipboyInventoryMenu;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_PipboyInventoryMenu()
{
    fBS2HkScaleSC_PipboyInventoryMenu = 1.0f / fHk2BSScaleSC_PipboyInventoryMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyInventoryMenu

// @f4 0x142a881e0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyInventoryMenu {
extern float DEG_15_PipboyInventoryMenu;
extern float fMaxAngleToConsiderForwardC_PipboyInventoryMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyInventoryMenu()
{
    fMaxAngleToConsiderForwardC_PipboyInventoryMenu = DEG_15_PipboyInventoryMenu;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyInventoryMenu

// @f4 0x142a88200  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PipboyInventoryMenu {
extern float DEG_15_PipboyInventoryMenu;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_PipboyInventoryMenu;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PipboyInventoryMenu()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_PipboyInventoryMenu = DEG_15_PipboyInventoryMenu;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PipboyInventoryMenu

// @f4 0x142a88220  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PipboyInventoryMenu {
extern float DEG_1_PipboyInventoryMenu;
extern float fSmallAngleS_PipboyInventoryMenu;

void init_Movement_Constants_fSmallAngleS_PipboyInventoryMenu()
{
    fSmallAngleS_PipboyInventoryMenu = DEG_1_PipboyInventoryMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PipboyInventoryMenu

// @f4 0x142a88240  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyInventoryMenu {
extern float DEG_1_PipboyInventoryMenu;
extern float fSmallAngleSpeedS_PipboyInventoryMenu;

void init_Movement_Constants_fSmallAngleSpeedS_PipboyInventoryMenu()
{
    fSmallAngleSpeedS_PipboyInventoryMenu = DEG_1_PipboyInventoryMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyInventoryMenu

// @f4 0x142a88260  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyInventoryMenu {
extern float fBS2HkScaleSC_PipboyInventoryMenu;
extern float vBS2HkScaleSC_PipboyInventoryMenu;
extern float vBS2HkScaleSC_m128_f32_1_PipboyInventoryMenu;
extern float vBS2HkScaleSC_m128_f32_2_PipboyInventoryMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_PipboyInventoryMenu()
{
    vBS2HkScaleSC_PipboyInventoryMenu = fBS2HkScaleSC_PipboyInventoryMenu;
    vBS2HkScaleSC_m128_f32_1_PipboyInventoryMenu = fBS2HkScaleSC_PipboyInventoryMenu;
    vBS2HkScaleSC_m128_f32_2_PipboyInventoryMenu = fBS2HkScaleSC_PipboyInventoryMenu;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyInventoryMenu

// @f4 0x142a88290  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyInventoryMenu {
extern float fHk2BSScaleSC_PipboyInventoryMenu;
extern float vHk2BSScaleSC_PipboyInventoryMenu;
extern float vHk2BSScaleSC_m128_f32_1_PipboyInventoryMenu;
extern float vHk2BSScaleSC_m128_f32_2_PipboyInventoryMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_PipboyInventoryMenu()
{
    vHk2BSScaleSC_PipboyInventoryMenu = fHk2BSScaleSC_PipboyInventoryMenu;
    vHk2BSScaleSC_m128_f32_1_PipboyInventoryMenu = fHk2BSScaleSC_PipboyInventoryMenu;
    vHk2BSScaleSC_m128_f32_2_PipboyInventoryMenu = fHk2BSScaleSC_PipboyInventoryMenu;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyInventoryMenu

// @f4 0x142bced10
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyInventoryMenu {
struct NiRefObject
{
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long references;
};

struct ReferenceSlot
{
    NiRefObject* object;
    uint64_t handle;
};

const int32_t slotCount = 0x200000;
extern ReferenceSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[slotCount];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyInventoryMenu()
{
    int32_t index = slotCount - 1;
    ReferenceSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + slotCount;
    do
    {
        NiRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->references) & 0x3ff) == 0)
            object->DeleteThis();
    } while (--index >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyInventoryMenu

// @f4 0x142bced70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyInventoryMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyInventoryMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyInventoryMenu

// @f4 0x142bced80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyInventoryMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyInventoryMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyInventoryMenu

// @f4 0x142bced90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PipboyInventoryMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PipboyInventoryMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PipboyInventoryMenu

// @f4 0x142bceda0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PipboyInventoryMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PipboyInventoryMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PipboyInventoryMenu

// @f4 0x142bcedb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PipboyInventoryMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PipboyInventoryMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PipboyInventoryMenu

// @f4 0x142bcedc0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PipboyInventoryMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PipboyInventoryMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PipboyInventoryMenu

// @f4 0x142bcedd0
namespace ns_atexit_PipboyInventoryMenu_ScaleformAmmoCountKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformAmmoCountKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformAmmoCountKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformAmmoCountKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformAmmoCountKeySC

// @f4 0x142bcede0
namespace ns_atexit_PipboyInventoryMenu_ScaleformAmmoTextKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformAmmoTextKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformAmmoTextKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformAmmoTextKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformAmmoTextKeySC

// @f4 0x142bcedf0
namespace ns_atexit_PipboyInventoryMenu_ScaleformCanFavoriteKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformCanFavoriteKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformCanFavoriteKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformCanFavoriteKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformCanFavoriteKeySC

// @f4 0x142bcee00
namespace ns_atexit_PipboyInventoryMenu_ScaleformComponentFormIDKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformComponentFormIDKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformComponentFormIDKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformComponentFormIDKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformComponentFormIDKeySC

// @f4 0x142bcee10
namespace ns_atexit_PipboyInventoryMenu_ScaleformComponentOwnersKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformComponentOwnersKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformComponentOwnersKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformComponentOwnersKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformComponentOwnersKeySC

// @f4 0x142bcee20
namespace ns_atexit_PipboyInventoryMenu_ScaleformComponentsKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformComponentsKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformComponentsKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformComponentsKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformComponentsKeySC

// @f4 0x142bcee30
namespace ns_atexit_PipboyInventoryMenu_ScaleformCountKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformCountKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformCountKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformCountKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformCountKeySC

// @f4 0x142bcee40
namespace ns_atexit_PipboyInventoryMenu_ScaleformDamageTypeKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformDamageTypeKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformDamageTypeKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformDamageTypeKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformDamageTypeKeySC

// @f4 0x142bcee50
namespace ns_atexit_PipboyInventoryMenu_ScaleformDiffRatingKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformDiffRatingKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformDiffRatingKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformDiffRatingKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformDiffRatingKeySC

// @f4 0x142bcee60
namespace ns_atexit_PipboyInventoryMenu_ScaleformDifferenceKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformDifferenceKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformDifferenceKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformDifferenceKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformDifferenceKeySC

// @f4 0x142bcee70
namespace ns_atexit_PipboyInventoryMenu_ScaleformDurationKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformDurationKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformDurationKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformDurationKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformDurationKeySC

// @f4 0x142bcee80
namespace ns_atexit_PipboyInventoryMenu_ScaleformEquipStateKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformEquipStateKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformEquipStateKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformEquipStateKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformEquipStateKeySC

// @f4 0x142bcee90
namespace ns_atexit_PipboyInventoryMenu_ScaleformFavIconTypeKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformFavIconTypeKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformFavIconTypeKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformFavIconTypeKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformFavIconTypeKeySC

// @f4 0x142bceea0
namespace ns_atexit_PipboyInventoryMenu_ScaleformFavoriteItemsKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformFavoriteItemsKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformFavoriteItemsKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformFavoriteItemsKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformFavoriteItemsKeySC

// @f4 0x142bceeb0
namespace ns_atexit_PipboyInventoryMenu_ScaleformFavoriteKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformFavoriteKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformFavoriteKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformFavoriteKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformFavoriteKeySC

// @f4 0x142bceec0
namespace ns_atexit_PipboyInventoryMenu_ScaleformFilterFlagKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformFilterFlagKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformFilterFlagKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformFilterFlagKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformFilterFlagKeySC

// @f4 0x142bceed0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformFormIDKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformFormIDKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformFormIDKeySC); }

// @f4 0x142bceee0
namespace ns_atexit_PipboyInventoryMenu_ScaleformHPGainKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformHPGainKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformHPGainKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformHPGainKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformHPGainKeySC

// @f4 0x142bceef0
namespace ns_atexit_PipboyInventoryMenu_ScaleformHolotapeKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformHolotapeKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformHolotapeKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformHolotapeKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformHolotapeKeySC

// @f4 0x142bcef00
namespace ns_atexit_PipboyInventoryMenu_ScaleformInvComponentKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformInvComponentKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformInvComponentKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformInvComponentKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformInvComponentKeySC

// @f4 0x142bcef10
namespace ns_atexit_PipboyInventoryMenu_ScaleformInvFilterNameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformInvFilterNameSC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformInvFilterNameSC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformInvFilterNameSC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformInvFilterNameSC

// @f4 0x142bcef20
namespace ns_atexit_PipboyInventoryMenu_ScaleformInvSelectedItemSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformInvSelectedItemSC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformInvSelectedItemSC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformInvSelectedItemSC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformInvSelectedItemSC

// @f4 0x142bcef30
namespace ns_atexit_PipboyInventoryMenu_ScaleformInventoryRootObjectNameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformInventoryRootObjectNameSC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformInventoryRootObjectNameSC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformInventoryRootObjectNameSC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformInventoryRootObjectNameSC

// @f4 0x142bcef40
namespace ns_atexit_PipboyInventoryMenu_ScaleformIsLegendaryKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformIsLegendaryKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformIsLegendaryKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformIsLegendaryKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformIsLegendaryKeySC

// @f4 0x142bcef50
namespace ns_atexit_PipboyInventoryMenu_ScaleformItemCardAccuracyKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformItemCardAccuracyKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformItemCardAccuracyKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformItemCardAccuracyKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformItemCardAccuracyKeySC

// @f4 0x142bcef60
namespace ns_atexit_PipboyInventoryMenu_ScaleformItemCardChargeKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformItemCardChargeKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformItemCardChargeKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformItemCardChargeKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformItemCardChargeKeySC

// @f4 0x142bcef70
namespace ns_atexit_PipboyInventoryMenu_ScaleformItemCardDamageKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformItemCardDamageKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformItemCardDamageKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformItemCardDamageKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformItemCardDamageKeySC

// @f4 0x142bcef80
namespace ns_atexit_PipboyInventoryMenu_ScaleformItemCardDefenseRatingKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformItemCardDefenseRatingKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformItemCardDefenseRatingKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformItemCardDefenseRatingKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformItemCardDefenseRatingKeySC

// @f4 0x142bcef90
namespace ns_atexit_PipboyInventoryMenu_ScaleformItemCardHPKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformItemCardHPKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformItemCardHPKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformItemCardHPKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformItemCardHPKeySC

// @f4 0x142bcefa0
namespace ns_atexit_PipboyInventoryMenu_ScaleformItemCardHealthKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformItemCardHealthKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformItemCardHealthKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformItemCardHealthKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformItemCardHealthKeySC

// @f4 0x142bcefb0
namespace ns_atexit_PipboyInventoryMenu_ScaleformItemCardRangeKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformItemCardRangeKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformItemCardRangeKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformItemCardRangeKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformItemCardRangeKeySC

// @f4 0x142bcefc0
namespace ns_atexit_PipboyInventoryMenu_ScaleformItemCardRatioFormatSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformItemCardRatioFormatSC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformItemCardRatioFormatSC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformItemCardRatioFormatSC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformItemCardRatioFormatSC

// @f4 0x142bcefd0
namespace ns_atexit_PipboyInventoryMenu_ScaleformItemCardRoFKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformItemCardRoFKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformItemCardRoFKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformItemCardRoFKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformItemCardRoFKeySC

// @f4 0x142bcefe0
namespace ns_atexit_PipboyInventoryMenu_ScaleformItemCardValueKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformItemCardValueKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformItemCardValueKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformItemCardValueKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformItemCardValueKeySC

// @f4 0x142bceff0
namespace ns_atexit_PipboyInventoryMenu_ScaleformItemCardWeightKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformItemCardWeightKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformItemCardWeightKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformItemCardWeightKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformItemCardWeightKeySC

// @f4 0x142bcf000
namespace ns_atexit_PipboyInventoryMenu_ScaleformNodeIDKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformNodeIDKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformNodeIDKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformNodeIDKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformNodeIDKeySC

// @f4 0x142bcf010
namespace ns_atexit_PipboyInventoryMenu_ScaleformPaperdollKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformPaperdollKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformPaperdollKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformPaperdollKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformPaperdollKeySC

// @f4 0x142bcf020
namespace ns_atexit_PipboyInventoryMenu_ScaleformPrecisionKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformPrecisionKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformPrecisionKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformPrecisionKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformPrecisionKeySC

// @f4 0x142bcf030
namespace ns_atexit_PipboyInventoryMenu_ScaleformScaleWithDurationKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformScaleWithDurationKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformScaleWithDurationKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformScaleWithDurationKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformScaleWithDurationKeySC

// @f4 0x142bcf040
namespace ns_atexit_PipboyInventoryMenu_ScaleformShowAsDescriptionKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformShowAsDescriptionKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformShowAsDescriptionKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformShowAsDescriptionKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformShowAsDescriptionKeySC

// @f4 0x142bcf050
namespace ns_atexit_PipboyInventoryMenu_ScaleformShowAsPercentKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformShowAsPercentKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformShowAsPercentKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformShowAsPercentKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformShowAsPercentKeySC

// @f4 0x142bcf060
namespace ns_atexit_PipboyInventoryMenu_ScaleformSortModeSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformSortModeSC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformSortModeSC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformSortModeSC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformSortModeSC

// @f4 0x142bcf070
namespace ns_atexit_PipboyInventoryMenu_ScaleformTaggedForSearchKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformTaggedForSearchKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformTaggedForSearchKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformTaggedForSearchKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformTaggedForSearchKeySC

// @f4 0x142bcf080
namespace ns_atexit_PipboyInventoryMenu_ScaleformTextKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformTextKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformTextKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformTextKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformTextKeySC

// @f4 0x142bcf090
namespace ns_atexit_PipboyInventoryMenu_ScaleformUnderwearKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformUnderwearKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformUnderwearKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformUnderwearKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformUnderwearKeySC

// @f4 0x142bcf0a0
namespace ns_atexit_PipboyInventoryMenu_ScaleformValueKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryMenu_ScaleformValueKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryMenu_ScaleformValueKeySC() { BSFixedStringCS_dtor(&PipboyInventoryMenu_ScaleformValueKeySC); }
}   // namespace ns_atexit_PipboyInventoryMenu_ScaleformValueKeySC
