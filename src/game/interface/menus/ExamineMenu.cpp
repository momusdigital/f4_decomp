// Functions of game/interface/menus/ExamineMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSReadWriteLock.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"
#include <string.h>
#include "BSTArray_inst.h"
#include <new>
#include "TESObjectREFR.h"
#include <cstdint>
#include <BSTArray.h>
#include <cstddef>
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <float.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/AllocatorStub.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTDataBuffer.h"
#include "shared/CountedList.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/EntryManager.h"
#include "shared/LockFields.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/Part.h"
#include "shared/ReadWriteLock.h"
#include "shared/RecordTable.h"
#include "shared/SortedRange.h"
#include "NiAVObject.h"
#include "shared/NiRect.h"
#include "shared/NoOpFunctor.h"
#include "shared/BGSTypedKeywordValue.h"
#include "BSTSingletonImplicit.h"
#include "shared/RefCounted.h"
#include "shared/Form.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "types/BGSKeyword.h"
#include "types/MenuCursor.h"
#include "types/BGSConstructibleObject.h"
#include "types/TESFullName.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/ExtraDataList.h"
#include "types/INSTANCE_FILTER.h"
#include "types/ScrapHeap.h"
#include "enums/BSContainer.h"
#include "enums/INPUT_EVENT_TYPE.h"
#include "enums/UI_MESSAGE_TYPE.h"
#include "types/InputEvent.h"

// @f4 0x140b17620  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ExamineMenu_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool ExamineMenu_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_ExamineMenu_lambda_3917b636_operator_call

// @f4 0x140b17670  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ExamineMenu_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ExamineMenu_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_ExamineMenu_lambda_4b841932_operator_call

// @f4 0x140b19360  game/interface/menus/ExamineMenu.cpp:1200

extern void WorkbenchMenuBase_MapCodeObjectFunctions(SWFToCodeFunctionHandler* handler);

void ExamineMenu_MapCodeObjectFunctions(SWFToCodeFunctionHandler* handler)
{
    WorkbenchMenuBase_MapCodeObjectFunctions(handler);
    handler->MapCodeMethodToASFunction("RegisterRequirementList", 9);
    handler->MapCodeMethodToASFunction("UpdateItemSelectList", 10);
    handler->MapCodeMethodToASFunction("ShowItem", 12);
    handler->MapCodeMethodToASFunction("FillModPartArray", 13);
    handler->MapCodeMethodToASFunction("SwitchMod", 14);
    handler->MapCodeMethodToASFunction("ItemSelect", 15);
    handler->MapCodeMethodToASFunction("RequestItemSelectListData", 16);
    handler->MapCodeMethodToASFunction("StartItemSelection", 17);
    handler->MapCodeMethodToASFunction("SetName", 18);
    handler->MapCodeMethodToASFunction("RevertChanges", 19);
    handler->MapCodeMethodToASFunction("CheckRequirements", 20);
    handler->MapCodeMethodToASFunction("HasNullMod", 21);
    handler->MapCodeMethodToASFunction("UpdateRequirements", 22);
    handler->MapCodeMethodToASFunction("SwitchBaseItem", 23);
    handler->MapCodeMethodToASFunction("ToggleFavoriteMod", 24);
    handler->MapCodeMethodToASFunction("ShouldShowTagForSearchButton", 25);
    handler->MapCodeMethodToASFunction("ToggleItemEquipped", 26);
    handler->MapCodeMethodToASFunction("RepairSelectedItem", 27);
    handler->MapCodeMethodToASFunction("CanRepairSelectedItem", 28);
    handler->MapCodeMethodToASFunction("IsSelectedItemEquipped", 29);
    handler->MapCodeMethodToASFunction("ScrapItem", 30);
    handler->MapCodeMethodToASFunction("SetItemSelectValuesForComponents", 31);
    handler->MapCodeMethodToASFunction("OnBuildFailed", 32);
    handler->MapCodeMethodToASFunction("StartRotate3DItem", 33);
    handler->MapCodeMethodToASFunction("EndRotate3DItem", 34);
    handler->MapCodeMethodToASFunction("RemoveHighlight", 35);
    handler->MapCodeMethodToASFunction("ZoomIn", 36);
    handler->MapCodeMethodToASFunction("ZoomOut", 37);
}

// @f4 0x140b199c0  game/interface/menus/ExamineMenu.cpp:803
namespace ns_ExamineMenu_SetItemName {
class ExamineMenu;
extern "C" void* memset_2(void* dest, int value, size_t count);
extern "C" __declspec(dllimport) int __stdcall strcpy_s(char* dest, size_t destSize, const char* src);

extern "C" void ExamineMenu_SetItemName(ExamineMenu* self, const char* apName)
{
    char* dest = reinterpret_cast<char*>(self) + 0x5F1;
    memset_2(dest, 0, 0x104);
    if (apName != nullptr) {
        strcpy_s(dest, 0x104, apName);
    }
}
}   // namespace ns_ExamineMenu_SetItemName

// @f4 0x140b19a10  game/interface/menus/ExamineMenu.cpp:816
namespace ns_ExamineMenu_VirtualKeyboardDone {
void memset_2(char*, uint32_t, uint32_t);
extern void* imp_strcpy_s;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ExamineMenu_VirtualKeyboardDone(char* apData, char* apEnteredText)
{
    if (apData != 0) {
        *((apData + 0x5EC)) = 1;
        memset_2((apData + 0x5F1), 0, 0x104);
        if (apEnteredText != 0) {
            reinterpret_cast<void (*)(char*, uint32_t, char*)>(imp_strcpy_s)((apData + 0x5F1), 0x104, apEnteredText);
        }
    }
}
}   // namespace ns_ExamineMenu_VirtualKeyboardDone

// @f4 0x140b19a70  game/interface/menus/ExamineMenu.cpp:846
// Same code as 0x1414d8440 (matched). Original name unknown.

void ExamineMenu_OnVirtualKeyboardCancel(void* apThis);

void ExamineMenu_VirtualKeyboardUserCancelled(void* apThis)
{
	if (apThis)
		ExamineMenu_OnVirtualKeyboardCancel(apThis);
}

// @f4 0x140b19c00  game/interface/menus/ExamineMenu.cpp:2709
namespace ns_ExamineMenu_ModdedItemHasKeyword {
char* BGSKeywordForm_GetFormAsKeywordForm(char*);
extern char* nsUIUtils_pModdedObject;
extern char* nsUIUtils_pModdedInstanceData;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ExamineMenu_ModdedItemHasKeyword(char* apKeyword)
{
    char* value1 = nsUIUtils_pModdedObject;
    char* result2 = BGSKeywordForm_GetFormAsKeywordForm(value1);
    if (result2 != 0) {
        char* value3 = nsUIUtils_pModdedInstanceData;
        char* value4 = *reinterpret_cast<char**>((result2 + 0x8));
        (*reinterpret_cast<void (***)(char*, char*, char*)>((result2 + 0x8)))[1]((result2 + 0x8), apKeyword, value3);
    }
}
}   // namespace ns_ExamineMenu_ModdedItemHasKeyword

// @f4 0x140b19c40  game/interface/menus/ExamineMenu.cpp:3986
namespace ns_ExamineMenu_GetInventoryEntryEquipState {
class ExamineMenu;
void TESObjectREFR_GetHandle(char*, uint64_t*);
void InventoryUserUIInterfaceEntry_GetEquipState(void*, uint64_t*, uint32_t);
extern char* pPlayer_2;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ExamineMenu_GetInventoryEntryEquipState(const ExamineMenu* self, void* arEntry)
{
    uint64_t hplayer;
    char* v1 = pPlayer_2;
    TESObjectREFR_GetHandle(v1, &hplayer);
    InventoryUserUIInterfaceEntry_GetEquipState(arEntry, &hplayer, 0);
}
}   // namespace ns_ExamineMenu_GetInventoryEntryEquipState

// @f4 0x140b1a970  game/interface/menus/ExamineMenu.cpp:4399
namespace ns_ExamineMenu_ShouldHandleEvent {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t);
typedef uint64_t (*StoredCallback4)(uint64_t);
extern uint64_t ExamineConfirmMenu_pConfirmCallback;
uint64_t WorkbenchMenuBase_ShouldHandleEvent();
uint64_t UserEvents_QLTrigger();
uint64_t UserEvents_QRTrigger();
uint64_t UserEvents_QLeftStick();

char ExamineMenu_ShouldHandleEvent(int64_t self,int64_t *apEvent)

{
  int64_t *value1;
  int64_t *destination2;
  char value3;

  value3 = (char)(WorkbenchMenuBase_ShouldHandleEvent());
  if (((*(char *)(self + 0x2e1) == '\0') && (*(char *)(self + 0x2e2) == '\0')) &&
     (value3 == '\0')) {
    if (*(char *)(self + 0x5dd) != '\0') {
      value1 = (int64_t *)UserEvents_QLTrigger();
      destination2 = (int64_t *)(*reinterpret_cast<const StoredCallback1*>((*apEvent + 0x10)))((uint64_t)(apEvent));
      if (*destination2 != *value1) {
        value1 = (int64_t *)UserEvents_QRTrigger();
        destination2 = (int64_t *)(*reinterpret_cast<const StoredCallback2*>((*apEvent + 0x10)))((uint64_t)(apEvent));
        if (*destination2 != *value1) {
          value1 = (int64_t *)UserEvents_QLeftStick();
          destination2 = (int64_t *)(*reinterpret_cast<const StoredCallback3*>((*apEvent + 0x10)))((uint64_t)(apEvent));
          if (*destination2 != *value1) {
            return '\0';
          }
        }
      }
      return '\x01';
    }
    if (ExamineConfirmMenu_pConfirmCallback != 0) {
      value1 = (int64_t *)UserEvents_QLeftStick();
      destination2 = (int64_t *)(*reinterpret_cast<const StoredCallback4*>((*apEvent + 0x10)))((uint64_t)(apEvent));
      value3 = *destination2 == *value1;
    }
  }
  return value3;
}
}   // namespace ns_ExamineMenu_ShouldHandleEvent

// @f4 0x140b1b240  game/interface/menus/ExamineMenu.cpp:2347
struct LazyOwner;

struct LazyOwnerVtable {
    void* slot00;
    void* slot08;
    void* slot10;
    void* slot18;
    void* slot20;
    void* slot28;
    void* slot30;
    void* slot38;
    void* slot40;
    void* slot48;
    void* slot50;
    void* slot58;
    void* slot60;
    void* slot68;
    void* slot70;
    void* slot78;
    void* slot80;
    void* slot88;
    void* slot90;
    void* slot98;
    void* slotA0;
    void* slotA8;
    void* slotB0;
    void* slotB8;
    void* slotC0;
    void* slotC8;
    void* slotD0;
    void* slotD8;
    void* slotE0;
    void* slotE8;
    void* slotF0;
    void* slotF8;
    void* slot100;
    void* slot108;
    void* slot110;
    void* slot118;
    void* slot120;
    void* slot128;
    void* slot130;
    void* slot138;
    void* slot140;
    void* slot148;
    void (*unk150)(LazyOwner* self);
};

struct LazyOwner {
    LazyOwnerVtable* vtable;
    char pad08[0x540 - 0x08];
    void* unk540;
    void* unk548;
};

void* ExamineMenu_GetCurrentObj(LazyOwner* owner)
{
    LazyOwner* self = owner;
    if (self->unk548 == 0) {
        self->vtable->unk150(self);
    }
    void* value = self->unk548;
    if (value == 0 || &self->unk548 == 0) {
        return 0;
    }
    return value;
}

// @f4 0x140b1bd00  game/interface/menus/ExamineMenu.cpp:4638
namespace ns_ExamineMenu_SortModChoiceArray {
struct SortArray_ExamineMenu_SortModChoiceArray {
	void* data;
	uint32_t capacity;
	uint32_t unk0c;
	uint32_t size;
};

struct ExamineMenu {
	uint8_t unk00[0x2d0];
	SortArray_ExamineMenu_SortModChoiceArray items;

	void ExamineMenu_SortModChoiceArray();
};

struct Tag_ExamineMenu_SortModChoiceArray { uint8_t v; };

uint32_t ArrayPartitionRecursive_lambda_72e8bcd3(SortArray_ExamineMenu_SortModChoiceArray* arr, Tag_ExamineMenu_SortModChoiceArray* scratch, uint32_t lo, uint32_t hi);
void ArrayQuickSortRecursive_lambda_72e8bcd3(SortArray_ExamineMenu_SortModChoiceArray* arr, Tag_ExamineMenu_SortModChoiceArray* scratch, uint32_t lo, uint32_t hi);

void ExamineMenu::ExamineMenu_SortModChoiceArray()
{
	if (items.size > 1) {
		SortArray_ExamineMenu_SortModChoiceArray* arr = &items;
		Tag_ExamineMenu_SortModChoiceArray scratch = Tag_ExamineMenu_SortModChoiceArray();
		uint32_t last = arr->size;
		if (last > 1) {
			if (last - 1 != 0) {
				uint32_t mid = ArrayPartitionRecursive_lambda_72e8bcd3(arr, &scratch, 0, last - 1);
				if (mid != 0)
					ArrayQuickSortRecursive_lambda_72e8bcd3(arr, &scratch, 0, mid - 1);
				if (mid < arr->size - 1)
					ArrayQuickSortRecursive_lambda_72e8bcd3(arr, &scratch, mid + 1, last - 1);
			}
		}
	}
}
}   // namespace ns_ExamineMenu_SortModChoiceArray

// @f4 0x140b1c060  game/interface/menus/ExamineMenu.cpp:2148
namespace ns_ExamineMenu_SwitchMod {
namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        bool RemoveElements(void* pdata, uint32_t idx, int32_t count);
    };

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    uint32_t pad0C;
    void* mValue;
    uint64_t DataAux;

    void ClearElements() {
        if ((Type & 0x8F) == 9) {
            pObjectInterface->RemoveElements(mValue, 0, -1);
        }
    }
};

} // namespace GFx
} // namespace Scaleform

struct ModChoiceEntry {
    void* mod;
    uint32_t flags;
    uint32_t pad0C;
};

struct ModChoiceArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    struct Range {
        ModChoiceEntry* first;
        ModChoiceEntry* second;
    };

    Range GetRange() {
        Range r;
        r.second = 0;
        r.first = 0;
        if (size) {
            r.first = static_cast<ModChoiceEntry*>(data);
            r.second = r.first + size;
        }
        return r;
    }
};

struct ModSlotEntry {
    uint64_t unk00;
    void* unk08;
    ModChoiceArray* pChoices;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

class ExamineMenu;

struct SwitchModLambda {
    Scaleform::GFx::Value* aEntryList;
    ExamineMenu* self;
};

int32_t ExamineMenu_lambda_da73b2bc_operator_call(SwitchModLambda* lambda, void* mod, uint32_t flags);

class ExamineMenu {
public:
    virtual void v0();
    virtual void Call();
    virtual void MapCodeObjectFunctions();
    virtual void ProcessMessage();
    virtual void AdvanceMovie();
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual void PassesRenderConditionText();
    virtual void SetIsTopButtonBar();
    virtual void OnMenuStackChanged();
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual void CanAdvanceMovie();
    virtual void CanHandleWhenDisabled();
    virtual void OnButtonEventRelease();
    virtual void CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer();
    virtual void SetViewportRect();
    virtual void AppendShaderFXInfos();
    virtual void OnHideMenu();
    virtual void UpdateMenu();
    virtual void BuildCanceled();
    virtual void BuildConfirmed();
    virtual void GetWorkbenchHasInventory();
    virtual void QCurrentModChoiceData();
    virtual void ShowBuildFailureMessage();
    virtual void TryCreate();
    virtual void GetInventoryEntryEquipState();
    virtual void ShowCurrent3D();
    virtual void GetCurrentObj();
    virtual void FindWeaponMods();
    virtual void BuildPossibleModList();
protected:
    virtual void SwitchMod(int aiIndex, Scaleform::GFx::Value& aEntryList);
public:
    virtual void NextItemPart();
    virtual void PreviousItemPart();
    virtual void UpdateModList(bool abFlag);

    uint64_t pad08[0x59]; // +0x08..+0x2CF
    BSTArrayHeapAllocator modSlotAlloc; // +0x2D0
    BSTArrayBase modSlotBase;           // +0x2E0
    uint32_t pad2E4;                    // +0x2E4
    uint32_t uiCurrentModIndex;         // +0x2E8
    uint32_t uiPreviousModIndex;        // +0x2EC
};

// src: PC_PDB_2019 0x140b1c060
void ExamineMenu::SwitchMod(int aiIndex, Scaleform::GFx::Value& aEntryList) {
    aEntryList.ClearElements();
    uiPreviousModIndex = uiCurrentModIndex;
    if (aiIndex >= 0 || aiIndex < static_cast<int>(modSlotBase.size)) {
        uiCurrentModIndex = aiIndex;
    }
    UpdateModList(true);

    SwitchModLambda lambda;
    lambda.aEntryList = &aEntryList;
    lambda.self = this;

    if (uiCurrentModIndex < modSlotBase.size) {
        if (static_cast<ModSlotEntry*>(modSlotAlloc.data)[uiCurrentModIndex].unk08 &&
            static_cast<ModSlotEntry*>(modSlotAlloc.data)[uiCurrentModIndex].pChoices) {
            ModChoiceArray* pChoices = static_cast<ModSlotEntry*>(modSlotAlloc.data)[uiCurrentModIndex].pChoices;
            ModChoiceArray::Range r = pChoices->GetRange();
            for (ModChoiceEntry* it = r.first; it != r.second; ++it) {
                if (ExamineMenu_lambda_da73b2bc_operator_call(&lambda, it->mod, it->flags) == 0) {
                    break;
                }
            }
        }
    }
}
}   // namespace ns_ExamineMenu_SwitchMod

// @f4 0x140b1c7c0  game/interface/menus/ExamineMenu.cpp:3836
namespace ns_ExamineMenu_GetInitialObjectInstanceExtra {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock* lock;
};

struct Key
{
    uint64_t unused;            // 0x00
    uint32_t flags;             // 0x08
    uint32_t pad0c;
    char* heapName;             // 0x10

    const uint16_t* Name() const
    {
        return (flags & 0x80000000) ? (const uint16_t*)&heapName : (const uint16_t*)heapName;
    }
};

struct Node
{
    char pad00[8];
    char entries[0x18];                 // 0x08
    BSReadWriteLock lock;     // 0x20
};

struct Entry
{
    Key key;
    uint64_t pad18;
};

void* BGSInventoryInterface_RequestInventoryItem(void* owner, const Key* key) throw();
void* BaseExtraList_GetExtraData(void* entries, uint8_t kind) throw();
void* GetIndexedStackNodeValue(const void* stack, unsigned int index);

extern void* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern Key InventoryUserUIInterface_INVALID_ENTRY;

class CookingMenu
{
public:
    void* ExamineMenu_GetInitialObjectInstanceExtra();

    char pad00[0x3d0];
    Entry* entries;           // 0x3d0
    char pad3d8[8];
    uint32_t entryCount;                // 0x3e0
    char pad3e4[4];
    bool filterDisabled;                // 0x3e8
};

int ExamineMenu_GetSelectedIndex(CookingMenu* menu) throw();

void* CookingMenu::ExamineMenu_GetInitialObjectInstanceExtra()
{
    int index = ExamineMenu_GetSelectedIndex(this);
    const Key* key;
    if (!filterDisabled && index >= 0 && (uint32_t)index < entryCount)
        key = &entries[(uint32_t)index].key;
    else
        key = &InventoryUserUIInterface_INVALID_ENTRY;

    void* owner = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, key);
    if (owner)
    {
        Node* node = (Node*)GetIndexedStackNodeValue(owner, *key->Name());
        if (node)
        {
            void* found;
            {
                BSAutoWriteLock guard(&node->lock);
                found = BaseExtraList_GetExtraData(node->entries, 0x35);
            }
            return found;
        }
    }
    return 0;
}
}   // namespace ns_ExamineMenu_GetInitialObjectInstanceExtra

// @f4 0x140b1c880  game/interface/menus/ExamineMenu.cpp:3849
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* ExamineMenu_GetModdedInventoryItem(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x548));
    if (value1 == 0) {
        char* value2 = *reinterpret_cast<char**>(self);
        (*reinterpret_cast<void (***)(char*)>(self))[42](self);
    }
    char* value4 = *reinterpret_cast<char**>((self + 0x548));
    char* value5 = value4 != 0 ? (self + 0x548) : 0;
    return value5;
}

// @f4 0x140b1c950  game/interface/menus/ExamineMenu.cpp:4618
namespace ns_ExamineMenu_GetItemExtraDataList {
struct Entry {
    uint8_t pad0[0x8];
    uint32_t flags;
    uint32_t pad1;
    uint8_t* name;
    uint64_t extra;
};

struct ExamineMenu {
    uint8_t pad0[0x3d0];
    Entry* InvInterface_StackedEntriesA_pBuffer;
    uint8_t pad3d8[0x8];
    uint32_t InvInterface_StackedEntriesA_iSize;
    uint32_t pad3;
    uint8_t InvInterface_bEntriesInvalid;
};

struct Item {
    uint8_t pad0[0x18];
    void* value;
};

extern Entry InventoryUserUIInterface_INVALID_ENTRY;
extern void* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
int ExamineMenu_GetSelectedIndex(void* obj);
void* BGSInventoryInterface_RequestInventoryItem(void* a, void* b);
Item* BGSInventoryItem_GetStackAt(void* a, uint32_t b);

void* ExamineMenu_GetItemExtraDataList(ExamineMenu* obj)
{
    int index = ExamineMenu_GetSelectedIndex(obj);
    Entry* entry;
    if (obj->InvInterface_bEntriesInvalid == 0 && index >= 0 && (uint32_t)index < obj->InvInterface_StackedEntriesA_iSize) {
        entry = obj->InvInterface_StackedEntriesA_pBuffer + (uint32_t)index;
    } else {
        entry = &InventoryUserUIInterface_INVALID_ENTRY;
    }
    void* found = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, entry);
    if (found != nullptr) {
        uint16_t* str;
        if (entry->flags & 0x80000000) {
            str = (uint16_t*)((uint8_t*)entry + 0x10);
        } else {
            str = (uint16_t*)entry->name;
        }
        Item* item = BGSInventoryItem_GetStackAt(found, *str);
        if (item != nullptr) {
            return item->value;
        }
    }
    return nullptr;
}
}   // namespace ns_ExamineMenu_GetItemExtraDataList

// @f4 0x140b1cc80  game/interface/menus/ExamineMenu.cpp:4595
void VatsEffectControl_ClearTargets();

void ExamineMenu_ResetHighlight(void)
{
    VatsEffectControl_ClearTargets();
    return;
}

// @f4 0x140b1d0c0  game/interface/menus/ExamineMenu.cpp:2255
namespace ns_ExamineMenu_StartModifyMode {
class ExamineMenu;
extern "C" void ExamineMenu_SetInspectModeState(void* self, int flag);
extern "C" void UIUtils_PlayMenuSound_char(const char* name);

extern "C" void ExamineMenu_StartModifyMode(ExamineMenu* self)
{
    void** vtable = *reinterpret_cast<void***>(self);
    void* result = reinterpret_cast<void* (*)(void*)>(vtable[0x1E])(self);
    if (result != nullptr) {
        uint8_t value = *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(result) + 0x1A);
        if (value == 0x2B || value == 0x1D) {
            ExamineMenu_SetInspectModeState(self, 1);
        }
    }
    UIUtils_PlayMenuSound_char("UIMenuOKSDC");
}
}   // namespace ns_ExamineMenu_StartModifyMode

// @f4 0x140b1d110  game/interface/menus/ExamineMenu.cpp:2267
namespace ns_ExamineMenu_SetInspectModeState {
struct MovieObjectInterface;
struct MovieValue;
struct FixedString;

bool Scaleform_GFx_Value_ObjectInterface_GotoAndPlay_char(MovieObjectInterface* interface, void* object, const char* name, bool enabled);
uint32_t Scaleform_GFx_Value_ObjectInterface_GetArraySize(MovieObjectInterface* interface, void* object);
bool Scaleform_GFx_Value_ObjectInterface_GetElement(MovieObjectInterface* interface, void* object, uint32_t index, MovieValue* result);
bool Scaleform_GFx_Value_ObjectInterface_GetMember(MovieObjectInterface* interface, void* object, const char* name,
                   MovieValue* result, bool displayObject);
bool Scaleform_GFx_Value_ObjectInterface_Invoke(MovieObjectInterface* interface, void* object, MovieValue* result,
                   const char* name, const MovieValue* arguments, size_t count, bool displayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(MovieObjectInterface* interface, MovieValue* value, void* object);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(MovieObjectInterface* interface, void* object, const char* name,
                   const MovieValue* value, bool displayObject);

struct MovieValue {
    enum Type {
        Undefined = 0,
        Integer = 3,
        Array = 9,
        DisplayObject = 10,
        TypeMask = 0x8f
    };

    MovieObjectInterface* interface;
    uint32_t type;
    union {
        int32_t integer;
        bool boolean;
        void* object;
    } data;
    uintptr_t managedState;

    MovieValue() : interface(0), type(Undefined) {}
    explicit MovieValue(int32_t value) : interface(0), type(Integer) { data.integer = value; }

    bool IsDisplayObject() const { return (type & TypeMask) == DisplayObject; }
    bool IsArray() const { return (type & TypeMask) == Array; }
    bool IsManaged() const { return (static_cast<uint8_t>(type >> 6) & 1) != 0; }

    bool GetMember(const char* name, MovieValue& result) const
    {
        return Scaleform_GFx_Value_ObjectInterface_GetMember(interface, data.object, name, &result, IsDisplayObject());
    }

    void SetMember(const char* name, const MovieValue& value) const
    {
        Scaleform_GFx_Value_ObjectInterface_SetMember(interface, data.object, name, &value, IsDisplayObject());
    }

    void Invoke(const char* name) const
    {
        Scaleform_GFx_Value_ObjectInterface_Invoke(interface, data.object, 0, name, 0, 0, IsDisplayObject());
    }

    void SetMovieState(const char* name, bool enabled) const
    {
        Scaleform_GFx_Value_ObjectInterface_GotoAndPlay_char(interface, data.object, name, enabled);
    }

    uint32_t ArraySize() const
    {
        return Scaleform_GFx_Value_ObjectInterface_GetArraySize(interface, data.object);
    }

    void GetElement(uint32_t index, MovieValue& value) const
    {
        Scaleform_GFx_Value_ObjectInterface_GetElement(interface, data.object, index, &value);
    }

    void Release()
    {
        if (IsManaged())
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(interface, this, data.object);
    }

    void Clear()
    {
        if (IsManaged()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(interface, this, data.object);
            interface = 0;
        }
        type = Undefined;
    }
};

enum MenuMode {
    Inspect,
    ModSelect,
    ItemSelect,
    FilterSelect
};

struct ExamineMenu {
    const void* methods;

    template <class Field>
    Field& FieldAt(size_t offset)
    {
        return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(this) + offset);
    }

    void RefreshPreview()
    {
        typedef void (*Method)(ExamineMenu*);
        static_cast<const Method*>(methods)[0x150 / sizeof(Method)](this);
    }

    void SetSelectionMode(bool selecting)
    {
        typedef void (*Method)(ExamineMenu*, bool);
        static_cast<const Method*>(methods)[0x170 / sizeof(Method)](this, selecting);
    }

    void ExamineMenu_SetInspectModeState(MenuMode mode);
};

void ExamineMenu_UpdateRequiredPartsList(ExamineMenu* menu);
void ExamineMenu_UpdateItemSelectList(ExamineMenu* menu);
const FixedString* InterfaceStrings_QSoundMenuCancel();
const char* BSFixedString_QString(const FixedString* name);
void UIUtils_PlayMenuSound_char(const char* soundName);

static inline void PlayCancelSound()
{
    UIUtils_PlayMenuSound_char(BSFixedString_QString(InterfaceStrings_QSoundMenuCancel()));
}

void ExamineMenu::ExamineMenu_SetInspectModeState(MenuMode aeState)
{
    const size_t menuMovieOffset = 0x20;
    const size_t itemCountOffset = 0x2e0;
    const size_t modeOffset = 0x368;
    const size_t selectionMovieOffset = 0x468;
    const size_t itemListOffset = 0x5a0;
    const size_t filterListOffset = 0x5c0;
    const size_t transitionOffset = 0x5e8;
    const size_t inspectOffset = 0x5e9;

    if (aeState == Inspect) {
        FieldAt<bool>(inspectOffset) = true;
        FieldAt<MovieValue>(selectionMovieOffset).SetMovieState("InspectMode", true);
        FieldAt<bool>(transitionOffset) = true;
        SetSelectionMode(false);
    } else if (aeState == ModSelect) {
        if (FieldAt<uint32_t>(itemCountOffset) > 0) {
            const MenuMode previousMode = FieldAt<MenuMode>(modeOffset);
            FieldAt<bool>(inspectOffset) = false;
            if (previousMode != ItemSelect) {
                RefreshPreview();
                FieldAt<MovieValue>(menuMovieOffset).Invoke("StartModSelect");
            } else {
                ExamineMenu_UpdateRequiredPartsList(this);
                MovieValue unselected(-1);
                FieldAt<MovieValue>(itemListOffset).SetMember("selectedIndex", unselected);
                unselected.Release();
            }
            FieldAt<bool>(transitionOffset) = true;
        } else {
            aeState = FieldAt<MenuMode>(modeOffset);
            PlayCancelSound();
        }
        SetSelectionMode(true);
    } else if (aeState == ItemSelect) {
        MovieValue modLists;
        FieldAt<MovieValue>(selectionMovieOffset).GetMember("ModLists", modLists);
        if (modLists.IsDisplayObject())
            modLists.SetMovieState("StartItemSelect", false);

        FieldAt<MovieValue>(itemListOffset).Invoke("GrabFocus");
        MovieValue selectedIndex(0);
        FieldAt<MovieValue>(itemListOffset).SetMember("selectedIndex", selectedIndex);
        ExamineMenu_UpdateItemSelectList(this);

        MovieValue entryList;
        if (FieldAt<MovieValue>(itemListOffset).GetMember("entryList", entryList) && entryList.IsArray()) {
            for (uint32_t index = 0; index < entryList.ArraySize(); ++index) {
                MovieValue element;
                MovieValue val;
                MovieValue accounted;
                val.type = MovieValue::Integer;
                val.data.integer = 0;
                entryList.GetElement(index, element);
                if (element.GetMember("accountedFor", accounted))
                    element.SetMember("accountedFor", val);
                accounted.Clear();
                val.Clear();
                element.Release();
            }
        }
        entryList.Clear();
        selectedIndex.Clear();
        modLists.Release();
    } else if (aeState == FilterSelect) {
        MovieValue& filters = FieldAt<MovieValue>(filterListOffset);
        const bool isDisplay = filters.IsDisplayObject();
        MovieValue empty;
        if (isDisplay && FieldAt<MovieValue>(filterListOffset).GetMember("filterEmpty", empty) && !empty.data.boolean)
            filters.Invoke("GrabFocus");
        else
            PlayCancelSound();
        empty.Release();
    }

    FieldAt<MenuMode>(modeOffset) = aeState;
}
}   // namespace ns_ExamineMenu_SetInspectModeState

// @f4 0x140b1d840  game/interface/menus/ExamineMenu.cpp:2367
void Inventory3DManager_StoreModelPosition(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ExamineMenu_RevertToInventoryItem(char* self)
{
    Inventory3DManager_StoreModelPosition((self + 0x110));
    char* v2 = *reinterpret_cast<char**>(self);
    (*reinterpret_cast<void (***)(char*)>(self))[42](self);
    char* v4 = *reinterpret_cast<char**>(self);
    (*reinterpret_cast<void (***)(char*)>(self))[29](self);
    char* v6 = *reinterpret_cast<char**>(self);
    (*reinterpret_cast<void (***)(char*, uint32_t)>(self))[46](self, 0);
}

// @f4 0x140b1d890  game/interface/menus/ExamineMenu.cpp:4601
namespace ns_ExamineMenu_GetCurrentName {
char* BGSInventoryItem_GetDisplayFullName_uint(char*, uint32_t);
extern char str_empty[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* ExamineMenu_GetCurrentName(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x548));
    if (value1 == 0) {
        char* value2 = *reinterpret_cast<char**>(self);
        (*reinterpret_cast<void (***)(char*)>(self))[42](self);
        char* value4 = *reinterpret_cast<char**>((self + 0x548));
        if (value4 != 0) {
            if ((self + 0x548) != 0) {
                return BGSInventoryItem_GetDisplayFullName_uint((self + 0x548), 0);
            }
            return str_empty;
        }
        return str_empty;
    }
    if ((self + 0x548) != 0) {
        return BGSInventoryItem_GetDisplayFullName_uint((self + 0x548), 0);
    }
    return str_empty;
}
}   // namespace ns_ExamineMenu_GetCurrentName

// @f4 0x140b1d8e0  game/interface/menus/ExamineMenu.cpp:4609
namespace ns_ExamineMenu_RenameCurrent {
class TESBoundObject;

// An item in an inventory.  src: PC_PDB_2019 (class name)
class BGSInventoryItem {
public:
    // One stack of the item.  src: PC_PDB_2019 (class name)
    class Stack;

    // A test that picks a stack.  src: PC_PDB_2019 (class name and virtual order)
    class StackDataCompareFunctor {
    public:
        virtual bool CompareData(const Stack& arStack) = 0;
        // src: PC_PDB_2019 (bound name)
        virtual bool UseDefaultStackIfNoMatch() const;
    };
    // The test that picks the stack with an ID.  src: PC_PDB_2019 (class name); layout src: modding community
    // (CommonLibF4)
    class CheckStackIDFunctor : public StackDataCompareFunctor {
    public:
        explicit CheckStackIDFunctor(unsigned int auiStackID) : stackID(auiStackID) {}
        // src: PC_PDB_2019 (bound name)
        virtual bool CompareData(const Stack& arStack);
        unsigned int stackID;
    };
    // A change written to a stack.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
    class StackDataWriteFunctor {
    public:
        StackDataWriteFunctor() : shouldSplitStacks(true), transferEquippedToSplitStack(false) {}
        virtual void WriteDataImpl(TESBoundObject& arObject, Stack& arStack) = 0;
        bool shouldSplitStacks;
        bool transferEquippedToSplitStack;
    };
    // The change that sets a stack's name.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
    class WriteTextExtra : public StackDataWriteFunctor {
    public:
        explicit WriteTextExtra(const char* apText) : textExtra(apText) {}
        // src: PC_PDB_2019 (bound name)
        virtual void WriteDataImpl(TESBoundObject& arObject, Stack& arStack);
        const char* textExtra;
    };
};

// The items of a reference.  src: PC_PDB_2019 (class name)
class BGSInventoryList {
public:
    // src: PC_PDB_2019 (bound name)
    static bool StandardObjectCompareCallbackFn(TESBoundObject* apObject1, TESBoundObject* apObject2);
};

// A placed object.  src: PC_PDB_2019 (class name)
class TESObjectREFR {
public:
    // src: PC_PDB_2019 (bound name)
    void FindAndWriteStackDataForInventoryItem(TESBoundObject* apObject, BGSInventoryItem::StackDataCompareFunctor& arCompare,
        BGSInventoryItem::StackDataWriteFunctor& arWrite, bool (*apObjCompFn)(TESBoundObject*, TESBoundObject*),
        bool abAlwaysContinue);
};
// The player.  src: PC_PDB_2019 (class name)
class PlayerCharacter : public TESObjectREFR {
public:
    // The player.  src: modding community (CommonLibF4 PlayerCharacter::GetSingleton)
    static PlayerCharacter* GetSingleton() { return pPlayer_2; }

    // The player singleton.  src: reasoned
    static PlayerCharacter* pPlayer_2;
};

// An inventory entry as the menus show it (0x20 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned (the
// handle +0, the stack indexes as a small array +8)
class InventoryUserUIInterfaceEntry {
public:
    // The entry's first stack.  src: reasoned
    unsigned int GetFirstStack() const
    {
        const uint16_t* stacks = (stackCapacity & 0x80000000) ? localStacks : heapStacks;
        return stacks[0];
    }
    unsigned int handle;                     // +00
    uint32_t pad04;
    uint32_t stackCapacity;                  // +08  high bit: the indexes are stored here
    uint32_t stackCount;                     // +0C
    union {
        uint16_t* heapStacks;
        uint16_t localStacks[4];
    };                                       // +10
    uint8_t pad18[8];
};
// The entry used for an index out of range.  src: reasoned
extern InventoryUserUIInterfaceEntry InventoryUserUIInterface_INVALID_ENTRY;

// The entries of one inventory as a menu lists them.  src: PC_PDB_2019 (class name); layout src: reasoned (the
// entries at +60, a flag at +78)
class InventoryUserUIInterface {
public:
    // The entry at an index, or the empty one.  src: reasoned
    const InventoryUserUIInterfaceEntry& GetEntry(int index) const
    {
        return !updating && index >= 0 && unsigned int(index) < entryCount ? entries[unsigned int(index)]
                                                                            : InventoryUserUIInterface_INVALID_ENTRY;
    }

    uint8_t pad00[0x60];
    InventoryUserUIInterfaceEntry* entries;   // +60
    uint32_t entryCapacity;
    uint32_t pad6C;
    uint32_t entryCount;                      // +70
    uint32_t pad74;
    bool updating;                            // +78
    uint8_t pad79[7];
};

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    // src: PC_PDB_2019 (vtable entry name)
    virtual TESBoundObject* GetCurrentObj();
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name and field names)
class ExamineMenu : public IMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    int GetSelectedIndex() const;
    virtual void RenameCurrent(const char* apNewName);

public:
    uint8_t pad08[0x368];
    InventoryUserUIInterface InvInterface;            // +370
};

// Gives the selected stack of the player's item a new name.  src: PC_PDB_2019 0x140b1d8e0
void ExamineMenu::RenameCurrent(const char* apNewName)
{
    BGSInventoryItem::CheckStackIDFunctor comparefunc(InvInterface.GetEntry(GetSelectedIndex()).GetFirstStack());
    BGSInventoryItem::WriteTextExtra writefunc(apNewName);
    PlayerCharacter::GetSingleton()->FindAndWriteStackDataForInventoryItem(GetCurrentObj(), comparefunc, writefunc,
        BGSInventoryList::StandardObjectCompareCallbackFn, false);
}
}   // namespace ns_ExamineMenu_RenameCurrent

// @f4 0x140b1d9b0  game/interface/menus/ExamineMenu.cpp:3823
namespace ns_ExamineMenu_GetInitialInstanceData {
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    volatile long refCount;
};

template<class T> struct BSTSmartPointer {
    __forceinline BSTSmartPointer& operator=(T* rhs) {
        T* old = object;
        if (rhs != old) {
            if (rhs) {
                _InterlockedIncrement(&rhs->refCount);
            }
            object = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }

    T* object;
};

struct KeyEntry {
    __forceinline uint16_t* GetData() { return (capacityAndFlags & 0x80000000) ? reinterpret_cast<uint16_t*>(local) : heap; }

    uint64_t size;
    uint32_t capacityAndFlags;
    uint32_t unk0c;
    union {
        uint16_t* heap;
        uint8_t local[0x10];
    };
};

extern KeyEntry InventoryUserUIInterface_INVALID_ENTRY;
extern void* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
void* BGSInventoryInterface_RequestInventoryItem(void* manager, KeyEntry* entry);
void* BGSInventoryItem_GetExtraDataAt(void* table, uint16_t key);
TBO_InstanceData* ExtraDataList_GetInstanceData(void* record);

struct ExamineMenu {
    void ExamineMenu_GetInitialInstanceData(BSTSmartPointer<TBO_InstanceData>* result);
    int32_t ExamineMenu_GetSelectedIndex();

    uint8_t unk00[0x3d0];
    KeyEntry* InvInterface_StackedEntriesA_pBuffer;
    uint64_t unk3d8;
    uint32_t InvInterface_StackedEntriesA_iSize;
    uint32_t unk3e4;
    bool InvInterface_bEntriesInvalid;
};

// Looks up the record for the current entry.
void ExamineMenu::ExamineMenu_GetInitialInstanceData(BSTSmartPointer<TBO_InstanceData>* aspInitialExtra) {
    int32_t index = ExamineMenu_GetSelectedIndex();
    KeyEntry* entry = !InvInterface_bEntriesInvalid && index >= 0 && static_cast<uint32_t>(index) < InvInterface_StackedEntriesA_iSize ? &InvInterface_StackedEntriesA_pBuffer[static_cast<uint32_t>(index)] : &InventoryUserUIInterface_INVALID_ENTRY;
    TBO_InstanceData* found;
    void* table = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, entry);
    void* record;
    if (table && (record = BGSInventoryItem_GetExtraDataAt(table, *entry->GetData())) != 0) {
        found = ExtraDataList_GetInstanceData(record);
    } else {
        found = 0;
    }
    *aspInitialExtra = found;
}
}   // namespace ns_ExamineMenu_GetInitialInstanceData

// @f4 0x140b1da80  game/interface/menus/ExamineMenu.cpp:3809
namespace ns_ExamineMenu_GetCurrentInstanceData {
extern "C" void BGSObjectInstanceExtra_CreateBaseInstanceData(void* self, void* a, void* b);

class TESBoundObject;
struct ExamineMenu {
    uint8_t unk00[0x548];
    void* ModdedInventoryItem_pObject;
};

extern "C" void ExamineMenu_GetCurrentInstanceData(ExamineMenu* self, void* aspCurrentExtra)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    void* rsi = reinterpret_cast<void*(*)(ExamineMenu*)>(vtbl[0x130 / 8])(self);
    void** rdi = &self->ModdedInventoryItem_pObject;
    if (*rdi == nullptr) {
        void** vtbl2 = *reinterpret_cast<void***>(self);
        reinterpret_cast<void(*)(ExamineMenu*)>(vtbl2[0x150 / 8])(self);
    }
    void* rdx = nullptr;
    if (*rdi != nullptr) {
        rdx = rdi;
    }
    if (rsi != nullptr && rdx != nullptr) {
        void* rdx2 = *reinterpret_cast<void**>(rdx);
        BGSObjectInstanceExtra_CreateBaseInstanceData(rsi, rdx2, aspCurrentExtra);
    }
}
}   // namespace ns_ExamineMenu_GetCurrentInstanceData

// @f4 0x140b1eba0  game/interface/menus/ExamineMenu.cpp:3865
namespace ns_ExamineMenu_CheckRequirements {
// Requires the event's object; calls this object's virtual 0x218 hook, checks the object's +0x58 member against the
// global key (when set), clears the global pair and forwards to BGSConstructibleObject_ListHasRequiredItems with this object's +0x250 member.

struct TESCondition
{
	bool TESCondition_IsTrue_TESObjectREFR(uint64_t a_first, uint64_t a_second);

	uint64_t pHead;  // 00
};

struct BGSConstructibleObject
{
	uint64_t unk00;  // 00
	uint64_t SourceFiles;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t pPickupSound;  // 28
	uint64_t pPutdownSound;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t pRequiredItemA;  // 50
	TESCondition Conditions;  // 58
};

struct Target10
{
	bool BGSConstructibleObject_ListHasRequiredItems(void* a_member, uint64_t a_arg3, uint64_t a_arg4);
};

struct ModChoiceData
{
	uint64_t unk00;    // 00
	BGSConstructibleObject* pMod;  // 08
	Target10* target;  // 10
};

extern uint64_t pPlayer_2;
extern uint64_t nsUIUtils_pModdedObject;
extern uint64_t nsUIUtils_pModdedInstanceData;

class ExamineMenu
{
public:
	virtual void Unk00();
	virtual void Call();
	virtual void MapCodeObjectFunctions();
	virtual void ProcessMessage();
	virtual void AdvanceMovie();
	virtual void PreDisplay();
	virtual void PostDisplay();
	virtual void PassesRenderConditionText();
	virtual void SetIsTopButtonBar();
	virtual void OnMenuStackChanged();
	virtual void OnMenuDisplayStateChanged();
	virtual void OnAddedToMenuStack();
	virtual void OnRemovedFromMenuStack();
	virtual void CanAdvanceMovie();
	virtual void CanHandleWhenDisabled();
	virtual void OnButtonEventRelease();
	virtual void CacheShaderFXQuadsForRenderer_Impl();
	virtual void TransferCachedShaderFXQuadsForRenderer();
	virtual void SetViewportRect();
	virtual void AppendShaderFXInfos();
	virtual void OnHideMenu();
	virtual void UpdateMenu();
	virtual void BuildCanceled();
	virtual void BuildConfirmed();
	virtual void GetWorkbenchHasInventory();
	virtual void QCurrentModChoiceData();
	virtual void ShowBuildFailureMessage();
	virtual void TryCreate();
	virtual void GetInventoryEntryEquipState();
	virtual void ShowCurrent3D();
	virtual void GetCurrentObj();
	virtual void FindWeaponMods();
	virtual void BuildPossibleModList();
	virtual void SwitchMod();
	virtual void NextItemPart();
	virtual void PreviousItemPart();
	virtual void AttachModToPreview();
	virtual void GetInitialObjectInstanceExtra();
	virtual void GetObjectInstanceExtra();
	virtual void GetItemExtraDataList();
	virtual void HighlightWeaponPart();
	virtual void ResetHighlight();
	virtual void CreateModdedInventoryItem();
	virtual void RevertToInventoryItem();
	virtual void GetCurrentName();
	virtual void RenameCurrent();
	virtual void UpdateItemCard();
	virtual void UpdateItemList();
	virtual void GetBuildConfirmButtonLabel();
	virtual void GetBuildConfirmQuestion();
	virtual void GetCanRepairSelectedItem();
	virtual void GetCurrent3D();
	virtual void GetCurrent3DLoaded();
	virtual void GetIsValidInventoryItem();
	virtual void GetMenuName();
	virtual void OnSwitchBaseItem();
	virtual void PopulateInventoryItemObj();
	virtual void RegisterMenuComponents();
	virtual void RepairSelectedItem();
	virtual void SetFilter();
	virtual void SetMouseRotation();
	virtual void ToggleItemEquipped();
	virtual void UpdateModSlotList();
	virtual void UpdateModChoiceList();
	virtual void GetRankSuffix();
	virtual void QIgnoreRank();
	virtual void ShouldInitToFirstMod();
	virtual void SetDataForConditionCheck();  // slot 0x43

	bool ExamineMenu_CheckRequirements(ModChoiceData* a_event);
};

bool ExamineMenu::ExamineMenu_CheckRequirements(ModChoiceData* arModChoiceData)
{
	if (arModChoiceData->pMod) {
		SetDataForConditionCheck();
		TESCondition* member = &arModChoiceData->pMod->Conditions;
		if (!member->pHead || member->TESCondition_IsTrue_TESObjectREFR(pPlayer_2, pPlayer_2)) {
			nsUIUtils_pModdedObject = 0;
			nsUIUtils_pModdedInstanceData = 0;
			return arModChoiceData->target->BGSConstructibleObject_ListHasRequiredItems(reinterpret_cast<char*>(this) + 0x250, 0, 0);
		}
	}
	return false;
}
}   // namespace ns_ExamineMenu_CheckRequirements

// @f4 0x140b1f5b0  game/interface/menus/ExamineMenu.cpp:3926
extern void* pBuildConfirmButtonLabelC;

void* ExamineMenu_GetBuildConfirmButtonLabel()
{
    return pBuildConfirmButtonLabelC;
}

// @f4 0x140b1f5c0  game/interface/menus/ExamineMenu.cpp:3934
namespace ns_ExamineMenu_GetBuildConfirmQuestion {
char* TESFullName_GetFullName_TESForm(char*);
void BSsprintf_char_uint64(char*, uint32_t, const char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ExamineMenu_GetBuildConfirmQuestion(char* self, char* apBufferA, uint32_t aBufferLength)
{
    char* value1 = *reinterpret_cast<char**>(self);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(self))[25](self);
    char* value3 = *reinterpret_cast<char**>((result2 + 0x8));
    if (value3 != 0) {
        char* value4 = *reinterpret_cast<char**>(self);
        char* result5 = (*reinterpret_cast<char* (***)(char*)>(self))[25](self);
        char* value6 = *reinterpret_cast<char**>((result5 + 0x8));
        char* value7 = *reinterpret_cast<char**>((value6 + 0x60));
        char* result8 = TESFullName_GetFullName_TESForm(value7);
        BSsprintf_char_uint64(apBufferA, aBufferLength, "$$Make %s?", result8);
    }
}
}   // namespace ns_ExamineMenu_GetBuildConfirmQuestion

// @f4 0x140b1f630  game/interface/menus/ExamineMenu.cpp:3944
namespace ns_ExamineMenu_GetCanRepairSelectedItem {
class CookingMenu;

bool ExamineMenu_GetCanRepairSelectedItem(const CookingMenu*)
{
    return false;
}
}   // namespace ns_ExamineMenu_GetCanRepairSelectedItem

// @f4 0x140b1f870  game/interface/menus/ExamineMenu.cpp:3998
namespace ns_ExamineMenu_GetIsValidInventoryItem {
class BGSKeyword;
class TBO_InstanceData;
class TESForm {
public:
    enum { kArmor = 0x1d };

    uint8_t GetFormType() const {
        return *reinterpret_cast<const uint8_t*>(reinterpret_cast<const char*>(this) + 0x1a);
    }
};
class TESBoundObject : public TESForm {};

class IKeywordFormBase {
public:
    typedef bool (*HasKeywordFn)(const IKeywordFormBase*, const BGSKeyword*, const TBO_InstanceData*);
    const HasKeywordFn* GetKeywordVTable() const {
        return *reinterpret_cast<const HasKeywordFn* const*>(this);
    }
};
class TESObjectARMO : public TESBoundObject {
public:
    const IKeywordFormBase& GetKeywordForm() const {
        return *reinterpret_cast<const IKeywordFormBase*>(reinterpret_cast<const char*>(this) + 0x210);
    }
};

class BGSInventoryItem {
public:
    TESBoundObject* object;
    TBO_InstanceData* GetInstanceData(unsigned int stackID) const;
};
namespace InventoryUserUIUtils {
bool IsValidItem(const BGSInventoryItem&, unsigned int);
}

// The special form exempted from the standard inventory test.
extern "C" TESBoundObject* PipboyClean_pForm;
// Returns the configured power-armor keyword if the default form is a keyword.
extern "C" BGSKeyword* PowerArmor_GetArmorKeyword();

class ExamineMenu {
    bool IsInspectMode() const {
        return *reinterpret_cast<const bool*>(reinterpret_cast<const char*>(this) + 0x5ed);
    }

protected:
    virtual bool GetIsValidInventoryItem(const BGSInventoryItem&, unsigned int) const;
};

// src: PC_PDB_2019 0x140b1f870
bool ExamineMenu::GetIsValidInventoryItem(const BGSInventoryItem& arItem, unsigned int auiStackID) const
{
    bool valid = InventoryUserUIUtils::IsValidItem(arItem, auiStackID);
    if (!valid && PipboyClean_pForm == arItem.object)
        valid = true;
    if (valid && !IsInspectMode()) {
        const TESBoundObject* object = arItem.object;
        if (object && object->GetFormType() == TESForm::kArmor) {
            const IKeywordFormBase& keywordForm = static_cast<const TESObjectARMO*>(object)->GetKeywordForm();
            const IKeywordFormBase::HasKeywordFn* vtable = keywordForm.GetKeywordVTable();
            const TBO_InstanceData* instance = arItem.GetInstanceData(auiStackID);
            if (vtable[1](&keywordForm, PowerArmor_GetArmorKeyword(), instance))
                return false;
        }
        return true;
    }
    return valid;
}
}   // namespace ns_ExamineMenu_GetIsValidInventoryItem

// @f4 0x140b1f920  game/interface/menus/ExamineMenu.cpp:4020
struct Arg;
struct Result;
Result* InterfaceStrings_QExamineMenu(Arg* arg);
void BSFixedString_QString(Result* result);

// Passes what the first helper finds for the argument to the second.
void ExamineMenu_GetMenuName(Arg* arg)
{
    BSFixedString_QString(InterfaceStrings_QExamineMenu(arg));
}

// @f4 0x140b1f940  game/interface/menus/ExamineMenu.cpp:4504
namespace ns_ExamineMenu_OnHideMenu {
struct ExamineMenu {
    char base[0x20];
    void* MenuObj_pObjectInterface;
    uint32_t MenuObj_Type;
    void* MenuObj_mValue;
    char reserved[0x5b5];
    bool InspectMode;
    char categoryData[2];
    bool ShowFeaturedItemMessage;
};

extern void WorkbenchMenuBase_OnHideMenu(ExamineMenu*);
extern void Scaleform_GFx_Value_ObjectInterface_Invoke(void*, void*, void*, const char*, void*, size_t, bool);

void ExamineMenu_OnHideMenu(ExamineMenu* menu)
{
    WorkbenchMenuBase_OnHideMenu(menu);
    if (menu->InspectMode && menu->ShowFeaturedItemMessage) {
        Scaleform_GFx_Value_ObjectInterface_Invoke(menu->MenuObj_pObjectInterface, menu->MenuObj_mValue, NULL, "UnloadVaultboySWF", NULL, 0,
                      (menu->MenuObj_Type & 0x8f) == 0xa);
    }
}
}   // namespace ns_ExamineMenu_OnHideMenu

// @f4 0x140b1f9a0  game/interface/menus/ExamineMenu.cpp:4029
namespace ns_ExamineMenu_OnSwitchBaseItem {
class CookingMenu;

// src: RTTI (slot 55 of CookingMenu's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ExamineMenu_OnSwitchBaseItem(CookingMenu* object)
{
}
}   // namespace ns_ExamineMenu_OnSwitchBaseItem

// @f4 0x140b1f9b0  game/interface/menus/ExamineMenu.cpp:4117
void InventoryUserUIUtils_PopulateMenuObj(uint32_t*, void*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ExamineMenu_PopulateInventoryItemObj(void* self, char* ahOwner, void* arEntry, void* arItemObj)
{
    uint32_t l38;
    uint32_t v1 = *reinterpret_cast<uint32_t*>(ahOwner);
    l38 = v1;
    InventoryUserUIUtils_PopulateMenuObj(&l38, arEntry, arItemObj);
}

// @f4 0x140b1fef0  game/interface/menus/ExamineMenu.cpp:1402
namespace ns_ExamineMenu_RepairSelectedItem {
class CookingMenu;

// src: RTTI (slot 58 of CookingMenu's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ExamineMenu_RepairSelectedItem(CookingMenu* object)
{
}
}   // namespace ns_ExamineMenu_RepairSelectedItem

// @f4 0x140b200e0  game/interface/menus/ExamineMenu.cpp:4630
// The part at 0x110 with its two modes.
struct ExamineMenu_SetMouseRotation_Part
{
    void Inventory3DManager_StartMouseRotation();
    void Inventory3DManager_StopMouseRotation();
    uint8_t data[8];
};

// Reasoned: switches the part at 0x110 on or off.
struct ExamineMenu_SetMouseRotation_Owner
{
    void ExamineMenu_SetMouseRotation(bool on);

    uint8_t            unk000[0x110];
    ExamineMenu_SetMouseRotation_Part part; // 0x110
};

void ExamineMenu_SetMouseRotation_Owner::ExamineMenu_SetMouseRotation(bool on)
{
    if (on)
        part.Inventory3DManager_StartMouseRotation();
    else
        part.Inventory3DManager_StopMouseRotation();
}

// @f4 0x140b20100  game/interface/menus/ExamineMenu.cpp:4155
namespace ns_ExamineMenu_ToggleItemEquipped {
class CookingMenu;

// src: RTTI (slot 61 of CookingMenu's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ExamineMenu_ToggleItemEquipped(CookingMenu* object)
{
}
}   // namespace ns_ExamineMenu_ToggleItemEquipped

// @f4 0x140b20a60  game/interface/menus/ExamineMenu.cpp:4726
extern void BGSMod_Attachment_Mod_GetRankSuffix(unsigned int value);
void ExamineMenu_GetRankSuffix(const void* context, unsigned int value)
{
    BGSMod_Attachment_Mod_GetRankSuffix(value);
}

// @f4 0x140b20a70  game/interface/menus/ExamineMenu.cpp:4716
namespace ns_ExamineMenu_SetDataForConditionCheck {
struct Key
{
    uint64_t unused;            // 0x00
    uint32_t flags;             // 0x08
    uint32_t pad0c;
    char* heapName;             // 0x10

    const uint16_t* Name() const
    {
        return (flags & 0x80000000) ? (const uint16_t*)&heapName : (const uint16_t*)heapName;
    }
};

struct Entry
{
    Key key;
    uint64_t pad18;
};

void* BGSInventoryInterface_RequestInventoryItem(void* owner, const Key* key) throw();
void* ExtraDataList_GetInstanceData(void* node) throw();
void* GetIndexedStackNodeValue(const void* stack, unsigned int index);

extern void* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern Key InventoryUserUIInterface_INVALID_ENTRY;
extern void* nsUIUtils_pModdedObject;
extern void* nsUIUtils_pModdedInstanceData;

class CookingMenu
{
public:
    void ExamineMenu_SetDataForConditionCheck();

    char pad00[0x3d0];
    Entry* entries;           // 0x3d0
    char pad3d8[8];
    uint32_t entryCount;                // 0x3e0
    char pad3e4[4];
    bool filterDisabled;                // 0x3e8
};

int ExamineMenu_GetSelectedIndex(CookingMenu* menu) throw();

void CookingMenu::ExamineMenu_SetDataForConditionCheck()
{
    int index = ExamineMenu_GetSelectedIndex(this);
    const Key* key;
    if (!filterDisabled && index >= 0 && (uint32_t)index < entryCount)
        key = &entries[(uint32_t)index].key;
    else
        key = &InventoryUserUIInterface_INVALID_ENTRY;

    void* owner = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, key);
    void* node = owner;
    void* first;
    if (owner)
    {
        node = GetIndexedStackNodeValue(owner, *key->Name());
        first = *(void**)owner;
    }
    else
        first = 0;
    nsUIUtils_pModdedObject = first;
    if (node)
        nsUIUtils_pModdedInstanceData = ExtraDataList_GetInstanceData(node);
    else
        nsUIUtils_pModdedInstanceData = 0;
}
}   // namespace ns_ExamineMenu_SetDataForConditionCheck

// @f4 0x140b20b40  game/interface/menus/ExamineMenu.cpp:4707
namespace ns_ExamineMenu_AddLooseModToModChoiceArray {
struct List
{
    void BSTArray_Add_WorkbenchMenuBase_ModChoiceData(uint32_t unk, void* item, uint32_t flag);
};

// src: RTTI
class CookingMenu
{
public:
    bool ExamineMenu_AddLooseModToModChoiceArray(void* item, unsigned char flag);

    uint8_t        unk000[0x2D0];
    List list; // 0x2D0
};

// Passes the item on to the menu's list; always reports success.
bool CookingMenu::ExamineMenu_AddLooseModToModChoiceArray(void* pmod, unsigned char crank)
{
    list.BSTArray_Add_WorkbenchMenuBase_ModChoiceData(0, pmod, crank);
    return true;
}
}   // namespace ns_ExamineMenu_AddLooseModToModChoiceArray

// @f4 0x140b20b70  game/interface/menus/ExamineMenu.cpp:3911
namespace ns_ExamineMenu_GetCurrentSlotKeyword {
// src: PC_PDB_2019 0x140b20b70


// One entry of ExamineMenu::SlotObjects: the object showing the keyword, and the keyword itself.
struct SlotObject
{
    NiAVObject*       pObject;
    BGSKeyword const* pKeyword;
};

// The engine's dynamic array: the allocator's block first, then the element count of BSTArrayBase.
template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase
{
public:
    T const& operator[](unsigned int index) const
    {
        return static_cast<T const*>(data)[index];
    }
};

namespace Scaleform {
namespace GFx {

class Value;

// Value::ObjectInterface::ObjectRelease (0x1420b9c80): lets go of the object a value holds.
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* pInterface, Value* pval, void* pdata);

class Value
{
public:
    enum ValueType
    {
        VT_Undefined     = 0x00,
        VT_Null          = 0x01,
        VT_Boolean       = 0x02,
        VT_Number        = 0x03,
        VT_String        = 0x04,
        VT_StringW       = 0x05,
        VT_Object        = 0x06,
        VT_Array         = 0x07,
        VT_Movie         = 0x08,
        VT_Sprite        = 0x09,
        VT_DisplayObject = 0x0a
    };

    // Type bits: a value can be marked for conversion and for managed release.
    enum
    {
        VTC_ConvertBit = 0x80,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask   = VTC_ConvertBit | 0x0f
    };

    union ValueUnion
    {
        double      NValue;
        int         i;
        void*       pData;
    };

    // The interface a Value that holds an object reaches the object's members through.
    class ObjectInterface
    {
    public:
        bool GetMember(void* pdata, const char* name, Value* pval, bool isStrict) const;
    };

    Value()
    {
        pObjectInterface = 0;
        Type = VT_Undefined;
    }

    // Lets go of the managed object the value refers to.
    void ReleaseManagedValue()
    {
        if (IsManaged())
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
    }

    bool IsManaged() const
    {
        return ((Type >> 6) & 1) != 0;
    }

    bool IsDisplayObject() const
    {
        return (Type & VTC_TypeMask) == VT_DisplayObject;
    }

    bool IsNumber() const
    {
        return (Type & VTC_TypeMask) == VT_Number;
    }

    // Reads a member of the object; display objects take the strict member path.
    bool GetMember(const char* name, Value* pval) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }

    // The value as an unsigned integer; a negative number counts as zero.
    unsigned int GetUInt() const
    {
        const int value = mValue.i;
        return (value >= 0) ? static_cast<unsigned int>(value) : 0;
    }

private:
    ObjectInterface* pObjectInterface;   // 0x00
    unsigned int     Type;               // 0x08
    unsigned int     Pad;                // 0x0c
    ValueUnion       mValue;             // 0x10
};

} // namespace GFx
} // namespace Scaleform

class ExamineMenu
{
public:
    BGSKeyword const* GetCurrentSlotKeyword();

private:
    unsigned char                     MenuBase[0x440];   // the menu bases
    BSTArray<SlotObject, BSTArrayHeapAllocator> SlotObjects;   // 0x440
    unsigned char                     spExtraDataList[8];     // 0x458
    unsigned int                      uiSlotObjectIndex;      // 0x460
    unsigned char                     Pad0[0x508 - 0x464];
    Scaleform::GFx::Value             ModSlotList;             // 0x508
};

// src: PC_PDB_2019 0x140b20b70
BGSKeyword const* ExamineMenu::GetCurrentSlotKeyword()
{
    Scaleform::GFx::Value selectedIndex;
    if (ModSlotList.GetMember("selectedIndex", &selectedIndex) && selectedIndex.IsNumber())
        uiSlotObjectIndex = selectedIndex.GetUInt();

    const unsigned int currentSlotObjectIndex = uiSlotObjectIndex;
    BGSKeyword const* pKeyword = nullptr;
    if (currentSlotObjectIndex < SlotObjects.size)
        pKeyword = SlotObjects[currentSlotObjectIndex].pKeyword;

    selectedIndex.ReleaseManagedValue();
    return pKeyword;
}
}   // namespace ns_ExamineMenu_GetCurrentSlotKeyword

// @f4 0x140b215a0  game/interface/menus/ExamineMenu.cpp:4549
namespace ns_ExamineMenu_ShowConfirmMenu {
struct LocalMovieValue;

struct MovieValue {
    void* objectInterface;
    uint32_t type;
    union {
        bool boolean;
        const char* string;
    } data;
};

struct ExamineMenu {
    uint8_t unk00[0x20];
    void* MenuObj_pObjectInterface;
    uint32_t MenuObj_Type;
    uint32_t unk2c;
    void* MenuObj_mValue;
    uint8_t unk38[0x5eb - 0x38];
    uint8_t bTextEntry;
    void ShowConfirmMenu(void* apData, void* apCallback);
};

extern void* BSTSingletonSDMBase_pinstanceS_ControlMap;
void Scaleform_GFx_Value_ObjectInterface_SetMember(void*,void*,const char*,LocalMovieValue*,bool);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*,LocalMovieValue*,const char*);
void ControlMap_SetTextEntryMode(void* manager, int mode);
void* InterfaceStrings_QExamineConfirmMenu();
void BSUIMessageData_SendUIPtrMessage(void* target, int mode, void* arg);
void ExamineConfirmMenu_SetConfirmCallback(void* arg);

void ExamineMenu::ShowConfirmMenu(void* apData, void* apCallback)
{
    if (bTextEntry)
    {
        MovieValue value;
        value.objectInterface = 0;
        value.type = 2;
        value.data.boolean = false;
        Scaleform_GFx_Value_ObjectInterface_SetMember(MenuObj_pObjectInterface, MenuObj_mValue, "enteringText", (LocalMovieValue*)&value, (MenuObj_Type & 0x8F) == 0xA);
        if ((uint8_t)(value.type >> 6) & 1)
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value.objectInterface, (LocalMovieValue*)&value, value.data.string);
        ControlMap_SetTextEntryMode(BSTSingletonSDMBase_pinstanceS_ControlMap, 0);
    }

    void* target = InterfaceStrings_QExamineConfirmMenu();
    BSUIMessageData_SendUIPtrMessage(target, UIMT_SHOW, apData);
    ExamineConfirmMenu_SetConfirmCallback(apCallback);
}
}   // namespace ns_ExamineMenu_ShowConfirmMenu

// @f4 0x140b21a10  game/interface/menus/ExamineMenu.cpp:538
namespace ns_ExamineMenu_SetUpExamineMenu {
namespace Scaleform {
// A counted pointer of Scaleform objects.  src: PC_PDB_2019 (class name)
template <class T>
class Ptr {
public:
    T* pObject;
};
namespace GFx {
// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // How a movie fills its view.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
    enum ScaleModeType {
        kNoScale = 0,
        kShowAll = 1,
        kExactFit = 2,
    };
};
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    void* pObjectInterface;
    uint32_t Type;
    void* pData;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The names of the game's menus.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QExamineMenu();
}


// The engine's containers.  src: PC_PDB_2019 (namespace name)
namespace BSContainer {
    // Whether a visit goes on.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

// The counting policy of a counted pointer.  src: PC_PDB_2019 (class name)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
};
// A counted pointer.  src: PC_PDB_2019 (class name)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }
    T* ptr;
};

// The events the player's input sends.  src: PC_PDB_2019 (namespace name)
namespace UserEvents {
    // Who asks for a change of the input.  src: PC_PDB_2019 (enum name)
    enum SENDER_ID {
    };
}

// One layer of switched-off input.  src: PC_PDB_2019 (class name); layout src: reasoned (its index +0)
class BSInputEnableLayer {
public:
    unsigned int layerIndex;
};

// The layers of switched-off input.  src: PC_PDB_2019 (class name)
class BSInputEnableManager {
public:
    // src: PC_PDB_2019 (bound name)
    bool AllocateNewLayer(BSTSmartPointer<BSInputEnableLayer>& layer, const char* debugName);
    // Switches one kind of input on or off in a layer.  src: reasoned
    void EnableUserEvent(const BSTSmartPointer<BSInputEnableLayer>& layer, unsigned int userEvent, bool enable,
        UserEvents::SENDER_ID sender)
    {
        if (layer) {
            EnableUserEvent(layer->layerIndex, userEvent, enable, sender);
        }
    }

private:
    // src: PC_PDB_2019 (bound name)
    void EnableUserEvent(unsigned int layerIndex, unsigned int userEvent, bool enable, UserEvents::SENDER_ID sender);
};
// The input layer manager singleton.  src: PC_PDB_2019 (BSInputEnableManager* pinstanceS)
extern BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

class IMenu;

// The movie's root path and the input layer's name.  src: reasoned
extern const char str_root1_BaseInstance[];
extern const char str_ExamineMenu_Input_Layer[];

// Loads the menus' movies.  src: PC_PDB_2019 (class name)
class BSScaleformManager {
public:
    // src: PC_PDB_2019 (bound name)
    bool LoadMovie(IMenu& menu, Scaleform::Ptr<Scaleform::GFx::Movie>& movie, const char* name, const char* rootPath,
        Scaleform::GFx::Movie::ScaleModeType scaleMode, float backgroundAlpha);
};
// The Scaleform manager singleton.  src: PC_PDB_2019 (BSScaleformManager* pinstanceS)
extern BSScaleformManager* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;

// The menu cursor singleton.  src: PC_PDB_2019 (MenuCursor* pinstanceS)
extern MenuCursor* BSTSingletonSDMBase_pinstanceS_MenuCursor;

// The player's controls.  src: PC_PDB_2019 (class name); layout src: reasoned (a flag at +251)
class PlayerControls {
public:
    uint8_t pad000[0x251];
    bool examineMenuOpen;     // +251  src: reasoned
};
// The player controls singleton.  src: PC_PDB_2019 (PlayerControls* pinstanceS)
extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;


// The game's data.  src: PC_PDB_2019 (class name); layout src: reasoned (the recipes at +DD0)
class TESDataHandler {
public:
    uint8_t pad000[0xdd0];
    BGSConstructibleObject** recipes;   // +DD0
    uint32_t recipeCapacity;
    uint32_t padDDC;
    uint32_t recipeCount;               // +DE0
};
// The data handler singleton.  src: PC_PDB_2019 (TESDataHandler* pinstanceS)
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
// The keyword of scrappable items.  src: reasoned (the local it is copied to is pscrappableKeyword)
extern BGSKeyword* WorkbenchScrappableKeyword_pForm;

// The do-nothing visitor of a hash map's entries.  src: PC_PDB_2019 (bound name
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,unsigned int,...>>::NoOpFunctor)
void BSTScatterTableKernel_NoOpFunctor_BGSAnimationSubGraphDataSingleton(const unsigned int& key, const unsigned int& value);

// A hash map of numbers.  src: PC_PDB_2019 (class name BSTHashMap); layout src: modding community (CommonLibF4)
struct ScrappableItemsHashMap {
    struct Entry {
        unsigned int key;
        unsigned int value;
        Entry* next;
    };
    __forceinline void Clear()
    {
        if (entries) {
            Entry* entry = entries;
            int i = capacity;
            while (i--) {
                if (entry->next) {
                    BSTScatterTableKernel_NoOpFunctor_BGSAnimationSubGraphDataSingleton(entry->key, entry->value);
                    entry->next = 0;
                }
                ++entry;
            }
        } else {
            capacity = 0;
        }
        free = capacity;
        good = capacity;
    }

    uint8_t pad00[0xc];
    uint32_t capacity;     // +0C
    uint32_t free;         // +10
    uint32_t good;         // +14
    void* sentinel;        // +18
    uint64_t pad20;
    Entry* entries;        // +28
};


// BSTArrayHeapAllocator::Allocate  // src: PC_PDB_2019 0x141b10ff0 (called by placeholder: BSTArray.h does not
// declare it)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: PC_PDB_2019 0x141b11070 (called by placeholder: BSTArray.h does not
// declare it)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount,
    uint32_t backCount, uint32_t itemSize);

// The slots of the item's 3D and their keywords.  src: PC_PDB_2019 (field type BSTArray<BSTTuple<NiAVObject *,
// BGSKeyword const *>>)
struct SlotObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    struct Item {
        NiAVObject* object;
        const BGSKeyword* keyword;
    };
    // Sets the number of items, growing the block when it is too small.  src: reasoned
    void SetSize(uint32_t newSize)
    {
        if (size == newSize || capacity >= newSize ||
            (capacity == 0 ? BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(Item))
                           : BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(Item)))) {
            size = newSize;
        }
    }
};

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    // src: PC_PDB_2019 (vtable entry name)
    virtual void SetViewportRect(NiRect<float>& rect);

    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;                      // +20
    Scaleform::Ptr<Scaleform::GFx::Movie> uiMovie;      // +40
    uint8_t pad48[0x10];
    uint32_t menuFlags;                                 // +58  src: modding community (CommonLibF4)
    uint8_t pad5C[8];
    uint8_t depthPriority;                              // +64  src: modding community (CommonLibF4)
    uint8_t pad65[3];
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name); layout src: reasoned
class WorkbenchMenuBase : public IMenu {
public:
    uint8_t pad68[0xb8];
    uint8_t menuState;                                  // +120  src: reasoned
    uint8_t pad121[7];
};

class ExamineMenu;

// The lambda that looks at one recipe, written as a class named after its type (lambda types cannot be named); it
// calls its out-of-line body.  src: PC_PDB_2019 (class name)
struct _lambda_f03d3a35773418a39be04e16a3973302_ {
    BGSKeyword*& pscrappableKeyword;
    ExamineMenu* menu;
    BSContainer::ForEachResult operator()(BGSConstructibleObject* recipe) { return ExamineMenu_lambda_f03d3a35_operator_call(recipe); }
    // _lambda_f03d3a35773418a39be04e16a3973302_::operator()  // src: PC_PDB_2019 0x140b226c0
    BSContainer::ForEachResult ExamineMenu_lambda_f03d3a35_operator_call(BGSConstructibleObject* recipe);
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public WorkbenchMenuBase {
private:
    // src: PC_PDB_2019 (bound name)
    void SetUpExamineMenu();

public:
    uint8_t pad128[0x2d0];
    ScrappableItemsHashMap ScrappableItemsMap;          // +3F8  src: PC_PDB_2019 (field name)
    uint8_t pad428[0x18];
    SlotObjectArray SlotObjects;                        // +440  src: PC_PDB_2019 (field name)
    uint8_t pad458[0x10c];
    float MenuCursorLeftPct;                            // +564  src: PC_PDB_2019 (field names)
    float MenuCursorRightPct;
    float MenuCursorTopPct;
    float MenuCursorBottomPct;
    uint8_t pad574[0x28c];
    BSTSmartPointer<BSInputEnableLayer> spInputLayer;   // +800  src: PC_PDB_2019 (field name)
};

// Sets the menu up: its flags and depth, its movie, an input layer that keeps one kind of input off, a full viewport,
// room for 32 slots, the cursor's limits (kept, then cleared), and the list of scrappable items (emptied); then goes
// through the game's recipes.
// src: PC_PDB_2019 0x140b21a10
void ExamineMenu::SetUpExamineMenu()
{
    menuFlags |= 0xa500;
    depthPriority = 9;
    const char* name = InterfaceStrings::QExamineMenu().QString();
    BSTSingletonSDMBase_pinstanceS_BSScaleformManager->LoadMovie(*this, uiMovie, name, str_root1_BaseInstance, Scaleform::GFx::Movie::kExactFit, 0.0f);
    BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->AllocateNewLayer(spInputLayer, str_ExamineMenu_Input_Layer);
    BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->EnableUserEvent(spInputLayer, 0x100, false, UserEvents::SENDER_ID(2));
    NiRect<float> renderArea = { 0.0f, 1.0f, 0.0f, 1.0f };
    SetViewportRect(renderArea);
    SlotObjects.SetSize(32);
    menuState |= 0x20;
    BSTSingletonSDMBase_pinstanceS_MenuCursor->GetCursorConstraints(MenuCursorLeftPct, MenuCursorRightPct, MenuCursorTopPct, MenuCursorBottomPct);
    BSTSingletonSDMBase_pinstanceS_MenuCursor->ClearConstraints();
    BSTSingletonSDMBase_pinstanceS_PlayerControls->examineMenuOpen = true;
    ScrappableItemsMap.Clear();
    BGSKeyword* pscrappableKeyword = WorkbenchScrappableKeyword_pForm;
    _lambda_f03d3a35773418a39be04e16a3973302_ lambda = { pscrappableKeyword, this };
    BGSConstructibleObject** it = BSTSingletonSDMBase_pinstanceS_TESDataHandler->recipeCount == 0 ? 0 : BSTSingletonSDMBase_pinstanceS_TESDataHandler->recipes;
    BGSConstructibleObject** end = BSTSingletonSDMBase_pinstanceS_TESDataHandler->recipeCount == 0 ? 0 : BSTSingletonSDMBase_pinstanceS_TESDataHandler->recipes + BSTSingletonSDMBase_pinstanceS_TESDataHandler->recipeCount;
    for (; it != end; ++it) {
        if (*it && lambda(*it) == BSContainer::kStop) {
            break;
        }
    }
}
}   // namespace ns_ExamineMenu_SetUpExamineMenu

// @f4 0x140b226c0  game/interface/menus/ExamineMenu.cpp:565
namespace ns_ExamineMenu_lambda_f03d3a35_operator_call {
// addr: 0x140b226c0
// src: PC_PDB_2019 0x140b226c0
// src: reasoned from the lambda body in ExamineMenu

extern "C" void BSCRC32_GenerateCRC_2(uint32_t& crc, uint32_t key, uint32_t seed);
extern "C" bool BGSTypedKeywordValueArray_9_HasKeyword(void* self, void* keyword);
extern "C" bool BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(void* self, void* entries, uint32_t hash,
                              const uint32_t& key, const uint32_t& value,
                              void* functor);
extern "C" void BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(void* self);

struct KeywordArray
{
    uint8_t data[0x20];
};

struct TESForm
{
    uint8_t   pad00[0x10];
    uint32_t  flags;        // 0x10
    uint32_t  formID;       // 0x14
    uint8_t   pad18[0x02];
    uint8_t   formType;     // 0x1a
    uint8_t   pad1b[0x45];
    TESForm*  keywordForm;  // 0x60
    uint8_t   pad68[0x10];
    KeywordArray keywords;  // 0x78
};

struct ScatterKernel
{
    uint8_t pad00[0x20];
    void*   entries;        // 0x20
};

struct Manager
{
    uint8_t       pad00[0x400];
    ScatterKernel table;    // 0x400
};


struct Capture
{
    TESForm** keyword;      // 0x00
    Manager*  manager;      // 0x08
};

int ExamineMenu_lambda_f03d3a35_operator_call(Capture* self, TESForm* apForm)
{
    if (apForm)
    {
        bool deleted = (apForm->flags >> 5) & 1;
        if (!deleted)
        {
            TESForm* keywordForm = apForm->keywordForm;
            if (keywordForm)
            {
                TESForm* wanted = *self->keyword;
                bool hasKeyword = wanted ? BGSTypedKeywordValueArray_9_HasKeyword(&apForm->keywords, wanted) : false;
                if (keywordForm->formType == 0x5e && hasKeyword)
                {
                    uint32_t formID = apForm->formID;
                    uint32_t keywordID = keywordForm->formID;
                    ScatterKernel* table = &self->manager->table;

                    uint32_t crcRaw;
                    BSCRC32_GenerateCRC_2(crcRaw, keywordID, 0);
                    uint32_t crc = crcRaw;

                    NoOpFunctor functor;
                    while (!BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(table, table->entries, crc, keywordID, formID, &functor))
                        BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(table);
                }
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_ExamineMenu_lambda_f03d3a35_operator_call

// @f4 0x140b22ae0  game/interface/menus/ExamineMenu.cpp:1361
namespace ns_ExamineMenu_lambda_15cd1ea3_operator_call {
uint32_t InventoryUserUIInterfaceEntry_GetFilterFlag(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t ExamineMenu_lambda_15cd1ea3_operator_call(char* self, char* arEntry)
{
    uint32_t result1 = InventoryUserUIInterfaceEntry_GetFilterFlag(arEntry);
    char* value2 = *reinterpret_cast<char**>(self);
    uint32_t value3 = *reinterpret_cast<uint32_t*>(value2);
    if (result1 == value3) {
        char* value4 = *reinterpret_cast<char**>((self + 0x10));
        char* value5 = *reinterpret_cast<char**>((self + 0x8));
        uint32_t value6 = *reinterpret_cast<uint32_t*>(value4);
        *reinterpret_cast<uint32_t*>(value5) = value6;
    }
    char* value9 = *reinterpret_cast<char**>((self + 0x10));
    *reinterpret_cast<uint32_t*>(value9) += 1;
    char* value10 = *reinterpret_cast<char**>((self + 0x8));
    uint32_t value11 = *reinterpret_cast<uint32_t*>(value10);
    bool value12 = value11 == 0xFFFFFFFF;
    return value12;
}
}   // namespace ns_ExamineMenu_lambda_15cd1ea3_operator_call

// @f4 0x140b22c80  game/interface/menus/ExamineMenu.cpp:1581
namespace ns_ExamineMenu_lambda_415acfef_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};


enum
{
    FORM_TYPE_KEYWORD = 4,   // 'KYWD'
};


// The keyword as a form of that type, or null.
inline BGSKeyword* AsKeyword(TESForm* apForm)
{
    return apForm && apForm->cFormType == FORM_TYPE_KEYWORD ? static_cast<BGSKeyword*>(apForm) : 0;
}

// The list of keywords that gives the display order (its forms at 0x20).  src: offsets this function reads
struct KeywordOrderList
{
    char cData[0x20];
    BSTArray<TESForm*> kForms;
};

extern KeywordOrderList* ModMenuSlotKeywordList_pForm;   // the keyword order list

// An entry the examine menu sorts (its keyword at 0x8).
struct SortEntry
{
    void* pData;
    BGSKeyword* pKeyword;
};

// Finds the positions of two keywords in the order list.
struct FindKeywordIndicesFunctor
{
    BSContainer::ForEachResult operator()(TESForm* apForm) const
    {
        BGSKeyword* pKeyword = AsKeyword(apForm);
        if (pKeyword == rEntryA.pKeyword)
            ruiIndexA = ruiIndex;
        if (pKeyword == rEntryB.pKeyword)
            ruiIndexB = ruiIndex;
        ++ruiIndex;
        return ruiIndexA != 0xffffffff && ruiIndexB != 0xffffffff ? BSContainer::Stop : BSContainer::Continue;
    }

    const SortEntry& rEntryA;
    const SortEntry& rEntryB;
    unsigned int& ruiIndexA;
    unsigned int& ruiIndexB;
    unsigned int& ruiIndex;
};

// The sort lambda in ExamineMenu.cpp: orders two entries by where their keywords are in the keyword order list.
struct SortByKeywordOrder
{
    int ExamineMenu_lambda_415acfef_operator_call(const SortEntry& arA, const SortEntry& arB) const;
};

int SortByKeywordOrder::ExamineMenu_lambda_415acfef_operator_call(const SortEntry& aItem1, const SortEntry& aItem2) const
{
    unsigned int uiIndexA = 0xffffffff;
    unsigned int uiIndex = 0;
    unsigned int uiIndexB = 0xffffffff;
    KeywordOrderList* pList = ModMenuSlotKeywordList_pForm;
    if (pList)
    {
        const FindKeywordIndicesFunctor func = { aItem1, aItem2, uiIndexA, uiIndexB, uiIndex };
        pList->kForms.ForEach(func);
    }
    if (uiIndexB > uiIndexA)
        return -1;
    if (uiIndexB < uiIndexA)
        return 1;
    return 0;
}
}   // namespace ns_ExamineMenu_lambda_415acfef_operator_call

// @f4 0x140b230d0  game/interface/menus/ExamineMenu.cpp:1642
namespace ns_ExamineMenu_lambda_101bb33b_operator_call {
extern "C" void* TESForm_GetFormComponent_2(void* self, uint32_t id);
extern "C" void BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_aaf486ae(void* self, void* arg);

extern "C" int ExamineMenu_lambda_101bb33b_operator_call(void** self, void* arMod)
{
    void* result = TESForm_GetFormComponent_2(arMod, 0x41505041);
    void** slot = reinterpret_cast<void**>(self[0]);
    *slot = result;
    void* obj = self[0];
    void* ptr = *reinterpret_cast<void**>(obj);
    if (ptr != nullptr) {
        BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_aaf486ae(reinterpret_cast<uint8_t*>(ptr) + 8, self[1]);
    }
    return BSContainer::Continue;
}
}   // namespace ns_ExamineMenu_lambda_101bb33b_operator_call

// @f4 0x140b23510  game/interface/menus/ExamineMenu.cpp:1699
namespace ns_ExamineMenu_lambda_26b7e685_operator_call {
int BSsprintf(char* aBuffer, size_t aSize, const char* aFmt, ...) throw(); // Q14:

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class BGSKeyword;

namespace Scaleform {
namespace GFx {

class Movie;

class Value {
public:
    enum ValueType {
        VT_Undefined = 0x00,
        VT_Null = 0x01,
        VT_Boolean = 0x02,
        VT_Int = 0x03,
        VT_UInt = 0x04,
        VT_Number = 0x05,
        VT_String = 0x06,
        VT_StringW = 0x07,
        VT_Object = 0x08,
        VT_Array = 0x09,
        VT_DisplayObject = 0x0A,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8F
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const wchar_t* pStringW;
        void* pData;
    };

    class ObjectInterface {
    public:
        void ObjectRelease(Value* pval, void* pdata) throw(); // Q14:
        bool PushBack(void* pdata, const Value& val) throw(); // Q14:
        bool SetMember(void* pdata, const char* name, const Value& val, bool isdobj) throw(); // Q14:
    };

    Value() : pObjectInterface(NULL), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(NULL), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(NULL), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(NULL), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* ps) : pObjectInterface(NULL), Type(VT_String) { mValue.pString = ps; }

    ~Value() throw() { // Q14:
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
    }

    bool IsManagedValue() const {
        return (((uint32_t)Type >> 6) & 1) != 0;
    }

    bool IsDisplayObject() const {
        return (Type & VTC_TypeMask) == VT_DisplayObject;
    }

    void ReleaseManagedValue() throw() { // Q14:
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = NULL;
    }

    void SetUndefined() throw() { // Q14:
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool SetMember(const char* name, const Value& val) throw() { // Q14:
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }

    bool PushBack(const Value& val) throw() { // Q14:
        return pObjectInterface->PushBack(mValue.pData, val);
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    size_t DataAux;
};

} // namespace GFx
} // namespace Scaleform

namespace UIUtils {
void CreateManagedString(Scaleform::GFx::Movie& arMovie, Scaleform::GFx::Value* apValue, const char* apString) throw(); // Q14:
}

class BGSKeyword {
public:
    enum KeywordType {
        kNone = 0,
        kComponentTechLevel = 1,
        kAttachPoint = 2
    };

    static BGSKeyword* GetTypedKeywordByIndex(KeywordType aeType, uint16_t ausIndex) throw(); // Q14:
};

template <int T>
class BGSTypedKeywordValueArray {
public:
    bool HasKeyword(BGSKeyword* apKeyword) const throw(); // Q14:

    uint16_t* array;
    uint32_t size;
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() {
        if (size == 0) {
            return BSTArrayIterator<T>(NULL);
        }
        return BSTArrayIterator<T>(static_cast<T*>(this->data));
    }
    BSTArrayIterator<T> end() {
        return BSTArrayIterator<T>(size == 0 ? NULL : static_cast<T*>(this->data) + size);
    }
};


class BGSConstructibleObject : public TESForm {
public:
    void* pickupSound;
    BGSSoundDescriptorForm* putdownSound;
    BGSSoundDescriptorForm* descriptionVtbl;
    void* descriptionData;
    void* conditions;
    void* unusedField;
    void* requiredItems;
    BGSKeyword* workbenchKeyword;
    TESForm* createdObject;
};

namespace BGSMod {
namespace Attachment {

class Mod : public TESForm, public TESFullName {
public:
    bool IsHidden() const { return ((iFormFlags >> 7) & 1) != 0; }

    void* descriptionVtbl;
    void* descriptionData;
    void* modelSwapFields[14];
    BGSTypedKeywordValueArray<4> filterKeywords;
    uint16_t attachPointIndex;
};

} // namespace Attachment
} // namespace BGSMod

static inline bool IsFormDeleted(const TESForm* apForm) {
    return ((apForm->iFormFlags >> 5) & 1) != 0;
}

class TESDataHandler {
public:
    template <class Func>
    void ForEachFormOfType(uint8_t aeType, Func& arFunc) {
        BSTArray<TESForm*>& forms = formArrays[aeType];
        for (BSTArrayIterator<TESForm*> it = forms.begin(), endIt = forms.end(); it != endIt; ++it) {
            TESForm* form = *it;
            if (form && form->cFormType == aeType && !IsFormDeleted(form)) {
                if (arFunc(form) == BSContainer::kStop) {
                    break;
                }
            }
        }
    }

    void* headerFields[13];
    BSTArray<TESForm*> formArrays[150];
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

class ExamineMenu {
public:
    virtual ~ExamineMenu();
    virtual void Call();
    virtual void MapCodeObjectFunctions();
    virtual void ProcessMessage();
    virtual void AdvanceMovie();
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual void PassesRenderConditionText();
    virtual void SetIsTopButtonBar();
    virtual void OnMenuStackChanged();
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual void CanAdvanceMovie();
    virtual void CanHandleWhenDisabled();
    virtual void OnButtonEventRelease();
    virtual void CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer();
    virtual void SetViewportRect();
    virtual void AppendShaderFXInfos();
    virtual void OnHideMenu();
    virtual void UpdateMenu();
    virtual void BuildCanceled();
    virtual void BuildConfirmed();
    virtual void GetWorkbenchHasInventory();
    virtual void QCurrentModChoiceData();
    virtual void ShowBuildFailureMessage();
    virtual void TryCreate();
    virtual void GetInventoryEntryEquipState();
    virtual void ShowCurrent3D();
    virtual void GetCurrentObj();
    virtual void FindWeaponMods();
    virtual void BuildPossibleModList();
    virtual void SwitchMod();
    virtual void NextItemPart();
    virtual void PreviousItemPart();
    virtual void AttachModToPreview();
    virtual void GetInitialObjectInstanceExtra();
    virtual void GetObjectInstanceExtra();
    virtual void GetItemExtraDataList();
    virtual void HighlightWeaponPart();
    virtual void ResetHighlight();
    virtual void CreateModdedInventoryItem();
    virtual void RevertToInventoryItem();
    virtual void GetCurrentName();
    virtual void RenameCurrent();
    virtual void UpdateItemCard();
    virtual void UpdateItemList();
    virtual void GetBuildConfirmButtonLabel();
    virtual void GetBuildConfirmQuestion();
    virtual void GetCanRepairSelectedItem();
    virtual void GetCurrent3D();
    virtual void GetCurrent3DLoaded();
    virtual void GetIsValidInventoryItem();
    virtual void GetMenuName();
    virtual void OnSwitchBaseItem();
    virtual void PopulateInventoryItemObj();
    virtual void RegisterMenuComponents();
    virtual void RepairSelectedItem();
    virtual void SetFilter();
    virtual void SetMouseRotation();
    virtual void ToggleItemEquipped();
    virtual void UpdateModSlotList();
    virtual void UpdateModChoiceList();
    virtual const char* GetModRankName(uint8_t acRank) throw(); // Q14:
    virtual void QIgnoreRank();
    virtual void ShouldInitToFirstMod();
    virtual void SetDataForConditionCheck();
    virtual void AddLooseModToModChoiceArray();
    virtual bool ShouldShowModSlot(const BGSKeyword* apKeyword) throw(); // Q14:

    void* menuFields[7];
    Scaleform::GFx::Movie* uiMovie;
    uint8_t extraState[0x5ed - 0x48];
    bool bShowingAllMods;
};

struct AttachSlotEntry {
    void* slotData;
    const BGSKeyword* keyword;
};

struct CheckConstructible {
    BGSMod::Attachment::Mod* mod;
    bool* showRank;
    inline BSContainer::ForEachResult operator()(TESForm* form) const {
        BGSConstructibleObject* cobj = static_cast<BGSConstructibleObject*>(form);
        if (cobj->createdObject == mod) {
            *showRank = (cobj->requiredItems != NULL);
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140b23510
struct lambda_26b7e685bc4f0e64598357e284cdff9f {
    const AttachSlotEntry* slot;
    BGSKeyword* const* filterKeyword;
    ExamineMenu* const* menu;
    Scaleform::GFx::Value* entryObj;
    Scaleform::GFx::Value* entryList;
    bool* found;

    BSContainer::ForEachResult operator()(BGSMod::Attachment::Mod& arMod, uint8_t __formal, uint8_t acRank) const throw(); // Q14:
};

BSContainer::ForEachResult lambda_26b7e685bc4f0e64598357e284cdff9f::operator()(BGSMod::Attachment::Mod& arMod, uint8_t __formal, uint8_t acRank) const throw() {
    const char* name = NULL;
    if (BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::kAttachPoint, arMod.attachPointIndex) == slot->keyword &&
        !arMod.IsHidden() &&
        (name = arMod.GetFullName()) != NULL && *name != '\0' &&
        (!*filterKeyword || !arMod.filterKeywords.HasKeyword(*filterKeyword)))
    {
        bool showRank = true;
        CheckConstructible checker = { &arMod, &showRank };
        BSTSingletonSDMBase_pinstanceS_TESDataHandler->ForEachFormOfType(COBJ_ID, checker);

        char str[260];
        memset(str, 0, sizeof(str));
        if (showRank && acRank > 1) {
            BSsprintf(str, sizeof(str), "%s %s", arMod.GetFullName(), (*menu)->GetModRankName(acRank));
        } else {
            strcpy_s(str, sizeof(str), arMod.GetFullName());
        }

        Scaleform::GFx::Value ptemp;
        UIUtils::CreateManagedString(*(*menu)->uiMovie, &ptemp, str);
        entryObj->SetMember("text", ptemp);
        entryObj->SetMember("noScroll", !(*menu)->bShowingAllMods);
        entryObj->SetMember("rank", static_cast<uint32_t>(acRank));
        ptemp.SetUndefined();
        entryObj->SetMember("filterFlag", (*menu)->ShouldShowModSlot(slot->keyword) ? 1 : 2);
        entryList->PushBack(*entryObj);
        *found = true;

        return BSContainer::kStop;
    }

    return BSContainer::kContinue;
}
}   // namespace ns_ExamineMenu_lambda_26b7e685_operator_call

// @f4 0x140b23960  game/interface/menus/ExamineMenu.cpp:1815
namespace ns_ExamineMenu_lambda_86f9aa59_operator_call {
class TESBoundObject;
class ExtraDataList;
class TBO_InstanceData;

class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  TESFileArray* pSourceFiles;
  unsigned int iFormFlags;
  unsigned int iFormID;
  unsigned short sInGameFormFlags;
  unsigned char cFormType;

  bool GetDelete() const { return ((iFormFlags >> 5) & 1) != 0; }
};

class TESBoundObject : public TESForm {};

class BGSKeyword : public TESForm {
public:
  enum KeywordType { KT_ATTACH_POINT = 2 };
  static BGSKeyword *GetTypedKeywordByIndex(KeywordType aeType, unsigned short ausIndex);
};


template <int N> class BGSTypedKeywordValueArray {
public:
  BGSTypedKeywordValue<N> *pArray;
  unsigned int uiSize;
  bool HasKeyword(BGSKeyword *apKeyword) const;
};

namespace BGSMod {
namespace Attachment {
class Mod : public TESForm {
public:
  char baseData[0xb0 - 0x20];
  BGSTypedKeywordValueArray<4> FilterKeywords;
  BGSTypedKeywordValue<2> pAttachPoint;

  bool CanBeUsedOnForm(TESForm *apForm, const ExtraDataList &arExtra) const;
  static unsigned char CalculateRankForPlayerMadeMod(const TESBoundObject &arObject, const Mod &arMod);
};
} // namespace Attachment
} // namespace BGSMod

struct ConditionCheckParams {
  ConditionCheckParams(TESObjectREFR *apActionRef, TESObjectREFR *apTargetRef, const TESForm *apForm);
  unsigned char data[0x68];
};

class TESConditionItem;
class TESCondition {
public:
  TESConditionItem *pHead;
  bool IsTrueForAllButFunction(ConditionCheckParams &aParamData, unsigned int aiFunction) const;
};

class BGSConstructibleObject : public TESForm {
public:
  char baseData[0x50 - 0x20];
  void *pRequiredItemA;
  TESCondition Conditions;
  TESForm *pCreatedItem;

  TESForm *GetCreatedItem() const { return pCreatedItem; }
};


class BGSDefaultObjectManager : public TESForm, public BSTSingletonImplicit<BGSDefaultObjectManager> {
public:
  TESForm *pObjectArray[394];
};

class BGSInventoryItem {
public:
  class Stack {
  public:
    virtual ~Stack();
    unsigned int uiRefCount;
    Stack *spNextStack;
    ExtraDataList *spExtra;
    const ExtraDataList &GetExtra() const { return *spExtra; }
  };
  TBO_InstanceData *GetInstanceData(unsigned int auiStackID) const;
};

struct StackIndexArray {
  unsigned int uiCapacity;
  union {
    unsigned short *pData;
    unsigned short usLocal[4];
  };
  unsigned int uiSize;

  const unsigned short *data() const { return (uiCapacity & 0x80000000) ? usLocal : pData; }
  unsigned short operator[](unsigned int i) const { return data()[i]; }
};

struct InventoryUserUIInterfaceEntry {
  unsigned int hInvHandle;
  StackIndexArray usStackIndexA;
};

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  template <class A1, class A2, class A3> unsigned int Add(A1 aArg1, A2 aArg2, A3 aArg3);
};

struct WorkbenchMenuBase {
  struct ModChoiceData;
};

class ExamineMenu {
public:
  char baseData[0x2d0];
  BSTArray<WorkbenchMenuBase::ModChoiceData> ModChoiceArray;
  char data2e8[0x598 - 0x2e8];
  const BGSMod::Attachment::Mod *pNullMod;
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

extern TESForm *nsUIUtils_pModdedObject;
extern TBO_InstanceData *nsUIUtils_pModdedInstanceData;
extern TESObjectREFR *pPlayer_2;

// The captures of the lambda, in capture order.
struct ModChoiceCaptures {
  BGSKeyword *&rpAttachKeyword;
  TESBoundObject *&rpObject;
  BGSInventoryItem *&rpInvItem;
  InventoryUserUIInterfaceEntry &rEntry;
  BGSInventoryItem::Stack *&rpStack;
  ExamineMenu *pThis;
};

// src: PC_PDB_2019 0x140b23960
BSContainer::ForEachResult ExamineMenu_lambda_86f9aa59_operator_call(ModChoiceCaptures *apCaptures, TESForm *apForm) {
  BGSConstructibleObject *precipe = !apForm->GetDelete() ? static_cast<BGSConstructibleObject *>(apForm) : nullptr;
  TESForm *pcreated = precipe ? precipe->GetCreatedItem() : nullptr;
  if (pcreated && pcreated->cFormType == 0x90) {
    BGSMod::Attachment::Mod *pmod = static_cast<BGSMod::Attachment::Mod *>(precipe->GetCreatedItem());
    if (pmod && BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::KT_ATTACH_POINT, pmod->pAttachPoint.usKeywordIndex) ==
                    apCaptures->rpAttachKeyword) {
      bool bpass = true;
      if (precipe->Conditions.pHead) {
        nsUIUtils_pModdedObject = apCaptures->rpObject;
        nsUIUtils_pModdedInstanceData = apCaptures->rpInvItem->GetInstanceData(apCaptures->rEntry.usStackIndexA[0]);
        ConditionCheckParams params(pPlayer_2, pPlayer_2, nullptr);
        bpass = precipe->Conditions.IsTrueForAllButFunction(params, 0x11c0);
        nsUIUtils_pModdedObject = nullptr;
        nsUIUtils_pModdedInstanceData = nullptr;
      }
      if (bpass && pmod->CanBeUsedOnForm(apCaptures->rpObject, apCaptures->rpStack->GetExtra())) {
        if (pmod->FilterKeywords.HasKeyword(
                static_cast<BGSKeyword *>(BGSDefaultObjectManager::QInstance().pObjectArray[351]))) {
          apCaptures->pThis->pNullMod = pmod;
        } else if (precipe->pRequiredItemA) {
          unsigned char crank = BGSMod::Attachment::Mod::CalculateRankForPlayerMadeMod(*apCaptures->rpObject, *pmod);
          do {
            apCaptures->pThis->ModChoiceArray.Add(precipe, pmod, crank);
          } while (--crank);
        } else {
          apCaptures->pThis->ModChoiceArray.Add(precipe, pmod, static_cast<unsigned char>(1));
        }
      }
    }
  }
  return BSContainer::kContinue;
}
}   // namespace ns_ExamineMenu_lambda_86f9aa59_operator_call

// @f4 0x140b23d50  game/interface/menus/ExamineMenu.cpp:2157
namespace ns_ExamineMenu_lambda_da73b2bc_operator_call {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
namespace GFx {

class Value {
public:
    struct ObjectInterface {
        bool SetMember(void* obj, const char* name, const Value& value, bool flag);
        bool PushBack(void* obj, const Value& value);
        void ObjectRelease(Value* value, void* p);
    };

    ObjectInterface* pInterface;  // +0x00
    unsigned int Flags;           // +0x08
    void* pObject;                // +0x10
    void* tail;                   // +0x18

    Value() : pInterface(0), Flags(0) {}
    Value(const char* text) : pInterface(0), Flags(6), pObject((void*)text) {}
};

} // namespace GFx
} // namespace Scaleform

class BGSKeyword {
    unsigned char pad[0x1a];
public:
    unsigned char formType;  // +0x1a
    const char* GetDisplayName() const;
};

struct GFxState {
    unsigned char pad[0x40];
    void* pfn;
};

extern "C" void Scaleform_GFx_Movie_CreateObject(void* self, void* value, void* a3, void* a4, int a5);

// The menu's keyword callback: captures the array to fill and the movie state.
struct ExamineKeywordFunctor {
    Scaleform::GFx::Value* pArray;   // +0x00
    void* pState;                    // +0x08

    int operator()(BGSKeyword* apObj);
};

// src: PC_PDB_2019 0x140b23d50
int ExamineKeywordFunctor::operator()(BGSKeyword* apObj)
{
    if (apObj->formType == 4 && (pArray->Flags & 0x8f) == 9)
    {
    Scaleform::GFx::Value tmpObj;
    Scaleform_GFx_Movie_CreateObject(((GFxState*)pState)->pfn, &tmpObj, 0, 0, 0);

    Scaleform::GFx::Value arg(apObj->GetDisplayName());
    tmpObj.pInterface->SetMember(tmpObj.pObject, "text", arg, (tmpObj.Flags & 0x8f) == 0xa);
    if (((uint8_t)(arg.Flags >> 6) & 1) != 0)
        ((Scaleform::GFx::Value::ObjectInterface*)arg.pInterface)->ObjectRelease(&arg, arg.pObject);

    pArray->pInterface->PushBack(pArray->pObject, tmpObj);
    if (((uint8_t)(tmpObj.Flags >> 6) & 1) != 0)
        ((Scaleform::GFx::Value::ObjectInterface*)tmpObj.pInterface)->ObjectRelease(&tmpObj, tmpObj.pObject);

    }
    return 1;
}
}   // namespace ns_ExamineMenu_lambda_da73b2bc_operator_call

// @f4 0x140b24ca0  game/interface/menus/ExamineMenu.cpp:2648
namespace ns_ExamineMenu_lambda_581455a5_operator_call {
class BGSKeyword {
public:
    enum KeywordType { KT_NONE = 0, KT_TYPE1 = 1, KT_TYPE2 = 2 };
    static BGSKeyword* GetTypedKeywordByIndex(KeywordType aeType, unsigned short ausIndex);
};
class TESFullName {
public:
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
    virtual void GetFullNameLength();
    virtual const char* GetFullName() const;   // 40
};
struct KeywordEntry {
    uint64_t unk00;
    BGSKeyword* pKeyword;   // 08
};
struct ItemOwner {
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    KeywordEntry* pEntries;   // 440
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    unsigned int uiCurrent;   // 460
};
struct Item {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t uiFlags;        // 10
    bool GetFlag7() const { return (uiFlags >> 7) & 1; }
    uint32_t unk14;
    uint64_t unk18;
    TESFullName kName;       // 20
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    unsigned short usKeywordIndex;   // c0
};
struct FindItemFunctor {
    int ExamineMenu_lambda_581455a5_operator_call(Item* apItem, void* apUnused, bool abValue);
    ItemOwner* pOwner;    // 00
    Item** ppItemOut;     // 08
    bool* pbValueOut;     // 10
};

int FindItemFunctor::ExamineMenu_lambda_581455a5_operator_call(Item* arMod, void* apUnused, bool acRank) {
    BGSKeyword* pKeyword = BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::KT_TYPE2, arMod->usKeywordIndex);
    if (pKeyword == pOwner->pEntries[pOwner->uiCurrent].pKeyword && !arMod->GetFlag7() && strlen(arMod->kName.GetFullName()) != 0) {
        *ppItemOut = arMod;
        *pbValueOut = acRank;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_ExamineMenu_lambda_581455a5_operator_call

// @f4 0x140b24d80  game/interface/menus/ExamineMenu.cpp:2665
namespace ns_ExamineMenu_lambda_d9ec4a83_operator_call {
// A value handed to the movie.
struct MovieValue {
    void* objectInterface; // 00
    uint32_t type;         // 08
    union {
        bool boolean;
        const char* string;
    } data;                // 10
};

struct MenuState {
    void* movie;           // 00
    uint32_t flags;        // 08
    uint32_t unk0c;
    void* root;            // 10
};

struct Candidate {
    uint64_t key;          // 00
    uint64_t unk08;
    void* item;            // 10
    uint8_t unk18[0x18];
    uint8_t kind;          // 30
};

struct Owner {
    uint8_t unk00[0x250];
    uint8_t requirements;  // 250
};

struct Closure {
    uint64_t* key;                 // 00
    uint8_t* kind;                 // 08
    MenuState* menu;     // 10
    Owner* owner;        // 18
    uint8_t* found;                // 20
};

bool BGSConstructibleObject_ListHasRequiredItems(void* item, uint8_t* requirements, bool a, bool b);
void Scaleform_GFx_Value_ObjectInterface_SetMember(void* movie, void* root, const char* name, MovieValue* value, bool isDisplayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* objectInterface, MovieValue* value, const char* data);

int ExamineMenu_lambda_d9ec4a83_operator_call(Closure* closure, Candidate* apObj)
{
    if (apObj->key != *closure->key || apObj->kind != *closure->kind)
        return BSContainer::Continue;

    bool hasRequired = BGSConstructibleObject_ListHasRequiredItems(apObj->item, &closure->owner->requirements, false, false);
    MenuState* menu = closure->menu;
    MovieValue value;
    value.objectInterface = 0;
    value.data.boolean = hasRequired;
    value.type = 2;
    Scaleform_GFx_Value_ObjectInterface_SetMember(menu->movie, menu->root, "hasRequired", &value, (menu->flags & 0x8F) == 0xA);
    if ((uint8_t)(value.type >> 6) & 1)
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value.objectInterface, &value, value.data.string);
    *closure->found = 1;
    return BSContainer::Stop;
}
}   // namespace ns_ExamineMenu_lambda_d9ec4a83_operator_call

// @f4 0x140b24e70  game/interface/menus/ExamineMenu.cpp:2490
namespace ns_ExamineMenu_lambda_9bab4bf8_operator_call {
// Scaleform GFx value.  src: PC_PDB_2019 0x140b24e70
namespace GFx {
namespace Scaleform {
struct Value {
    void* obj;             // 0x00
    uint32_t type;         // 0x08
    uint32_t pad0c;        // 0x0c
    union {
        uint64_t q;
        uint32_t d;
        uint8_t b;
    } data;                // 0x10
};
}
}

extern "C" uint32_t ExtraDataList_GetModRank(void* source);
extern "C" void* TESObjectMISC_GetDefaultMod(void* form);
extern "C" bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* iface, void* object, const char* name,
                              const GFx::Scaleform::Value& value, bool flag);
extern "C" void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* iface, GFx::Scaleform::Value* value, void* object);

extern const char str_hasLooseMod[];
extern const char str_looseModRank[];

// A mod record.  src: PC_PDB_2019 0x140b24e70
struct Mod {};

// The form being inspected.  src: PC_PDB_2019 0x140b24e70
struct TESForm {
    uint8_t pad00[0x10];     // 0x00
    uint32_t flags;          // 0x10
    uint8_t pad14[6];        // 0x14
    uint8_t formType;        // 0x1a
};

// A link in the extra data chain.  src: PC_PDB_2019 0x140b24e70
struct ChainNode {
    uint64_t unk00[2];
    ChainNode* next;         // 0x10
    void* modSource;         // 0x18
};

// The item handed to the lambda.  src: PC_PDB_2019 0x140b24e70
struct Item {
    TESForm* form;           // 0x00
    ChainNode* extra;        // 0x08
};

// A host object with the queried virtual slot.  src: PC_PDB_2019 0x140b24e70
struct ExamineMenu {
    virtual void Unk00() = 0;
    virtual void Call() = 0;
    virtual void MapCodeObjectFunctions() = 0;
    virtual void ProcessMessage() = 0;
    virtual void AdvanceMovie() = 0;
    virtual void PreDisplay() = 0;
    virtual void PostDisplay() = 0;
    virtual void PassesRenderConditionText() = 0;
    virtual void SetIsTopButtonBar() = 0;
    virtual void OnMenuStackChanged() = 0;
    virtual void OnMenuDisplayStateChanged() = 0;
    virtual void OnAddedToMenuStack() = 0;
    virtual void OnRemovedFromMenuStack() = 0;
    virtual void CanAdvanceMovie() = 0;
    virtual void CanHandleWhenDisabled() = 0;
    virtual void OnButtonEventRelease() = 0;
    virtual void CacheShaderFXQuadsForRenderer_Impl() = 0;
    virtual void TransferCachedShaderFXQuadsForRenderer() = 0;
    virtual void SetViewportRect() = 0;
    virtual void AppendShaderFXInfos() = 0;
    virtual void OnHideMenu() = 0;
    virtual void UpdateMenu() = 0;
    virtual void BuildCanceled() = 0;
    virtual void BuildConfirmed() = 0;
    virtual void GetWorkbenchHasInventory() = 0;
    virtual void QCurrentModChoiceData() = 0;
    virtual void ShowBuildFailureMessage() = 0;
    virtual void TryCreate() = 0;
    virtual void GetInventoryEntryEquipState() = 0;
    virtual void ShowCurrent3D() = 0;
    virtual void GetCurrentObj() = 0;
    virtual void FindWeaponMods() = 0;
    virtual void BuildPossibleModList() = 0;
    virtual void SwitchMod() = 0;
    virtual void NextItemPart() = 0;
    virtual void PreviousItemPart() = 0;
    virtual void AttachModToPreview() = 0;
    virtual void GetInitialObjectInstanceExtra() = 0;
    virtual void GetObjectInstanceExtra() = 0;
    virtual void GetItemExtraDataList() = 0;
    virtual void HighlightWeaponPart() = 0;
    virtual void ResetHighlight() = 0;
    virtual void CreateModdedInventoryItem() = 0;
    virtual void RevertToInventoryItem() = 0;
    virtual void GetCurrentName() = 0;
    virtual void RenameCurrent() = 0;
    virtual void UpdateItemCard() = 0;
    virtual void UpdateItemList() = 0;
    virtual void GetBuildConfirmButtonLabel() = 0;
    virtual void GetBuildConfirmQuestion() = 0;
    virtual void GetCanRepairSelectedItem() = 0;
    virtual void GetCurrent3D() = 0;
    virtual void GetCurrent3DLoaded() = 0;
    virtual void GetIsValidInventoryItem() = 0;
    virtual void GetMenuName() = 0;
    virtual void OnSwitchBaseItem() = 0;
    virtual void PopulateInventoryItemObj() = 0;
    virtual void RegisterMenuComponents() = 0;
    virtual void RepairSelectedItem() = 0;
    virtual void SetFilter() = 0;
    virtual void SetMouseRotation() = 0;
    virtual void ToggleItemEquipped() = 0;
    virtual void UpdateModSlotList() = 0;
    virtual void UpdateModChoiceList() = 0;
    virtual void GetRankSuffix() = 0;
    virtual bool IsFiltered() = 0;   // slot at +0x208
};

struct HostHolder { ExamineMenu* host; };

struct ItemState {
    Mod* mod;                // 0x00
    uint8_t pad08[0x28];     // 0x08
    uint8_t rank;            // 0x30
};

struct Capture {
    ItemState* state;                    // 0x00
    HostHolder* holder;                  // 0x08
    GFx::Scaleform::Value* container;    // 0x10
    uint8_t* flag;                       // 0x18
};

static inline bool TestBit(uint32_t value, uint32_t bit)
{
    return ((value >> bit) & 1) != 0;
}

// <lambda_9bab4bf8b9420d100f09f54bb1970a28>::operator()  // src: PC_PDB_2019 0x140b24e70
uint32_t ExamineMenu_lambda_9bab4bf8_operator_call(Capture* capture, Item* arItem)
{
    uint32_t result = 0;
    TESForm* form = arItem->form;
    if (!form)
        goto done;
    if (form->formType != 0x23)
        goto done;

    uint32_t rank = 0;
    ChainNode* node = arItem->extra;
    for (;;) {
        if (!node)
            break;
        rank = ExtraDataList_GetModRank(node->modSource);
        node = node->next;
        if (!rank)
            continue;
        break;
    }

    if (form->formType != 0x23)
        goto done;
    if (!TestBit(form->flags, 7))
        goto done;
    Mod* defaultMod = static_cast<Mod*>(TESObjectMISC_GetDefaultMod(form));
    if (capture->state->mod != defaultMod)
        goto done;
    if (!capture->holder->host->IsFiltered() && capture->state->rank != rank)
        goto done;

    __declspec(align(16)) GFx::Scaleform::Value value;
    value.obj = nullptr;
    value.type = 2;
    value.data.b = 1;
    bool flag = (capture->container->type & 0x8f) == 0x0a;
    Scaleform_GFx_Value_ObjectInterface_SetMember(capture->container->obj,
                  reinterpret_cast<void*>(capture->container->data.q),
                  str_hasLooseMod, value, flag);
    if (TestBit(value.type, 6))
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value.obj, &value, reinterpret_cast<void*>(value.data.q));

    value.obj = nullptr;
    value.type = 4;
    value.data.d = rank;
    flag = (capture->container->type & 0x8f) == 0x0a;
    Scaleform_GFx_Value_ObjectInterface_SetMember(capture->container->obj,
                  reinterpret_cast<void*>(capture->container->data.q),
                  str_looseModRank, value, flag);
    if (TestBit(value.type, 6))
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value.obj, &value, reinterpret_cast<void*>(value.data.q));

    *capture->flag = 1;

done:
    result = *capture->flag == 0;
    return result;
}
}   // namespace ns_ExamineMenu_lambda_9bab4bf8_operator_call

// @f4 0x140b250a0  game/interface/menus/ExamineMenu.cpp:2573
namespace ns_ExamineMenu_lambda_18a51ba4_operator_call {

namespace BGSMod
{
    namespace Attachment
    {
        class Mod;
    }
}

class TESObjectMISC : public TESForm
{
public:
    // src: PC_PDB_2019 0x140344dd0
    BGSMod::Attachment::Mod* GetDefaultMod() const;
};

struct BGSInventoryItem
{
    struct Stack
    {
        uint64_t unk00;
        uint64_t unk08;
        Stack* nextStack;
        ExtraDataList* extra;
    };

    TESForm* object;
    Stack* stackData;
};

struct ModSlot
{
    BGSMod::Attachment::Mod* mod;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t rank;
};

class ExamineMenu
{
public:
    virtual void Unk00();
    virtual void Call();
    virtual void MapCodeObjectFunctions();
    virtual void ProcessMessage();
    virtual void AdvanceMovie();
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual void PassesRenderConditionText();
    virtual void SetIsTopButtonBar();
    virtual void OnMenuStackChanged();
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual void CanAdvanceMovie();
    virtual void CanHandleWhenDisabled();
    virtual void OnButtonEventRelease();
    virtual void CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer();
    virtual void SetViewportRect();
    virtual void AppendShaderFXInfos();
    virtual void OnHideMenu();
    virtual void UpdateMenu();
    virtual void BuildCanceled();
    virtual void BuildConfirmed();
    virtual void GetWorkbenchHasInventory();
    virtual void QCurrentModChoiceData();
    virtual void ShowBuildFailureMessage();
    virtual void TryCreate();
    virtual void GetInventoryEntryEquipState();
    virtual void ShowCurrent3D();
    virtual void GetCurrentObj();
    virtual void FindWeaponMods();
    virtual void BuildPossibleModList();
    virtual void SwitchMod();
    virtual void NextItemPart();
    virtual void PreviousItemPart();
    virtual void AttachModToPreview();
    virtual void GetInitialObjectInstanceExtra();
    virtual void GetObjectInstanceExtra();
    virtual void GetItemExtraDataList();
    virtual void HighlightWeaponPart();
    virtual void ResetHighlight();
    virtual void CreateModdedInventoryItem();
    virtual void RevertToInventoryItem();
    virtual void GetCurrentName();
    virtual void RenameCurrent();
    virtual void UpdateItemCard();
    virtual void UpdateItemList();
    virtual void GetBuildConfirmButtonLabel();
    virtual void GetBuildConfirmQuestion();
    virtual void GetCanRepairSelectedItem();
    virtual void GetCurrent3D();
    virtual void GetCurrent3DLoaded();
    virtual void GetIsValidInventoryItem();
    virtual void GetMenuName();
    virtual void OnSwitchBaseItem();
    virtual void PopulateInventoryItemObj();
    virtual void RegisterMenuComponents();
    virtual void RepairSelectedItem();
    virtual void SetFilter();
    virtual void SetMouseRotation();
    virtual void ToggleItemEquipped();
    virtual void UpdateModSlotList();
    virtual void UpdateModChoiceList();
    virtual void GetRankSuffix();
    virtual bool QIgnoreRank();
};

struct UnkOwnerRef
{
    ExamineMenu** owner;
};


bool ExamineMenu_lambda_18a51ba4_operator_call(UnkOwnerRef* ref, ModSlot* arModChoiceData, BGSInventoryItem* arItem)
{
    uint32_t rank = 0;
    BGSInventoryItem::Stack* stack = arItem->stackData;
    do
    {
        if (!stack)
            break;
        rank = stack->extra->GetModRank();
        stack = stack->nextStack;
    } while (rank == 0);
    TESForm* object = arItem->object;
    return object->cFormType == 0x23 && (static_cast<uint8_t>(object->iFormFlags >> 7) & 1)
        && arModChoiceData->mod == static_cast<TESObjectMISC*>(object)->GetDefaultMod()
        && ((*ref->owner)->QIgnoreRank() || arModChoiceData->rank == rank);
}
}   // namespace ns_ExamineMenu_lambda_18a51ba4_operator_call

// @f4 0x140b25160  game/interface/menus/ExamineMenu.cpp:2595
uint32_t ExtraDataList_GetModRank(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t ExamineMenu_lambda_c3d4bfb4_operator_call(char* self, char* arExtra)
{
    uint32_t result1 = ExtraDataList_GetModRank(arExtra);
    char* value2 = *reinterpret_cast<char**>(self);
    *reinterpret_cast<uint32_t*>(value2) = result1;
    char* value3 = *reinterpret_cast<char**>(self);
    uint32_t value4 = *reinterpret_cast<uint32_t*>(value3);
    bool value5 = value4 <= 0;
    return value5;
}

// @f4 0x140b25200  game/interface/menus/ExamineMenu.cpp:2499
namespace ns_ExamineMenu_lambda_f301e35d_operator_call {
uint32_t ExtraDataList_GetModRank(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t ExamineMenu_lambda_f301e35d_operator_call(char* self, char* arExtra)
{
    uint32_t result1 = ExtraDataList_GetModRank(arExtra);
    char* value2 = *reinterpret_cast<char**>(self);
    *reinterpret_cast<uint32_t*>(value2) = result1;
    char* value3 = *reinterpret_cast<char**>(self);
    uint32_t value4 = *reinterpret_cast<uint32_t*>(value3);
    bool value5 = value4 <= 0;
    return value5;
}
}   // namespace ns_ExamineMenu_lambda_f301e35d_operator_call

// @f4 0x140b25240  game/interface/menus/ExamineMenu.cpp:2576
namespace ns_ExamineMenu_lambda_57a96029_operator_call {
uint32_t ExtraDataList_GetModRank(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t ExamineMenu_lambda_57a96029_operator_call(char* self, char* arExtra)
{
    uint32_t result1 = ExtraDataList_GetModRank(arExtra);
    char* value2 = *reinterpret_cast<char**>(self);
    *reinterpret_cast<uint32_t*>(value2) = result1;
    char* value3 = *reinterpret_cast<char**>(self);
    uint32_t value4 = *reinterpret_cast<uint32_t*>(value3);
    bool value5 = value4 <= 0;
    return value5;
}
}   // namespace ns_ExamineMenu_lambda_57a96029_operator_call

// @f4 0x140b256e0  game/interface/menus/ExamineMenu.cpp:3102
namespace ns_ExamineMenu_lambda_f844683a_operator_call {
// src: PC_PDB_2019 0x140b256e0 (<lambda_f844683a1127a03a96abebac2011ec45>::operator(), ExamineMenu.cpp; params arMod,
// __formal, acRank; local bfound). Lambdas get compiler-made names, so the closure is spelled out as a struct and the
// call operator keeps its address name. For each mod on the examined item that has a loose-mod item (and is not
// tagged with the default object keyword at 0xb18), gives the player that loose mod unless the item already
// carries the same mod at the same rank.

extern char MemoryManager_Instance_cbuffer[];          // the memory manager's storage
extern unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation fence

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

class TESBoundObject;
class TESObjectMISC;

// src: PC_PDB_2019 (BGSTypedKeywordValueArray<4>::HasKeyword)
template <int N>
class BGSTypedKeywordValueArray
{
public:
    bool HasKeyword(BGSKeyword* apKeyword) const;
};

namespace BGSMod
{
    namespace Attachment
    {
        // src: PC_PDB_2019 (BGSMod::Attachment::Mod::GetLooseMod)
        class Mod
        {
        public:
            TESObjectMISC* GetLooseMod() const;

            char unk00[0xb0];
            BGSTypedKeywordValueArray<4> kKeywords;   // b0
        };
    }
}

// src: PC_PDB_2019 (BGSDefaultObjectManager, BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance)
class BGSDefaultObjectManager
{
public:
    char unk000[0xb18];
    BGSKeyword* pModNoLooseModKeyword;   // b18 (reasoned name)
};


// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    ExtraDataList();
    ~ExtraDataList();

    static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

    void SetModRank(unsigned int auiRank);

    volatile long iRefCount;        // 00
    BSExtraData* pHead;             // 08
    BSExtraData** ppTail;           // 10
    unsigned char* pPresence;       // 18
    unsigned int uiLockOwner;       // 20
    volatile long iLockCount;       // 24
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount, BSTSmartPointer)
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->iRefCount);
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->iRefCount);
    }
    ~BSTSmartPointer()
    {
        if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
            delete pObject;
    }

    BSTSmartPointer& operator=(T* apObject)
    {
        if (pObject != apObject)
        {
            if (apObject)
                _InterlockedIncrement(&apObject->iRefCount);
            T* pOld = pObject;
            pObject = apObject;
            if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
                delete pOld;
        }
        return *this;
    }

    T* operator->() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (TESObjectREFR::AddInventoryItem)
class TESObjectREFR
{
public:
    void AddInventoryItem(TESBoundObject* apObject, BSTSmartPointer<ExtraDataList> aspExtra, unsigned int auiCount,
                          TESObjectREFR* apOldContainer, const INSTANCE_FILTER* apFilter, const TESObjectREFR* apNewContainer);
};

extern TESObjectREFR* pPlayer_2;   // the player

// Callback state of the mod walk: finds whether the item already has this mod at this rank.
struct HasModAtRankFunctor
{
    const BGSMod::Attachment::Mod& rMod;
    const unsigned char& rRank;
    bool& rbFound;
};

// Wrapper the mod walk builds around a callback (skip flag, callback).
struct ModIndexDataVisitor
{
    const bool& rbSkipDisabled;
    HasModAtRankFunctor& rFunctor;
};

struct ModIndexDataVisitorRef
{
    ModIndexDataVisitor& rVisitor;
};

// src: PC_PDB_2019 (BGSObjectInstanceExtra::ForEachModIndexData<lambda>)
class BGSObjectInstanceExtra
{
public:
    void ForEachModIndexData(ModIndexDataVisitorRef& arVisitor) const;

    void ForEachModIndexData(ModIndexDataVisitor& arVisitor) const
    {
        ModIndexDataVisitorRef kRef = { arVisitor };
        ForEachModIndexData(kRef);
    }

    void ForEachMod(HasModAtRankFunctor& aFunctor, bool abSkipDisabled = false) const
    {
        ModIndexDataVisitor kVisitor = { abSkipDisabled, aFunctor };
        ForEachModIndexData(kVisitor);
    }
};

namespace BSContainer
{
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct ExamineMenuAddLooseModFunctor
{
    BGSObjectInstanceExtra*& rpInstanceExtra;

    BSContainer::ForEachResult ExamineMenu_lambda_f844683a_operator_call(const BGSMod::Attachment::Mod& arMod, bool, unsigned char acRank) const throw();
};

BSContainer::ForEachResult ExamineMenuAddLooseModFunctor::ExamineMenu_lambda_f844683a_operator_call(const BGSMod::Attachment::Mod& arMod, bool, unsigned char acRank) const throw()
{
    bool bfound = false;
    TESObjectMISC* pLooseMod = arMod.GetLooseMod();
    if (pLooseMod && !arMod.kKeywords.HasKeyword(BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pModNoLooseModKeyword))
    {
        HasModAtRankFunctor kFunctor = { arMod, acRank, bfound };
        rpInstanceExtra->ForEachMod(kFunctor);
        if (!bfound)
        {
            BSTSmartPointer<ExtraDataList> spExtra;
            spExtra = new ExtraDataList;
            spExtra->SetModRank(acRank);
            pPlayer_2->AddInventoryItem((TESBoundObject*)pLooseMod, spExtra, 1, 0, 0, 0);
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_ExamineMenu_lambda_f844683a_operator_call

// @f4 0x140b258a0  game/interface/menus/ExamineMenu.cpp:3174
namespace ns_ExamineMenu_lambda_bbb8598a_operator_call {
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }

namespace BGSMod { namespace Attachment { class Mod; } }


class TESForm {
public:
    unsigned long long uiUnknown0;   // meaning unknown
    unsigned long long uiUnknown8;   // meaning unknown
    unsigned int uiFlags;
    unsigned short usUnknown14;      // meaning unknown
    unsigned short usUnknown16;      // meaning unknown
    unsigned short usUnknown18;      // meaning unknown
    unsigned char cFormType;

    bool IsFlagSet7() const { return (uiFlags >> 7) & 1; }  // flag name unknown
};

class TESBoundObject : public TESForm {};

class TESObjectMISC : public TESBoundObject {
public:
    BGSMod::Attachment::Mod* GetDefaultMod() const;
};

class BGSInventoryItem {
public:
    class Stack {
    public:
        unsigned long long uiUnknown0;   // meaning unknown
        unsigned long long uiUnknown8;   // meaning unknown
        Stack* spNextStack;
        ExtraDataList* spExtra;
    };

    TESBoundObject* pObject;
    Stack* pStackData;
};

// Layout guessed from the one use site; names are guesses.
struct WorkshopEntry {
    BGSMod::Attachment::Mod* pMod;
    unsigned long long uiUnknown8;   // meaning unknown
    unsigned long long uiUnknown10;   // meaning unknown
    unsigned long long uiUnknown18;   // meaning unknown
    unsigned long long uiUnknown20;   // meaning unknown
    unsigned long long uiUnknown28;   // meaning unknown
    unsigned char ucRank;
    unsigned char ucUnknown31;   // meaning unknown
    unsigned short usUnknown32;  // meaning unknown
    unsigned int uiUnknown34;    // meaning unknown
};

struct lambda_bbb8598a179371a9789aca7fa2c6737e;

class WorkbenchMenuBase {
    friend struct lambda_bbb8598a179371a9789aca7fa2c6737e;
public:
    unsigned long long uiUnknown0;   // meaning unknown
    unsigned long long uiUnknown8;   // meaning unknown
    unsigned long long uiUnknown10;   // meaning unknown
    unsigned long long uiUnknown18;   // meaning unknown
    unsigned long long uiUnknown20;   // meaning unknown
    unsigned long long uiUnknown28;   // meaning unknown
    unsigned long long uiUnknown30;   // meaning unknown
    unsigned long long uiUnknown38;   // meaning unknown
    unsigned long long uiUnknown40;   // meaning unknown
    unsigned long long uiUnknown48;   // meaning unknown
    unsigned long long uiUnknown50;   // meaning unknown
    unsigned long long uiUnknown58;   // meaning unknown
    unsigned long long uiUnknown60;   // meaning unknown
    unsigned long long uiUnknown68;   // meaning unknown
    unsigned long long uiUnknown70;   // meaning unknown
    unsigned long long uiUnknown78;   // meaning unknown
    unsigned long long uiUnknown80;   // meaning unknown
    unsigned long long uiUnknown88;   // meaning unknown
    unsigned long long uiUnknown90;   // meaning unknown
    unsigned long long uiUnknown98;   // meaning unknown
    unsigned long long uiUnknownA0;   // meaning unknown
    unsigned long long uiUnknownA8;   // meaning unknown
    unsigned long long uiUnknownB0;   // meaning unknown
    unsigned long long uiUnknownB8;   // meaning unknown
    unsigned long long uiUnknownC0;   // meaning unknown
    unsigned long long uiUnknownC8;   // meaning unknown
    unsigned long long uiUnknownD0;   // meaning unknown
    unsigned long long uiUnknownD8;   // meaning unknown
    unsigned long long uiUnknownE0;   // meaning unknown
    unsigned long long uiUnknownE8;   // meaning unknown
    unsigned long long uiUnknownF0;   // meaning unknown
    unsigned long long uiUnknownF8;   // meaning unknown
    unsigned long long uiUnknown100;   // meaning unknown
    unsigned long long uiUnknown108;   // meaning unknown
    unsigned long long uiUnknown110;   // meaning unknown
    unsigned long long uiUnknown118;   // meaning unknown
    unsigned long long uiUnknown120;   // meaning unknown
    unsigned long long uiUnknown128;   // meaning unknown
    unsigned long long uiUnknown130;   // meaning unknown
    unsigned long long uiUnknown138;   // meaning unknown
    unsigned long long uiUnknown140;   // meaning unknown
    unsigned long long uiUnknown148;   // meaning unknown
    unsigned long long uiUnknown150;   // meaning unknown
    unsigned long long uiUnknown158;   // meaning unknown
    unsigned long long uiUnknown160;   // meaning unknown
    unsigned long long uiUnknown168;   // meaning unknown
    unsigned long long uiUnknown170;   // meaning unknown
    unsigned long long uiUnknown178;   // meaning unknown
    unsigned long long uiUnknown180;   // meaning unknown
    unsigned long long uiUnknown188;   // meaning unknown
    unsigned long long uiUnknown190;   // meaning unknown
    unsigned long long uiUnknown198;   // meaning unknown
    unsigned long long uiUnknown1A0;   // meaning unknown
    unsigned long long uiUnknown1A8;   // meaning unknown
    unsigned long long uiUnknown1B0;   // meaning unknown
    unsigned long long uiUnknown1B8;   // meaning unknown
    unsigned long long uiUnknown1C0;   // meaning unknown
    unsigned long long uiUnknown1C8;   // meaning unknown
    unsigned long long uiUnknown1D0;   // meaning unknown
    unsigned long long uiUnknown1D8;   // meaning unknown
    unsigned long long uiUnknown1E0;   // meaning unknown
    unsigned long long uiUnknown1E8;   // meaning unknown
    unsigned long long uiUnknown1F0;   // meaning unknown
    unsigned long long uiUnknown1F8;   // meaning unknown
    unsigned long long uiUnknown200;   // meaning unknown
    unsigned long long uiUnknown208;   // meaning unknown
    unsigned long long uiUnknown210;   // meaning unknown
    unsigned long long uiUnknown218;   // meaning unknown
    unsigned long long uiUnknown220;   // meaning unknown
    unsigned long long uiUnknown228;   // meaning unknown
    unsigned long long uiUnknown230;   // meaning unknown
    unsigned long long uiUnknown238;   // meaning unknown
    unsigned long long uiUnknown240;   // meaning unknown
    unsigned long long uiUnknown248;   // meaning unknown
    unsigned long long uiUnknown250;   // meaning unknown
    unsigned long long uiUnknown258;   // meaning unknown
    unsigned long long uiUnknown260;   // meaning unknown
    unsigned long long uiUnknown268;   // meaning unknown
    unsigned long long uiUnknown270;   // meaning unknown
    unsigned long long uiUnknown278;   // meaning unknown
    unsigned long long uiUnknown280;   // meaning unknown
    unsigned long long uiUnknown288;   // meaning unknown
    unsigned long long uiUnknown290;   // meaning unknown
    unsigned long long uiUnknown298;   // meaning unknown
    unsigned long long uiUnknown2A0;   // meaning unknown
    unsigned long long uiUnknown2A8;   // meaning unknown
    unsigned long long uiUnknown2B0;   // meaning unknown
    unsigned long long uiUnknown2B8;   // meaning unknown
    unsigned long long uiUnknown2C0;   // meaning unknown
    unsigned long long uiUnknown2C8;   // meaning unknown
    WorkshopEntry* pEntriesA;
    unsigned long long uiUnknown2D8;   // meaning unknown
    unsigned long long uiUnknown2E0;   // meaning unknown
    unsigned int uiSelectedIndex;
protected:
    void RemoveItemFromWorkshopContainers(TESBoundObject* apItem, unsigned int auiRank);
};

struct lambda_bbb8598a179371a9789aca7fa2c6737e {
    WorkbenchMenuBase* pThis;
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const;
};

// src: PC_PDB_2019 0x140b258a0
BSContainer::ForEachResult lambda_bbb8598a179371a9789aca7fa2c6737e::operator()(const BGSInventoryItem& arItem) const
{
    TESBoundObject* pObject = arItem.pObject;
    BGSInventoryItem::Stack* pStack = arItem.pStackData;
    bool bRemoved = false;
    unsigned int uiRank = 0;

    while (uiRank == 0 && pStack) {
        uiRank = pStack->spExtra->GetModRank();
        pStack = pStack->spNextStack;
    }

    if (pObject->cFormType == 0x23 && pObject->IsFlagSet7()) {
        const WorkshopEntry& rEntry = pThis->pEntriesA[pThis->uiSelectedIndex];
        if (rEntry.pMod == static_cast<TESObjectMISC*>(pObject)->GetDefaultMod()
            && pThis->pEntriesA[pThis->uiSelectedIndex].ucRank == uiRank) {
            pThis->RemoveItemFromWorkshopContainers(pObject, 1);
            bRemoved = true;
        }
    }
    return bRemoved ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace ns_ExamineMenu_lambda_bbb8598a_operator_call

// @f4 0x140b25ac0  game/interface/menus/ExamineMenu.cpp:3182
namespace ns_ExamineMenu_lambda_a13df6d2_operator_call {
uint32_t ExtraDataList_GetModRank(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t ExamineMenu_lambda_a13df6d2_operator_call(char* self, char* arExtra)
{
    uint32_t result1 = ExtraDataList_GetModRank(arExtra);
    char* value2 = *reinterpret_cast<char**>(self);
    *reinterpret_cast<uint32_t*>(value2) = result1;
    char* value3 = *reinterpret_cast<char**>(self);
    uint32_t value4 = *reinterpret_cast<uint32_t*>(value3);
    bool value5 = value4 <= 0;
    return value5;
}
}   // namespace ns_ExamineMenu_lambda_a13df6d2_operator_call

// @f4 0x140b26070  game/interface/menus/ExamineMenu.cpp:3304
namespace ns_ExamineMenu_lambda_b0fc7712_operator_call {
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }
namespace Workshop { unsigned int AdjustComponentCount(bool abFlag, unsigned int auiCount); }

class TESBoundObject;

struct ComponentEntry
{
    ComponentEntry(const ComponentEntry& arRhs) : pComponent(arRhs.pComponent), uiCount(arRhs.uiCount) {}
    TESBoundObject* pComponent;
    uint32_t uiCount;
};

class ScrapHeap;
struct ComponentArray
{
    ComponentEntry* begin() { return uiSize == 0 ? 0 : pData; }
    ComponentEntry* end() { return uiSize == 0 ? 0 : pData + uiSize; }
    ScrapHeap* pHeap;
    ComponentEntry* pData;      // +0x08
    uint32_t uiCapacity;
    uint32_t uiPad;
    uint32_t uiSize;            // +0x18
};

struct InnerLambda
{
    TESBoundObject* const& rpObject;
    uint32_t& ruiRequired;
    uint32_t& ruiFound;
    void* const& rpOwner;
    BSContainer::ForEachResult ExamineMenu_lambda_b1e4a6d1_operator_call(ComponentEntry aEntry) const;
};

struct OuterLambda
{
    const bool& rbFlag;
    ComponentArray& rArray;
    void* const& rpOwner;
    BSContainer::ForEachResult ExamineMenu_lambda_b0fc7712_operator_call(TESBoundObject* apObject, uint32_t auiCount) const;
};

// Converts the requested count with the workshop rules, then lets the inner lambda consume components from the list
// until it reports that it is done.
// src: PC_PDB_2019 0x140b26070
BSContainer::ForEachResult OuterLambda::ExamineMenu_lambda_b0fc7712_operator_call(TESBoundObject* apForm, uint32_t auiCount) const
{
    auiCount = Workshop::AdjustComponentCount(rbFlag, auiCount);
    uint32_t required = 0;
    InnerLambda kInner = { apForm, auiCount, required, rpOwner };
    for (ComponentEntry& rEntry : rArray)
        if (kInner.ExamineMenu_lambda_b1e4a6d1_operator_call(rEntry) != BSContainer::kContinue)
            break;
    return BSContainer::kContinue;
}
}   // namespace ns_ExamineMenu_lambda_b0fc7712_operator_call

// @f4 0x140b26160  game/interface/menus/ExamineMenu.cpp:3365
namespace ns_ExamineMenu_lambda_549ee000_operator_call {
struct Obj { char pad[0x1a]; uint8_t type; char pad2[0x13d]; void* list; };
struct Item { void* key; uint32_t value; uint32_t pad; };
struct List {
    Item* data; uint32_t cap; uint32_t pad; uint32_t size;
    Item* begin() { return size == 0 ? 0 : data; }
    Item* end() { return size == 0 ? 0 : data + size; }
};
struct Ctx { void* a; void* b; void** ref; };

int ExamineMenu_lambda_702ac5f0_operator_call(Ctx* ctx, void* key, uint32_t value);

struct Owner {
    void* a; void* b;
    int ExamineMenu_lambda_549ee000_operator_call(Obj** ref);
};

int Owner::ExamineMenu_lambda_549ee000_operator_call(Obj** Object)
{
    Obj* obj = *Object;
    if (obj->type == 0x23) {
        List* list = (List*)obj->list;
        Ctx ctx;
        ctx.a = a;
        ctx.b = b;
        ctx.ref = (void**)Object;
        if (list) {
            Item* it = list->begin();
            Item* last = list->end();
            for (; it != last; ++it) {
                if (!ExamineMenu_lambda_702ac5f0_operator_call(&ctx, it->key, it->value))
                    break;
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_ExamineMenu_lambda_549ee000_operator_call

// @f4 0x140b26220  game/interface/menus/ExamineMenu.cpp:3388
namespace ns_ExamineMenu_lambda_5b5cf832_operator_call {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
    int m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
    uint8_t pad1b[0x7d];
    void* m98; // +0x98
};

struct Object3
{
    void* m0; // +0x0
};

void TESObjectREFR_AddInventoryItem(void*, void*, void*, int, __int64, __int64, __int64);

int ExamineMenu_lambda_5b5cf832_operator_call(Object3* apArg1, Object* apArg2)
{
    void* tmp;
    void* value;
    if (apArg2->m0 != 0 && apArg2->m0->m1a == 8)
    {
        value = apArg2->m0->m98;
    }
    else
    {
        value = 0;
    }
    void* value4 = value;
    if (value == 0)
    {
        if (apArg2->m0 == 0)
        {
            return BSContainer::Continue;
        }
        value4 = apArg2->m0;
    }
    void* value3 = apArg1->m0;
    tmp = 0;
    TESObjectREFR_AddInventoryItem(value3, value4, &tmp, apArg2->m8, 0, 0, 0);
    return BSContainer::Continue;
}
}   // namespace ns_ExamineMenu_lambda_5b5cf832_operator_call

// @f4 0x140b26300  game/interface/menus/ExamineMenu.cpp:3309
namespace ns_ExamineMenu_lambda_b1e4a6d1_operator_call {
template <class T1, class T2> struct BSTTuple {
  T1 first;
  T2 second;

  BSTTuple(const BSTTuple &other) : first(other.first), second(other.second) {}
  BSTTuple(const T1 &a, const T2 &b) : first(a), second(b) {}
};
namespace BGSTypedFormValuePair {
union SharedVal {
  unsigned int i;
  float f;
};
}
typedef BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> FormValueArray;
namespace BGSTypedFormValuePair {
unsigned int GetFormValue(FormValueArray *apPairs, const TESForm *apForm);
}

class TESObjectMISC : public TESForm {
public:
  unsigned char objectData[0x158 - sizeof(TESForm)];
  FormValueArray *pComponents;
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

typedef BSTTuple<TESForm *, unsigned int> ComponentCount;
typedef BSTArray<ComponentCount, BSTArrayHeapAllocator> ComponentCounts;

static inline void PushComponentCount(ComponentCounts &counts, TESForm *key, unsigned int count) {
  BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&counts);
  const unsigned int index = counts.AddUninitialized(functor, counts.capacity, sizeof(ComponentCount));
  new (static_cast<ComponentCount *>(counts.data) + index) ComponentCount(key, count);
}

static __forceinline void AddComponentCount(ComponentCounts &counts, TESForm *const &key, unsigned int count) {
  const unsigned int notFound = static_cast<unsigned int>(-1);
  unsigned int index = notFound;
  for (unsigned int i = 0; i < counts.size && index == notFound; ++i) {
    const auto &entry = ComponentCount(static_cast<ComponentCount *>(counts.data)[i]);
    const size_t &pos = i;
    if (entry.first == key)
      index = static_cast<unsigned int>(pos);
  }
  if (index != notFound)
    static_cast<ComponentCount *>(counts.data)[index].second += count;
  else if (count)
    PushComponentCount(counts, key, count);
}

// The callback reads the component, limit, running count and excess array through four captures.
struct lambda_b1e4a6d1034bd4eb0ac0de06d3c5c3ac {
  TESForm *&component;
  const unsigned int &limit;
  unsigned int &used;
  ComponentCounts &excess;
  BSContainer::ForEachResult operator()(const BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal> &Object) const;
};

// src: PC_PDB_2019 0x140b26300
BSContainer::ForEachResult lambda_b1e4a6d1034bd4eb0ac0de06d3c5c3ac::operator()(
    const BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal> &Object) const {
  unsigned int extra = 0;
  TESForm *form = Object.first;
  if (form->cFormType == 0x23) {
    const unsigned int value = BGSTypedFormValuePair::GetFormValue(static_cast<TESObjectMISC *>(form)->pComponents, component);
    if (value) {
      const unsigned int need = Object.second.i * value;
      if (limit - used >= need) {
        used += need;
      } else {
        extra = used - limit + need;
        used = limit;
      }
    }
    AddComponentCount(excess, component, extra);
  } else if (form->cFormType == 8) {
    if (limit - used >= Object.second.i) {
      used += Object.second.i;
    } else {
      extra = used - limit + Object.second.i;
      used = limit;
    }
    AddComponentCount(excess, component, extra);
  }
  return BSContainer::kContinue;
}
}   // namespace ns_ExamineMenu_lambda_b1e4a6d1_operator_call

// @f4 0x140b264c0  game/interface/menus/ExamineMenu.cpp:3369
namespace ns_ExamineMenu_lambda_702ac5f0_operator_call {
extern "C" const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

struct TESForm;

struct ExaminePart {
    TESForm* pForm;
    uint32_t uiCount;
    uint32_t pad;
};

struct ExaminePartList {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

struct AllocatorFunctor {
    const void* vftable;
    void* pAllocator;
    AllocatorFunctor(void* pAlloc) : vftable(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable), pAllocator(pAlloc) {}
};

struct ExaminePartContext {
    ExaminePartList** apCollected;
    ExaminePartList* pPartList;
    ExaminePart* pCurrentPart;

    int operator()(TESForm* apSourceComp, int aCount);
};

uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* pArray, const AllocatorFunctor& functor, uint32_t count, uint32_t elemSize);

// src: PC_PDB_2019 0x140b264c0
int ExaminePartContext::operator()(TESForm* apSourceComp, int aCount)
{
    ExaminePartList* pCollected = *apCollected;
    if (pCollected != NULL) {
        uint32_t uiSize = pCollected->base.size;
        ExaminePart* pEnd = NULL;
        ExaminePart* pEntry = NULL;
        if (uiSize != 0) {
            pEntry = (ExaminePart*)pCollected->alloc.data;
            pEnd = pEntry + uiSize;
        }
        bool bSameForm = false;
        for (ExaminePart* pIter = pEntry; pIter != pEnd; ++pIter) {
            bSameForm = pIter->pForm == apSourceComp;
            if (bSameForm) {
                break;
            }
        }
        if (bSameForm) {
            return 1;
        }
    }

    int iCount = aCount * pCurrentPart->uiCount;
    ExaminePartList* pList = pPartList;
    uint32_t uiIndex = BSTArrayBase_AddUninitialized(&pList->base, AllocatorFunctor(pList), pList->alloc.capacity, sizeof(ExaminePart));
    int iResult = 1;
    ExaminePart* pNewPart = (ExaminePart*)pList->alloc.data + uiIndex;
    if (pNewPart == NULL) {
        return iResult;
    }
    pNewPart->pForm = apSourceComp;
    pNewPart->uiCount = iCount;
    return iResult;
}
}   // namespace ns_ExamineMenu_lambda_702ac5f0_operator_call

// @f4 0x140b26640  game/interface/menus/ExamineMenu.cpp:3412
namespace ns_ExamineMenu_lambda_4606700b_operator_call {
void WorkbenchMenuBase_RemoveItemFromWorkshopContainers(char*, char*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t ExamineMenu_lambda_4606700b_operator_call(char* self, char* pObject)
{
    uint32_t v1 = *reinterpret_cast<uint32_t*>((pObject + 0x8));
    char* v2 = *reinterpret_cast<char**>(self);
    char* v3 = *reinterpret_cast<char**>(pObject);
    WorkbenchMenuBase_RemoveItemFromWorkshopContainers(v2, v3, v1);
    return BSContainer::Continue;
}
}   // namespace ns_ExamineMenu_lambda_4606700b_operator_call

// @f4 0x140b26680  game/interface/menus/ExamineMenu.cpp:3419
namespace ns_ExamineMenu_lambda_3b70e8c3_operator_call {
struct Target;
void WorkbenchMenuBase_QueueCraftingComponent(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int ExamineMenu_lambda_3b70e8c3_operator_call(Target** slot)
{
    WorkbenchMenuBase_QueueCraftingComponent(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_ExamineMenu_lambda_3b70e8c3_operator_call

// @f4 0x140b26ba0  game/interface/menus/ExamineMenu.cpp:3588
namespace ns_ExamineMenu_lambda_8ca1d11d_operator_call {
uint64_t BGSKeyword_GetTypedKeywordByIndex(uint32_t, uint32_t);

uint32_t ExamineMenu_lambda_8ca1d11d_operator_call(uint64_t self, uint64_t arMod)
{
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(arMod + 0xc0);
    const uint64_t callResult1 = BGSKeyword_GetTypedKeywordByIndex(BGSKeyword::AttachPoint, static_cast<uint32_t>(value1));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self);
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value3 + 0x460);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value3 + 0x440);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5 + ((static_cast<uint64_t>(value4) + static_cast<uint64_t>(value4)) * 8) + 0x8);
    if (!(callResult1 != value6)) {
        const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arMod + 0x10);
        if (!((static_cast<uint8_t>((value7 >> 7)) & 1) != 0)) {
            const uint64_t value8 = *reinterpret_cast<const uint64_t*>(self + 0x8);
            *reinterpret_cast<uint64_t*>(value8) = arMod;
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }
    return BSContainer::Continue;
}
}   // namespace ns_ExamineMenu_lambda_8ca1d11d_operator_call

// @f4 0x140b26c30  game/interface/menus/ExamineMenu.cpp:3599
namespace ns_ExamineMenu_lambda_f287a051_operator_call {
// src: PC_PDB_2019 0x140b26c30

extern int MemoryManager_Instance_uiinitFence;
extern char str_s;
extern char MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* pointer, bool flag);
int BSsprintf_char_uint64(void* buffer, uint64_t size, const char* format, ...);

struct BridgeI {
    virtual void GetPropertyCount() = 0;
    virtual void GetPropertyIndex() = 0;
    virtual void GetPropertyName() = 0;
    virtual const char* GetName(uint32_t flags) = 0;
    virtual void GetPropertyDisplayNameGS() = 0;
    virtual float GetValue(uint32_t flags) = 0;
};

struct SelectionHolder {
    void* selected;
};

struct Menu {
    SelectionHolder* selectionHolder;
    BridgeI** providerHolder;
    void* propertyArray;
};

struct ComparedObject {
    uint8_t GetPropertyCount[0x10];
    uint32_t flags;
};

union PropertyValue {
    uint32_t asUInt;
    int32_t asInt;
    float asFloat;
};

struct PropertyModInfo {
    PropertyValue value;
    uint32_t unk04;
    uint32_t flags;
};

struct BSStringT {
    char* data;
    uint16_t length;
};

void BSTTuple_ctor_BSStringT_char_1_ExamineMenu_2(void* tuple);
bool BSStringT_char_1_DynamicMemoryManagementPol_Set(void* str, const void* text, uint64_t length);
const char* BSFixedString_QString(const void* fixedString);
uint32_t BSTArray_Add_PropertyModInfo(void* array, const void* tuple);
void ExamineMenu_PropertyModInfo_dtor(void* info);

struct LocalPropertyInfo {
    uint8_t GetPropertyCount[0x10];
    BSStringT formatted;
    uint8_t GetPropertyDisplayNameGS[0x4];
    float value;
};

struct Tuple {
    BSStringT name;
    LocalPropertyInfo info;
};

struct FormatBuffer {
    uint16_t prefix;
    char text[0x102];
};

int ExamineMenu_lambda_f287a051_operator_call(Menu* menu, ComparedObject* apMod, PropertyModInfo* arppropMod)
{
    if (menu->selectionHolder->selected != 0 && apMod != menu->selectionHolder->selected)
        return BSContainer::Continue;
    if (apMod == 0)
        return BSContainer::Continue;
    uint8_t deletedFlag = apMod->flags >> 7;
    if (deletedFlag & 1)
        return BSContainer::Continue;
    if ((arppropMod->flags & 0xe000) == 0) {
        if (arppropMod->value.asUInt >= 0xffffffffu) {
            if (arppropMod->unk04 >= 0xffffffffu)
                return BSContainer::Continue;
        }
    }

    Tuple modInfo;
    BSTTuple_ctor_BSStringT_char_1_ExamineMenu_2(&modInfo);

    const char* name = (*menu->providerHolder)->GetName(arppropMod->flags & 0x7ff);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&modInfo, name, 0);

    float base = (*menu->providerHolder)->GetValue(arppropMod->flags & 0x7ff);
    uint32_t type = (arppropMod->flags >> 13) & 7;
    if (type == 1) {
        modInfo.info.value = base * arppropMod->value.asFloat;
    } else if (type == 0) {
        modInfo.info.value = (float)arppropMod->value.asInt * base;
    } else if (type == 3) {
        FormatBuffer pstring;
        pstring.prefix = 0;
        memset(pstring.text, 0, sizeof(pstring.text));
        const char* text = BSFixedString_QString(arppropMod);
        BSsprintf_char_uint64(&pstring, 0x104, &str_s, text);
        BSStringT_char_1_DynamicMemoryManagementPol_Set(&modInfo.info.formatted, &pstring, 0);
    } else {
        goto finish;
    }

    uint16_t nameLength = modInfo.name.length;
    uint32_t length = (nameLength == 0xffff) ? (uint32_t)strlen(modInfo.name.data) : (uint32_t)nameLength;
    if (length != 0)
        BSTArray_Add_PropertyModInfo(menu->propertyArray, &modInfo);

finish:
    ExamineMenu_PropertyModInfo_dtor(&modInfo.info);

    char* allocated = modInfo.name.data;
    if (allocated != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocated, false);
    }
    return BSContainer::Continue;
}
}   // namespace ns_ExamineMenu_lambda_f287a051_operator_call

// @f4 0x140b272e0  game/interface/menus/ExamineMenu.cpp:4083
namespace ns_ExamineMenu_lambda_62d768cb_operator_call {

template <class T>
class BSScrapArray {
public:
    T* data;
    unsigned int size;
    unsigned int capacity;
};


class BGSInventoryItem {
public:
    class Stack;
    Stack const* GetStackAt(unsigned int index) const;
};

namespace UIUtils {
bool ShouldShowModSlot(BGSKeyword const* keyword, BGSInventoryItem const* item,
                       BGSInventoryItem::Stack const* stack,
                       BSScrapArray<NiPointer<TESObjectREFR>> const& refs);
}

class FormRef {
public:
    unsigned int unk0;
    unsigned int unk4;
    unsigned int flags;
    unsigned int unkC;
    void* value;
};

class LambdaState {
public:
    bool* result;
    BGSInventoryItem** item;
    FormRef* form;
    BSScrapArray<NiPointer<TESObjectREFR>>* refs;
};

bool ExamineMenu_lambda_62d768cb_operator_call(LambdaState* self, BGSKeyword const* aKeyword) {
    FormRef* form = self->form;
    void* idPtr;
    if ((form->flags & 0x80000000u) != 0)
        idPtr = reinterpret_cast<char*>(form) + 0x10;
    else
        idPtr = form->value;
    unsigned short index = *static_cast<unsigned short*>(idPtr);

    BGSInventoryItem::Stack const* stack = (*self->item)->GetStackAt(index);

    bool show = UIUtils::ShouldShowModSlot(aKeyword, *self->item, stack, *self->refs);
    *self->result = show;
    return *self->result == 0;
}
}   // namespace ns_ExamineMenu_lambda_62d768cb_operator_call

// @f4 0x140b27370  game/interface/menus/ExamineMenu.cpp:4133
namespace ns_ExamineMenu_lambda_ff017d03_operator_call {
// The heap or local block of a BSTSmallArray: the top bit of the first word says the local buffer is in use.
// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage)
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    const void* QBuffer() const { return bLocal ? static_cast<const void*>(cLocal) : pHeap; }

    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad04;
    union
    {
        void* pHeap;
        char cLocal[N];
    };
};

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }

    // Index of the first element equal to the key, or -1.
    template <class K>
    uint32_t Find(const K& arKey) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        const uint32_t uiSize = size;
        for (uint32_t i = 0; i < uiSize && uiIndex == (uint32_t)-1; ++i)
        {
            if ((*this)[i] == arKey)
                uiIndex = i;
        }
        return uiIndex;
    }
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class BGSInventoryItem;

// src: PC_PDB_2019 (BGSInventoryInterface)
class BGSInventoryInterface
{
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& auiHandleID) const;
};

extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

// One row of an inventory list: the item's handle and the stacks it shows.
// src: PC_PDB_2019 (InventoryUserUIInterfaceEntry)
class InventoryUserUIInterfaceEntry
{
public:
    int GetFilterFlag() const;

    unsigned int uiHandleID;                                                                  // 0x00
    BSTArray<unsigned short, BSTSmallArrayHeapAllocator<sizeof(void*)> > StackIndices;      // 0x08
};

// The menu fields the callback reads.
class InventoryMenuData
{
public:
    char cMenuData[0x2f8];
    void* pPendingItem;               // 0x2f8
    char cMenuData2[0xf0];
    unsigned int uiItemHandleID;      // 0x3f0
    unsigned int uiStackIndex;        // 0x3f4
};

// The entry callback: takes the filter flag of the entry that shows the menu's item and stack.
// src: PC_PDB_2019 (<lambda_ff017d0328a708522381027773876886>, ExamineMenu.cpp)
class lambda_ff017d0328a708522381027773876886
{
public:
    BSContainer::ForEachResult ExamineMenu_lambda_ff017d03_operator_call(const InventoryUserUIInterfaceEntry& arEntry) const;

    InventoryMenuData* pMenu;
    int* piFilterFlag;
};

// src: PC_PDB_2019 0x140b27370
BSContainer::ForEachResult lambda_ff017d0328a708522381027773876886::ExamineMenu_lambda_ff017d03_operator_call(const InventoryUserUIInterfaceEntry& arEntry) const
{
    if (BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(arEntry.uiHandleID) && arEntry.uiHandleID == pMenu->uiItemHandleID
        && arEntry.StackIndices.Find(pMenu->uiStackIndex) != (uint32_t)-1 && !pMenu->pPendingItem)
    {
        *piFilterFlag = arEntry.GetFilterFlag();
    }
    return *piFilterFlag ? BSContainer::Stop : BSContainer::Continue;
}
}   // namespace ns_ExamineMenu_lambda_ff017d03_operator_call

// @f4 0x140b27430  game/interface/menus/ExamineMenu.cpp:4166
namespace ns_ExamineMenu_lambda_e1ec67da_operator_call {
void TESObjectREFR_AddInventoryItem(char*, char*, uint64_t*, uint32_t, uint64_t, uint64_t, uint64_t);
extern char* pPlayer_2;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t ExamineMenu_lambda_e1ec67da_operator_call(void* self, char* aItem)
{
    uint64_t l58;
    uint32_t v1 = *reinterpret_cast<uint32_t*>((aItem + 0x8));
    char* v2 = pPlayer_2;
    char* v3 = *reinterpret_cast<char**>(aItem);
    l58 = 0;
    TESObjectREFR_AddInventoryItem(v2, v3, &l58, v1, 0, 0, 0);
    return BSContainer::Continue;
}
}   // namespace ns_ExamineMenu_lambda_e1ec67da_operator_call

// @f4 0x140b27480  game/interface/menus/ExamineMenu.cpp:4171
namespace ns_ExamineMenu_lambda_e1ec67da_helper_func_cdecl {
void TESObjectREFR_AddInventoryItem(char*, char*, uint64_t*, uint32_t, uint64_t, uint64_t, uint64_t);
extern char* pPlayer_2;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t ExamineMenu_lambda_e1ec67da_helper_func_cdecl(char* aItem)
{
    uint64_t l50;
    uint32_t v1 = *reinterpret_cast<uint32_t*>((aItem + 0x8));
    char* v2 = *reinterpret_cast<char**>(aItem);
    char* v3 = pPlayer_2;
    l50 = 0;
    TESObjectREFR_AddInventoryItem(v3, v2, &l50, v1, 0, 0, 0);
    return BSContainer::Continue;
}
}   // namespace ns_ExamineMenu_lambda_e1ec67da_helper_func_cdecl

// @f4 0x140b27590  game/interface/menus/ExamineMenu.cpp:4270
namespace ns_ExamineMenu_lambda_f5a114ca_operator_call {
struct Self
{
    uint64_t m_uField0;
};

struct Pair { uint64_t a; uint64_t b; Pair() {} };

extern "C" void* BGSConstructibleObject_FindRecipe(void* a2);
extern "C" void BGSTypedFormValuePair_ForEachPair_lambda_e475e2b7(void* p, void* x);

int ExamineMenu_lambda_f5a114ca_operator_call(Self* self, void* arMod)
{
    void* r = BGSConstructibleObject_FindRecipe(arMod);
    if (r)
    {
        Pair tmp;
        tmp.a = self->m_uField0;
        BGSTypedFormValuePair_ForEachPair_lambda_e475e2b7(&tmp, *(void**)((char*)r + 0x50));
    }
    return BSContainer::Continue;
}
}   // namespace ns_ExamineMenu_lambda_f5a114ca_operator_call

// @f4 0x140b275f0  game/interface/menus/ExamineMenu.cpp:4294
namespace ns_ExamineMenu_lambda_97e1174e_operator_call {
class TESFile;
class TESForm {
public:
    virtual ~TESForm();
    TESFile** pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t usInGameFormFlags;
    uint8_t cFormType;

    static TESForm* GetFormByNumericID(uint32_t);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class BGSListForm : public TESForm {
public:
    BSTArray<TESForm*> arrayOfForms;
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

// The capture names and the item type are inferred from the form ID comparison.
class TESBoundObject : public TESForm {};

class BGSInventoryItem {
public:
    TESBoundObject* pObject;
};

struct lambda_97e1174ecee85f203e836bde3cd9e043 {
    BGSInventoryItem* const& item;
    bool& found;
    uint32_t& recipeID;

    BSContainer::ForEachResult operator()(uint32_t aCreatedItemID, uint32_t aRecipeID) const;
};

// src: PC_PDB_2019 0x140b275f0
BSContainer::ForEachResult lambda_97e1174ecee85f203e836bde3cd9e043::operator()(uint32_t aCreatedItemID, uint32_t aRecipeID) const
{
    const BGSListForm* list = static_cast<BGSListForm*>(TESForm::GetFormByNumericID(aCreatedItemID));
    BGSInventoryItem* const& selected = item;
    bool& matched = found;
    uint32_t& result = recipeID;
    const BSTArray<TESForm*>& forms = list->arrayOfForms;
    TESForm* const* first;
    if (forms.size == 0)
        first = 0;
    else
        first = static_cast<TESForm* const*>(forms.data);

    TESForm* const* last;
    if (forms.size == 0)
        last = 0;
    else
        last = static_cast<TESForm* const*>(forms.data) + forms.size;

    for (; first != last; ++first) {
        TESForm* form = *first;
        if (form->iFormID == selected->pObject->iFormID) {
            matched = true;
            result = aRecipeID;
        }
        if (matched)
            break;
    }
    return found ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace ns_ExamineMenu_lambda_97e1174e_operator_call

// @f4 0x140b276b0  game/interface/menus/ExamineMenu.cpp:4318
namespace ns_ExamineMenu_lambda_c6aa9396_operator_call {
struct TESForm;

struct CountEntry {
    TESForm* form;
    int32_t count;
    uint32_t unk0c;
};

struct CountList {
    CountEntry* begin() const { return size == 0 ? 0 : data; }
    CountEntry* end() const { return size == 0 ? 0 : data + size; }

    uint64_t unk00;
    CountEntry* data;
    uint64_t capacity;
    uint32_t size;
};

void BSTArray_Add_TESForm_uint(CountList* list, TESForm* form, int32_t count);

struct CountHolder {
    CountList* list;
};

struct CountVisitor {
    uint32_t ExamineMenu_lambda_c6aa9396_operator_call(TESForm* form, int32_t count);

    CountHolder* holder;
};

// Adds count to every entry for form, appending a new entry when there is none.
uint32_t CountVisitor::ExamineMenu_lambda_c6aa9396_operator_call(TESForm* apForm, int32_t auiCount) {
    CountHolder* target = holder;
    if (apForm && auiCount) {
        CountList* list = target->list;
        bool missing = true;
        for (CountEntry* it = list->begin(), *last = list->end(); it != last; ++it) {
            if (it->form == apForm) {
                it->count += auiCount;
                missing = false;
            }
        }
        if (missing) {
            BSTArray_Add_TESForm_uint(target->list, apForm, auiCount);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_ExamineMenu_lambda_c6aa9396_operator_call

// @f4 0x140b27740  game/interface/menus/ExamineMenu.cpp:4275
namespace ns_ExamineMenu_lambda_e475e2b7_operator_call {
// addr: 0x140b27740
// src: reasoned from PC_PDB_2019 0x140b27740
// <lambda_e475e2b74d475665d07d3ddc33e0a023>::operator()(apForm, aCount)

class TESForm;

struct Tuple
{
    TESForm* first;
    uint32_t second;
};

struct Array
{
    void* allocator;
    Tuple* data;
    uint32_t capacity;
    uint32_t pad_14;
    uint32_t size;
};

extern "C" uint32_t BSTArray_Add_TESForm_uint(Array* items, TESForm* apForm, uint32_t aCount);

struct Closure
{
    Array** items;
};

uint32_t ExamineMenu_lambda_e475e2b7_operator_call(Closure* self, TESForm* apForm, uint32_t aCount)
{
    Array*& items = *self->items;

    if (apForm && aCount)
    {
        Array* arr = items;
        bool notFound = true;
        Tuple* it = 0;
        if (arr->size) it = arr->data;
        Tuple* last = 0;
        if (arr->size) last = arr->data + arr->size;
        for (; it != last; ++it)
        {
            if (it->first == apForm)
            {
                it->second += aCount;
                notFound = false;
            }
        }
        if (notFound)
            BSTArray_Add_TESForm_uint(items, apForm, aCount);
    }
    return BSContainer::Continue;
}
}   // namespace ns_ExamineMenu_lambda_e475e2b7_operator_call

// @f4 0x140b27aa0  game/interface/menus/ExamineMenu.cpp:4642
namespace ns_ExamineMenu_lambda_72e8bcd3_operator_call {
// src: PDB layouts for WorkbenchMenuBase::ModChoiceData, BGSMod::Attachment::Mod,
// BGSConstructibleObject (pRequiredItemA at +0x50) and TESFullName (GetFullName at +0x20/+0x40 in Mod).
extern "C" int strcmp(const char* left, const char* right);



class TESBoundObject
{
};

class TESObjectMISC : public TESBoundObject
{
};


namespace BGSMod
{
    namespace Attachment
    {
        class Mod : public TESForm, public TESFullName
        {
        public:
            TESObjectMISC* GetLooseMod() const;
        };
    }
}

class ExtraDataList
{
public:
    ExtraDataList();
    char pad_0000[0x28];
};

struct Record
{
    char bytes[0x28];
};

void ClearEmbeddedList(Record* apRecord);

namespace BGSInventoryItemUtils
{
    int GetInventoryValue(TESBoundObject* apObject, const ExtraDataList& aExtraDataList);
}

class WorkbenchMenuBase
{
public:
    struct ModChoiceData
    {
        union
        {
            BGSMod::Attachment::Mod* pMod;
            TESBoundObject* pObj;
        };
        const BGSConstructibleObject* pRecipe;    // 0x8
        char pad_0010[0x20];
        unsigned char cRank;                      // 0x30
        unsigned char Index;                      // 0x31
        char pad_0032[6];
    };
};

// Compares two mod choices for sorting: choices without a recipe sort first, and
// a missing/loose recipe requirement, inventory value, full name and rank break ties.
// Single-exit form (library L0808): every path assigns result and shares one return.
int ExamineMenu_lambda_72e8bcd3_operator_call(void* sortFunctor, const WorkbenchMenuBase::ModChoiceData* pitem1, const WorkbenchMenuBase::ModChoiceData* pitem2)
{
    (void)sortFunctor;
    int result = 0;
    if (!pitem1->pRecipe)
        result = -1;
    else if (!pitem2->pRecipe)
        result = 1;
    else
    {
        BGSMod::Attachment::Mod* leftMod = pitem1->pMod;
        BGSMod::Attachment::Mod* rightMod = pitem2->pMod;
        if (leftMod && rightMod)
        {
            bool leftNoRequiredItems = pitem1->pRecipe->pRequiredItemA == nullptr;
            bool rightNoRequiredItems = pitem2->pRecipe->pRequiredItemA == nullptr;
            if (leftNoRequiredItems != rightNoRequiredItems)
                result = leftNoRequiredItems ? -1 : 1;
            else
            {
                TESObjectMISC* leftLooseMod = leftMod->GetLooseMod();
                TESObjectMISC* rightLooseMod = rightMod->GetLooseMod();

                ExtraDataList extra;
                int leftInventoryValue = BGSInventoryItemUtils::GetInventoryValue(leftLooseMod, extra);
                int rightInventoryValue = BGSInventoryItemUtils::GetInventoryValue(rightLooseMod, extra);

                if (leftLooseMod && rightLooseMod && leftInventoryValue != rightInventoryValue)
                    result = leftInventoryValue > rightInventoryValue;
                else
                {
                    const char* rightName = rightMod->GetFullName();
                    const char* leftName = leftMod->GetFullName();
                    result = strcmp(leftName, rightName);
                    if (!result && pitem1->cRank != pitem2->cRank)
                        result = pitem1->cRank > pitem2->cRank ? 1 : -1;
                }
                ClearEmbeddedList(reinterpret_cast<Record*>(&extra));
            }
        }
    }
    return result;
}
}   // namespace ns_ExamineMenu_lambda_72e8bcd3_operator_call

// @f4 0x140b27c60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ExamineMenu_lambda_c852bc8b_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool ExamineMenu_lambda_c852bc8b_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_ExamineMenu_lambda_c852bc8b_operator_call

// @f4 0x140b27ce0  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool ExamineMenu_lambda_62da5182_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *value, *key);
    }
    return false;
}

// @f4 0x140b27d60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ExamineMenu_lambda_a8a1aecf_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool ExamineMenu_lambda_a8a1aecf_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiTexture(&BSTSingletonSDMBase_pinstanceS_BSTextureDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_ExamineMenu_lambda_a8a1aecf_operator_call

// @f4 0x140b27de0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ExamineMenu_lambda_1820dcb1_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool ExamineMenu_lambda_1820dcb1_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSShaderData(&BSTSingletonSDMBase_pinstanceS_BSMaterialDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_ExamineMenu_lambda_1820dcb1_operator_call

// @f4 0x140b27e60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ExamineMenu_lambda_72f604ab_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool ExamineMenu_lambda_72f604ab_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_ExamineMenu_lambda_72f604ab_operator_call

// @f4 0x140b27ef0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ExamineMenu_lambda_c53d70e7_operator_call {
// The global table that owns object registrations.  src: modding community
extern "C" void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

// Adds an object to one of the table's sub-tables.  src: reasoned name from the call site
extern "C" void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* table, void* object);

struct TrackedObject {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

struct TrackedObjectHandle {
    TrackedObject* object;
};

// Registers the object when its category bits name one of the two tracked groups.
// src: no RTTI descriptor or string binds to this address; placeholder name.
bool ExamineMenu_lambda_c53d70e7_operator_call(void* unused, TrackedObjectHandle* aHandle)
{
    TrackedObject* object = aHandle->object;
    void* table = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t flags = object->flags;
    uint32_t category = flags & 0x70000000u;
    if (category == 0x10000000u || category == 0x20000000u) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB((char*)table + 0x100, object);
        return object->flags || true;
    }
    return true;
}
}   // namespace ns_ExamineMenu_lambda_c53d70e7_operator_call

// @f4 0x140b27f40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ExamineMenu_lambda_c53d70e7_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ExamineMenu_lambda_c53d70e7_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_ExamineMenu_lambda_c53d70e7_helper_func_cdecl

// @f4 0x140b27fa0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ExamineMenu_lambda_ad6b0286_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool ExamineMenu_lambda_ad6b0286_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_ExamineMenu_lambda_ad6b0286_operator_call

// @f4 0x140b27ff0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ExamineMenu_lambda_ad6b0286_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ExamineMenu_lambda_ad6b0286_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_ExamineMenu_lambda_ad6b0286_helper_func_cdecl

// @f4 0x140b28050  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ExamineMenu_lambda_12cfeae7_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool ExamineMenu_lambda_12cfeae7_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_ExamineMenu_lambda_12cfeae7_operator_call

// @f4 0x140b28070  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ExamineMenu_lambda_12cfeae7_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool ExamineMenu_lambda_12cfeae7_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_ExamineMenu_lambda_12cfeae7_helper_func_cdecl

// @f4 0x140b280a0  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool ExamineMenu_lambda_484e29d5_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, handle);
    return true;
}

// @f4 0x140b280c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ExamineMenu_lambda_484e29d5_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool ExamineMenu_lambda_484e29d5_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_ExamineMenu_lambda_484e29d5_helper_func_cdecl

// @f4 0x140b28110  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ExamineMenu_lambda_54a342da_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ExamineMenu_lambda_54a342da_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ExamineMenu_lambda_54a342da_operator_call

// @f4 0x140b28130  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ExamineMenu_lambda_54a342da_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool ExamineMenu_lambda_54a342da_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ExamineMenu_lambda_54a342da_helper_func_cdecl

// @f4 0x140b28210  shared/extradata/BGSObjectInstanceExtra.h:177
namespace ns_ExamineMenu_lambda_6d6d9cbf_operator_call {
// addr: 0x140b28210
// src: PC_PDB_2019 0x140b28210
// src: public symbol name, PC_PDB_2019 0x140b28210

// object returned by the typed form lookup
struct ExamineObject;

// captured result slot and target
struct ExamineModRef
{
    ExamineObject** ppObject;
    void* pTarget;
};

// lambda capture block
struct ExamineModLambda
{
    bool* pbSkipFlagged;
    ExamineModRef* pRef;
};

// BGSMod::Attachment::Mod
struct ExamineModForm
{
    char pad00[0x10];
    unsigned int uiFlags;
};

struct ExamineModData
{
    char pad00[6];
    bool bDisabled;
};

ExamineObject* TESForm_GetFormComponent_2(ExamineModForm* apForm, unsigned int auiType);
void BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_aaf486ae(void* apList, void* apTarget);

// <lambda_6d6d9cbf46f7d86caf9d7066ab247924>::operator()
int ExamineMenu_lambda_6d6d9cbf_operator_call(ExamineModLambda* apThis, ExamineModForm* arMod, ExamineModData* arData)
{
    if (!arData->bDisabled && (!*apThis->pbSkipFlagged || !((unsigned char)(arMod->uiFlags >> 7) & 1)))
    {
        ExamineModRef* pRef = apThis->pRef;
        *pRef->ppObject = TESForm_GetFormComponent_2(arMod, 0x41505041);
        ExamineObject* pObject = *pRef->ppObject;
        if (pObject)
        {
            BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_aaf486ae((char*)pObject + 8, pRef->pTarget);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_ExamineMenu_lambda_6d6d9cbf_operator_call

// @f4 0x140b28780  shared/extradata/BGSObjectInstanceExtra.h:177
namespace ns_ExamineMenu_lambda_3ee71ab6_operator_call {
uint64_t BGSKeyword_GetTypedKeywordByIndex(uint32_t kind, uint16_t index);

struct Form {
    // Whether bit 7 of the flags is set.
    bool HasFlag7() const { return (flags >> 7) & 1; }

    uint64_t unk00;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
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
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint16_t index;
};

struct Extra {
    uint32_t unk00;
    uint16_t unk04;
    bool skip;
};

struct TableEntry {
    uint64_t first;
    uint64_t second;
};

struct Owner {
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
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    TableEntry* table;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint32_t current;
};

// Stops at the first form whose handle is the owner's current table entry and whose flag 7 is clear.
struct MatchCurrent {
    uint32_t operator()(Form* form) const
    {
        uint64_t handle = BGSKeyword_GetTypedKeywordByIndex(2, form->index);
        if (handle == owner->table[owner->current].second && !form->HasFlag7()) {
            *result = form;
            return 0;
        }
        return 1;
    }

    Owner* owner;
    Form** result;
};

// Passes the forms that are not skipped on to the inner visitor.
struct FilterSkipped {
    uint32_t ExamineMenu_lambda_3ee71ab6_operator_call(Form* form, Extra* extra) const;

    bool* skipFlagged;
    MatchCurrent* inner;
};

// Visits one form: skipped entries, and flagged forms when those are excluded, continue the walk (1); otherwise the
// inner visitor decides, returning 0 to stop once it has found its form.
uint32_t FilterSkipped::ExamineMenu_lambda_3ee71ab6_operator_call(Form* arMod, Extra* arData) const
{
    uint32_t result = 1;
    if (!arData->skip && (!*skipFlagged || !arMod->HasFlag7())) {
        result = (*inner)(arMod);
    }
    return result;
}
}   // namespace ns_ExamineMenu_lambda_3ee71ab6_operator_call

// @f4 0x140b289a0  shared/extradata/BGSObjectInstanceExtra.h:289
namespace ns_ExamineMenu_lambda_4b558d91_operator_call {
extern "C" void BGSMod_Container_ForEachPropertyMod_lambda_220f705a(void* self, void* param);

struct TESObjectARMO_lambda_f59740d4_operator_call_Struct
{
    uint8_t* unk00;
    uint8_t* unk08;
    void** unk10;
    uint8_t* unk18;
    void* unk20;
};

extern "C" int32_t ExamineMenu_lambda_4b558d91_operator_call(TESObjectARMO_lambda_f59740d4_operator_call_Struct* self, uint8_t* arMod, void* param_r8, uint8_t acRank)
{
    if (*self->unk00 != 0)
    {
        uint8_t val = *self->unk08;
        if (arMod[0xc5] != val)
        {
            return BSContainer::Continue;
        }
    }

    *self->unk10 = arMod;
    *self->unk18 = acRank;
    BGSMod_Container_ForEachPropertyMod_lambda_220f705a(arMod + 0x88, self->unk20);
    *self->unk10 = nullptr;
    *self->unk18 = 1;
    return BSContainer::Continue;
}
}   // namespace ns_ExamineMenu_lambda_4b558d91_operator_call

// @f4 0x140b28b70  shared/extradata/BGSObjectInstanceExtra.h:190
namespace ns_ExamineMenu_lambda_069e705c_operator_call {
struct Form
{
    char pad00[0x10];
    uint32_t flags;             // 0x10

    bool IsFlag7Set() const { return (flags >> 7) & 1; }
};

struct Info
{
    char pad00[0x6];
    bool skip;                  // 0x06
};

struct Found
{
    char pad00[0x50];
    void* value;                // 0x50
};

struct LocalVisitor
{
    bool* filterFlagged;        // 0x00
    void** target;              // 0x08
};

Found* BGSConstructibleObject_FindRecipe(Form* form);
void BGSTypedFormValuePair_ForEachPair_lambda_e475e2b7(void** target, void* value);

// Visitor: for entries not marked skip (and, when filtering, forms without flag bit 7), passes the found
// value to BGSTypedFormValuePair_ForEachPair_lambda_e475e2b7 with a copy of the target. Always continues.
int ExamineMenu_lambda_069e705c_operator_call(LocalVisitor* visitor, Form* arMod, Info* info)
{
    if (!info->skip)
    {
        if (!*visitor->filterFlagged || !arMod->IsFlag7Set())
        {
            void** target = visitor->target;
            Found* found = BGSConstructibleObject_FindRecipe(arMod);
            if (found)
            {
                void* copy = *target;
                BGSTypedFormValuePair_ForEachPair_lambda_e475e2b7(&copy, found->value);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_ExamineMenu_lambda_069e705c_operator_call

// @f4 0x140b28be0  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_ExamineMenu_lambda_7d93f1b6_operator_call {
uint64_t BGSObjectInstanceExtra_GetModFromID(uint32_t);
uint64_t TESForm_GetFormComponent_2(uint64_t, uint32_t, uint64_t);
uint64_t BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_aaf486ae(uint64_t, uint64_t);

uint32_t ExamineMenu_lambda_7d93f1b6_operator_call(uint64_t self, uint64_t arData)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arData);
    const uint64_t callResult1 = BGSObjectInstanceExtra_GetModFromID(value1);
    if (!(callResult1 == 0)) {
        const uint8_t value3 = *reinterpret_cast<const uint8_t*>(arData + 0x6);
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self);
        if (!(value3 != 0)) {
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4);
            const uint8_t value6 = *reinterpret_cast<const uint8_t*>(value5);
            if (!(value6 == 0)) {
                const uint32_t value7 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x10);
                if (!((static_cast<uint8_t>((value7 >> 7)) & 1) != 0)) {
                    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value4 + 0x8);
                    const uint64_t callResult2 = TESForm_GetFormComponent_2(callResult1, 0x41505041, value4);
                    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(value8);
                    *reinterpret_cast<uint64_t*>(value10) = callResult2;
                    const uint64_t value12 = *reinterpret_cast<const uint64_t*>(value8);
                    const uint64_t value13 = *reinterpret_cast<const uint64_t*>(value12);
                    if (!(value13 == 0)) {
                        const uint64_t value14 = *reinterpret_cast<const uint64_t*>(value8 + 0x8);
                        const uint64_t callResult3 = BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_aaf486ae((value13 + 8), value14);
                        return BSContainer::Continue;
                    }
                    return BSContainer::Continue;
                }
                return BSContainer::Continue;
            }
            const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value4 + 0x8);
            const uint64_t callResult2 = TESForm_GetFormComponent_2(callResult1, 0x41505041, value4);
            const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value7);
            *reinterpret_cast<uint64_t*>(value9) = callResult2;
            const uint64_t value11 = *reinterpret_cast<const uint64_t*>(value7);
            const uint64_t value12 = *reinterpret_cast<const uint64_t*>(value11);
            if (!(value12 == 0)) {
                const uint64_t value13 = *reinterpret_cast<const uint64_t*>(value7 + 0x8);
                const uint64_t callResult3 = BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_aaf486ae((value12 + 8), value13);
                return BSContainer::Continue;
            }
            return BSContainer::Continue;
        }
        return BSContainer::Continue;
    }
    return BSContainer::Continue;
}
}   // namespace ns_ExamineMenu_lambda_7d93f1b6_operator_call

// @f4 0x140b28c70  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_ExamineMenu_lambda_a687f2d4_operator_call {
// addr: 0x140333c40
// src: reasoned

struct TESForm
{
    void* vtable;
    uint8_t unk08[8];
    uint32_t flags;
    uint32_t formID;

    bool IsFlagged() const { return (flags >> 7) & 1; }
};

TESForm* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct Entry
{
    uint32_t formID;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target
{
    int ExamineMenu_lambda_26b7e685_operator_call(TESForm* form, uint8_t value, uint8_t);
};

struct VisitContext
{
    bool* skipFlagged;
    Target* target;

    int Visit(TESForm* form, const Entry* entry)
    {
        int result = 1;
        if (!entry->unk06 && (!*skipFlagged || !form->IsFlagged()))
            result = target->ExamineMenu_lambda_26b7e685_operator_call(form, entry->unk04, entry->unk05);
        return result;
    }
};

struct EntryVisitor
{
    VisitContext* context;

    int ExamineMenu_lambda_a687f2d4_operator_call(const Entry* entry);
};

int EntryVisitor::ExamineMenu_lambda_a687f2d4_operator_call(const Entry* arData)
{
    int result = 1;
    TESForm* form = BGSObjectInstanceExtra_GetModFromID(arData->formID);
    if (form)
        result = context->Visit(form, arData);
    return result;
}
}   // namespace ns_ExamineMenu_lambda_a687f2d4_operator_call

// @f4 0x140b28d00  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_ExamineMenu_lambda_ad144527_operator_call {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct Entry
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target;

int32_t ExamineMenu_lambda_581455a5_operator_call(Target* target, LookupForm* form, bool option, uint8_t);

struct VisitContext
{
    bool* filtered;
    Target* target;

    int32_t Visit(LookupForm* form, const Entry* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = ExamineMenu_lambda_581455a5_operator_call(target, form, entry->unk04, entry->unk05);
        return result;
    }
};

struct EntryVisitor
{
    VisitContext* context;

    int32_t ExamineMenu_lambda_ad144527_operator_call(const Entry* entry);
};

int32_t EntryVisitor::ExamineMenu_lambda_ad144527_operator_call(const Entry* arData)
{
    int32_t result = 1;
    LookupForm* form = BGSObjectInstanceExtra_GetModFromID(arData->formID);
    if (form)
        result = context->Visit(form, arData);
    return result;
}
}   // namespace ns_ExamineMenu_lambda_ad144527_operator_call

// @f4 0x140b28d90  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_ExamineMenu_lambda_ba38413a_operator_call {
uint64_t BGSObjectInstanceExtra_GetModFromID(uint32_t);

struct ObservedLayout2 {
    uint32_t field0;
    uint8_t field4;
    uint8_t field5;
    uint8_t field6;
};

uint32_t ExamineMenu_lambda_ba38413a_operator_call(uint64_t self, const ObservedLayout2* arData)
{
    const uint32_t value131 = arData->field0;
    const uint64_t callResult181 = BGSObjectInstanceExtra_GetModFromID(value131);
    if (!(callResult181 == 0)) {
        const uint8_t value311 = arData->field6;
        const uint64_t value351 = *reinterpret_cast<const uint64_t*>(self);
        if (!(value311 != 0)) {
            const uint64_t value401 = *reinterpret_cast<const uint64_t*>(value351);
            const uint8_t value431 = *reinterpret_cast<const uint8_t*>(value401);
            if (!(value431 == 0)) {
                const uint32_t value481 = *reinterpret_cast<const uint32_t*>(callResult181 + 0x10);
                if (!((static_cast<uint8_t>((value481 >> 7)) & 1) != 0)) {
                    const uint64_t value591 = *reinterpret_cast<const uint64_t*>(value351 + 0x8);
                    const uint64_t value631 = *reinterpret_cast<const uint64_t*>(value591);
                    const uint64_t value661 = *reinterpret_cast<const uint64_t*>(value631);
                    if (!(callResult181 != value661)) {
                        const uint64_t value711 = *reinterpret_cast<const uint64_t*>(value591 + 0x8);
                        const uint8_t value751 = *reinterpret_cast<const uint8_t*>(value711);
                        const uint8_t value781 = arData->field5;
                        if (!(value781 != static_cast<uint8_t>(static_cast<uint32_t>(value751)))) {
                            const uint64_t value831 = *reinterpret_cast<const uint64_t*>(value591 + 0x10);
                            const uint8_t value871 = *reinterpret_cast<const uint8_t*>(value831 + 0x31);
                            const uint8_t value911 = arData->field4;
                            if (!(value911 == static_cast<uint8_t>(static_cast<uint32_t>(value871)))) {
                                if (!(static_cast<uint8_t>(static_cast<uint32_t>(value871)) != 0xff)) {
                                    const uint64_t value1011 = *reinterpret_cast<const uint64_t*>(value591 + 0x20);
                                    const uint64_t value1051 = *reinterpret_cast<const uint64_t*>(value591 + 0x18);
                                    const uint32_t value1091 = *reinterpret_cast<const uint32_t*>(value1011);
                                    *reinterpret_cast<uint32_t*>(value1051) = value1091;
                                    const uint64_t value1131 = *reinterpret_cast<const uint64_t*>(value591 + 0x28);
                                    *reinterpret_cast<uint8_t*>(value1131) = 1;
                                }
                            } else {
                                const uint64_t value1011 = *reinterpret_cast<const uint64_t*>(value591 + 0x20);
                                const uint64_t value1051 = *reinterpret_cast<const uint64_t*>(value591 + 0x18);
                                const uint32_t value1091 = *reinterpret_cast<const uint32_t*>(value1011);
                                *reinterpret_cast<uint32_t*>(value1051) = value1091;
                                const uint64_t value1131 = *reinterpret_cast<const uint64_t*>(value591 + 0x28);
                                *reinterpret_cast<uint8_t*>(value1131) = 1;
                            }
                        }
                    }
                }
            } else {
                const uint64_t value591 = *reinterpret_cast<const uint64_t*>(value351 + 0x8);
                const uint64_t value631 = *reinterpret_cast<const uint64_t*>(value591);
                const uint64_t value661 = *reinterpret_cast<const uint64_t*>(value631);
                if (!(callResult181 != value661)) {
                    const uint64_t value711 = *reinterpret_cast<const uint64_t*>(value591 + 0x8);
                    const uint8_t value751 = *reinterpret_cast<const uint8_t*>(value711);
                    const uint8_t value781 = arData->field5;
                    if (!(value781 != static_cast<uint8_t>(static_cast<uint32_t>(value751)))) {
                        const uint64_t value831 = *reinterpret_cast<const uint64_t*>(value591 + 0x10);
                        const uint8_t value871 = *reinterpret_cast<const uint8_t*>(value831 + 0x31);
                        const uint8_t value911 = arData->field4;
                        if (!(value911 == static_cast<uint8_t>(static_cast<uint32_t>(value871)))) {
                            if (!(static_cast<uint8_t>(static_cast<uint32_t>(value871)) != 0xff)) {
                                const uint64_t value1011 = *reinterpret_cast<const uint64_t*>(value591 + 0x20);
                                const uint64_t value1051 = *reinterpret_cast<const uint64_t*>(value591 + 0x18);
                                const uint32_t value1091 = *reinterpret_cast<const uint32_t*>(value1011);
                                *reinterpret_cast<uint32_t*>(value1051) = value1091;
                                const uint64_t value1131 = *reinterpret_cast<const uint64_t*>(value591 + 0x28);
                                *reinterpret_cast<uint8_t*>(value1131) = 1;
                            }
                        } else {
                            const uint64_t value1011 = *reinterpret_cast<const uint64_t*>(value591 + 0x20);
                            const uint64_t value1051 = *reinterpret_cast<const uint64_t*>(value591 + 0x18);
                            const uint32_t value1091 = *reinterpret_cast<const uint32_t*>(value1011);
                            *reinterpret_cast<uint32_t*>(value1051) = value1091;
                            const uint64_t value1131 = *reinterpret_cast<const uint64_t*>(value591 + 0x28);
                            *reinterpret_cast<uint8_t*>(value1131) = 1;
                        }
                    }
                }
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_ExamineMenu_lambda_ba38413a_operator_call

// @f4 0x140b28e30  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_ExamineMenu_lambda_1107c60e_operator_call {
// Looks up the object for an id.  src: traced callee
extern "C" void* BGSObjectInstanceExtra_GetModFromID(uint32_t id);

// The parameter block: an id and two single-byte flags.  src: reasoned name
struct LookupParam {
    uint32_t id;       // 0x00
    uint8_t pad04;     // 0x04
    uint8_t field5;    // 0x05
    uint8_t field6;    // 0x06
};

// A byte flag reached through a chain of pointers.  src: reasoned name
struct FlagByte {
    uint8_t value;  // 0x00
};

// The first link of the chain.  src: reasoned name
struct ChainHead {
    FlagByte* flag;    // 0x00
    void* tail;        // 0x08
};

// The object whose fields are updated once the checks pass.  src: reasoned name
struct ChainTail {
    void** object;       // 0x00
    uint8_t* tag;        // 0x08
    uint32_t* out;       // 0x10
    uint32_t* value;     // 0x18
    uint8_t* result;     // 0x20
};

// The owner holding the chain head.  src: reasoned name
struct ChainOwner {
    ChainHead* head;  // 0x00
};

// The looked-up object: the state word at 0x10 carries the checked bit.
// src: reasoned name
struct LookupObject {
    uint8_t pad00[0x10];
    uint32_t state;  // 0x10
};

// Performs the lookup and copies the result out when the checks pass.
// src: reasoned name
int32_t ExamineMenu_lambda_1107c60e_operator_call(ChainOwner* self, LookupParam* arData)
{
    LookupObject* object = (LookupObject*)BGSObjectInstanceExtra_GetModFromID(arData->id);
    if (object != NULL) {
        ChainHead* head = self->head;
        if (arData->field6 == 0) {
            bool bit = ((object->state >> 7) & 1) != 0;
            if (head->flag->value != 0) {
                if (bit)
                    return BSContainer::Continue;
            }

            ChainTail* tail = (ChainTail*)head->tail;
            if (object != (LookupObject*)*tail->object)
                return BSContainer::Continue;
            if (arData->field5 != *tail->tag)
                return BSContainer::Continue;

            *tail->out = *tail->value;
            *tail->result = 1;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_ExamineMenu_lambda_1107c60e_operator_call

// @f4 0x140b28ec0  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_ExamineMenu_lambda_e785bbf9_operator_call {
// addr: 0x140333c40
// src: reasoned

struct TESForm
{
    void* vtable;
    uint8_t unk08[8];
    uint32_t flags;
    uint32_t formID;

    bool IsFlagged() const { return (flags >> 7) & 1; }
};

TESForm* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct Entry
{
    uint32_t formID;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target
{
    int ExamineMenu_lambda_f844683a_operator_call(TESForm* form, uint8_t value, uint8_t);
};

struct VisitContext
{
    bool* skipFlagged;
    Target* target;

    int Visit(TESForm* form, const Entry* entry)
    {
        int result = 1;
        if (!entry->unk06 && (!*skipFlagged || !form->IsFlagged()))
            result = target->ExamineMenu_lambda_f844683a_operator_call(form, entry->unk04, entry->unk05);
        return result;
    }
};

struct EntryVisitor
{
    VisitContext* context;

    int ExamineMenu_lambda_e785bbf9_operator_call(const Entry* entry);
};

int EntryVisitor::ExamineMenu_lambda_e785bbf9_operator_call(const Entry* arData)
{
    int result = 1;
    TESForm* form = BGSObjectInstanceExtra_GetModFromID(arData->formID);
    if (form)
        result = context->Visit(form, arData);
    return result;
}
}   // namespace ns_ExamineMenu_lambda_e785bbf9_operator_call

// @f4 0x140b28f50  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_ExamineMenu_lambda_b79c7cef_operator_call {
__int64 BGSObjectInstanceExtra_GetModFromID(int);

// src: PC_PDB_2019 0x140b28f50 (a lambda's operator(); its type has no name to write here)
int ExamineMenu_lambda_b79c7cef_operator_call(__int64 self, __int64 arData)
{
    int ret_p2;
    __int64 v1004;
    unsigned int v1005;
    __int64 v1006;
    unsigned int v1007;
    __int64 modFromID;
    __int64 v1022;
    __int64 v1021;

    unsigned int v1023;

    __int64 v1025;
    __int64 v1026;
    unsigned int v1027;

    __int64 v1029;
    unsigned int v1030;
    unsigned int v1032;
    {
      unsigned int v1024;
    unsigned char t5;
    v1004 = (__int64)((__int64)(self));
    v1005 = (unsigned int)(*(int*)((char*)((__int64)(arData))));
    v1006 = (__int64)((__int64)(arData));
    v1007 = (unsigned int)((int)1);
    modFromID = (__int64)BGSObjectInstanceExtra_GetModFromID((int)((int)(v1005)));

        if (modFromID != (__int64)0) {
          __int64 v1028;
            v1021 = (__int64)(*(__int64*)((char*)(v1004)));
            if ((unsigned char)*(unsigned char*)((char*)(v1006) + 6) == (unsigned char)0) {
                v1022 = (__int64)(*(__int64*)((char*)(v1021)));
                if ((unsigned char)*(unsigned char*)((char*)(v1022)) != (unsigned char)0) {
                    v1023 = (unsigned int)(*(int*)((char*)(modFromID) + 16));
                    v1024 = (unsigned int)(v1023 >> (unsigned char)7);
                    t5 = (unsigned char)((unsigned char)(v1007) & (unsigned char)(v1024));
                    if (t5 != (unsigned char)0) {
                        ;
        v1032 = (unsigned int)(v1007);
        { ret_p2 = (int)((int)(v1032)); goto exit_p2;
                    }
                }
                }
              {
                auto t1 = *(__int64*)((char*)(v1021) + 8);
                v1025 = (__int64)(t1);
              }
                if (modFromID == (__int64)*(__int64*)((char*)(v1025))) {
                    v1026 = (__int64)(*(__int64*)((char*)(v1025) + 8));
                    v1027 = (unsigned int)(*(unsigned char*)((char*)(v1006) + 5));
                    if ((unsigned char)*(unsigned char*)((char*)(v1026)) == (unsigned char)(v1027)) {
                        v1028 = (__int64)(((*(__int64*)((char*)(v1025) + 16))));
                        *(unsigned char*)((char*)(v1028)) = (unsigned char)((unsigned char)(v1007));
                    }
                }
                v1029 = (__int64)(*(__int64*)((char*)(v1025) + 16));
                v1030 = (unsigned int)((unsigned int)0);
                v1007 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(v1029)) == (unsigned char)(v1030));
            }
        }
    } while (0);
    v1032 = (unsigned int)(v1007);
    ret_p2 = (int)((int)(v1032));
    exit_p2:
    return ret_p2;
}
}   // namespace ns_ExamineMenu_lambda_b79c7cef_operator_call

// @f4 0x140b28fe0  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_ExamineMenu_lambda_20f599ac_operator_call {
void* BGSObjectInstanceExtra_GetModFromID(uint32_t value);
int ExamineMenu_lambda_3ee71ab6_operator_call(void* object, void* found, uint32_t* source);

int ExamineMenu_lambda_20f599ac_operator_call(void** object, uint32_t* arData)
{
    void* found = BGSObjectInstanceExtra_GetModFromID(*arData);
    if (found != NULL)
        return ExamineMenu_lambda_3ee71ab6_operator_call(*object, found, arData);
    return BSContainer::Continue;
}
}   // namespace ns_ExamineMenu_lambda_20f599ac_operator_call

// @f4 0x140b290b0  shared/extradata/BGSObjectInstanceExtra.h:190
namespace ns_ExamineMenu_lambda_7d3cd080_operator_call {
struct WorkItem;

// Pointers to the fields a worker writes its progress into.
struct WorkState
{
    bool* inUse;            // 0x00
    uint8_t* ownerId;       // 0x08
    WorkItem** current;     // 0x10
    uint8_t* state;         // 0x18
    void* context;          // 0x20
};

// The caller's view of the worker that owns the state.
struct WorkerContext
{
    bool* active;           // 0x00
    WorkState* state;       // 0x08
};

// The part of a work item that is handed to the worker.
struct WorkSection
{
    uint8_t unknown[0x3D];
};

struct WorkItem
{
    uint8_t unknown00[0x10];
    uint32_t flags;         // 0x10
    uint8_t unknown14[0x74];
    WorkSection section;    // 0x88
    uint8_t ownerId;        // 0xC5
};

// The request that describes the work to perform.
struct WorkRequest
{
    uint8_t unknown0[5];
    uint8_t priority;       // 0x05
    bool skip;              // 0x06
};

extern void BGSMod_Container_ForEachPropertyMod_lambda_220f705a(WorkSection* section, void* context);

int ExamineMenu_lambda_7d3cd080_operator_call(WorkerContext* context, WorkItem* arMod, WorkRequest* arData)
{
    if (arData->skip)
        return BSContainer::Continue;

    if (*context->active)
    {
        const bool selected = ((arMod->flags >> 7) & 1) != 0;
        if (selected)
            return BSContainer::Continue;
    }

    uint8_t priority = arData->priority;
    WorkState* state = context->state;
    if (*state->inUse && arMod->ownerId != *state->ownerId)
        return BSContainer::Continue;

    *state->current = arMod;
    *state->state = priority;
    BGSMod_Container_ForEachPropertyMod_lambda_220f705a(&arMod->section, state->context);
    *state->current = 0;
    *state->state = 1;
    return BSContainer::Continue;
}
}   // namespace ns_ExamineMenu_lambda_7d3cd080_operator_call

// @f4 0x140b294b0  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_ExamineMenu_lambda_bd8d838d_operator_call {
// src: reasoned name. Per-entry callback: looks up the entry's form by id; unless the entry is flagged (+6) or (when asked) the form
// has flag bit 7 set, converts it with BGSConstructibleObject_FindRecipe and adds the result's +0x50 data through the captured list
// reference. Always continues.

struct TESForm
{
    bool HasFlag7() const { return (flags >> 7) & 1; }

    char unk00[0x10];
    uint32_t flags;   // 10
};

struct Converted
{
    char unk00[0x50];
    void* data;       // 50
};

TESForm* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);
Converted* BGSConstructibleObject_FindRecipe(TESForm* form);

struct ListRef
{
    void BGSTypedFormValuePair_ForEachPair_lambda_e475e2b7(void* data);

    void* list;
};

struct FormIdEntry
{
    uint32_t formID;  // 00
    uint16_t unk04;   // 04
    bool skip;        // 06
};

struct Captures
{
    const bool* skipFlagged;
    ListRef* target;
};

struct AddFormDataFunctor
{
    Captures* captures;

    int operator()(const FormIdEntry& entry);
};

int AddFormDataFunctor::operator()(const FormIdEntry& entry)
{
    TESForm* form = BGSObjectInstanceExtra_GetModFromID(entry.formID);
    if (form) {
        Captures* c = captures;
        if (!entry.skip && (!*c->skipFlagged || !form->HasFlag7())) {
            ListRef* target = c->target;
            Converted* converted = BGSConstructibleObject_FindRecipe(form);
            if (converted) {
                ListRef ref = *target;
                ref.BGSTypedFormValuePair_ForEachPair_lambda_e475e2b7(converted->data);
            }
        }
    }
    return 1;
}
}   // namespace ns_ExamineMenu_lambda_bd8d838d_operator_call

// @f4 0x140b297a0  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_ExamineMenu_lambda_2100c132_operator_call {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct Entry
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target;

int32_t ExamineMenu_lambda_17ba5ff2_operator_call(Target* target, LookupForm* form, bool option);

struct VisitContext
{
    bool* filtered;
    Target* target;

    int32_t Visit(LookupForm* form, const Entry* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = ExamineMenu_lambda_17ba5ff2_operator_call(target, form, entry->unk04);
        return result;
    }
};

struct EntryVisitor
{
    VisitContext* context;

    int32_t ExamineMenu_lambda_2100c132_operator_call(const Entry* entry);
};

int32_t EntryVisitor::ExamineMenu_lambda_2100c132_operator_call(const Entry* arData)
{
    int32_t result = 1;
    LookupForm* form = BGSObjectInstanceExtra_GetModFromID(arData->formID);
    if (form)
        result = context->Visit(form, arData);
    return result;
}
}   // namespace ns_ExamineMenu_lambda_2100c132_operator_call

// @f4 0x140b29820  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_ExamineMenu_lambda_dd739411_operator_call {
struct Event;

Form* BGSObjectInstanceExtra_GetModFromID(uint32_t id) throw();

struct Target
{
    int ExamineMenu_lambda_7d3cd080_operator_call(Form* form, Event* event) throw();
};

struct Handler
{
    int ExamineMenu_lambda_dd739411_operator_call(Event* event);

    Target* target;       // 0x00
};

struct Event
{
    uint32_t formId;                // 0x00
};

int Handler::ExamineMenu_lambda_dd739411_operator_call(Event* arData)
{
    Form* form = BGSObjectInstanceExtra_GetModFromID(arData->formId);
    if (form)
        return target->ExamineMenu_lambda_7d3cd080_operator_call(form, arData);
    return BSContainer::Continue;
}
}   // namespace ns_ExamineMenu_lambda_dd739411_operator_call

// @f4 0x140b298e0  VC/Memory:1369
struct std_unique_ptr_operator_assign_ExamineMenu_Struct {
    void* unk00;
};

extern "C" std_unique_ptr_operator_assign_ExamineMenu_Struct* std_unique_ptr_operator_assign_ExamineMenu(std_unique_ptr_operator_assign_ExamineMenu_Struct* self, void** other)
{
    void* incoming = *other;
    *other = nullptr;
    void* current = self->unk00;
    if (incoming != current) {
        if (current != nullptr) {
            void** vtable = *reinterpret_cast<void***>(current);
            typedef void (*ReleaseFunc)(void*, int);
            ReleaseFunc release = reinterpret_cast<ReleaseFunc>(vtable[0]);
            release(current, 1);
        }
        self->unk00 = incoming;
    }
    return self;
}

// @f4 0x140b29920  bscore/BSTArray.inl:653
namespace ns_BSTArray_Add_WorkbenchMenuBase_ModChoiceData {
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern unsigned int BSTArrayBase_AddUninitialized(void* pThis, void* pFunctor, unsigned int uiCapacity, unsigned int uiElementSize);
extern void WorkbenchMenuBase_ModChoiceData_ctor_BGSConstructibleObject_BGSMod_Attachment(void* pElem, unsigned int arg2, void* arg3, unsigned char arg4);

struct Struct {
    char* m_o00;
    unsigned int m_o08;
    unsigned int m_o0c;
    char m_o10[1];
};

struct Functor {
    void* vftable;
    void* m_o08;
};

unsigned int BSTArray_Add_WorkbenchMenuBase_ModChoiceData(Struct* pThis, void* aP0, void* aP1, unsigned char aP2) {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.m_o08 = pThis;
    unsigned int idx = BSTArrayBase_AddUninitialized(pThis->m_o10, &functor, pThis->m_o08, 0x38);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (idx != 0xFFFFFFFF) {
        char* elem = pThis->m_o00 + (unsigned long long)idx * 0x38;
        if (elem) {
            WorkbenchMenuBase_ModChoiceData_ctor_BGSConstructibleObject_BGSMod_Attachment(elem, 0, aP1, aP2);
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_Add_WorkbenchMenuBase_ModChoiceData

// @f4 0x140b299b0  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_BGSComponent {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	unsigned __int64 u0;
	unsigned char u8;
	char pad09[0x7];
};

unsigned int BSTArray_Add_BGSComponent(Object* apThis, unsigned __int64 aP0, unsigned char aP1)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, capacity2, 0x10);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = aP0;
	v1->u8 = (unsigned char)((unsigned char)aP1);
	}
	}
	return r0;
}
}   // namespace ns_BSTArray_Add_BGSComponent

// @f4 0x140b29a20  bscore/BSTArray.inl:653
namespace ns_BSTArray_Add_ExamineMenu {
struct Functor {
    void* vftable;
    void* alloc;
};

struct Obj {
    char* m_o0;
    uint32_t m_o8;
    uint32_t m_oC;
    uint32_t m_o10;
};

extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern uint32_t BSTArrayBase_AddUninitialized(void* arr, void* functor, uint32_t cap, uint32_t elemSize);
extern void WorkbenchMenuBase_ModChoiceData_ctor_BGSConstructibleObject_BGSMod_Attachment(void* slot, void* a2, void* a3, uint8_t a4);

uint32_t BSTArray_Add_ExamineMenu(Obj* self, void* aP0, void* aP1, uint8_t aP2) {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.alloc = self;
    uint32_t idx = BSTArrayBase_AddUninitialized(&self->m_o10, &functor, self->m_o8, 0x38);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (idx != 0xFFFFFFFF) {
        char* slot = self->m_o0 + (uint64_t)idx * 0x38;
        if (slot) {
            WorkbenchMenuBase_ModChoiceData_ctor_BGSConstructibleObject_BGSMod_Attachment(slot, aP0, aP1, aP2);
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_Add_ExamineMenu

// @f4 0x140b29ac0  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_BGSInventoryItem_int {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// A 16-byte item: a pointer and a 32-bit value.
struct ScrapPairItem {
    void* first;      // 00
    uint32_t second;  // 08

    ScrapPairItem(void* a_first, uint32_t a_second) : first(a_first), second(a_second) {}
};

// A scrap array of such items.
struct ScrapPairArray : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t BSTArray_Add_BGSInventoryItem_int(void* a_first, uint32_t a_second);
};

// Appends an item built from the two values; returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t ScrapPairArray::BSTArray_Add_BGSInventoryItem_int(void* aP0, uint32_t aP1)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(ScrapPairItem));
    if (index != 0xFFFFFFFF)
        new (&static_cast<ScrapPairItem*>(data)[index]) ScrapPairItem(aP0, aP1);
    return index;
}
}   // namespace ns_BSTArray_Add_BGSInventoryItem_int

// @f4 0x140b29b30  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_FXExamineMenu {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_FXExamineMenu(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_FXExamineMenu

// @f4 0x140b29b90  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_BSTTuple_TESBoundObject {
struct Entry {
    void* field_00;
    uint32_t field_08;
};

struct ArrayWrapper {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add_BSTTuple_TESBoundObject(ArrayWrapper* array, void* aP0, uint32_t aP1)
{
    uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(Entry));
    if (index != -1) {
        Entry* entry = &static_cast<Entry*>(array->allocator.data)[index];
        if (entry != 0) {
            entry->field_00 = aP0;
            entry->field_08 = aP1;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTTuple_TESBoundObject

// @f4 0x140b29cf0  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_lambda_72e8bcd3 {
namespace BSTArrayInternal { void SwapElements(void* a, void* b, void* temp, uint32_t size); }

struct ModChoiceData { char data[0x38]; };

template <class T, class A>
class BSTArray : public A
{
public:
    BSTArrayBase base;
    T& operator[](uint32_t i) { return ((T*)this->data)[i]; }
    void Swap(uint32_t i, uint32_t j)
    {
        T temp;
        BSTArrayInternal::SwapElements(&(*this)[i], &(*this)[j], &temp, sizeof(T));
    }
};

class ModChoiceLess
{
public:
    int ExamineMenu_lambda_72e8bcd3_operator_call(const ModChoiceData& a, const ModChoiceData& b) const;
};

// src: PC_PDB_2019 0x140b29cf0
unsigned int ArrayPartitionRecursive_lambda_72e8bcd3(BSTArray<ModChoiceData, BSTArrayHeapAllocator>& arArray, const ModChoiceLess& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    ModChoiceData& pivot = arArray[aiLowIndex];
    unsigned int i = aiLowIndex;
    unsigned int j = aiHighIndex;
    while (i < j)
    {
        while (i < j && arFunctor.ExamineMenu_lambda_72e8bcd3_operator_call(arArray[j], pivot) > 0)
            --j;
        while (i < j && arFunctor.ExamineMenu_lambda_72e8bcd3_operator_call(arArray[i], pivot) <= 0)
            ++i;
        if (i < j)
            arArray.Swap(i, j);
    }
    arArray.Swap(aiLowIndex, j);
    return j;
}
}   // namespace ns_ArrayPartitionRecursive_lambda_72e8bcd3

// @f4 0x140b29de0  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_lambda_72e8bcd3 {
unsigned int ArrayPartitionRecursive_lambda_72e8bcd3(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_lambda_72e8bcd3(SortedRange* arArray, void* arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    while (aiLowIndex < aiHighIndex) {
        unsigned int split = ArrayPartitionRecursive_lambda_72e8bcd3(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (split != 0) {
            ArrayQuickSortRecursive_lambda_72e8bcd3(arArray, arFunctor, aiLowIndex, split - 1);
        }
        if (split >= arArray->count - 1) {
            break;
        }
        aiLowIndex = split + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_lambda_72e8bcd3

// @f4 0x140b29ff0  bscore/BSTArray.inl:1380
namespace ns_BSTArray_ConstructItems_nullptr_t {
class TESBoundObject;
class BGSPerk;
class BGSConstructibleObject;
namespace BGSMod { namespace Attachment { class Mod; } }
namespace BGSTypedFormValuePair { union SharedVal; }
template<class First, class Second> struct BSTTuple;

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class A, class B, class C>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, A aP0, B aP1, C aP2);
};

class WorkbenchMenuBase {
public:
    struct ModChoiceData {
        union {
            BGSMod::Attachment::Mod* mod;
            TESBoundObject* object;
        };
        const BGSConstructibleObject* recipe;
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> >* requiredItems;
        BSTArray<BSTTuple<BGSPerk*, unsigned> > requiredPerks;
        unsigned char rank;
        unsigned char index;
    };
};

typedef WorkbenchMenuBase::ModChoiceData ModChoice;
extern ModChoice* WorkbenchMenuBase_ModChoiceData_ctor_BGSConstructibleObject_BGSMod_Attachment(ModChoice*, const BGSConstructibleObject*, BGSMod::Attachment::Mod*, unsigned char);

template<> template<>
// src: PC_PDB_2019 0x140b29ff0
void BSTArray<ModChoice>::ConstructItems<std::nullptr_t, BGSMod::Attachment::Mod*, unsigned char>(
    unsigned aiStartIndex, unsigned aiCount, std::nullptr_t aP0, BGSMod::Attachment::Mod* aP1, unsigned char aP2)
{
    ModChoice* next = static_cast<ModChoice*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next) {
        if (next)
            WorkbenchMenuBase_ModChoiceData_ctor_BGSConstructibleObject_BGSMod_Attachment(next, aP0, aP1, aP2);
    }
}
}   // namespace ns_BSTArray_ConstructItems_nullptr_t

// @f4 0x140b2a090  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_ExamineMenu {
template<class Char, int MaxLength, class Policy> class BSStringT {
    Char* pString;
    unsigned short sLen, sMaxLen;
    void Set(const Char*, unsigned) throw();
public:
    BSStringT(const BSStringT& other) : pString(0), sLen(0), sMaxLen(0) {
        Set(other.pString ? other.pString : "", 0);
    }
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> String;

class ExamineMenu {
public:
    struct PropertyModInfo {
        unsigned char properties[48];
        void ExamineMenu_PropertyModInfo_ctor(const PropertyModInfo&) throw();
        PropertyModInfo(const PropertyModInfo& other) { ExamineMenu_PropertyModInfo_ctor(other); }
    };
};

template<class A, class B> struct BSTTuple { A first; B second; };
typedef BSTTuple<String, ExamineMenu::PropertyModInfo> Item;

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140b2a090
void BSTArray<Item, BSScrapArrayAllocator>::ConstructItems<const Item&>(
    unsigned aiStartIndex, unsigned aiCount, const Item& aP0)
{
    Item* next = static_cast<Item*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Item(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_ExamineMenu

// @f4 0x140b2a150  bscore/BSTArray.inl:1380
namespace ns_BSTArray_ConstructItems_WorkbenchMenuBase_ExamineMenu {
class BGSConstructibleObject;
class TESBoundObject;
class BGSPerk;
namespace BGSMod { namespace Attachment { class Mod; } }
namespace BGSTypedFormValuePair { union SharedVal; }
template<class A, class B> struct BSTTuple;

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1, class P2>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1, P2 aP2);
};

class WorkbenchMenuBase {
public:
    struct ModChoiceData {
        union {
            BGSMod::Attachment::Mod* mod;
            TESBoundObject* object;
        };
        const BGSConstructibleObject* recipe;
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> >* requiredItems;
        BSTArray<BSTTuple<BGSPerk*, unsigned> > requiredPerks;
        unsigned char rank;
        unsigned char index;

        void WorkbenchMenuBase_ModChoiceData_ctor_BGSConstructibleObject_BGSMod_Attachment(BGSConstructibleObject*, BGSMod::Attachment::Mod*, unsigned char) throw();
        ModChoiceData(BGSConstructibleObject* recipe, BGSMod::Attachment::Mod* mod, unsigned char rank) {
            WorkbenchMenuBase_ModChoiceData_ctor_BGSConstructibleObject_BGSMod_Attachment(recipe, mod, rank);
        }
    };
};

template<> template<>
// src: PC_PDB_2019 0x140b2a150
void BSTArray<WorkbenchMenuBase::ModChoiceData>::ConstructItems<BGSConstructibleObject*, BGSMod::Attachment::Mod*, unsigned char>(
    unsigned aiStartIndex, unsigned aiCount, BGSConstructibleObject* aP0, BGSMod::Attachment::Mod* aP1, unsigned char aP2)
{
    typedef WorkbenchMenuBase::ModChoiceData ModChoiceData;
    ModChoiceData* next = static_cast<ModChoiceData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) ModChoiceData(aP0, aP1, aP2);
}
}   // namespace ns_BSTArray_ConstructItems_WorkbenchMenuBase_ExamineMenu

// @f4 0x140b2a260  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_ExamineMenu {
// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown_ScrapAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_ScrapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// One 16-byte entry of the array.
struct Unknown_Entry {
    Unknown_Entry(const Unknown_Entry& other) : unk00(other.unk00), unk08(other.unk08) {}
    Unknown_Entry& operator=(const Unknown_Entry& other)
    {
        if (&other != this) {
            unk00 = other.unk00;
            unk08 = other.unk08;
        }
        return *this;
    }

    uint64_t unk00;
    uint32_t unk08;
};

// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(Unknown_Entry* item) : item(item) {}
    Unknown_Entry& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Unknown_Entry* item;
};

struct Unknown_Array;

void BSTArray_SetSize_TESBoundObject_BSScrapArrayAllocator(Unknown_Array* array, uint32_t size);

// A BSScrapArray of entries.
struct Unknown_Array {
    Unknown_Iterator begin()
    {
        Unknown_Entry* first = nullptr;
        if (base.size) {
            first = static_cast<Unknown_Entry*>(allocator.data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        Unknown_Entry* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_Entry*>(allocator.data) + base.size;
        }
        return Unknown_Iterator(last);
    }

    Unknown_Entry& operator[](uint32_t index) { return static_cast<Unknown_Entry*>(allocator.data)[index]; }

    // Copies every entry of this array into other; false when other cannot grow.
    bool BSTArray_CopyTo_ExamineMenu(Unknown_Array& other);

    Unknown_ScrapAllocator allocator;
    BSTArrayBase base;
};

bool Unknown_Array::BSTArray_CopyTo_ExamineMenu(Unknown_Array& arDestArray)
{
    if (arDestArray.base.size >= base.size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            arDestArray[index++] = item;
        }
        BSTArray_SetSize_TESBoundObject_BSScrapArrayAllocator(&arDestArray, base.size);
        return true;
    } else {
        if (arDestArray.allocator.capacity < base.size) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
            functor.allocator = &arDestArray.allocator;
            if (!BSTArrayBase_SetAllocSize(&arDestArray.base, functor, arDestArray.allocator.capacity, base.size, sizeof(Unknown_Entry))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = arDestArray.base.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                arDestArray[index++] = item;
            } else {
                Unknown_Functor functor;
                functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
                functor.allocator = &arDestArray.allocator;
                uint32_t added = arDestArray.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), arDestArray.allocator.capacity, sizeof(Unknown_Entry));
                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                if (added != 0xffffffff) {
                    new (&arDestArray[added]) Unknown_Entry(item);
                }
            }
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_ExamineMenu

// @f4 0x140b2a490  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_b4b60dbe {
class TESForm;

// src: PC_PDB_2019 0x140b2a490 (BSTTuple<TESForm*, unsigned int>, the element type)
struct FormCountTuple
{
    TESForm* first;
    uint32_t second;
};

// src: PC_PDB_2019 0x140b2a490 (BSTArray<BSTTuple<TESForm*, unsigned int>, BSTArrayHeapAllocator>)
struct FormCountArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// src: PC_PDB_2019 0x140b2a490
// Find<BSTTuple<TESForm*, unsigned int>, lambda, BSTArrayHeapAllocator, TESForm*>: the index of the first
// element at or after aiStartIndex whose form is *apValue, or -1.
uint32_t Find_lambda_b4b60dbe(const FormCountArray& arArray, TESForm* const* __restrict arValue, uint32_t aiStartIndex)
{
    TESForm* form;
    TESForm** formSlot = &form;
    uint32_t index = UINT32_MAX;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == UINT32_MAX; ++i) {
        form = static_cast<FormCountTuple*>(arArray.data)[i].first;
        if (form == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_lambda_b4b60dbe

// @f4 0x140b2a4e0  bscore/bstarrayalg.h:197
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

void Find_lambda_e3bc5ae5(uint64_t * arArray,uint64_t * __restrict arValue,unsigned int aiStartIndex)
{
  int64_t value2;
  uint64_t entry;
  uint64_t *entry64 = (uint64_t *)&entry;
  uint32_t value1;

  value2 = (uint64_t)aiStartIndex;
  value1 = 4294967295;
  if ((uint32_t)value2 < *(uint32_t *)(arArray + 0x2)) {
    value2 = (int64_t)value2 << 4u;
    do {
      if (value1 != 0xffffffffull) {
        break;
      }
      entry = *(uint64_t *)(arArray[0] + value2);
      if (entry == *arValue) {
        value1 = aiStartIndex;
      }
      value2 = 0x10 + value2;
      aiStartIndex = 1 + aiStartIndex;
    } while (aiStartIndex < *(unsigned int *)(0x2 + arArray));
  }
  return;
}

// @f4 0x140b2a530  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_18a51ba4 {
// The modifications of objects.  src: PC_PDB_2019 (namespace name)
namespace BGSMod {
namespace Attachment {
    // A modification.  src: PC_PDB_2019 (class name)
    class Mod;
}
}

// The engine's containers.  src: PC_PDB_2019 (namespace name)
namespace BSContainer {
    // Whether a visit goes on.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

// The kinds of forms.  src: PC_PDB_2019 (enum name); value src: modding community (CommonLibF4)
enum ENUM_FORM_ID {
    kMISC = 0x23,
};

// A record of the game's data.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class TESForm {
public:
    virtual ~TESForm();
    uint8_t pad08[8];
    uint32_t formFlags;       // +10
    uint32_t formID;          // +14
    uint8_t pad18[2];
    uint8_t formType;         // +1A
};
class TESBoundObject : public TESForm {
};
// A miscellaneous item.  src: PC_PDB_2019 (class name)
class TESObjectMISC : public TESBoundObject {
public:
    // The flag of the items that are loose mods.  src: reasoned
    enum {
        kLooseMod = 1 << 7,
    };
    // src: PC_PDB_2019 (bound name)
    BGSMod::Attachment::Mod* GetDefaultMod() const;
    // Whether the item is a loose mod.  src: reasoned
    bool IsLooseMod() const { return (formFlags >> 7) & 1; }
};


// An item in an inventory.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSInventoryItem {
public:
    // One stack of the item.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
    class Stack {
    public:
        uint8_t pad00[0x10];
        Stack* nextStack;             // +10
        ExtraDataList* extra;         // +18
    };
    // Visits each stack while the functor goes on.  src: PC_PDB_2019 (template name)
    template <class F>
    __forceinline BSContainer::ForEachResult ForEachStack(F& functor) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (Stack* stack = stackData; result == BSContainer::kContinue && stack; stack = stack->nextStack) {
            result = functor(*stack);
        }
        return result;
    }

    TESBoundObject* object;           // +00
    Stack* stackData;                 // +08
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(this->data)[index]; }
};

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
};
// The base of the crafting menus.  src: PC_PDB_2019 (class name)
class WorkbenchMenuBase : public IMenu {
public:
    // One possible modification.  src: PC_PDB_2019 (class name); layout src: reasoned (the mod +0, the rank +30)
    struct ModChoiceData {
        const BGSMod::Attachment::Mod* mod;      // +00
        uint8_t pad08[0x28];
        unsigned char rank;                      // +30
        uint8_t pad31[7];
    };
};
// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public WorkbenchMenuBase {
public:
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual bool VirtualSlot65();
};

// The lambda that reads the mod rank of the first stack that has one (inlined; its type name is not in the
// symbols).  src: reasoned
struct GetRankFunctor {
    unsigned int& rank;
    __forceinline BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& stack) const
    {
        rank = stack.extra->GetModRank();
        return rank ? BSContainer::kStop : BSContainer::kContinue;
    }
};

// The lambda that tells whether a mod choice is the loose mod an item stands for, at the item's rank, written as a
// class named after its type (lambda types cannot be named).  src: PC_PDB_2019 (class name)
struct _lambda_18a51ba4d60e1b4678f8a22f326531a1_ {
    ExamineMenu*& menu;
    __forceinline bool operator()(const WorkbenchMenuBase::ModChoiceData& choice, const BGSInventoryItem& item) const
    {
        unsigned int rank = 0;
        GetRankFunctor getRank = { rank };
        item.ForEachStack(getRank);
        return item.object->formType == kMISC && static_cast<TESObjectMISC*>(item.object)->IsLooseMod() &&
               choice.mod == static_cast<TESObjectMISC*>(item.object)->GetDefaultMod() &&
               (menu->VirtualSlot65() || choice.rank == rank);
    }
};

// Find<WorkbenchMenuBase::ModChoiceData, lambda, BSTArrayHeapAllocator, BGSInventoryItem>: the index of the first
// element from a start index that the lambda accepts for the value, or -1.  src: PC_PDB_2019 0x140b2a530
unsigned int Find_lambda_18a51ba4(const BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator>& arArray,
    const BGSInventoryItem& arValue, unsigned int aiStartIndex, const _lambda_18a51ba4d60e1b4678f8a22f326531a1_& arFunctor)
{
    unsigned int index = unsigned int(-1);
    const unsigned int size = arArray.size;
    for (unsigned int i = aiStartIndex; i < size && index == unsigned int(-1); ++i) {
        if (arFunctor(arArray[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_lambda_18a51ba4

// @f4 0x140b2a620  bscore/bstarrayalg.inl:262
namespace ns_FindFirstGreaterEqualSorted_ExamineMenu {
void FindFirstGreaterEqualSorted_NiAVObject_BGSKeyword_lambda_415acfef_bool(void* apA, void* apB, void* apC, void* apOut);

void FindFirstGreaterEqualSorted_BSTTuple_NiAVObject_BGSKeyword_lambda_415acfef(void* arArray, void* arValue, void* arFunctor)
{
	char bignore[8];
	FindFirstGreaterEqualSorted_NiAVObject_BGSKeyword_lambda_415acfef_bool(arArray, arValue, arFunctor, bignore);
}
}   // namespace ns_FindFirstGreaterEqualSorted_ExamineMenu

// @f4 0x140b2a640  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_BSTTuple_NiAVObject_BGSKeyword_lambda_415acfef_bool {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data) + size); }

    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};


// The keyword as a form of that type, or null.  src: reasoned
inline const BGSKeyword* AsKeyword(TESForm* apForm)
{
    return apForm && apForm->cFormType == 4 ? static_cast<const BGSKeyword*>(apForm) : 0;
}

// The list of keywords that gives the display order (its forms at 0x20).  src: offsets this function reads
struct KeywordOrderList
{
    char cData[0x20];
    BSTArray<TESForm*> kForms;
};

extern KeywordOrderList* ModMenuSlotKeywordList_pForm;


// src: PC_PDB_2019 (BSTTuple)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

typedef BSTTuple<NiAVObject*, const BGSKeyword*> SortEntry;
typedef BSTArray<SortEntry, BSTArrayHeapAllocator> SortArray;

// src: reasoned
struct FindKeywordIndicesFunctor
{
    FindKeywordIndicesFunctor(const SortEntry& arEntryA, const SortEntry& arEntryB, unsigned int& aruiIndexA, unsigned int& aruiIndexB, unsigned int& aruiIndex)
        : rEntryA(arEntryA), rEntryB(arEntryB), ruiIndexA(aruiIndexA), ruiIndexB(aruiIndexB), ruiIndex(aruiIndex)
    {
    }

    BSContainer::ForEachResult operator()(TESForm* apForm) const
    {
        const BGSKeyword* pKeyword = AsKeyword(apForm);
        if (pKeyword == rEntryA.second)
            ruiIndexA = ruiIndex;
        if (pKeyword == rEntryB.second)
            ruiIndexB = ruiIndex;
        ++ruiIndex;
        return ruiIndexA == 0xFFFFFFFFu || ruiIndexB == 0xFFFFFFFFu ? BSContainer::Continue : BSContainer::Stop;
    }

    const SortEntry& rEntryA;
    const SortEntry& rEntryB;
    unsigned int& ruiIndexA;
    unsigned int& ruiIndexB;
    unsigned int& ruiIndex;
};

// src: reasoned
struct KeywordCompareFunctor
{
    explicit KeywordCompareFunctor(KeywordOrderList*& arpOrderList) : rpOrderList(arpOrderList) {}

    int operator()(const SortEntry& arEntryA, const SortEntry& arEntryB) const
    {
        unsigned int uiIndexA = 0xFFFFFFFFu;
        unsigned int uiIndexB = 0xFFFFFFFFu;
        unsigned int uiIndex = 0;
        if (rpOrderList)
            rpOrderList->kForms.ForEach(FindKeywordIndicesFunctor(arEntryA, arEntryB, uiIndexA, uiIndexB, uiIndex));
        if (uiIndexB > uiIndexA)
            return 1;
        if (uiIndexB < uiIndexA)
            return -1;
        return 0;
    }

    KeywordOrderList*& rpOrderList;
};

unsigned int FindFirstGreaterEqualSorted_NiAVObject_BGSKeyword_lambda_415acfef_bool(const SortArray& arArray, const SortEntry& arValue, const KeywordCompareFunctor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    unsigned int uiResult = arArray.size;
    unsigned int uiExactIndex = 0xFFFFFFFFu;
    if (uiResult == 0)
        return uiResult;
    int aiBegin = 0;
    int aiEnd = static_cast<int>(uiResult) - 1;
    KeywordCompareFunctor kFunctor(ModMenuSlotKeywordList_pForm);
    while (aiBegin <= aiEnd)
    {
        if (uiExactIndex != 0xFFFFFFFFu)
            return uiExactIndex;
        unsigned int uiMid = aiBegin + ((aiEnd - aiBegin) >> 1);
        int aiCompare = kFunctor(arValue, arArray[uiMid]);
        if (aiCompare > 0)
        {
            aiEnd = static_cast<int>(uiMid) - 1;
        }
        else if (aiCompare == 0)
        {
            arbFoundExact = true;
            uiExactIndex = uiMid;
        }
        else
        {
            aiBegin = static_cast<int>(uiMid) + 1;
        }
    }
    if (uiExactIndex == 0xFFFFFFFFu)
        return static_cast<unsigned int>(aiBegin);
    return uiExactIndex;
}
}   // namespace ns_FindFirstGreaterEqualSorted_BSTTuple_NiAVObject_BGSKeyword_lambda_415acfef_bool

// @f4 0x140b2a7a0  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0f881832 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t ExamineMenu_lambda_0f881832_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0f881832(EntryArray* entries, void* functor)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = ExamineMenu_lambda_0f881832_operator_call(functor, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0f881832

// @f4 0x140b2a810  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_0f881832 {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_0f881832(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0f881832(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0f881832 on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_0f881832(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0f881832(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_0f881832

// @f4 0x140b2a860  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_4606700b {
struct Entry
{
    uint64_t first;
    uint32_t second;
};

struct EntryArray
{
    uint8_t unknown000[0x8];
    Entry* begin;
    uint8_t unknown010[0x8];
    uint32_t count;
};

void WorkbenchMenuBase_RemoveItemFromWorkshopContainers(uint64_t owner, uint64_t value, uint32_t code);

uint32_t BSTArray_ForEach_lambda_4606700b(const EntryArray* array, const uint64_t* functor)
{
    uint32_t count = array->count;
    Entry* last = 0;
    Entry* first = 0;
    if (count != 0)
    {
        first = array->begin;
        last = first + count;
    }
    for (Entry* entry = first; entry != last; ++entry)
        WorkbenchMenuBase_RemoveItemFromWorkshopContainers(*functor, entry->first, entry->second);
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_4606700b

// @f4 0x140b2a8c0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_549ee000 {
struct Item {
    uint64_t a;
    uint32_t b;
};

struct ItemArray {
    uint64_t pad0;
    Item* items;
    uint32_t pad10;
    uint32_t pad14;
    uint32_t count;
};

extern "C" int ExamineMenu_lambda_549ee000_operator_call(void* self, Item* item);

int BSTArray_ForEach_lambda_549ee000(ItemArray* arr, void* functor)
{
    Item* end = nullptr;
    Item* it = nullptr;
    if (arr->count != 0) {
        it = arr->items;
        end = it + arr->count;
    }
    int result = 1;
    while (it != end) {
        Item tmp;
        tmp.a = it->a;
        tmp.b = it->b;
        result = ExamineMenu_lambda_549ee000_operator_call(functor, &tmp);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_549ee000

// @f4 0x140b2a940  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_5b5cf832 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class TESBoundObject;

class TESForm
{
public:
    uint8_t pad00[0x1a];
    uint8_t formType;
    uint8_t pad1b[0x98 - 0x1b];
    TESBoundObject* base;

    TESBoundObject* GetBase() const { return formType == 8 ? base : 0; }
};

class TESBoundObject;
class ExtraDataList;
struct INSTANCE_FILTER;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : _ptr(0) {}
    BSTSmartPointer(const BSTSmartPointer& rhs);
    ~BSTSmartPointer();
    T* _ptr;
};

class TESObjectREFR
{
public:
    void AddInventoryItem(TESBoundObject* object, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> extra,
        uint32_t count, TESObjectREFR* oldContainer, const INSTANCE_FILTER* filter,
        const TESObjectREFR* newContainer);
};

struct FormCount
{
    TESForm* first;
    uint32_t second;
};

struct FormCountArray
{
    FormCount* data;
    uint64_t capacity;
    uint32_t size;

    FormCount* begin() const { return !size ? 0 : data; }
    FormCount* end() const { return !size ? 0 : data + size; }
};

struct ExamineLambda
{
    TESObjectREFR* ref;

    BSContainer::ForEachResult operator()(const FormCount& e) const
    {
        TESForm* form = e.first;
        TESBoundObject* obj = form ? form->GetBase() : 0;
        TESBoundObject* item = obj;
        if (!item && form) item = reinterpret_cast<TESBoundObject*>(form);
        if (item)
            ref->AddInventoryItem(item, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>(), e.second, 0, 0, 0);
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140b2a940
BSContainer::ForEachResult BSTArray_ForEach_lambda_5b5cf832(FormCountArray* arr, const ExamineLambda& functor)
{
    for (FormCount* it = arr->begin(), *e = arr->end(); it != e; ++it) {
        if (functor(*it) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_ForEach_lambda_5b5cf832

// @f4 0x140b2a9f0  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_5fbeff62 {
struct Count
{
    char pad00[0x10];
    Count* next;      // 0x10
    char pad18[8];
    int32_t count;              // 0x20
};

struct Form
{
    char pad00[0x1a];
    uint8_t type;               // 0x1a
    char pad1b[0x158 - 0x1b];
    void* data;                 // 0x158
};

struct Entry
{
    Form* form;       // 0x00
    Count* counts;    // 0x08
};

struct Query
{
    Form** target;    // 0x00
    int32_t* total;             // 0x08
};

int BGSTypedFormValuePair_GetFormValue(void* data, Form* target);

template <class F>
inline int VisitCounts(Count* node, F& visitor)
{
    int result = 1;
    do {
        if (!node)
            break;
        result = visitor(node);
        node = node->next;
    } while (result == 1);
    return result;
}

struct SumCounts
{
    int32_t* total;
    int operator()(Count* node) { *total += node->count; return 1; }
};

struct EntryList
{
    Entry* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Entry* begin() { return size == 0 ? 0 : data; }
    Entry* end() { return size == 0 ? 0 : data + size; }

    uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_5fbeff62(Query* query);
};

uint32_t EntryList::BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_5fbeff62(Query* functor)
{
    Entry* it = begin();
    Entry* last = end();
    for (; it != last; ++it)
    {
        Form* form = it->form;
        if (!form)
            continue;
        if (form->type == 0x23 && (*functor->target)->type == 8)
        {
            int multiplier = BGSTypedFormValuePair_GetFormValue(form->data, *functor->target);
            if (multiplier)
            {
                int sum = 0;
                SumCounts f = { &sum };
                VisitCounts(it->counts, f);
                *functor->total += sum * multiplier;
            }
        }
        else if (form == *functor->target)
        {
            SumCounts f = { functor->total };
            VisitCounts(it->counts, f);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_5fbeff62

// @f4 0x140b2aac0  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_5fbeff62 {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_5fbeff62(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_5fbeff62(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_5fbeff62 on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_5fbeff62(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_5fbeff62(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_5fbeff62

// @f4 0x140b2ab10  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_BGSComponent {
struct Entry
{
	void* object;       // 0x00
	uint8_t flag;       // 0x08
};


int ExamineMenu_lambda_889f7d8b_operator_call(void* visitor, Entry* entry);

struct EntryList
{
	Entry* data;   // 0x00
	uint32_t capacity;              // 0x08
	uint32_t pad0c;
	uint32_t size;                  // 0x10

	Entry* begin() { return size == 0 ? 0 : data; }
	Entry* end() { return size == 0 ? 0 : data + size; }
};

int BSTArray_ForEach_BGSComponent(EntryList* list, void* functor)
{
	Entry* it = list->begin();
	Entry* last = list->end();
	int result = 1;
	for (; it != last; ++it) {
		Entry copy;
		copy.object = it->object;
		copy.flag = it->flag;
		result = ExamineMenu_lambda_889f7d8b_operator_call(functor, &copy);
		if (result != 1)
			break;
	}
	return result;
}
}   // namespace ns_BSTArray_ForEach_BGSComponent

// @f4 0x140b2aba0  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_9bab4bf8 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t ExamineMenu_lambda_9bab4bf8_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_9bab4bf8(EntryArray* entries, void* functor)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = ExamineMenu_lambda_9bab4bf8_operator_call(functor, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_9bab4bf8

// @f4 0x140b2ac10  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_9bab4bf8 {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_9bab4bf8(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_9bab4bf8(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_9bab4bf8 on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_9bab4bf8(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_9bab4bf8(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_9bab4bf8

// @f4 0x140b2ac60  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_a26b14a3 {
struct Entry
{
    Entry() {}
    Entry(const Entry& o) : first(o.first), second(o.second) {}
    void* first;
    void* second;
};

struct Array
{
    Entry* data;      // 0x00
    uint32_t capacity;          // 0x08
    char pad0c[4];
    uint32_t size;              // 0x10

    Entry* begin() { return size == 0 ? 0 : data; }
    Entry* end() { return size == 0 ? 0 : data + size; }

    int BSTArray_ForEach_lambda_a26b14a3(void* visitor);
};

int ExamineMenu_lambda_a26b14a3_operator_call(void* visitor, Entry entry);

int Array::BSTArray_ForEach_lambda_a26b14a3(void* functor)
{
    int result = 1;
    Entry* it = begin();
    Entry* last = end();
    for (; it != last; ++it)
    {
        result = ExamineMenu_lambda_a26b14a3_operator_call(functor, *it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_a26b14a3

// @f4 0x140b2ad50  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_b1e4a6d1 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};
}

// BSTTuple<TESBoundObject*, unsigned int>: an object pointer and a count, padded to 16 bytes.
struct SpareChangeEntry
{
    void* object;     // +0x00
    uint32_t count;   // +0x08
};

struct SpareChangeFunctor;


// BSTArray<T, Allocator>: allocator first, then BSTArrayBase.  src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() const
    {
        T* p = nullptr;
        if (size != 0)
            p = static_cast<T*>(data);
        return p;
    }

    T* end() const
    {
        T* p = nullptr;
        if (size != 0)
            p = static_cast<T*>(data) + size;
        return p;
    }

    BSContainer::ForEachResult ForEach(const SpareChangeFunctor& functor);
};

BSContainer::ForEachResult ExamineMenu_lambda_b1e4a6d1_operator_call(const SpareChangeFunctor* functor, const SpareChangeEntry& entry);

// BSTArray<BSTTuple<TESBoundObject*, unsigned int>, BSScrapArrayAllocator>::ForEach<spare-change visitor>  // src: PC_PDB_2019 0x140b2ad50
BSContainer::ForEachResult BSTArray<SpareChangeEntry, BSScrapArrayAllocator>::ForEach(const SpareChangeFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (SpareChangeEntry* current = begin(), *last = end(); current != last; ++current)
    {
        SpareChangeEntry entry;
        entry.object = current->object;
        entry.count = current->count;
        result = ExamineMenu_lambda_b1e4a6d1_operator_call(&functor, entry);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_b1e4a6d1

// @f4 0x140b2add0  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b7609155 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t ExamineMenu_lambda_b7609155_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b7609155(EntryArray* entries, void* functor)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = ExamineMenu_lambda_b7609155_operator_call(functor, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b7609155

// @f4 0x140b2ae40  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_b7609155 {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_b7609155(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b7609155(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b7609155 on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_b7609155(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b7609155(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_b7609155

// @f4 0x140b2ae90  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bbb8598a {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t ExamineMenu_lambda_bbb8598a_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bbb8598a(EntryArray* entries, void* functor)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = ExamineMenu_lambda_bbb8598a_operator_call(functor, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bbb8598a

// @f4 0x140b2af00  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_bbb8598a {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_bbb8598a(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bbb8598a(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bbb8598a on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_bbb8598a(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bbb8598a(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_bbb8598a

// @f4 0x140b2af50  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_d9ec4a83 {
struct Element
{
    uint8_t unknown000[0x38];
};

class Visitor
{
public:
    uint32_t ExamineMenu_lambda_d9ec4a83_operator_call(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_lambda_d9ec4a83(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_lambda_d9ec4a83(Visitor* functor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = functor->ExamineMenu_lambda_d9ec4a83_operator_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_d9ec4a83

// @f4 0x140b2afc0  bscore/BSTArray.h:688
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ddde4887 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t ExamineMenu_lambda_ddde4887_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ddde4887(EntryArray* entries, void* functor)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = ExamineMenu_lambda_ddde4887_operator_call(functor, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ddde4887

// @f4 0x140b2b030  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_lambda_ddde4887 {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_ddde4887(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ddde4887(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ddde4887 on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_ddde4887(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ddde4887(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_ddde4887

// @f4 0x140b2b080  bscore/BSTArray.h:700
#pragma push_macro("LocalArr")
#pragma push_macro("LocalBSTSmartPointer")
#pragma push_macro("LocalEntry")
#pragma push_macro("LocalTESObjectREFR")
namespace ns_BSTArray_ForEach_lambda_e1ec67da {
// addr: 0x140b2b080
// src: Fallout BSTArray ForEach inventory item add (PC_PDB_2019 0x140b2b080)

#define LocalBSTSmartPointer BSTSmartPointer
#define LocalEntry Entry
#define LocalArr Arr
#define LocalTESObjectREFR TESObjectREFR

class TESBoundObject;
class ExtraDataList;
struct INSTANCE_FILTER;
struct BSTSmartPointerIntrusiveRefCount;
class LocalTESObjectREFR;

template <class T, class P>
class LocalBSTSmartPointer
{
public:
    T* pPtr;
LocalBSTSmartPointer(const LocalBSTSmartPointer& o) : pPtr(o.pPtr) {}
LocalBSTSmartPointer() : pPtr(0) {}
    ~LocalBSTSmartPointer() {}
};

struct LocalEntry
{
    TESBoundObject* obj;
    unsigned int count;
};

struct LocalArr
{
    LocalEntry* data;
    unsigned int cap;
    unsigned int pad;
    unsigned int n;
};

class LocalTESObjectREFR
{
public:
    void AddInventoryItem(TESBoundObject* o, LocalBSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> extra, unsigned int count, LocalTESObjectREFR* a, const INSTANCE_FILTER* b, const LocalTESObjectREFR* c);
};

extern LocalTESObjectREFR* pPlayer_2;

int BSTArray_ForEach_lambda_e1ec67da(LocalArr* self)
{
    LocalEntry* p = 0;
    if (self->n) {
        p = self->data;
    }
    LocalEntry* e = !self->n ? 0 : p + self->n;
    for (; p != e; ++p) {
        LocalBSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> sp;
        pPlayer_2->AddInventoryItem(p->obj, sp, p->count, 0, 0, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_e1ec67da
#pragma pop_macro("LocalArr")
#pragma pop_macro("LocalBSTSmartPointer")
#pragma pop_macro("LocalEntry")
#pragma pop_macro("LocalTESObjectREFR")

// @f4 0x140b2b100  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_fe293f0f {
struct Element
{
    uint8_t unknown000[0x38];
};

class Visitor
{
public:
    uint32_t ExamineMenu_lambda_fe293f0f_operator_call(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_lambda_fe293f0f(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_lambda_fe293f0f(Visitor* functor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = functor->ExamineMenu_lambda_fe293f0f_operator_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_fe293f0f

// @f4 0x140b2b170  bscore/BSTArray.h:688
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_MiscItemFinder {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t MiscItemFinder_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_MiscItemFinder(EntryArray* entries, void* functor)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = MiscItemFinder_operator_call(functor, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_MiscItemFinder

// @f4 0x140b2b1e0  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_MiscItemFinder {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_MiscItemFinder(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_MiscItemFinder(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_MiscItemFinder on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_MiscItemFinder(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_MiscItemFinder(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_MiscItemFinder

// @f4 0x140b2b230  shared/extradata/BGSObjectInstanceExtra.h:175
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_101bb33b {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_7d93f1b6(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_101bb33b(void* object, void* value, uint8_t abIgnoreCollections)
{
    Holder holder;
    holder.flagPtr = &abIgnoreCollections;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_7d93f1b6(object, &holderPtr);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_101bb33b

// @f4 0x140b2b260  shared/extradata/BGSObjectInstanceExtra.h:175
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_17ba5ff2 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_2100c132(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_17ba5ff2(void* object, void* value, uint8_t abIgnoreCollections)
{
    Holder holder;
    holder.flagPtr = &abIgnoreCollections;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_2100c132(object, &holderPtr);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_17ba5ff2

// @f4 0x140b2b290  shared/extradata/BGSObjectInstanceExtra.h:175
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_8ca1d11d {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_20f599ac(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_8ca1d11d(void* object, void* value, uint8_t abIgnoreCollections)
{
    Holder holder;
    holder.flagPtr = &abIgnoreCollections;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_20f599ac(object, &holderPtr);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_8ca1d11d

// @f4 0x140b2b2c0  shared/extradata/BGSObjectInstanceExtra.h:188
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_08df21cf {
struct Object;
struct Arg;

// Captures by reference.  src: reasoned name
struct Pack {
    bool* flag;
    Arg* arg;
};

void BGSObjectInstanceExtra_ForEachMod_lambda_c310b87b(Object* object, Pack* pack);

// Runs the worker with the argument and flag.
void BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_08df21cf(Object* object, Arg* arFunctor, bool abIgnoreCollections)
{
    Pack pack = { &abIgnoreCollections, arFunctor };
    BGSObjectInstanceExtra_ForEachMod_lambda_c310b87b(object, &pack);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_08df21cf

// @f4 0x140b2b2f0  shared/extradata/BGSObjectInstanceExtra.h:188
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_26b7e685 {
struct Actor;
struct BGSObjectInstanceExtra;
struct RecordVisitor {
    const bool& skipFlagged;
    Actor* actor;
};
struct VisitorReference {
    RecordVisitor* visitor;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_a687f2d4(BGSObjectInstanceExtra*, const VisitorReference&);

struct BGSObjectInstanceExtra {
    void BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_26b7e685(Actor* actor, bool skipFlagged);
};

void BGSObjectInstanceExtra::BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_26b7e685(Actor* actor, bool abIgnoreCollections)
{
    RecordVisitor visitor = { abIgnoreCollections, actor };
    const VisitorReference callback = { &visitor };
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_a687f2d4(this, callback);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_26b7e685

// @f4 0x140b2b320  shared/extradata/BGSObjectInstanceExtra.h:188
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_4b558d91 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_dd739411(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_4b558d91(void* object, void* value, uint8_t abIgnoreCollections)
{
    Holder holder;
    holder.flagPtr = &abIgnoreCollections;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_dd739411(object, &holderPtr);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_4b558d91

// @f4 0x140b2b350  shared/extradata/BGSObjectInstanceExtra.h:188
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_4bc83b4a {
// A small temporary record assembled on the stack before the worker is called.
struct Temp {
    char* bytePtr;
    void* arg;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_1107c60e(void* owner, Temp*& record);

void BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_4bc83b4a(void* owner, void* arg, char abIgnoreCollections)
{
    Temp t;
    t.arg = arg;
    t.bytePtr = &abIgnoreCollections;
    Temp* p = &t;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_1107c60e(owner, p);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_4bc83b4a

// @f4 0x140b2b380  shared/extradata/BGSObjectInstanceExtra.h:188
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_4deff719 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_b79c7cef(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_4deff719(void* object, void* value, uint8_t abIgnoreCollections)
{
    Holder holder;
    holder.flagPtr = &abIgnoreCollections;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_b79c7cef(object, &holderPtr);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_4deff719

// @f4 0x140b2b3b0  shared/extradata/BGSObjectInstanceExtra.h:188
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_581455a5 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_ad144527(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_581455a5(void* object, void* value, uint8_t abIgnoreCollections)
{
    Holder holder;
    holder.flagPtr = &abIgnoreCollections;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_ad144527(object, &holderPtr);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_581455a5

// @f4 0x140b2b3e0  shared/extradata/BGSObjectInstanceExtra.h:188
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_f5a114ca {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_bd8d838d(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_f5a114ca(void* object, void* value, uint8_t abIgnoreCollections)
{
    Holder holder;
    holder.flagPtr = &abIgnoreCollections;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_bd8d838d(object, &holderPtr);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_f5a114ca

// @f4 0x140b2b410  shared/extradata/BGSObjectInstanceExtra.h:188
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_f844683a {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_e785bbf9(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_f844683a(void* object, void* value, uint8_t abIgnoreCollections)
{
    Holder holder;
    holder.flagPtr = &abIgnoreCollections;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_e785bbf9(object, &holderPtr);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_f844683a

// @f4 0x140b2b440  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_17bbcc4d {
struct Stack {
    uint8_t field_00[0x20];
    uint32_t uiCount;
};

class TESBoundObject;
struct BGSInventoryItem {
    TESBoundObject* pObject;
    Stack* spStackData;
};

struct ContainerObject {
    uint32_t i_count;
    uint32_t field_04;
    TESBoundObject* pObj;
};

struct TESContainer {
    uint64_t field_00;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

struct Holder {
    BGSInventoryItem* target;
    void* owner;
};

uint32_t ExamineMenu_lambda_9bab4bf8_operator_call(void* owner, BGSInventoryItem* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(ContainerObject* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        BGSInventoryItem* target = holder->target;
        uint32_t count = record->i_count;
        target->pObject = record->pObj;
        if (target->spStackData)
            target->spStackData->uiCount = count < 1 ? 1 : count;
        result = ExamineMenu_lambda_9bab4bf8_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_17bbcc4d(TESContainer* list, Holder* arFunc)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->uiNumContainerObjects; ++index) {
        result = ApplyRecord(list->pContainerObjectsA[index], arFunc);
        if (result != 1)
            index = list->uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_17bbcc4d

// @f4 0x140b2b4d0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_56d307b5 {
struct Stack {
    uint8_t field_00[0x20];
    uint32_t uiCount;
};

class TESBoundObject;
struct BGSInventoryItem {
    TESBoundObject* pObject;
    Stack* spStackData;
};

struct ContainerObject {
    uint32_t i_count;
    uint32_t field_04;
    TESBoundObject* pObj;
};

struct TESContainer {
    uint64_t field_00;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

struct Holder {
    BGSInventoryItem* target;
    void* owner;
};

uint32_t MiscItemFinder_operator_call(void* owner, BGSInventoryItem* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(ContainerObject* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        BGSInventoryItem* target = holder->target;
        uint32_t count = record->i_count;
        target->pObject = record->pObj;
        if (target->spStackData)
            target->spStackData->uiCount = count < 1 ? 1 : count;
        result = MiscItemFinder_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_56d307b5(TESContainer* list, Holder* arFunc)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->uiNumContainerObjects; ++index) {
        result = ApplyRecord(list->pContainerObjectsA[index], arFunc);
        if (result != 1)
            index = list->uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_56d307b5

// @f4 0x140b2b560  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_57f086bd {
struct Stack {
    uint8_t field_00[0x20];
    uint32_t uiCount;
};

class TESBoundObject;
struct BGSInventoryItem {
    TESBoundObject* pObject;
    Stack* spStackData;
};

struct ContainerObject {
    uint32_t i_count;
    uint32_t field_04;
    TESBoundObject* pObj;
};

struct TESContainer {
    uint64_t field_00;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

struct Holder {
    BGSInventoryItem* target;
    void* owner;
};

uint32_t ExamineMenu_lambda_b7609155_operator_call(void* owner, BGSInventoryItem* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(ContainerObject* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        BGSInventoryItem* target = holder->target;
        uint32_t count = record->i_count;
        target->pObject = record->pObj;
        if (target->spStackData)
            target->spStackData->uiCount = count < 1 ? 1 : count;
        result = ExamineMenu_lambda_b7609155_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_57f086bd(TESContainer* list, Holder* arFunc)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->uiNumContainerObjects; ++index) {
        result = ApplyRecord(list->pContainerObjectsA[index], arFunc);
        if (result != 1)
            index = list->uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_57f086bd

// @f4 0x140b2b5f0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_673420cd {
struct Stack {
    uint8_t field_00[0x20];
    uint32_t uiCount;
};

class TESBoundObject;
struct BGSInventoryItem {
    TESBoundObject* pObject;
    Stack* spStackData;
};

struct ContainerObject {
    uint32_t i_count;
    uint32_t field_04;
    TESBoundObject* pObj;
};

struct TESContainer {
    uint64_t field_00;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

struct Holder {
    BGSInventoryItem* target;
    void* owner;
};

uint32_t ExamineMenu_lambda_ddde4887_operator_call(void* owner, BGSInventoryItem* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(ContainerObject* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        BGSInventoryItem* target = holder->target;
        uint32_t count = record->i_count;
        target->pObject = record->pObj;
        if (target->spStackData)
            target->spStackData->uiCount = count < 1 ? 1 : count;
        result = ExamineMenu_lambda_ddde4887_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_673420cd(TESContainer* list, Holder* arFunc)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->uiNumContainerObjects; ++index) {
        result = ApplyRecord(list->pContainerObjectsA[index], arFunc);
        if (result != 1)
            index = list->uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_673420cd

// @f4 0x140b2b680  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_826a0cd1 {
struct Stack {
    uint8_t field_00[0x20];
    uint32_t uiCount;
};

class TESBoundObject;
struct BGSInventoryItem {
    TESBoundObject* pObject;
    Stack* spStackData;
};

struct ContainerObject {
    uint32_t i_count;
    uint32_t field_04;
    TESBoundObject* pObj;
};

struct TESContainer {
    uint64_t field_00;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

struct Holder {
    BGSInventoryItem* target;
    void* owner;
};

uint32_t ExamineMenu_lambda_0f881832_operator_call(void* owner, BGSInventoryItem* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(ContainerObject* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        BGSInventoryItem* target = holder->target;
        uint32_t count = record->i_count;
        target->pObject = record->pObj;
        if (target->spStackData)
            target->spStackData->uiCount = count < 1 ? 1 : count;
        result = ExamineMenu_lambda_0f881832_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_826a0cd1(TESContainer* list, Holder* arFunc)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->uiNumContainerObjects; ++index) {
        result = ApplyRecord(list->pContainerObjectsA[index], arFunc);
        if (result != 1)
            index = list->uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_826a0cd1

// @f4 0x140b2b710  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_e5f0aa51 {
struct Stack {
    uint8_t field_00[0x20];
    uint32_t limit;
};

class TESBoundObject;
struct BGSInventoryItem {
    TESBoundObject* pObject;
    Stack* spStackData;
};

struct ContainerObject {
    uint32_t i_count;
    uint32_t field_04;
    TESBoundObject* pObj;
};

struct TESContainer {
    uint64_t field_00;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

struct Holder {
    BGSInventoryItem* target;
    void* owner;
};

uint32_t ExamineMenu_lambda_bbb8598a_operator_call(void* owner, BGSInventoryItem* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(ContainerObject* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        BGSInventoryItem* target = holder->target;
        uint32_t count = record->i_count;
        target->pObject = record->pObj;
        if (target->spStackData)
            target->spStackData->limit = count < 1 ? 1 : count;
        result = ExamineMenu_lambda_bbb8598a_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_e5f0aa51(TESContainer* list, Holder* arFunc)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->uiNumContainerObjects; ++index) {
        result = ApplyRecord(list->pContainerObjectsA[index], arFunc);
        if (result != 1)
            index = list->uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_e5f0aa51

// @f4 0x140b2b7a0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_fad52c7d {
struct Stack {
    uint8_t field_00[0x20];
    uint32_t limit;
};

class TESBoundObject;
struct BGSInventoryItem {
    TESBoundObject* pObject;
    Stack* spStackData;
};

struct ContainerObject {
    uint32_t i_count;
    uint32_t field_04;
    TESBoundObject* pObj;
};

struct TESContainer {
    uint64_t field_00;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

struct Holder {
    BGSInventoryItem* target;
    void* owner;
};

uint32_t ExamineMenu_lambda_5fbeff62_operator_call(void* owner, BGSInventoryItem* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(ContainerObject* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        BGSInventoryItem* target = holder->target;
        uint32_t count = record->i_count;
        target->pObject = record->pObj;
        if (target->spStackData)
            target->spStackData->limit = count < 1 ? 1 : count;
        result = ExamineMenu_lambda_5fbeff62_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_fad52c7d(TESContainer* list, Holder* arFunc)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->uiNumContainerObjects; ++index) {
        result = ApplyRecord(list->pContainerObjectsA[index], arFunc);
        if (result != 1)
            index = list->uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_fad52c7d

// @f4 0x140b2b830  game/interface/InventoryUserUIInterface.h:199
namespace ns_InventoryUserUIInterface_ForEachEntry_lambda_15cd1ea3 {
struct InventoryUserUIInterface
{
    uint8_t unk00[0x60];
    uint8_t* StackedEntriesA_pBuffer;
    uint8_t unk68[8];
    uint32_t StackedEntriesA_iSize;
    uint8_t unk74[4];
    uint8_t bEntriesInvalid;
};

struct MatchContext
{
    int32_t* expected;
    int32_t* matchIndex;
    int32_t* counter;
};

int InventoryUserUIInterfaceEntry_GetFilterFlag(uint8_t* element);

void InventoryUserUIInterface_ForEachEntry_lambda_15cd1ea3(InventoryUserUIInterface* state, MatchContext* arForEachFunc)
{
    uint32_t n = state->StackedEntriesA_iSize;

    uint8_t* end = 0;
    uint8_t* begin = end;
    if (n != 0)
    {
        begin = state->StackedEntriesA_pBuffer;
        end = begin + ((uint64_t)n << 5);
    }

    for (uint8_t* element = begin; element != end; element += 0x20)
    {
        if (state->bEntriesInvalid)
            break;

        int result = InventoryUserUIInterfaceEntry_GetFilterFlag(element);
        if (result == *arForEachFunc->expected)
            *arForEachFunc->matchIndex = *arForEachFunc->counter;

        ++*arForEachFunc->counter;
        if (*arForEachFunc->matchIndex != -1)
            break;
    }
}
}   // namespace ns_InventoryUserUIInterface_ForEachEntry_lambda_15cd1ea3

// @f4 0x140b2b8c0  game/interface/InventoryUserUIInterface.h:199
namespace ns_InventoryUserUIInterface_ForEachEntry_lambda_543015b2 {
struct Entry32 {
    uint8_t data[0x20];
};

struct InventoryUserUIInterface {
    uint8_t field_0[0x60];
    Entry32* StackedEntriesA_pBuffer;
    uint8_t field_68[0x8];
    uint32_t StackedEntriesA_iSize;
    uint8_t pad_74[0x4];
    bool bEntriesInvalid;
    void ForEachEntry(void* context);
};

int ExamineMenu_lambda_543015b2_operator_call(void* context, Entry32* entry);

void InventoryUserUIInterface::ForEachEntry(void* arForEachFunc)
{
    Entry32* end = 0;
    Entry32* begin = 0;
    if (StackedEntriesA_iSize != 0) {
        begin = StackedEntriesA_pBuffer;
        end = begin + StackedEntriesA_iSize;
    }
    for (Entry32* it = begin; it != end; ++it) {
        if (bEntriesInvalid)
            break;
        if (ExamineMenu_lambda_543015b2_operator_call(arForEachFunc, it) == 0)
            break;
    }
}
}   // namespace ns_InventoryUserUIInterface_ForEachEntry_lambda_543015b2

// @f4 0x140b2b930  game/interface/InventoryUserUIInterface.h:199
namespace ns_InventoryUserUIInterface_ForEachEntry_lambda_ff017d03 {
struct Entry32 {
    uint8_t data[0x20];
};

struct InventoryUserUIInterface {
    uint8_t field_0[0x60];
    Entry32* StackedEntriesA_pBuffer;
    uint8_t field_68[0x8];
    uint32_t StackedEntriesA_iSize;
    uint8_t pad_74[0x4];
    bool bEntriesInvalid;
    void ForEachEntry(void* context);
};

int ExamineMenu_lambda_ff017d03_operator_call(void* context, Entry32* entry);

void InventoryUserUIInterface::ForEachEntry(void* arForEachFunc)
{
    Entry32* end = 0;
    Entry32* begin = 0;
    if (StackedEntriesA_iSize != 0) {
        begin = StackedEntriesA_pBuffer;
        end = begin + StackedEntriesA_iSize;
    }
    for (Entry32* it = begin; it != end; ++it) {
        if (bEntriesInvalid)
            break;
        if (ExamineMenu_lambda_ff017d03_operator_call(arForEachFunc, it) == 0)
            break;
    }
}
}   // namespace ns_InventoryUserUIInterface_ForEachEntry_lambda_ff017d03

// @f4 0x140b2b9a0  game/interface/InventoryUserUIInterface.h:95
namespace ns_InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_2b82c6cd {
struct Node {
    uint64_t unk00;
    uint64_t unk08;
    Node* next;
    uint64_t unk18;
    uint32_t value;
};

struct Record {
    uint64_t unk00;
    Node* nodes;
};

union IndexStorage {
    uint16_t* external;
    uint16_t inPlace[4];
};

struct InventoryUserUIInterfaceEntry {
    uint64_t unk00;
    uint32_t flags;
    uint32_t unk0c;
    IndexStorage indices;
    uint32_t usStackIndexA_iSize;
};

struct Counter {
    uint32_t* value;
};

struct LookupContext;

extern "C" {
extern LookupContext* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
Record* BGSInventoryInterface_RequestInventoryItem(LookupContext* context, const InventoryUserUIInterfaceEntry* source);
}

void InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_2b82c6cd(const InventoryUserUIInterfaceEntry* source, Counter* arFunctor)
{
    Record* record = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, source);
    if (record == 0)
        return;

    Node* node = record->nodes;
    uint32_t itemIndex = 0;
    uint32_t nodeIndex = 0;
    for (;;)
    {
        if (node == 0)
            break;

        uint32_t continueFlag = 1;
        const uint16_t* indices;
        if ((source->flags & 0x80000000u) != 0)
            indices = source->indices.inPlace;
        else
            indices = source->indices.external;

        if (indices[itemIndex] == nodeIndex)
        {
            *arFunctor->value += node->value;
            continueFlag = *arFunctor->value <= 1;
            ++itemIndex;
            if (continueFlag == 1 && itemIndex == source->usStackIndexA_iSize)
                continueFlag = 0;
        }

        node = node->next;
        ++nodeIndex;
        if (continueFlag == 1)
            continue;
        break;
    }
}
}   // namespace ns_InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_2b82c6cd

// @f4 0x140b2ba40  game/interface/InventoryUserUIInterface.h:95
namespace ns_InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_cac36033 {
// src: PC_PDB_2019 0x140b2ba40

class TESBoundObject;
class BGSInventoryItem {
public:
	struct Stack {
		uint64_t unk00;
		uint64_t unk08;
		Stack* pNext;
		uint64_t unk18;
		uint32_t unk20;
		uint8_t uiFlags;
	};

	TESBoundObject* pObject;
	Stack* spStackData;
};

class BGSInventoryInterface {
public:
	const BGSInventoryItem* RequestInventoryItem(const uint32_t& aiHandle) const;
};

extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

struct StackIndexArray {
	uint32_t uiCapacity;
	union {
		uint16_t aInline[4];
		uint16_t* pData;
	};
	uint32_t uiSize;
	const uint16_t* data() const { return (uiCapacity & 0x80000000) ? aInline : pData; }
};

struct LoopState { uint32_t uiContinue; };

struct EntryStackLambda {
	uint32_t& riOut;
	void operator()(uint32_t aiIndex) const { riOut = aiIndex; }
};

class InventoryUserUIInterfaceEntry {
public:
	uint32_t hInvHandle;
	StackIndexArray usStackIndexA;

	void ForEachEntryStack(const EntryStackLambda& arFunctor) const;
};

void InventoryUserUIInterfaceEntry::ForEachEntryStack(const EntryStackLambda& arFunctor) const
{
	const BGSInventoryItem* pItem = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(hInvHandle);
	if (!pItem)
		return;
	const BGSInventoryItem::Stack* pStack = pItem->spStackData;
	uint32_t uiStackIndex = 0;
	uint32_t uiItemIndex = 0;
	LoopState kState = { 0 };
	do {
		if (!pStack)
			break;
		kState.uiContinue = 1;
		const uint16_t* pIndices = usStackIndexA.data();
		if (pIndices[uiStackIndex] == uiItemIndex) {
			if (!(pStack->uiFlags & 7)) {
				arFunctor(uiItemIndex);
				kState.uiContinue = 0;
			}
			++uiStackIndex;
			if (kState.uiContinue == 1 && uiStackIndex == usStackIndexA.uiSize)
				kState.uiContinue = 0;
		}
		pStack = pStack->pNext;
		++uiItemIndex;
	} while (kState.uiContinue == 1);
}
}   // namespace ns_InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_cac36033

// @f4 0x140b2bad0  shared/misc/BGSInventoryItem.h:283
namespace ns_BGSInventoryItem_ForEachExtraList_lambda_57a96029 {
unsigned int ExtraDataList_GetModRank(void* a_data);

// A list node: the next node at +0x10, its data at +0x18.
struct Stack
{
	void*      unk00;   // 00
	void*      unk08;   // 08
	Stack* spNextStack;  // 10
	void*      spExtra;  // 18
};

// A list whose first node is at +8.
class TESBoundObject;
struct BGSInventoryItem
{
	TESBoundObject*      pObject;   // 00
	Stack* spStackData;  // 08

	int BGSInventoryItem_ForEachExtraList_lambda_57a96029(unsigned int** a_out);
};

// Stores ExtraDataList_GetModRank of each node's data through a_out in turn, going on while it is 0; returns 1 when every
// value was 0 (or the list is empty), else 0.
int BGSInventoryItem::BGSInventoryItem_ForEachExtraList_lambda_57a96029(unsigned int** arFunctor)
{
	int result = 1;
	Stack* node = spStackData;
	while (result == 1 && node) {
		**arFunctor = ExtraDataList_GetModRank(node->spExtra);
		node = node->spNextStack;
		result = **arFunctor <= 0;
	}
	return result;
}
}   // namespace ns_BGSInventoryItem_ForEachExtraList_lambda_57a96029

// @f4 0x140b2bb20  shared/misc/BGSInventoryItem.h:283
namespace ns_BGSInventoryItem_ForEachExtraList_lambda_a13df6d2 {
unsigned int ExtraDataList_GetModRank(void* a_data);

// A list node: the next node at +0x10, its data at +0x18.
struct Stack
{
	void*      unk00;   // 00
	void*      unk08;   // 08
	Stack* spNextStack;  // 10
	void*      spExtra;  // 18
};

// A list whose first node is at +8.
class TESBoundObject;
struct BGSInventoryItem
{
	TESBoundObject*      pObject;   // 00
	Stack* spStackData;  // 08

	int BGSInventoryItem_ForEachExtraList_lambda_a13df6d2(unsigned int** a_out);
};

// Stores ExtraDataList_GetModRank of each node's data through a_out in turn, going on while it is 0; returns 1 when every
// value was 0 (or the list is empty), else 0.
int BGSInventoryItem::BGSInventoryItem_ForEachExtraList_lambda_a13df6d2(unsigned int** arFunctor)
{
	int result = 1;
	Stack* node = spStackData;
	while (result == 1 && node) {
		**arFunctor = ExtraDataList_GetModRank(node->spExtra);
		node = node->spNextStack;
		result = **arFunctor <= 0;
	}
	return result;
}
}   // namespace ns_BGSInventoryItem_ForEachExtraList_lambda_a13df6d2

// @f4 0x140b2bb70  shared/misc/BGSInventoryItem.h:283
namespace ns_BGSInventoryItem_ForEachExtraList_lambda_c3d4bfb4 {
unsigned int ExtraDataList_GetModRank(void* a_data);

// A list node: the next node at +0x10, its data at +0x18.
struct Stack
{
	void*      unk00;   // 00
	void*      unk08;   // 08
	Stack* spNextStack;  // 10
	void*      spExtra;  // 18
};

// A list whose first node is at +8.
class TESBoundObject;
struct BGSInventoryItem
{
	TESBoundObject*      pObject;   // 00
	Stack* spStackData;  // 08

	int BGSInventoryItem_ForEachExtraList_lambda_c3d4bfb4(unsigned int** a_out);
};

// Stores ExtraDataList_GetModRank of each node's data through a_out in turn, going on while it is 0; returns 1 when every
// value was 0 (or the list is empty), else 0.
int BGSInventoryItem::BGSInventoryItem_ForEachExtraList_lambda_c3d4bfb4(unsigned int** arFunctor)
{
	int result = 1;
	Stack* node = spStackData;
	while (result == 1 && node) {
		**arFunctor = ExtraDataList_GetModRank(node->spExtra);
		node = node->spNextStack;
		result = **arFunctor <= 0;
	}
	return result;
}
}   // namespace ns_BGSInventoryItem_ForEachExtraList_lambda_c3d4bfb4

// @f4 0x140b2bbc0  shared/misc/BGSInventoryItem.h:283
namespace ns_BGSInventoryItem_ForEachExtraList_lambda_f301e35d {
unsigned int ExtraDataList_GetModRank(void* a_data);

// A list node: the next node at +0x10, its data at +0x18.
struct Stack
{
	void*      unk00;   // 00
	void*      unk08;   // 08
	Stack* m_next;  // 10
	void*      m_data;  // 18
};

// A list whose first node is at +8.
class TESBoundObject;
struct BGSInventoryItem
{
	TESBoundObject*      pObject;   // 00
	Stack* spStackData;  // 08

	int BGSInventoryItem_ForEachExtraList_lambda_f301e35d(unsigned int** a_out);
};

// Stores ExtraDataList_GetModRank of each node's data through a_out in turn, going on while it is 0; returns 1 when every
// value was 0 (or the list is empty), else 0.
int BGSInventoryItem::BGSInventoryItem_ForEachExtraList_lambda_f301e35d(unsigned int** arFunctor)
{
	int result = 1;
	Stack* node = spStackData;
	while (result == 1 && node) {
		**arFunctor = ExtraDataList_GetModRank(node->m_data);
		node = node->m_next;
		result = **arFunctor <= 0;
	}
	return result;
}
}   // namespace ns_BGSInventoryItem_ForEachExtraList_lambda_f301e35d

// @f4 0x140b2bc80  shared/fileio/TESDataHandler.h:384
namespace ns_TESDataHandler_ForEachFormOfType_lambda_86f9aa59 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct TESDataHandler {
    uint8_t field_00[0x68];
    PointerArray lists[1];
    void ForEachFormOfType(int index, void* context);
};

int ExamineMenu_lambda_86f9aa59_operator_call(void* context, void* item);

void TESDataHandler::ForEachFormOfType(int aeType, void* arFunc)
{    PointerArray& list = lists[aeType];
    for (void* item : list) {
        if (item != nullptr && ExamineMenu_lambda_86f9aa59_operator_call(arFunc, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_86f9aa59

// @f4 0x140b2bcf0  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_b6ecc8c1 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct TESDataHandler {
    uint8_t field_00[0x68];
    PointerArray lists[1];
    void ForEachFormOfType(int index, void* context);
};

int ExamineMenu_lambda_b6ecc8c1_operator_call(void* context, void* item);

void TESDataHandler::ForEachFormOfType(int aeType, void* arFunc)
{    PointerArray& list = lists[aeType];
    for (void* item : list) {
        if (item != nullptr && ExamineMenu_lambda_b6ecc8c1_operator_call(arFunc, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_b6ecc8c1

// @f4 0x140b2bd60  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_f03d3a35 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct TESDataHandler {
    uint8_t field_00[0x68];
    PointerArray lists[1];
    void ForEachFormOfType(int index, void* context);
};

int ExamineMenu_lambda_f03d3a35_operator_call(void* context, void* item);

void TESDataHandler::ForEachFormOfType(int aeType, void* arFunc)
{    PointerArray& list = lists[aeType];
    for (void* item : list) {
        if (item != nullptr && ExamineMenu_lambda_f03d3a35_operator_call(arFunc, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_f03d3a35

// @f4 0x140b2bdd0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_97e1174e {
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


// A hash table: ids to ids.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class IdTable {
public:
    struct Entry {
        uint32_t key;
        uint32_t value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_97e1174ecee85f203e836bde3cd9e043_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_97e1174e(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_97e1174ecee85f203e836bde3cd9e043_: the work done on each entry (its type has no name in C++).
struct Work97e1174e {
    // _lambda_97e1174ecee85f203e836bde3cd9e043_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult ExamineMenu_lambda_97e1174e_operator_call(uint32_t key, uint32_t value);

    BSContainer::ForEachResult operator()(uint32_t& key, uint32_t& value) { return ExamineMenu_lambda_97e1174e_operator_call(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void IdTable::BSTScatterTableBase_ForEachImpl_lambda_97e1174e<Work97e1174e>(Work97e1174e& functor)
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
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_97e1174e

// @f4 0x140b2c350  shared/tesforms/character/BGSKeyword.h:474
namespace ns_BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_62d768cb {
extern "C" void* BGSKeyword_GetTypedKeywordByIndex(uint32_t a, uint32_t b);
extern "C" void* BGSInventoryItem_GetStackAt(void* a, uint32_t b);
extern "C" bool UIUtils_ShouldShowModSlot(void* a, void* b, void* c, void* d);

struct Cls {
    uint16_t* data;
    uint32_t count;
};

struct Sub {
    uint8_t* unk00;
    void** unk08;
    uint8_t* unk10;
    uint8_t* unk18;
};

struct Inner {
    uint8_t unk00[8];
    uint32_t flags;
    uint8_t* unk10;
};

extern "C" void BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_62d768cb(Cls* self, Sub* aFunc)
{
    uint32_t i = 0;
    if (self->count > 0) {
        do {
            void* rbp = BGSKeyword_GetTypedKeywordByIndex(2, self->data[i]);
            Inner* inner = reinterpret_cast<Inner*>(aFunc->unk10);
            uint8_t* p;
            if (inner->flags & 0x80000000U) {
                p = reinterpret_cast<uint8_t*>(inner) + 0x10;
            } else {
                p = inner->unk10;
            }
            void* r = BGSInventoryItem_GetStackAt(*aFunc->unk08, *reinterpret_cast<uint16_t*>(p));
            bool res = UIUtils_ShouldShowModSlot(rbp, *aFunc->unk08, r, aFunc->unk18);
            *aFunc->unk00 = res;
            if (*aFunc->unk00 != 0) {
                break;
            }
            ++i;
        } while (i < self->count);
    }
}
}   // namespace ns_BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_62d768cb

// @f4 0x140b2c770  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_03e9e84b {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_1107c60e(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_03e9e84b(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_1107c60e(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_03e9e84b

// @f4 0x140b2c790  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_069e705c {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_bd8d838d(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_069e705c(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_bd8d838d(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_069e705c

// @f4 0x140b2c7b0  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_2b2a6e42 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_b79c7cef(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_2b2a6e42(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_b79c7cef(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_2b2a6e42

// @f4 0x140b2c7d0  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_3ee71ab6 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_20f599ac(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_3ee71ab6(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_20f599ac(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_3ee71ab6

// @f4 0x140b2c7f0  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_457300cb {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_ad144527(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_457300cb(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_ad144527(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_457300cb

// @f4 0x140b2c810  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_6d6d9cbf {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_7d93f1b6(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_6d6d9cbf(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_7d93f1b6(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_6d6d9cbf

// @f4 0x140b2c830  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_7d3cd080 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_dd739411(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_7d3cd080(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_dd739411(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_7d3cd080

// @f4 0x140b2c850  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_855cf288 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_2100c132(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_855cf288(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_2100c132(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_855cf288

// @f4 0x140b2c870  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_9ae9449e {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_a687f2d4(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_9ae9449e(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_a687f2d4(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_9ae9449e

// @f4 0x140b2c890  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_c310b87b {
// stand-in: only the form flags are used here
class TESForm {
public:
    bool IsFlag7Set() const { return (formFlags >> 7) & 1; }

    void* vtable;
    uint64_t SourceFiles_pArray;
    uint32_t formFlags;
};

TESForm* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

// stand-in: one 8-byte entry of the packed list
struct PackedFormEntry {
    uint32_t formID;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
};

// stand-in: the header of one chunk of the packed block
struct PackedChunkHeader {
    uint32_t size : 24;
    uint32_t type : 8;
};

// stand-in: a packed block of chunks; the chunk headers start at headerOffset
struct PackedFormData {
    uint8_t* data;
    uint32_t headerOffset;

    PackedChunkHeader* GetHeaders() const { return data ? (PackedChunkHeader*)(data + headerOffset) : 0; }

    // the entries of the chunk of the given type (chunks are sorted by type and end with type 0xFF)
    uint32_t GetChunk(uint8_t chunkType, PackedFormEntry*& entries) const
    {
        entries = 0;
        if (PackedChunkHeader* header = GetHeaders()) {
            uint32_t offset = 0;
            for (uint32_t i = 0; i < chunkType + 1u; i++, header++) {
                if (header->type == chunkType) {
                    entries = (PackedFormEntry*)(data + offset);
                    return header->size / sizeof(PackedFormEntry);
                }
                if (header->type == 0xFF)
                    break;
                offset += header->size;
            }
        }
        return 0;
    }
};

// stand-in: the object whose byte at 0x31 selects the entries (0xFF matches every entry)
struct ModChoiceData {
    uint64_t pMod;
    uint64_t pRecipe;
    uint64_t pRequiredItems;
    uint64_t RequiredPerksA_pBuffer;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t cRank;
    uint8_t Index;
};

// the caller's matching functor (captures by reference)
struct FindPackedFormValue {
    TESForm*& form;
    uint8_t& unk05;
    ModChoiceData& filter;
    uint32_t& result;
    uint32_t& value;
    bool& found;

    void operator()(PackedFormEntry& entry, TESForm* entryForm)
    {
        if (entryForm == form && entry.unk05 == unk05 && (entry.unk04 == filter.Index || filter.Index == 0xFF)) {
            result = value;
            found = true;
        }
    }
};

// wraps a functor and optionally skips forms with flag 7 set
struct SkipFlaggedForms {
    bool& skipFlagged;
    FindPackedFormValue& functor;

    void operator()(PackedFormEntry& entry, TESForm* entryForm)
    {
        if (skipFlagged && entryForm->IsFlag7Set())
            return;
        functor(entry, entryForm);
    }
};

class BGSObjectInstanceExtra {
public:
    void BGSObjectInstanceExtra_ForEachMod_lambda_c310b87b(SkipFlaggedForms& functor);

    uint64_t unk00;
    uint64_t pNext;
    uint64_t unk10;
    PackedFormData* packed;
};

// calls the functor for every entry of chunk 0 whose form exists and whose byte 6 is clear
void BGSObjectInstanceExtra::BGSObjectInstanceExtra_ForEachMod_lambda_c310b87b(SkipFlaggedForms& arFunctor)
{
    if (!packed)
        return;
    PackedFormEntry* entries;
    uint32_t count = packed->GetChunk(0, entries);
    for (uint32_t i = 0; i < count; i++) {
        TESForm* form = BGSObjectInstanceExtra_GetModFromID(entries[i].formID);
        if (form && !entries[i].unk06)
            arFunctor(entries[i], form);
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_c310b87b

// @f4 0x140b2c9a0  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_debf6b79 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_e785bbf9(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_debf6b79(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_e785bbf9(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_debf6b79

// @f4 0x140b2c9c0  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_1107c60e {
void* BGSObjectInstanceExtra_GetModFromID(uint32_t formId);

struct TableEntry {
    uint32_t formId;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
};

struct FormRecord {
    void* unk00;
    void* unk08;
    uint32_t flags;
};

struct MatchContext {
    FormRecord** record;
    uint8_t* matchBytePtr;
    uint32_t* destValue;
    uint32_t* srcValue;
    uint8_t* flagByte;
};

struct OuterContext {
    uint8_t* flag;
    MatchContext* match;
};

struct BGSObjectInstanceExtra {
    void* unk00;
    BSExtraData* pNext;
    void* unk10;
    RecordTable* pValues;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_1107c60e(BGSObjectInstanceExtra* owner, OuterContext** arFunctor)
{
    RecordTable* table = owner->pValues;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry* entries = 0;

    uint8_t* payload = table->payload;
    if (payload != 0)
    {
        uint8_t* trailer = payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry*)(payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    count = 0;

scan:
    for (uint32_t index = 0; index < count; ++index)
    {
        TableEntry* entry = &entries[index];
        FormRecord* record = (FormRecord*)BGSObjectInstanceExtra_GetModFromID(entry->formId);
        if (record == 0)
            continue;

        OuterContext* outer = *arFunctor;
        if (entry->unk06 != 0)
            continue;

        if (*outer->flag != 0 && ((uint8_t)(record->flags >> 7) & 1) != 0)
            continue;

        MatchContext* match = outer->match;
        if (record != *match->record)
            continue;
        if (entry->unk05 != *match->matchBytePtr)
            continue;
        *match->destValue = *match->srcValue;
        *match->flagByte = 1;
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_1107c60e

// @f4 0x140b2cab0  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_20f599ac {
void* BGSObjectInstanceExtra_GetModFromID(uint32_t formId);

struct TableEntry {
    uint32_t formId;
    uint32_t unk04;
};

struct TableOwner {
    void* unk00;
    void* unk08;
    void* unk10;
    RecordTable* table;
};

int ExamineMenu_lambda_3ee71ab6_operator_call(void* context, void* record, TableEntry* entry);

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_20f599ac(void* object, void* arFunctor)
{
    TableOwner* owner = (TableOwner*)object;
    void** context = (void**)arFunctor;
    RecordTable* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry* entries = 0;
    uint32_t index;

    if (table->payload != 0)
    {
        uint8_t* trailer = table->payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry*)(table->payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    entries = 0;
    count = 0;

scan:
    for (index = 0; index < count; ++index)
    {
        TableEntry* entry = &entries[index];
        void* record = BGSObjectInstanceExtra_GetModFromID(entry->formId);
        if (record != 0)
        {
            if (ExamineMenu_lambda_3ee71ab6_operator_call(*context, record, entry) == 0)
                break;
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_20f599ac

// @f4 0x140b2cb80  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_2100c132 {
struct Header {
    uint32_t size : 24;
    uint32_t tag : 8;
};

struct Item {
    uint32_t id;
    uint8_t arg;
    uint8_t field_05;
    uint8_t skip;
    uint8_t field_07;
};

struct Source {
    uint8_t* data;
    uint32_t offset;
};

struct Context {
    char* flags;
    void* target;
};

struct Object {
    uint8_t pad[0x10];
    uint32_t flags;
};

struct BGSObjectInstanceExtra {
    uint8_t pad[0x18];
    Source* pValues;
};

extern Object* BGSObjectInstanceExtra_GetModFromID(uint32_t id);
extern int ExamineMenu_lambda_17ba5ff2_operator_call(void* target, Object* object, uint8_t arg);

// Visits each item of a packed table until a visitor stops it.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_2100c132(BGSObjectInstanceExtra* self, Context** arFunctor)
{
    Source* source = self->pValues;
    if (!source)
        return;
    uint8_t* data = source->data;
    Item* items;
    uint32_t count;
    bool found = false;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + source->offset);
        if (header) {
            uint32_t sum = 0;
            for (uint32_t i = 0; i < 1; i++) {
                if (header->tag == 0) {
                    items = reinterpret_cast<Item*>(data + sum);
                    count = header->size >> 3;
                    found = true;
                    break;
                }
                if (header->tag == 0xff)
                    break;
                sum += header->size;
                header++;
            }
        }
    }
    if (!found) {
        items = 0;
        count = 0;
    }
    for (uint32_t index = 0; index < count; index++) {
        Item* item = &items[index];
        Object* object = BGSObjectInstanceExtra_GetModFromID(item->id);
        if (object) {
            Context* current = *arFunctor;
            if (!item->skip && (!*current->flags || !(static_cast<bool>(object->flags >> 7 & 1)))) {
                if (!ExamineMenu_lambda_17ba5ff2_operator_call(current->target, object, item->arg))
                    return;
            }
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_2100c132

// @f4 0x140b2cc70  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_7d93f1b6 {
struct TableOwner {
    void* unk00;
    void* unk08;
    void* unk10;
    RecordTable* table;
};

struct TableEntry {
    uint32_t formId;
    uint16_t unk04;
    uint8_t flag;
    uint8_t unk07;
};

struct FormRecord {
    void* unk00;
    void* unk08;
    uint32_t flags;
    uint32_t unk14;
};

struct Result {
    void* unk00;
    void* unk08;
};

struct Inner {
    Result** slot;
    void* unk08;
};

struct Context {
    uint8_t* flag;
    Inner* inner;
};
void* BGSObjectInstanceExtra_GetModFromID(uint32_t);
Result* TESForm_GetFormComponent_2(FormRecord* record, uint32_t type);
void BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_aaf486ae(void* target, void* source);

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_7d93f1b6(void* object, void* arFunctor)
{
    TableOwner* owner = (TableOwner*)object;
    Context** context = (Context**)arFunctor;
    RecordTable* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry* entries = 0;

    if (table->payload != 0)
    {
        uint8_t* trailer = table->payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry*)(table->payload + offset);
                    count &= 0x1fffff;
                    goto scanEntries;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    count = 0;

scanEntries:
    for (uint32_t index = 0; index < count; ++index)
    {
        TableEntry* entry = &entries[index];
        FormRecord* record = reinterpret_cast<FormRecord*>(BGSObjectInstanceExtra_GetModFromID(entry->formId));
        if (record == 0)
            continue;

        Context* ctx = *context;
        if (entry->flag != 0)
            continue;
        if (*ctx->flag != 0 && ((uint8_t)(record->flags >> 7) & 1) != 0)
            continue;

        Inner* inner = ctx->inner;
        Result* result = TESForm_GetFormComponent_2(record, 0x41505041);
        *inner->slot = result;
        Result* stored = *inner->slot;
        if (stored != 0)
            BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_aaf486ae(&stored->unk08, inner->unk08);
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_7d93f1b6

// @f4 0x140b2cd70  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_a687f2d4 {
struct Record
{
    uint32_t id;
    uint8_t arg1;
    uint8_t arg2;
    uint8_t skip;
    uint8_t unk_07;
};

struct Header
{
    uint32_t word;
};

struct Settings
{
    uint8_t mode;
};

struct Handler
{
    Settings* settings;
    void* target;
};

struct Environment
{
    Handler* handler;
};

struct Item
{
    uint8_t unk_00[0x10];
    uint32_t flags;

    bool IsHidden() const { return ((flags >> 7) & 1) != 0; }
};

struct Stream
{
    uint8_t* data;
    uint32_t size;
};

struct BGSObjectInstanceExtra
{
    uint8_t unk_00[0x18];
    Stream* pValues;
};

extern Item* BGSObjectInstanceExtra_GetModFromID(uint32_t id);
extern int ExamineMenu_lambda_26b7e685_operator_call(void* target, Item* item, uint8_t arg1, uint8_t arg2);

inline void Locate(const Stream* stream, Record*& records, uint32_t& count)
{
    uint8_t* data = stream->data;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + stream->size);
        if (header) {
            uint32_t offset = 0;
            for (uint32_t index = 0; index < 1; ++index) {
                uint8_t kind = reinterpret_cast<uint8_t*>(header)[3];
                if (kind == 0) {
                    records = reinterpret_cast<Record*>(data + offset);
                    count = (header->word >> 3) & 0x1fffff;
                    return;
                }
                if (kind == 0xff) {
                    break;
                }
                offset += header->word & 0xffffff;
                ++header;
            }
        }
    }
    records = 0;
    count = 0;
}

// Walks a packed table of records and applies each one to its item until one fails.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_a687f2d4(BGSObjectInstanceExtra* holder, Environment* arFunctor)
{
    Stream* stream = holder->pValues;
    if (!stream) {
        return;
    }
    Record* records;
    uint32_t count;
    Locate(stream, records, count);
    for (uint32_t index = 0; index < count; ++index) {
        Item* item = BGSObjectInstanceExtra_GetModFromID(records[index].id);
        if (!item) {
            continue;
        }
        Handler* handler = arFunctor->handler;
        if (records[index].skip != 0) {
            continue;
        }
        if (handler->settings->mode != 0 && item->IsHidden()) {
            continue;
        }
        if (!ExamineMenu_lambda_26b7e685_operator_call(handler->target, item, records[index].arg1, records[index].arg2)) {
            break;
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_a687f2d4

// @f4 0x140b2ce60  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_ad144527 {
class BGSKeyword
{
public:
    enum KeywordType
    {
        kType_None = 0,
        kType_ComponentTechLevel = 1,
        kType_AttachPoint = 2
    };

    static BGSKeyword* GetTypedKeywordByIndex(KeywordType aeType, unsigned short ausIndex);
};

class TESFullName
{
public:
    virtual void V00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void V05();
    virtual void V06();
    virtual void GetFullNameLength();
    virtual const char* GetFullName() const;
};

namespace BGSMod
{
    namespace Attachment
    {
        class Mod : public TESForm, public TESFullName
        {
        public:
            uint64_t f28, f30, f38, f40, f48, f50, f58, f60;
            uint64_t f68, f70, f78, f80, f88, f90, f98, fa0;
            uint64_t fa8, fb0, fb8;
            unsigned short usAttachPointIndex;
        };
    }
}

struct ModIndexData
{
    unsigned int uiModFormID;
    unsigned char ucIndex;
    unsigned char ucRank;
    unsigned char ucOptional;
    unsigned char ucUnused;
};

struct BSDataBufferHeapAllocator
{
    unsigned char* pBuffer;
    unsigned int uiSize;
    unsigned int uiUnused;
};

template <unsigned int TCount, class Allocator>
class BSTDataBuffer : public Allocator
{
};


class BGSObjectInstanceExtra : public BSExtraData
{
public:
    static BGSMod::Attachment::Mod* GetModFromID(unsigned int auiFormID);

    template <class Functor>
    void ForEachModIndexData(const Functor& arFunctor) const;

    const BSTDataBuffer<1, BSDataBufferHeapAllocator>* pValues;
    unsigned short usItemIndex;
};

struct ExamineMenuSlot
{
    void* pUnk00;
    BGSKeyword* pAttachPoint;
};

class ExamineMenuBase
{
public:
    uint64_t f000, f008, f010, f018, f020, f028, f030, f038;
    uint64_t f040, f048, f050, f058, f060, f068, f070, f078;
    uint64_t f080, f088, f090, f098, f0a0, f0a8, f0b0, f0b8;
    uint64_t f0c0, f0c8, f0d0, f0d8, f0e0, f0e8, f0f0, f0f8;
    uint64_t f100, f108, f110, f118, f120, f128, f130, f138;
    uint64_t f140, f148, f150, f158, f160, f168, f170, f178;
    uint64_t f180, f188, f190, f198, f1a0, f1a8, f1b0, f1b8;
    uint64_t f1c0, f1c8, f1d0, f1d8, f1e0, f1e8, f1f0, f1f8;
    uint64_t f200, f208, f210, f218, f220, f228, f230, f238;
    uint64_t f240, f248, f250, f258, f260, f268, f270, f278;
    uint64_t f280, f288, f290, f298, f2a0, f2a8, f2b0, f2b8;
    uint64_t f2c0, f2c8, f2d0, f2d8, f2e0, f2e8, f2f0, f2f8;
    uint64_t f300, f308, f310, f318, f320, f328, f330, f338;
    uint64_t f340, f348, f350, f358, f360, f368, f370, f378;
    uint64_t f380, f388, f390, f398, f3a0, f3a8, f3b0, f3b8;
    uint64_t f3c0, f3c8, f3d0, f3d8, f3e0, f3e8, f3f0, f3f8;
    uint64_t f400, f408, f410, f418, f420, f428, f430, f438;
};

class ExamineMenu : public ExamineMenuBase
{
public:
    ExamineMenuSlot* pSlots;
    uint64_t f448, f450, f458;
    unsigned int uiSelectedSlot;
};

struct ExamineModResult
{
    ExamineMenu* pMenu;
    BGSMod::Attachment::Mod** ppOutMod;
    unsigned char* pOutRank;
};

struct ExamineModInnerFunctor
{
    bool* pbSkipFlag;
    ExamineModResult* pResult;
};

struct lambda_ad144527df063e4f96ef1f7437adc3e5
{
    ExamineModInnerFunctor* pInner;
};

// src: PC_PDB_2019 0x140b2ce60
template <>
void BGSObjectInstanceExtra::ForEachModIndexData<lambda_ad144527df063e4f96ef1f7437adc3e5>(const lambda_ad144527df063e4f96ef1f7437adc3e5& arFunctor) const
{
    const BSTDataBuffer<1, BSDataBufferHeapAllocator>* pBuf = pValues;
    if (!pBuf)
        return;

    unsigned int uiCount = 0;
    const ModIndexData* pEntries = 0;

    if (pBuf->pBuffer)
    {
        const unsigned char* pMeta = pBuf->pBuffer + pBuf->uiSize;
        if (pMeta)
        {
            unsigned int uiOffset = 0;
            for (unsigned int i = 0; i < 1; ++i)
            {
                unsigned char ucTag = pMeta[3];
                if (ucTag == 0)
                {
                    uiCount = *reinterpret_cast<const unsigned int*>(pMeta) >> 3;
                    pEntries = reinterpret_cast<const ModIndexData*>(pBuf->pBuffer + uiOffset);
                    uiCount &= 0x1fffff;
                    goto found;
                }
                if (ucTag == 0xff)
                    break;
                uiOffset += *reinterpret_cast<const unsigned int*>(pMeta) & 0xffffff;
                pMeta += 4;
            }
        }
    }
    pEntries = 0;
    uiCount = 0;

found:
    for (unsigned int uiIdx = 0; uiIdx < uiCount; ++uiIdx)
    {
        const ModIndexData& rEntry = pEntries[uiIdx];
        BGSMod::Attachment::Mod* pMod = BGSObjectInstanceExtra::GetModFromID(rEntry.uiModFormID);
        if (pMod)
        {
            ExamineModInnerFunctor* pInner = arFunctor.pInner;
            if (rEntry.ucOptional == 0)
            {
                if (!*pInner->pbSkipFlag || (static_cast<unsigned char>(pMod->iFormFlags >> 7) & 1) == 0)
                {
                    unsigned char ucRank = rEntry.ucRank;
                    ExamineModResult* pRes = pInner->pResult;
                    BGSKeyword* pKeyword = BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::kType_AttachPoint, pMod->usAttachPointIndex);

                    ExamineMenu* pMenu = pRes->pMenu;
                    if (pKeyword == pMenu->pSlots[pMenu->uiSelectedSlot].pAttachPoint &&
                        (static_cast<unsigned char>(pMod->iFormFlags >> 7) & 1) == 0)
                    {
                        const char* pName = pMod->GetFullName();
                        if (strlen(pName) != 0)
                        {
                            *pRes->ppOutMod = pMod;
                            *pRes->pOutRank = ucRank;
                            break;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_ad144527

// @f4 0x140b2cfd0  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_b79c7cef {
namespace BSContainer {
    enum ForEachResult {
        Stop = 0,
        Continue = 1
    };
}

namespace BGSMod {
    namespace Attachment {
        class Mod {
        public:
            uint8_t pad00[0x10];
            uint32_t flags;
        };
    }
}

struct BSDataBufferHeapAllocator {
    const uint8_t* buffer;
    uint32_t size;
};

union DataBufferEntryHeader {
    uint32_t raw;
    struct {
        uint8_t bytes[3];
        uint8_t type;
    };
};

template <uint32_t N, class Allocator>
struct BSTDataBuffer : public Allocator {
    template <class T>
    void GetBlock(uint32_t blockType, const T*& outPtr, uint32_t& outCount) const {
        if (buffer) {
            const DataBufferEntryHeader* header = reinterpret_cast<const DataBufferEntryHeader*>(buffer + size);
            if (header) {
                uint32_t offset = 0;
                for (uint32_t i = 0; i < N; ++i, ++header) {
                    uint8_t tag = header->type;
                    if (tag == blockType) {
                        outPtr = reinterpret_cast<const T*>(buffer + offset);
                        outCount = (header->raw & 0xffffff) / sizeof(T);
                        return;
                    }
                    if (tag == 0xff) {
                        break;
                    }
                    offset += header->raw & 0xffffff;
                }
            }
        }
        outPtr = 0;
        outCount = 0;
    }
};

struct ModIndexData {
    uint32_t modID;
    uint8_t index;
    uint8_t rank;
    uint8_t optional;
    uint8_t pad;
};

struct ExamineMenuModMatchInner {
    BGSMod::Attachment::Mod* mod;
    uint8_t* rankPtr;
    bool* foundPtr;
};

struct ExamineMenuModMatchOuter {
    bool* skipLoosePtr;
    ExamineMenuModMatchInner* inner;
};

struct ExamineMenuModMatchLambda {
    ExamineMenuModMatchOuter* outer;

    BSContainer::ForEachResult operator()(BGSMod::Attachment::Mod* mod, const ModIndexData& data) const {
        ExamineMenuModMatchOuter* o = outer;
        if (data.optional == 0) {
            if (*o->skipLoosePtr && ((uint8_t)(mod->flags >> 7) & 1)) {
                return BSContainer::Continue;
            }
            ExamineMenuModMatchInner* inner = o->inner;
            if (mod == inner->mod && *inner->rankPtr == data.rank) {
                *inner->foundPtr = true;
            }
            return (*inner->foundPtr == 0) ? BSContainer::Continue : BSContainer::Stop;
        }
        return BSContainer::Continue;
    }
};


class BGSObjectInstanceExtra : public BSExtraData {
public:
    static BGSMod::Attachment::Mod* GetModFromID(unsigned int id);

    void ForEachModIndexData(const ExamineMenuModMatchLambda& arFunctor) const;

    const BSTDataBuffer<1, BSDataBufferHeapAllocator>* pValues;
    unsigned short usItemIndex;
};

// src: PC_PDB_2019 0x140b2cfd0
void BGSObjectInstanceExtra::ForEachModIndexData(const ExamineMenuModMatchLambda& arFunctor) const {
    if (!pValues) {
        return;
    }

    const ModIndexData* entries = 0;
    uint32_t count = 0;
    pValues->GetBlock<ModIndexData>(0, entries, count);
    for (uint32_t i = 0; i < count; ++i) {
        BGSMod::Attachment::Mod* mod = GetModFromID(entries[i].modID);
        if (mod) {
            if (arFunctor(mod, entries[i]) == BSContainer::Stop) {
                break;
            }
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_b79c7cef

// @f4 0x140b2d0d0  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_ba38413a {
// src: PC_PDB_2019 0x140b2d0d0 (BGSObjectInstanceExtra::ForEachModIndexData<lambda>, Game/Interface/Menus/ExamineMenu.cpp)
// Finds the mod-index chunk of the instance data buffer and hands each entry to the functor until it says stop.

// src: PC_PDB_2019 (BSDataBufferHeapAllocator)
struct BSDataBufferHeapAllocator
{
    char* pBuffer;          // 00
    uint32_t uiHeaderOffset;  // 08: the chunk headers start here
};

// One chunk header of a data buffer: bits 0-23 the chunk size, byte 3 the chunk type (0xff ends the list).
union BSDataBufferChunkHeader
{
    uint32_t uiValue;
    struct
    {
        unsigned char ucSize[3];
        unsigned char ucType;
    };
};

// src: PC_PDB_2019 (BSTDataBuffer<N, Allocator>): a block of up to N typed chunks, described by 4-byte headers
// (bits 0-23 size, bits 24-31 type; type 0xff ends the list).
template <unsigned int N, class Allocator>
class BSTDataBuffer : public Allocator
{
public:
    // The entries of the chunk of the given type (none when the buffer has no such chunk).
    template <class T>
    struct ChunkView
    {
        ChunkView(const T* apData, uint32_t auiCount) : pData(apData), uiCount(auiCount) {}

        const T* pData;
        uint32_t uiCount;
    };

    template <class T>
    ChunkView<T> GetChunk(unsigned char aucType) const
    {
        const BSDataBufferChunkHeader* pHeader;
        if (this->pBuffer && (pHeader = (const BSDataBufferChunkHeader*)(this->pBuffer + this->uiHeaderOffset)) != 0)
        {
            uint32_t uiOffset = 0;
            for (uint32_t i = 0; i < N; ++i, ++pHeader)
            {
                unsigned char ucType = pHeader->ucType;
                if (ucType == aucType)
                    return ChunkView<T>((const T*)(this->pBuffer + uiOffset), (pHeader->uiValue & 0xffffff) / sizeof(T));
                if (ucType == 0xff)
                    break;
                uiOffset += pHeader->uiValue & 0xffffff;
            }
        }
        return ChunkView<T>(0, 0);
    }
};

// src: PC_PDB_2019 (BGSMod::Attachment::Mod index data, 8 bytes)
struct ModIndexData
{
    uint32_t uiModFormID;   // 00
    uint32_t uiFlags;       // 04
};

// The ExamineMenu lambda: its operator() is ExamineMenu_lambda_ba38413a_operator_call.
struct ExamineModFunctor;
int ExamineMenu_lambda_ba38413a_operator_call(const ExamineModFunctor* functor, const ModIndexData* data);

struct ExamineModFunctor
{
    int operator()(const ModIndexData* data) const { return ExamineMenu_lambda_ba38413a_operator_call(this, data); }
};

// src: PC_PDB_2019 (BGSObjectInstanceExtra)
class BGSObjectInstanceExtra
{
public:
    template <class F>
    void ForEachModIndexData(const F& arFunctor) const;

    char unk00[0x18];
    const BSTDataBuffer<1, BSDataBufferHeapAllocator>* pValues;   // 18
    unsigned short usItemIndex;                                    // 20
};

template <class F>
void BGSObjectInstanceExtra::ForEachModIndexData(const F& arFunctor) const
{
    if (pValues)
    {
        BSTDataBuffer<1, BSDataBufferHeapAllocator>::ChunkView<ModIndexData> mods = pValues->GetChunk<ModIndexData>(0);
        for (uint32_t i = 0; i < mods.uiCount; ++i)
        {
            if (!arFunctor(&mods.pData[i]))
                break;
        }
    }
}

template void BGSObjectInstanceExtra::ForEachModIndexData<ExamineModFunctor>(const ExamineModFunctor&) const;
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_ba38413a

// @f4 0x140b2d180  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_bd8d838d {
struct TableEntry {
    uint32_t formId;
    uint16_t unk04;
    uint8_t flag;
    uint8_t unk07;
};

struct Record {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
};

struct Result {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* boundObject;
};

struct FlagOwner {
    uint8_t flag;
};

struct Context {
    FlagOwner* unk00;
    void** unk08;
};

struct BGSObjectInstanceExtra {
    void* unk00;
    BSExtraData* pNext;
    void* unk10;
    RecordTable* pValues;
};

void* BGSObjectInstanceExtra_GetModFromID(uint32_t formId);
Result* BGSConstructibleObject_FindRecipe(Record* record);
void BGSTypedFormValuePair_ForEachPair_lambda_e475e2b7(void** local, void* bound);

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_bd8d838d(BGSObjectInstanceExtra* owner, Context** arFunctor)
{
    RecordTable* table = owner->pValues;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry* entries = 0;

    uint8_t* payload = table->payload;
    if (payload != 0)
    {
        uint8_t* trailer = payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry*)(payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    count = 0;

scan:
    for (uint32_t index = 0; index < count; ++index)
    {
        TableEntry* entry = &entries[index];
        Record* record = (Record*)BGSObjectInstanceExtra_GetModFromID(entry->formId);
        if (record == 0)
            continue;
        Context* context = *arFunctor;
        if (entry->flag != 0)
            continue;
        if (context->unk00->flag != 0 && ((uint8_t)(record->flags >> 7) & 1) != 0)
            continue;
        void** slot = context->unk08;
        Result* __restrict result = BGSConstructibleObject_FindRecipe(record);
        if (result == 0)
            continue;
        void* local = *slot;
        void* bound = result->boundObject;
        BGSTypedFormValuePair_ForEachPair_lambda_e475e2b7(&local, bound);
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_bd8d838d

// @f4 0x140b2d280  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_dd739411 {
void* BGSObjectInstanceExtra_GetModFromID(uint32_t formId);

struct TableEntry {
    uint32_t formId;
    uint32_t unk04;
};

struct TableOwner {
    void* unk00;
    void* unk08;
    void* unk10;
    RecordTable* table;
};

int ExamineMenu_lambda_7d3cd080_operator_call(void* context, void* record, TableEntry* entry);

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_dd739411(void* object, void* arFunctor)
{
    TableOwner* owner = (TableOwner*)object;
    void** context = (void**)arFunctor;
    RecordTable* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry* entries = 0;
    uint32_t index;

    if (table->payload != 0)
    {
        uint8_t* trailer = table->payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry*)(table->payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    entries = 0;
    count = 0;

scan:
    for (index = 0; index < count; ++index)
    {
        TableEntry* entry = &entries[index];
        void* record = BGSObjectInstanceExtra_GetModFromID(entry->formId);
        if (record != 0)
        {
            if (ExamineMenu_lambda_7d3cd080_operator_call(*context, record, entry) == 0)
                break;
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_dd739411

// @f4 0x140b2d350  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_e785bbf9 {
struct Record
{
    uint32_t id;
    uint8_t arg1;
    uint8_t arg2;
    uint8_t skip;
    uint8_t unk_07;
};

struct Header
{
    uint32_t word;
};

struct Settings
{
    uint8_t mode;
};

struct Handler
{
    Settings* settings;
    void* target;
};

struct Environment
{
    Handler* handler;
};

struct Item
{
    uint8_t unk_00[0x10];
    uint32_t flags;

    bool IsHidden() const { return ((flags >> 7) & 1) != 0; }
};

struct Stream
{
    uint8_t* data;
    uint32_t size;
};

struct BGSObjectInstanceExtra
{
    uint8_t unk_00[0x18];
    Stream* pValues;
};

extern Item* BGSObjectInstanceExtra_GetModFromID(uint32_t id);
extern int ExamineMenu_lambda_f844683a_operator_call(void* target, Item* item, uint8_t arg1, uint8_t arg2);

inline void Locate(const Stream* stream, Record*& records, uint32_t& count)
{
    uint8_t* data = stream->data;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + stream->size);
        if (header) {
            uint32_t offset = 0;
            for (uint32_t index = 0; index < 1; ++index) {
                uint8_t kind = reinterpret_cast<uint8_t*>(header)[3];
                if (kind == 0) {
                    records = reinterpret_cast<Record*>(data + offset);
                    count = (header->word >> 3) & 0x1fffff;
                    return;
                }
                if (kind == 0xff) {
                    break;
                }
                offset += header->word & 0xffffff;
                ++header;
            }
        }
    }
    records = 0;
    count = 0;
}

// Walks a packed table of records and applies each one to its item until one fails.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_e785bbf9(BGSObjectInstanceExtra* holder, Environment* arFunctor)
{
    Stream* stream = holder->pValues;
    if (!stream) {
        return;
    }
    Record* records;
    uint32_t count;
    Locate(stream, records, count);
    for (uint32_t index = 0; index < count; ++index) {
        Item* item = BGSObjectInstanceExtra_GetModFromID(records[index].id);
        if (!item) {
            continue;
        }
        Handler* handler = arFunctor->handler;
        if (records[index].skip != 0) {
            continue;
        }
        if (handler->settings->mode != 0 && item->IsHidden()) {
            continue;
        }
        if (!ExamineMenu_lambda_f844683a_operator_call(handler->target, item, records[index].arg1, records[index].arg2)) {
            break;
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_e785bbf9

// @f4 0x140b2d440  shared/extradata/BGSObjectInstanceExtra.h:200
namespace ns_BGSObjectInstanceExtra_ForEachObjectModPropertyModAndRank_lambda_f287a051 {
class TESBoundObject;
struct ExaminePropertyVisitor;

// src: PC_PDB_2019 0x141b114b0
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* scrapHeap;
    uint8_t* data;
    uint32_t capacity;
};

void BSTArrayBase_ctor(BSTArrayBase* array);
void BSTArrayBase_dtor(BSTArrayBase* array);
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator,
                  uint32_t capacity, uint32_t itemSize);

// src: reasoned names for the byte array and the callbacks that collect and visit mod priorities.
struct PriorityArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    PriorityArray() {
        allocator.scrapHeap = nullptr;
        allocator.data = nullptr;
        allocator.capacity = 0;
        BSTArrayBase_ctor(&base);
        BSTArrayBase_InitialReserve(&base, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&allocator), 32, 1);
    }

    void Clear() {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    void Add(uint8_t priority) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, 1);
        new (allocator.data + index) uint8_t(priority);
    }
};

struct CollectPriority {
    PriorityArray& priorities;
};

struct CollectModPriority {
    const bool& includeDisabled;
    const CollectPriority& collect;
};

struct CollectModIndex {
    const CollectModPriority& collect;
};

// src: PC_PDB_2019 0x140050bd0
namespace BGSMod {
class Container {
public:
    const void* properties;
    uint32_t propertyCount;
};

namespace Template {
class Item {
public:
    Item* GetParentItem() const;

    const TESBoundObject* object;
    const Item* parent;
    Container properties;
};
}

namespace Attachment {
class Mod;
}
}

// src: reasoned names for the form components and attachment data used during visitation.
struct TESFormLayout {
    void* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;

    bool IsDeleted() const {
        return (formFlags & (1u << 7)) != 0;
    }
};

struct FullNameComponent {
    void* vtable;
    const char* name;
};

struct DescriptionComponent {
    void* vtable;
    const void* descriptionFile;
    uint32_t descriptionOffset;
};

struct ModelMaterialSwapComponent {
    void* vtable;
    const char* modelName;
    const void* modelTextures;
    const void* materialSwap;
    const void* textureRemaps;
    const void* modelData;
    const void* modelResources;
    const void* modelTags;
};

namespace BGSMod {
namespace Attachment {
class Mod {
public:
    TESFormLayout form;
    FullNameComponent fullName;
    DescriptionComponent description;
    ModelMaterialSwapComponent model;
    Container properties;
    const void* attachPoint;
    const void* attachParentSlots;
    uint32_t attachParentSlotCount;
    const void* targetKeywords;
    uint32_t targetKeywordCount;
    uint32_t includedModCount;
    uint32_t attachFlags;
    uint8_t maxRank;
    uint8_t priority;
};
}
}

// src: reasoned names for the packed mod index and its data-buffer directory.
struct ModIndex {
    uint32_t formID;
    uint8_t attachIndex;
    uint8_t rank;
    bool disabled;
    uint8_t flags;
};

struct DataBlock {
    uint32_t byteSize : 24;
    uint32_t type : 8;
};

struct ModDataBuffer {
    const uint8_t* data;
    uint32_t size;

};

struct BSExtraDataLayout {
    void* vtable;
    BSExtraDataLayout* next;
    uint16_t flags;
};

// src: PC_PDB_2019 0x140b2d440
class BGSObjectInstanceExtra : public BSExtraDataLayout {
public:
    const BGSMod::Template::Item* GetItem(const TESBoundObject& object) const;
    static BGSMod::Attachment::Mod* GetModFromID(uint32_t formID);

    void ForEachObjectModPropertyModAndRank(const ExaminePropertyVisitor& arFunctor, const TESBoundObject* apObject,
                      bool abInOpOrder) const;

    template <class Visitor>
    void ForEachModIndexData(const Visitor& visit) const;

    template <class Visitor>
    void ForEachMod(const Visitor& visit, bool activeOnly) const;

    const ModDataBuffer* pValues;
    uint16_t usItemIndex;
};

struct ExaminePropertyVisitor;

// src: reasoned names for the operation filter and the property visitation state.
enum PropertyFilter {
    kSet,
    kAdd,
    kMultiply,
    kAll
};

struct PropertyVisitor {
    const PropertyFilter& filter;
    bool& foundAdd;
    bool& foundMultiply;
    const ExaminePropertyVisitor& visitor;
    const BGSMod::Attachment::Mod*& currentMod;
    uint8_t& currentRank;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_2100c132(const BGSObjectInstanceExtra* instance, const CollectModIndex& collect);
void BGSMod_Container_ForEachPropertyMod_lambda_220f705a(const BGSMod::Container* properties, const PropertyVisitor& visit);

// src: PC_PDB_2019 0x140b2d440
void BGSObjectInstanceExtra::ForEachObjectModPropertyModAndRank(const ExaminePropertyVisitor& arFunctor,
                                            const TESBoundObject* apObject, bool abInOpOrder) const {
    if (!this->pValues && this->usItemIndex == 0xffff) {
        return;
    }

    const BGSMod::Attachment::Mod* pcurrentmod = nullptr;
    bool bfoundmul = false;
    bool bfoundadd = false;
    PropertyFilter efilter = abInOpOrder ? kSet : kAll;
    uint8_t ccurrentrank = 1;
    PropertyVisitor propvisitor = {efilter, bfoundmul, bfoundadd, arFunctor, pcurrentmod, ccurrentrank};

    PriorityArray priorityA;
    priorityA.Add(0);
    if (abInOpOrder) {
        bool includeDisabled = true;
        const CollectPriority collect = {priorityA};
        const CollectModPriority collectMods = {includeDisabled, collect};
        const CollectModIndex visitMods = {collectMods};
        BGSObjectInstanceExtra_ForEachModIndexData_lambda_2100c132(this, visitMods);
    }

    for (uint32_t priorityIndex = 0; priorityIndex < priorityA.base.size;) {
        uint8_t cpri = priorityA.allocator.data[priorityIndex++];
        efilter = abInOpOrder ? kSet : kAll;
        uint32_t pass = 0;
        do {
            if (apObject && cpri == 0) {
                for (const BGSMod::Template::Item* item = this->GetItem(*apObject); item;
                     item = item->GetParentItem()) {
                    BGSMod_Container_ForEachPropertyMod_lambda_220f705a(&item->properties, propvisitor);
                }
            }

            ForEachMod([&abInOpOrder, &cpri, &pcurrentmod, &ccurrentrank, &propvisitor](
                                   const BGSMod::Attachment::Mod* mod, uint8_t rank) {
                if (!abInOpOrder || mod->priority == cpri) {
                    pcurrentmod = mod;
                    ccurrentrank = rank;
                    BGSMod_Container_ForEachPropertyMod_lambda_220f705a(&mod->properties, propvisitor);
                    pcurrentmod = nullptr;
                    ccurrentrank = 1;
                }
            }, false);

            if (!abInOpOrder) {
                break;
            }
            ++pass;
            if (pass == 1) {
                if (!bfoundmul) {
                    pass = 2;
                } else {
                    efilter = kAdd;
                    continue;
                }
            }
            if (pass == 2) {
                if (!bfoundadd) {
                    break;
                }
                efilter = kMultiply;
            }
        } while (pass < 3);
    }
    priorityA.Clear();
    BSTArrayBase_dtor(&priorityA.base);
}

// src: reasoned names for the mod index traversal and its enabled-mod filter.
template <class Visitor>
void BGSObjectInstanceExtra::ForEachModIndexData(const Visitor& visit) const {
    if (!pValues) {
        return;
    }
    const uint8_t* data = pValues->data;
    if (!data) {
        return;
    }
    const DataBlock* block = reinterpret_cast<const DataBlock*>(data + pValues->size);
    if (!block) {
        return;
    }

    uint32_t offset = 0;
    uint32_t blockIndex = 0;
    do {
        const uint8_t type = static_cast<uint8_t>(block->type);
        if (type == 0) {
            const ModIndex* entries = reinterpret_cast<const ModIndex*>(data + offset);
            uint32_t count = block->byteSize / sizeof(ModIndex);
            for (uint32_t index = 0; index < count; ++index) {
                visit(entries[index]);
            }
            return;
        }
        if (type == 0xff) {
            return;
        }
        ++blockIndex;
        offset += (block++)->byteSize;
    } while (blockIndex < 1);
}

template <class Visitor>
void BGSObjectInstanceExtra::ForEachMod(const Visitor& visit, bool activeOnly) const {
    const auto visitIndex = [&activeOnly, &visit](const ModIndex& entry) {
        BGSMod::Attachment::Mod* mod = BGSObjectInstanceExtra::GetModFromID(entry.formID);
        if (mod && !entry.disabled && (!activeOnly || !mod->form.IsDeleted())) {
            visit(mod, entry.rank);
        }
    };
    ForEachModIndexData([&visitIndex](const ModIndex& entry) { visitIndex(entry); });
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachObjectModPropertyModAndRank_lambda_f287a051

// @f4 0x140b2d7d0  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_ExamineMenu_ComponentBuilderFunctor {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class BGSComponent;

// src: PC_PDB_2019 0x140344ce0
class TESObjectMISC {
public:
    uint8_t GetDisplayIndex(BGSComponent* component);
};

// A form and the value paired with it.
struct Unknown_Pair {
    TESForm* form;
    uint32_t value;
};

// A position in a BSTArray.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray on the heap allocator.
template <class T>
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator<T> begin() const
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return Unknown_Iterator<T>(first);
    }
    Unknown_Iterator<T> end() const
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return Unknown_Iterator<T>(last);
    }
};

// A component and its display index.
struct Unknown_Entry {
    BGSComponent* component;
    uint8_t displayIndex;
};


// Collects the components of a pair list with their display indices.
struct ComponentBuilderFunctor {
    mutable Unknown_Array<Unknown_Entry> components;
    TESObjectMISC* item;
    mutable uint32_t changed;
};

// BGSTypedFormValuePair::ForEachPair<ExamineMenu::ComponentBuilderFunctor>  src: PC_PDB_2019 0x140b2d7d0
// Calls the functor on every pair of the list: adds each component with its display index.
void BGSTypedFormValuePair_ForEachPair_ExamineMenu_ComponentBuilderFunctor(const ComponentBuilderFunctor& arFunc, const Unknown_Array<Unknown_Pair>* apPairs)
{
    if (apPairs) {
        for (auto& pair : *apPairs) {
            TESForm* form = pair.form;
            if (form->cFormType == 8) {
                BGSComponent* component = reinterpret_cast<BGSComponent*>(form);
                uint8_t displayIndex = arFunc.item->GetDisplayIndex(component);
                Unknown_Functor functor;
                functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
                functor.allocator = &arFunc.components;
                uint32_t index = arFunc.components.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), arFunc.components.capacity, sizeof(Unknown_Entry));
                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                if (index != (uint32_t)-1) {
                    Unknown_Entry* slot = static_cast<Unknown_Entry*>(arFunc.components.data) + index;
                    if (slot) {
                        slot->component = component;
                        slot->displayIndex = displayIndex;
                    }
                }
                if (!arFunc.changed) {
                    arFunc.changed = 1;
                }
            }
        }
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_ExamineMenu_ComponentBuilderFunctor

// @f4 0x140b2d8d0  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_3b70e8c3 {
struct Entry
{
    void* value;
    uint8_t unknown008[8];
};

struct EntryArray
{
    Entry* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct Container
{
    void* object;
};

extern "C" void WorkbenchMenuBase_QueueCraftingComponent(void* object, void* value);

void BGSTypedFormValuePair_ForEachPair_lambda_3b70e8c3(Container* arFunc, const EntryArray* apPairs)
{
    if (apPairs)
    {
        Entry* begin = apPairs->count == 0 ? 0 : apPairs->data;
        Entry* end = apPairs->count == 0 ? 0 : apPairs->data + apPairs->count;
        for (Entry* entry = begin; entry != end; ++entry)
            WorkbenchMenuBase_QueueCraftingComponent(arFunc->object, entry->value);
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_3b70e8c3

// @f4 0x140b2d930  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_3e5ceb78 {
extern "C" int ExamineMenu_lambda_3e5ceb78_operator_call(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void BGSTypedFormValuePair_ForEachPair_lambda_3e5ceb78(void* arFunc, Arr* apPairs) {
    if (!apPairs) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = apPairs->size;
    if (n) {
        begin = apPairs->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!ExamineMenu_lambda_3e5ceb78_operator_call(arFunc, it->first, it->second)) break;
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_3e5ceb78

// @f4 0x140b2d9a0  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_5ebabcdf {
extern "C" int ExamineMenu_lambda_5ebabcdf_operator_call(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void BGSTypedFormValuePair_ForEachPair_lambda_5ebabcdf(void* arFunc, Arr* apPairs) {
    if (!apPairs) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = apPairs->size;
    if (n) {
        begin = apPairs->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!ExamineMenu_lambda_5ebabcdf_operator_call(arFunc, it->first, it->second)) break;
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_5ebabcdf

// @f4 0x140b2da10  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_702ac5f0 {
extern "C" int ExamineMenu_lambda_702ac5f0_operator_call(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void BGSTypedFormValuePair_ForEachPair_lambda_702ac5f0(void* arFunc, Arr* apPairs) {
    if (!apPairs) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = apPairs->size;
    if (n) {
        begin = apPairs->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!ExamineMenu_lambda_702ac5f0_operator_call(arFunc, it->first, it->second)) break;
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_702ac5f0

// @f4 0x140b2da80  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_9c81b566 {
extern "C" int ExamineMenu_lambda_9c81b566_operator_call(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void BGSTypedFormValuePair_ForEachPair_lambda_9c81b566(void* arFunc, Arr* apPairs) {
    if (!apPairs) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = apPairs->size;
    if (n) {
        begin = apPairs->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!ExamineMenu_lambda_9c81b566_operator_call(arFunc, it->first, it->second)) break;
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_9c81b566

// @f4 0x140b2daf0  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_a53904bf {
extern "C" int ExamineMenu_lambda_a53904bf_operator_call(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void BGSTypedFormValuePair_ForEachPair_lambda_a53904bf(void* arFunc, Arr* apPairs) {
    if (!apPairs) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = apPairs->size;
    if (n) {
        begin = apPairs->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!ExamineMenu_lambda_a53904bf_operator_call(arFunc, it->first, it->second)) break;
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_a53904bf

// @f4 0x140b2db60  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_b0fc7712 {
extern "C" int ExamineMenu_lambda_b0fc7712_operator_call(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void BGSTypedFormValuePair_ForEachPair_lambda_b0fc7712(void* arFunc, Arr* apPairs) {
    if (!apPairs) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = apPairs->size;
    if (n) {
        begin = apPairs->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!ExamineMenu_lambda_b0fc7712_operator_call(arFunc, it->first, it->second)) break;
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_b0fc7712

// @f4 0x140b2dbd0  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_c6aa9396 {
class Unknown_Key;

// A key and how many of it.
struct Unknown_Entry {
    Unknown_Entry(Unknown_Key* key, uint32_t count) : key(key), count(count) {}

    Unknown_Key* key;
    uint32_t count;
};

// A position in an array of entries.
struct Unknown_Iterator {
    explicit Unknown_Iterator(Unknown_Entry* item) : item(item) {}
    Unknown_Entry*& Get() { return item; }
    Unknown_Entry& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Unknown_Entry* item;
};

// A BSTArray<Unknown_Entry> on the heap allocator.
struct Unknown_Array {
    Unknown_Iterator begin() const
    {
        Unknown_Entry* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<Unknown_Entry*>(allocator.data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end() const
    {
        Unknown_Entry* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_Entry*>(allocator.data) + base.size;
        }
        return Unknown_Iterator(last);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSScrapArray<Unknown_Entry>.
struct Unknown_ScrapArray {
    Unknown_Entry* Data() const { return static_cast<Unknown_Entry*>(allocator.data); }
    Unknown_Iterator begin() const
    {
        Unknown_Entry* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = Data();
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end() const
    {
        Unknown_Entry* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown_Iterator(last);
    }

    void Push(Unknown_Key* key, uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (&Data()[index]) Unknown_Entry(key, count);
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Holds the totals.
struct Unknown_Totals {
    Unknown_ScrapArray* entries;
};

struct Unknown {
    void BGSTypedFormValuePair_ForEachPair_lambda_c6aa9396(const Unknown_Array* source);

    Unknown_Totals* totals;
};

// Adds every entry of source with a key and a non-zero count to the totals: to the key's total, or as a new entry
// when the key has none yet.
void Unknown::BGSTypedFormValuePair_ForEachPair_lambda_c6aa9396(const Unknown_Array* apPairs)
{
    if (apPairs) {
        for (auto& entry : *apPairs) {
            Unknown_Key* key = entry.key;
            uint32_t count = entry.count;
            Unknown_Totals* totals = this->totals;
            if (key && count) {
                bool add = true;
                for (auto& total : *totals->entries) {
                    if (total.key == key) {
                        total.count += count;
                        add = false;
                    }
                }
                if (add) {
                    totals->entries->Push(key, count);
                }
            }
        }
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_c6aa9396

// @f4 0x140b2dd80  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_da73b2bc {
extern "C" int ExamineMenu_lambda_da73b2bc_operator_call(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void BGSTypedFormValuePair_ForEachPair_lambda_da73b2bc(void* arFunc, Arr* apPairs) {
    if (!apPairs) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = apPairs->size;
    if (n) {
        begin = apPairs->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!ExamineMenu_lambda_da73b2bc_operator_call(arFunc, it->first, it->second)) break;
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_da73b2bc

// @f4 0x140b2ddf0  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_e475e2b7 {
class Unknown_Key;

// A key and how many of it.
struct Unknown_Entry {
    Unknown_Entry(Unknown_Key* key, uint32_t count) : key(key), count(count) {}

    Unknown_Key* key;
    uint32_t count;
};

// A position in an array of entries.
struct Unknown_Iterator {
    explicit Unknown_Iterator(Unknown_Entry* item) : item(item) {}
    Unknown_Entry*& Get() { return item; }
    Unknown_Entry& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Unknown_Entry* item;
};

// A BSTArray<Unknown_Entry> on the heap allocator.
struct Unknown_Array {
    Unknown_Iterator begin() const
    {
        Unknown_Entry* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<Unknown_Entry*>(allocator.data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end() const
    {
        Unknown_Entry* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_Entry*>(allocator.data) + base.size;
        }
        return Unknown_Iterator(last);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSScrapArray<Unknown_Entry>.
struct Unknown_ScrapArray {
    Unknown_Entry* Data() const { return static_cast<Unknown_Entry*>(allocator.data); }
    Unknown_Iterator begin() const
    {
        Unknown_Entry* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = Data();
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end() const
    {
        Unknown_Entry* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown_Iterator(last);
    }

    void Push(Unknown_Key* key, uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (&Data()[index]) Unknown_Entry(key, count);
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Holds the totals.
struct Unknown_Totals {
    Unknown_ScrapArray* entries;
};

struct Unknown {
    void BGSTypedFormValuePair_ForEachPair_lambda_e475e2b7(const Unknown_Array* source);

    Unknown_Totals* totals;
};

// Adds every entry of source with a key and a non-zero count to the totals: to the key's total, or as a new entry
// when the key has none yet.
void Unknown::BGSTypedFormValuePair_ForEachPair_lambda_e475e2b7(const Unknown_Array* apPairs)
{
    if (apPairs) {
        for (auto& entry : *apPairs) {
            Unknown_Key* key = entry.key;
            uint32_t count = entry.count;
            Unknown_Totals* totals = this->totals;
            if (key && count) {
                bool add = true;
                for (auto& total : *totals->entries) {
                    if (total.key == key) {
                        total.count += count;
                        add = false;
                    }
                }
                if (add) {
                    totals->entries->Push(key, count);
                }
            }
        }
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_e475e2b7

// @f4 0x140b2df40  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_ee5c3f3a {
extern "C" int ExamineMenu_lambda_ee5c3f3a_operator_call(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void BGSTypedFormValuePair_ForEachPair_lambda_ee5c3f3a(void* arFunc, Arr* apPairs) {
    if (!apPairs) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = apPairs->size;
    if (n) {
        begin = apPairs->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!ExamineMenu_lambda_ee5c3f3a_operator_call(arFunc, it->first, it->second)) break;
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_ee5c3f3a

// @f4 0x140b2dfb0  shared/formcomponents/BGSMod_Container.h:312
namespace ns_BGSMod_Container_ForEachPropertyMod_lambda_220f705a {
// addr: 0x140b2dfb0
// src: reasoned, PC_PDB_2019 0x140b2dfb0
// BGSMod::Container::ForEachPropertyMod, instantiated for an examine-menu lambda

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BSDataBufferHeapAllocator;

namespace BGSMod
{
    namespace Property
    {
        class Mod
        {
        public:
            uint64_t uiData0;       // 0x00
            uint32_t uiTarget : 11; // 0x08
            uint32_t uiType : 2;
            uint32_t uiRest : 19;
            uint32_t uiData1;       // 0x0c
        };
    }

    struct ChunkHeader
    {
        uint32_t uiSize : 24;
        uint32_t ucType : 8;
    };
}

BSContainer::ForEachResult ExamineMenu_lambda_f287a051_operator_call(void* apOwner, void* apItem, const BGSMod::Property::Mod& arMod, bool abFlag);

namespace BGSMod
{
    class ExamineModFunctor
    {
    public:
        const uint32_t* pFilter;    // 0x00
        bool* pbFoundFirst;         // 0x08
        bool* pbFoundSecond;        // 0x10
        void* pOwner;               // 0x18
        void** ppItem;              // 0x20
        const bool* pbFlag;         // 0x28

        BSContainer::ForEachResult operator()(const Property::Mod& arMod) const
        {
            BSContainer::ForEachResult eResult = BSContainer::kContinue;
            if (*pFilter != 3)
            {
                if (arMod.uiType == 1)
                    *pbFoundFirst = true;
                else if (arMod.uiType == 2)
                    *pbFoundSecond = true;
            }
            if (*pFilter == 3 || arMod.uiType == *pFilter)
                eResult = ExamineMenu_lambda_f287a051_operator_call(pOwner, *ppItem, arMod, *pbFlag);
            return eResult;
        }
    };

    class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator>
    {
    public:
        BSContainer::ForEachResult BGSMod_Container_ForEachPropertyMod_lambda_220f705a(const ExamineModFunctor& arFunctor) const;

        void GetChunk(uint32_t auiType, const void*& arpData, uint32_t& auiCount) const
        {
            if (data)
            {
                const char* pData = static_cast<const char*>(data);
                const ChunkHeader* pHeader = reinterpret_cast<const ChunkHeader*>(pData + uiCapacity);
                if (pHeader)
                {
                    uint32_t uiOffset = 0;
                    for (uint32_t i = 0; i < 2; ++i)
                    {
                        if (pHeader->ucType == auiType)
                        {
                            arpData = pData + uiOffset;
                            auiCount = (*reinterpret_cast<const uint32_t*>(pHeader) >> 4) & 0xFFFFF;
                            return;
                        }
                        if (pHeader->ucType == 0xFF)
                            break;
                        uiOffset += pHeader->uiSize;
                        ++pHeader;
                    }
                }
            }
            arpData = 0;
            auiCount = 0;
        }
    };
}

BSContainer::ForEachResult BGSMod::Container::BGSMod_Container_ForEachPropertyMod_lambda_220f705a(const ExamineModFunctor& arFunctor) const
{
    const void* pData;
    uint32_t uiModCount;
    GetChunk(1, pData, uiModCount);
    const Property::Mod* pMods = static_cast<const Property::Mod*>(pData);
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; eResult == BSContainer::kContinue && i < uiModCount; ++i)
        eResult = arFunctor(pMods[i]);
    return eResult;
}
}   // namespace ns_BGSMod_Container_ForEachPropertyMod_lambda_220f705a

// @f4 0x140b2e100  shared/misc/BGSInventoryItem.h:265
namespace ns_BGSInventoryItem_ForEachStack_lambda_10867f62 {

class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;
};


class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const throw();
    void* pHead;
    void* pTail;
    void* pFlags;
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aucType) const
    {
        BSAutoReadLock kLock(ExtraRWLock);
        return BaseList.GetExtraData(aucType);
    }
    uint64_t uiRefCount;
    BaseExtraList BaseList;            // +0x08
    mutable BSReadWriteLock ExtraRWLock;   // +0x20
};

namespace InventoryInterface
{
    class Handle
    {
    public:
        Handle& operator=(const unsigned int& auiID) throw();
        unsigned int uiID;
    };
}

namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        uint64_t uiRefCount;
        uint64_t uiCount;
        Stack* pNextStack;              // +0x10
        ExtraDataList* pExtra;          // +0x18
    };

    template <class F> BSContainer::ForEachResult ForEachStack(const F& arFunctor) const;
    void* pObject;
    Stack* pStackData;                  // +0x08
};

struct ItemOwner
{
    char pad000[0x3f0];
    InventoryInterface::Handle kHandle;   // +0x3f0
    uint32_t uiStackIndex;                // +0x3f4
};

// The lambda: finds the stack whose extra data of type 0x35 differs from the captured one.
struct FindStackLambda
{
    BSExtraData* const& rpExtra;
    ItemOwner* pOwner;
    const unsigned int& ruiHandleID;
    uint32_t& ruiIndex;
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        ExtraDataList* pExtra = arStack.pExtra;
        if (pExtra)
        {
            BSExtraData* pData = pExtra->GetByType(0x35);
            if (pData && rpExtra && !rpExtra->Compare(pData))
            {
                pOwner->kHandle = ruiHandleID;
                pOwner->uiStackIndex = ruiIndex;
                eResult = BSContainer::kStop;
            }
        }
        ++ruiIndex;
        return eResult;
    }
};

template <class F> BSContainer::ForEachResult BGSInventoryItem::ForEachStack(const F& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    Stack* pStack = pStackData;
    do
    {
        if (!pStack)
            break;
        eResult = arFunctor(*pStack);
        pStack = pStack->pNextStack;
    } while (eResult == BSContainer::kContinue);
    return eResult;
}

// src: PC_PDB_2019 0x140b2e100
template BSContainer::ForEachResult BGSInventoryItem::ForEachStack<FindStackLambda>(const FindStackLambda&) const;
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_10867f62

// @f4 0x140b2e1e0  shared/misc/BGSInventoryItem.h:265
namespace ns_BGSInventoryItem_ForEachStack_lambda_111f1ee1 {
struct Stack
{
    uint8_t pad00[0x10];
    Stack* spNextStack;   // 0x10
    uint8_t pad18[0xc];
    uint32_t flags;         // 0x24
};

struct BGSInventoryItem
{
    uint8_t pad00[8];
    Stack* spStackData;   // 0x08
};

struct InventoryUserUIInterfaceEntry
{
    uint8_t pad00[8];
    uint32_t flags;         // 0x08
    uint8_t pad0c[4];
    uint16_t inlineData[4]; // 0x10
    uint32_t usStackIndexA_iSize;         // 0x18
    uint16_t* data() { return (flags & 0x80000000) ? inlineData : *(uint16_t**)&inlineData; }
};

struct Ctx
{
    InventoryUserUIInterfaceEntry* table; // 0x00
    uint32_t* index;        // 0x08
    uint32_t* current;      // 0x10
    uint32_t** out;         // 0x18
};

int BGSInventoryItem_ForEachStack_lambda_111f1ee1(BGSInventoryItem* self, Ctx* arFunctor)
{
    Stack* node = self->spStackData;
    int result = 1;
    do
    {
        if (!node)
            break;
        result = 1;
        uint16_t* data = arFunctor->table->data();
        uint32_t cur = *arFunctor->current;
        if (data[*arFunctor->index] == cur)
        {
            if ((node->flags & 7) == 0)
            {
                **arFunctor->out = cur;
                result = 0;
            }
            ++*arFunctor->index;
            if (result == 1 && *arFunctor->index == arFunctor->table->usStackIndexA_iSize)
                result = 0;
        }
        ++*arFunctor->current;
        node = node->spNextStack;
    } while (result == 1);
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_111f1ee1

// @f4 0x140b2e5e0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_ShowingFeaturedItemVaultBoyEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingFeaturedItemVaultBoyEvent;
Owner* BSTGlobalEvent_EventSource_ShowingFeaturedItemVaultBoyEvent_ctor(Pool* pool, Part* part);
void BSTEventSource_ShowingFeaturedItemVaultBoyEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_ShowingFeaturedItemVaultBoyEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent)
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent = BSTGlobalEvent_EventSource_ShowingFeaturedItemVaultBoyEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingFeaturedItemVaultBoyEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_ShowingFeaturedItemVaultBoyEvent_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_ShowingFeaturedItemVaultBoyEvent

// @f4 0x140b2e640  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_lambda_72e8bcd3 {
uint32_t ArrayPartitionRecursive_lambda_72e8bcd3(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_lambda_72e8bcd3(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_lambda_72e8bcd3(CountedList* arArray, void* arFunctor) {
    uint32_t count = arArray->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_lambda_72e8bcd3(arArray, arFunctor, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_lambda_72e8bcd3(arArray, arFunctor, 0, found - 1);
            }
            if (found < arArray->count - 1) {
                ArrayQuickSortRecursive_lambda_72e8bcd3(arArray, arFunctor, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_lambda_72e8bcd3

// @f4 0x140b2e710  bscore/bstarrayalg.inl:336
namespace ns_SortedInsert_NiAVObject {
extern "C" int32_t FindFirstGreaterEqualSorted_NiAVObject_BGSKeyword_lambda_415acfef_bool(void* self, void* param_rdx, void* param_r8, void** out);
extern "C" void BSTArray_BSTTuple_NiAVObject_BGSKeyword_BSTArrayHeapAllocator_Insert(void* self, uint32_t index, void* value);

extern "C" int32_t SortedInsert_NiAVObject(void* arArray, void* arValue, void* arFunctor)
{
    void* local;
    int32_t index = FindFirstGreaterEqualSorted_NiAVObject_BGSKeyword_lambda_415acfef_bool(arArray, arValue, arFunctor, &local);
    if (index != -1) {
        BSTArray_BSTTuple_NiAVObject_BGSKeyword_BSTArrayHeapAllocator_Insert(arArray, (uint32_t)index, arValue);
    }
    return index;
}
}   // namespace ns_SortedInsert_NiAVObject

// @f4 0x140b2e780  game/interface/InventoryUserUIInterface.h:179
struct EntryOwner;
struct EntryData;
struct EntryState
{
    uint64_t baseState[15];
    bool initialized;

    void InventoryUserUIInterface_UpdateInventory_Full_lambda_bf11cf91(EntryOwner* owner, const EntryData* data);
};

void InventoryUserUIInterface_ClearEntries(EntryState* entry, EntryOwner* owner, const EntryData* data);
void InventoryUserUIInterface_AddEntries_lambda_bf11cf91(EntryState* entry, EntryOwner* owner, const EntryData* data);

void EntryState::InventoryUserUIInterface_UpdateInventory_Full_lambda_bf11cf91(EntryOwner* owner, const EntryData* data)
{
    InventoryUserUIInterface_ClearEntries(this, owner, data);
    InventoryUserUIInterface_AddEntries_lambda_bf11cf91(this, owner, data);
    initialized = false;
}

// @f4 0x140b2e7e0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSComponent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSComponent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSComponent_BSTArrayHeapAllocator_ctor

// @f4 0x140b2e800  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTTuple_BGSComponent_unsigned_char_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTTuple_BGSComponent_unsigned_char_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTTuple_BGSComponent_unsigned_char_BSTArrayHeapAllocator_ctor

// @f4 0x140b2e820  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTTuple_NiAVObject_BGSKeyword_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTTuple_NiAVObject_BGSKeyword_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTTuple_NiAVObject_BGSKeyword_BSTArrayHeapAllocator_ctor

// @f4 0x140b2e840  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTTuple_TESForm_unsigned_int_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTTuple_TESForm_unsigned_int_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTTuple_TESForm_unsigned_int_BSTArrayHeapAllocator_ctor

// @f4 0x140b2e940  bscore/bsttuple.h:31
namespace ns_BSTTuple_ctor_BSStringT_char_1_ExamineMenu {
void BSStringT_char_1_DynamicMemoryManagementPol_Set(char*, char*, uint32_t);
void ExamineMenu_PropertyModInfo_ctor(char*, char*);
extern char str_empty[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTTuple_ctor_BSStringT_char_1_ExamineMenu(char* self, char* arOtherPair)
{
    *reinterpret_cast<char**>(self) = 0;
    *reinterpret_cast<uint32_t*>((self + 0x8)) = 0;
    char* value1 = *reinterpret_cast<char**>(arOtherPair);
    char* value2 = value1 != 0 ? value1 : str_empty;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(self, value2, 0);
    ExamineMenu_PropertyModInfo_ctor((self + 0x10), (arOtherPair + 0x10));
    return self;
}
}   // namespace ns_BSTTuple_ctor_BSStringT_char_1_ExamineMenu

// @f4 0x140b2e990  bscore/bsttuple.h:29
namespace ns_BSTTuple_ctor_BSStringT_char_1_ExamineMenu_2 {
extern "C" char str_empty;

template <class T, int N, class Policy>
class BSStringT
{
public:
    BSStringT() : m_data(0), m_size(0) {}
    BSStringT(const char* apText) : m_data(0), m_size(0) { Set(apText, 0); }

    bool Set(const char* apText, unsigned long long auiLength);

    unsigned long long m_data;              // +0x00
    unsigned int m_size;                    // +0x08
};

namespace ExamineMenu
{
struct PropertyModInfo
{
    BSStringT<char, -1, DynamicMemoryManagementPol> m_name;     // +0x00
    BSStringT<char, -1, DynamicMemoryManagementPol> m_value;    // +0x10
    int m_first;                            // +0x20
    float m_second;                         // +0x24
    float m_third;                          // +0x28
    bool m_flag;                            // +0x2c

    PropertyModInfo()
        : m_name(&str_empty)
        , m_value(&str_empty)
        , m_first(0x7fffffff)
        , m_second(FLT_MAX)
        , m_third(FLT_MAX)
        , m_flag(false)
    {
    }
};
}

template <class A, class B>
struct BSTTuple
{
    A First;                                // +0x00
    B Second;                               // +0x10

    BSTTuple() : First(), Second() {}
};

template struct BSTTuple<BSStringT<char, -1, DynamicMemoryManagementPol>, ExamineMenu::PropertyModInfo>;
}   // namespace ns_BSTTuple_ctor_BSStringT_char_1_ExamineMenu_2

// @f4 0x140b2ea10  bscore/BSTValueEvent.h:323
namespace ns_BSTValueEventSource_ShowingFeaturedItemVaultBoyEvent_ctor {
extern "C" void* BSTValueEventSource_ShowingFeaturedItemVaultBoyEvent_vftable[];
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent;
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent[];
extern "C" uint8_t* BSTGlobalEvent_EventSource_ctor_ShowingFeaturedItemVaultBoyEvent(void* guard, uint8_t* arg);
extern "C" void BSTEventSource_RegisterSink_ShowingFeaturedItemVaultBoyEvent(void* mgrPlus10, void* self);
extern "C" void BSTValueEventSource_ShowingFeaturedItemVaultBoyEvent_BroadcastEvent(void* self);

struct PadBase {
    uint8_t pad00[0x1];
    uint8_t flag;
    PadBase() { flag = 0; }
};

struct EventSink {
    void* vtbl;
    EventSink() { vtbl = BSTValueEventSource_ShowingFeaturedItemVaultBoyEvent_vftable; }
};

struct EventSource : EventSink, PadBase {
    uint8_t pad_mid[0x2];
    LockFields lock;
    EventSource();
};

// Constructs the 7_BSTValueEventSource_VShowingFeaturedItemVaultB value event source and registers it with its manager.
// src: reasoned name
EventSource::EventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent = BSTGlobalEvent_EventSource_ctor_ShowingFeaturedItemVaultBoyEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
    }
    BSTEventSource_RegisterSink_ShowingFeaturedItemVaultBoyEvent(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent + 0x10, this);
    BSTValueEventSource_ShowingFeaturedItemVaultBoyEvent_BroadcastEvent(this);
}
}   // namespace ns_BSTValueEventSource_ShowingFeaturedItemVaultBoyEvent_ctor

// @f4 0x140b2ea80  bsmenu/tmenufactory.h:39
namespace ns_TMenuFactory_ExamineMenu_g_pExamineMenuNameA_ctor {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIPool BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_ExamineMenu_g_pExamineMenuNameA_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the ExamineMenu creator with the UI, creating the UI on first use.  src: STRING "ExamineMenu"
Registration* TMenuFactory_ExamineMenu_g_pExamineMenuNameA_ctor(Registration* registration, Argument* apfStaticUpdate)
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "ExamineMenu", TMenuFactory_ExamineMenu_g_pExamineMenuNameA_CreateMenu, apfStaticUpdate);
    return registration;
}
}   // namespace ns_TMenuFactory_ExamineMenu_g_pExamineMenuNameA_ctor

// @f4 0x140b2eb80  game/interface/menus/ExamineMenu.h:139
namespace ns_ExamineMenu_ComponentBuilderFunctor_ctor {
void BSTArrayBase_ctor(char*);
void BSTArrayHeapAllocator_ctor(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* ExamineMenu_ComponentBuilderFunctor_ctor(char* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor((self + 0x10));
    *reinterpret_cast<uint32_t*>((self + 0x20)) = 0x0;
    return self;
}
}   // namespace ns_ExamineMenu_ComponentBuilderFunctor_ctor

// @f4 0x140b2ee50  game/interface/menus/ExamineMenu.cpp:655
namespace ns_MiscItemFinder_ctor {
class TESBoundObject;
void* BSTArrayBase_ctor(BSTArrayBase* base);
void Scaleform_RefCountImpl_AddRef(void* object);
void WorkbenchMenuBase_GenerateBestRecipe(void* a, void* b, void* c, void* d);

struct MiscItemFinder
{
    void* RequiredItems_pScrapHeap;
    void* RequiredItems_pBuffer;
    uint32_t RequiredItems_uiAllocSize;
    uint32_t unk14;
    BSTArrayBase base;
    void* pSearchIngredient;
    void* pOutItemsA;
    void* pUIMovie;
    uint32_t uiCount;
    uint32_t uiAccountedFor;
};

MiscItemFinder* MiscItemFinder_ctor(MiscItemFinder* self, void* arExamineMenu, TESBoundObject* apIngredient, void* apOutArray,
                                void* arUIMovie, uint32_t auiCount, void* apRequiredItems, void* arOptimizedList)
{
    self->RequiredItems_pScrapHeap = 0;
    self->RequiredItems_pBuffer = 0;
    self->RequiredItems_uiAllocSize = 0;
    BSTArrayBase_ctor(&self->base);
    self->pSearchIngredient = apIngredient;
    self->pOutItemsA = apOutArray;
    if (arUIMovie != 0)
        Scaleform_RefCountImpl_AddRef(arUIMovie);
    (&self->pUIMovie)[0] = arUIMovie;
    self->uiCount = auiCount;
    self->uiAccountedFor = 0;
    WorkbenchMenuBase_GenerateBestRecipe(arExamineMenu, apRequiredItems, arOptimizedList, self);
    return self;
}
}   // namespace ns_MiscItemFinder_ctor

// @f4 0x140b2ef10
namespace ns_ExamineMenu_PropertyModInfo_ctor {
extern "C" void BSStringT_char_1_DynamicMemoryManagementPol_Set(void* self, const char* str, uint32_t a);
extern "C" char str_empty;

struct PropertyModInfo {
    uint8_t unk00[0x10];
    uint8_t unk10[0x10];
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint8_t unk2c;
};

extern "C" PropertyModInfo* ExamineMenu_PropertyModInfo_ctor(PropertyModInfo* self, PropertyModInfo* src)
{
    PropertyModInfo* rsi = self;
    char* rbx = &str_empty;
    *reinterpret_cast<uint64_t*>(self->unk00) = 0;
    *reinterpret_cast<uint32_t*>(self->unk00 + 8) = 0;
    char* rax = *reinterpret_cast<char**>(src->unk00);
    char* rdx = rbx;
    if (rax != nullptr) {
        rdx = rax;
    }
    BSStringT_char_1_DynamicMemoryManagementPol_Set(rsi, rdx, 0);
    uint8_t* p = rsi->unk10;
    *reinterpret_cast<uint64_t*>(p) = 0;
    *reinterpret_cast<uint32_t*>(p + 8) = 0;
    char* rax2 = *reinterpret_cast<char**>(src->unk10);
    if (rax2 != nullptr) {
        rbx = rax2;
    }
    BSStringT_char_1_DynamicMemoryManagementPol_Set(p, rbx, 0);
    rsi->unk20 = src->unk20;
    rsi->unk24 = src->unk24;
    rsi->unk28 = src->unk28;
    rsi->unk2c = src->unk2c;
    return rsi;
}
}   // namespace ns_ExamineMenu_PropertyModInfo_ctor

// @f4 0x140b2efa0  game/interface/menus/ExamineMenu.h:183
namespace ns_ExamineMenu_PropertyModInfo_ctor_2 {
// BSStringT: a counted string. The buffer pointer sits at +0x00 and the length at
// +0x08, so an empty string is a null pointer paired with a zero length.
template <typename CharT, int StrLen = -1, typename MemPolicy = DynamicMemoryManagementPol>
class BSStringT
{
public:
	bool Set(const CharT* a_str, std::uint64_t a_length);

	CharT* m_data;
	std::uint32_t m_dataSize;
};

// src: PC_PDB_2019 0x140b2efa0
class ExamineMenu
{
public:
	// One label/value row of the Examine menu's list of modifier properties.
	class PropertyModInfo
	{
	public:
		PropertyModInfo();

		BSStringT<char, -1, DynamicMemoryManagementPol> Label;
		BSStringT<char, -1, DynamicMemoryManagementPol> Value;
		int iValue;
		float fValue;
		float fMultBy;
		bool bMult;
	};
};

// A blank row: neither column has any text, and the numeric fields start at their
// widest range with no multiplier applied.
ExamineMenu::PropertyModInfo::PropertyModInfo()
{
	BSStringT<char, -1, DynamicMemoryManagementPol>* label = &Label;
	label->m_data = nullptr;
	label->m_dataSize = 0;
	label->Set("", 0);

	BSStringT<char, -1, DynamicMemoryManagementPol>* value = &Value;
	value->m_data = nullptr;
	value->m_dataSize = 0;
	value->Set("", 0);

	iValue = 0x7FFFFFFF;
	fValue = 3.402823466e+38f;
	fMultBy = 3.402823466e+38f;
	bMult = false;
}
}   // namespace ns_ExamineMenu_PropertyModInfo_ctor_2

// @f4 0x140b2f160  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSComponent_BSTArrayHeapAllocator_dtor {
struct BGSComponent;  // BGSComponent
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSComponent*, BSTArrayHeapAllocator>
struct BGSComponentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSComponent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSComponentPtrArray::BSTArray_BGSComponent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSComponent_BSTArrayHeapAllocator_dtor

// @f4 0x140b2f1a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_BGSComponent_unsigned_char_BSTArrayHeapAllocator_dtor {
struct BSTTupleBGSComponentUchar;  // BSTTuple<BGSComponent*,uchar>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<BGSComponent*,uchar>, BSTArrayHeapAllocator>
struct BSTTupleBGSComponentUcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTTuple_BGSComponent_unsigned_char_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleBGSComponentUcharArray::BSTArray_BSTTuple_BGSComponent_unsigned_char_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTTuple_BGSComponent_unsigned_char_BSTArrayHeapAllocator_dtor

// @f4 0x140b2f1e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_NiAVObject_BGSKeyword_BSTArrayHeapAllocator_dtor {
struct BSTTupleNiAVObjectBGSKeyword;  // BSTTuple<NiAVObject*,BGSKeyword*>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<NiAVObject*,BGSKeyword*>, BSTArrayHeapAllocator>
struct BSTTupleNiAVObjectBGSKeywordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTTuple_NiAVObject_BGSKeyword_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleNiAVObjectBGSKeywordArray::BSTArray_BSTTuple_NiAVObject_BGSKeyword_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTTuple_NiAVObject_BGSKeyword_BSTArrayHeapAllocator_dtor

// @f4 0x140b2f220  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_TESForm_unsigned_int_BSTArrayHeapAllocator_dtor {
struct BSTTupleTESFormUint;  // BSTTuple<TESForm*,uint>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<TESForm*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESFormUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTTuple_TESForm_unsigned_int_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleTESFormUintArray::BSTArray_BSTTuple_TESForm_unsigned_int_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTTuple_TESForm_unsigned_int_BSTArrayHeapAllocator_dtor

// @f4 0x140b2f2b0
namespace ns_BSTTuple_dtor_BSStringT {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void ExamineMenu_PropertyModInfo_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTTuple_dtor_BSStringT(char* self)
{
    ExamineMenu_PropertyModInfo_dtor((self + 0x10));
    char* value2 = *reinterpret_cast<char**>(self);
    if (value2 != 0) {
        int value3 = MemoryManager_Instance_uiinitFence;
        if (value3 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(value2, false);
        *reinterpret_cast<char**>(self) = 0;
    }
}
}   // namespace ns_BSTTuple_dtor_BSStringT

// @f4 0x140b2f310  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_ShowingFeaturedItemVaultBoyEvent_dtor {
extern "C" void* BSTValueEventSource_ShowingFeaturedItemVaultBoyEvent_vftable[];
extern "C" void* BSTEventSink_vftable_ShowingFeaturedItemVaultBoyEvent[];
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent;
extern "C" void BSTEventSource_UnregisterSink_ShowingFeaturedItemVaultBoyEvent(void* mgr, void* sink);
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
extern "C" void BSTValueEventSource_ShowingFeaturedItemVaultBoyEvent_BroadcastEvent(void* self);

struct AutoSpinLock {
    BSSpinLock* lock;
    AutoSpinLock(BSSpinLock* l) : lock(l) {
        BSSpinLock_Lock(l, 0);
    }
    ~AutoSpinLock() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct FlagWrap {
    uint8_t val;
    ~FlagWrap() {
        if (val) val = 0;
    }
};

struct EventSink {
    void* vtbl;
    ~EventSink() {
        vtbl = BSTEventSink_vftable_ShowingFeaturedItemVaultBoyEvent;
    }
};

struct EventSource : EventSink {
    uint8_t pad08[0x1];
    FlagWrap flag28;
    uint8_t padMid[0x2];
    BSSpinLock lock;

    ~EventSource();
};

// Unregisters and clears the VShowingFeaturedItemVaultBoyEvent value event source under spin-lock.
// src: reasoned name
EventSource::~EventSource()
{
    vtbl = BSTValueEventSource_ShowingFeaturedItemVaultBoyEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent) {
        BSTEventSource_UnregisterSink_ShowingFeaturedItemVaultBoyEvent(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent + 0x10, this);
    }
    {
        AutoSpinLock guard(&lock);
        if (flag28.val) flag28.val = 0;
        BSTValueEventSource_ShowingFeaturedItemVaultBoyEvent_BroadcastEvent(this);
    }
}
}   // namespace ns_BSTValueEventSource_ShowingFeaturedItemVaultBoyEvent_dtor

// @f4 0x140b2f3e0
namespace ns_ExamineMenu_ComponentBuilderFunctor_dtor {
struct ComponentBuilderFunctor : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(ComponentBuilderFunctor* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void ExamineMenu_ComponentBuilderFunctor_dtor(ComponentBuilderFunctor* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_ExamineMenu_ComponentBuilderFunctor_dtor

// @f4 0x140b2f420
namespace ns_ComponentCountVerifyFunc_dtor {
// src: PC_PDB_2019 0x140b2f420 (declaration types; members are read and written at byte offsets)

extern uint8_t Scaleform_GFx_Value_ObjectInterface_ArrVisitor_vftable[];
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(uint8_t*, uint8_t*, uint8_t*);

void ComponentCountVerifyFunc_dtor(uint8_t* self)
{
    if (((uint8_t)((uint8_t)(*(uint32_t*)(self + 0x38) >> (uint8_t)0x6) & (uint8_t)0x1) != (uint8_t)0x0)) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease((uint8_t*)*(uint64_t*)(self + 0x30), (self + 0x30), (uint8_t*)*(uint64_t*)(self + 0x40));
        *(uint64_t*)(self + 0x30) = (uint64_t)0;
    }
    *(uint32_t*)(self + 0x38) = 0;
    if (((uint8_t)((uint8_t)(((uint32_t*)(self + 0x18))[0] >> (uint8_t)0x6) & (uint8_t)0x1) != (uint8_t)0x0)) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease((uint8_t*)*(uint64_t*)(self + 0x10), (self + 0x10), (uint8_t*)*(uint64_t*)(self + 0x20));
        *(uint64_t*)(self + 0x10) = (uint64_t)0;
    }
    ((uint32_t*)(self + 0x18))[0] = 0;
    *(uint64_t*)(self) = (uint64_t)Scaleform_GFx_Value_ObjectInterface_ArrVisitor_vftable;
}
}   // namespace ns_ComponentCountVerifyFunc_dtor

// @f4 0x140b2f570
namespace ns_ExamineMenu_FXExamineMenu_FXExamineSubMenu_dtor {
// ExamineMenu_FXExamineMenu_FXExamineSubMenu_dtor: runs BSGFxShaderFXTarget_dtor on its part at +0xB0, then BSGFxShaderFXTarget_dtor on itself.
// src: reasoned (name unknown)
struct BSGFxShaderFXTarget {
    uint64_t unk00;  // 00

    void BSGFxShaderFXTarget_dtor();
};

struct FXExamineSubMenu {
    uint64_t unk00;  // 00
    uint64_t pObjectInterface;  // 08
    uint64_t unk10;  // 10
    uint64_t mValue;  // 18
    uint64_t DataAux;  // 20
    uint64_t pFunctionsA_pBuffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t pParentDisplayObject;  // 40
    uint64_t InitialState;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t ShaderFXObjectsA_pBuffer;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    BSGFxShaderFXTarget part;  // B0

    void BSGFxShaderFXTarget_dtor();
    void ExamineMenu_FXExamineMenu_FXExamineSubMenu_dtor();
};

void FXExamineSubMenu::ExamineMenu_FXExamineMenu_FXExamineSubMenu_dtor()
{
    part.BSGFxShaderFXTarget_dtor();
    BSGFxShaderFXTarget_dtor();
}
}   // namespace ns_ExamineMenu_FXExamineMenu_FXExamineSubMenu_dtor

// @f4 0x140b2f5a0
namespace ns_FindFormFunc_dtor {
namespace Scaleform {
namespace GFx {

// A Scaleform script value: the object interface, the type bits, then the payload.  src: RTTI (class key), Scaleform SDK layout
class Value {
public:
    class ObjectInterface {
    public:
        // Visits the elements of an array value.  src: RTTI
        class ArrVisitor {
        public:
            virtual ~ArrVisitor() {}
            virtual void Visit(uint32_t index, const Value& value) = 0;
        };
    };

    ~Value();

    bool IsManaged() const
    {
        return (type >> 6) & 1;
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    void* data;
};

}  // namespace GFx
}  // namespace Scaleform

// Releases a managed value's object.  src: reasoned name (Scaleform ObjectInterface::ObjectRelease)
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Scaleform::GFx::Value::ObjectInterface* objectInterface, Scaleform::GFx::Value* value, void* data);

// Drops the managed reference (type bit 0x40), then clears the type.
inline Scaleform::GFx::Value::~Value()
{
    if (IsManaged()) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, data);
        objectInterface = 0;
    }
    type = 0;
}

// An array visitor that holds one value.  src: reasoned name
class FindFormFunc : public Scaleform::GFx::Value::ObjectInterface::ArrVisitor {
public:
    void Visit(uint32_t index, const Scaleform::GFx::Value& value);
    void FindFormFunc_dtor();

    Scaleform::GFx::Value value;
};

// The visitor's teardown: destroys the held value, then the ArrVisitor base.
void FindFormFunc::FindFormFunc_dtor()
{
    value.~Value();
    this->ArrVisitor::~ArrVisitor();
}
}   // namespace ns_FindFormFunc_dtor

// @f4 0x140b2f600
namespace ns_MiscItemFinder_dtor {
void Scaleform_GFx_Movie_Release(char*);
void BSScrapArrayAllocator_Deallocate(char*);
void BSTArrayBase_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MiscItemFinder_dtor(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x30));
    if (value1 != 0) {
        Scaleform_GFx_Movie_Release(value1);
    }
    char* value3 = *reinterpret_cast<char**>((self + 0x8));
    if (value3 != 0) {
        BSScrapArrayAllocator_Deallocate(self);
        *reinterpret_cast<uint32_t*>((self + 0x18)) = 0;
    }
    BSTArrayBase_dtor((self + 0x18));
}
}   // namespace ns_MiscItemFinder_dtor

// @f4 0x140b2f650
namespace ns_ExamineMenu_PropertyModInfo_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ExamineMenu_PropertyModInfo_dtor(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x10));
    if (value1 != 0) {
        int value2 = MemoryManager_Instance_uiinitFence;
        if (value2 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        *reinterpret_cast<char**>((self + 0x10)) = 0;
    }
    char* value5 = *reinterpret_cast<char**>(self);
    if (value5 != 0) {
        int value6 = MemoryManager_Instance_uiinitFence;
        if (value6 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(value5, false);
        *reinterpret_cast<char**>(self) = 0;
    }
}
}   // namespace ns_ExamineMenu_PropertyModInfo_dtor

// @f4 0x140b2f6f0
namespace ns_RemoveUsedCountFunc_dtor {
namespace Scaleform {
namespace GFx {

// A value handed between the game and a movie.  src: RTTI (nested class names), GFx SDK naming
class Value {
public:
    class ObjectInterface {
    public:
        // Visits the elements of an array value.
        class ArrVisitor {
        public:
            virtual ~ArrVisitor() throw() {}
            virtual void Visit(uint32_t index, const Value& value) = 0;
        };

        void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value* value, void* data) throw();
    };

    enum { ManagedBit = 6 };

    Value() : objectInterface(0), type(0) {}
    ~Value() throw()
    {
        if (IsManaged()) {
            objectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, data);
            objectInterface = 0;
        }
        type = 0;
    }

    bool IsManaged() const { return (type >> ManagedBit) & 1; }

    ObjectInterface* objectInterface;
    uint32_t type;
    void* data;
    uint64_t unk18;
};

}  // namespace GFx
}  // namespace Scaleform

// An array visitor that keeps two values.  Its destructor is the one the compiler writes: it releases the second
// value, then the first, then ends the visitor base.  The class is a template here only so that this implicit
// destructor is emitted as a function of its own; the tag parameter stands for nothing.
template <class Tag>
class TwoValueVisitor : public Scaleform::GFx::Value::ObjectInterface::ArrVisitor {
public:
    TwoValueVisitor() {}

    Scaleform::GFx::Value first;
    Scaleform::GFx::Value second;
};

template class TwoValueVisitor<int>;
void FUN_keep_TwoValueVisitor(TwoValueVisitor<int>* visitor) { visitor->TwoValueVisitor<int>::~TwoValueVisitor(); }
}   // namespace ns_RemoveUsedCountFunc_dtor

// @f4 0x140b2f890  game/interface/menus/ExamineMenu.h:142
namespace ns_ExamineMenu_ComponentBuilderFunctor_operator_call {
// The event the handler receives.  src: reasoned name
struct Event {
    unsigned char pad00[0x1a];  // 0x00
    uint8_t type;               // 0x1a
};

// The handler's owning object.  src: reasoned name
struct Handler {
    unsigned char pad00[0x18];  // 0x00
    void* field18;              // 0x18
    uint32_t field20;           // 0x20
};

extern "C" bool TESObjectMISC_GetDisplayIndex(void* object);
extern "C" void BSTArray_Add_BGSComponent(Handler* self, Event* event, bool result);

// Handles an event and marks the handler as fired.  src: reasoned name
int ExamineMenu_ComponentBuilderFunctor_operator_call(Handler* self, Event* apForm)
{
    if (apForm->type == 8) {
        BSTArray_Add_BGSComponent(self, apForm, TESObjectMISC_GetDisplayIndex(self->field18));
        if (!self->field20)
            self->field20 = 1;
    }
    return BSContainer::Continue;
}
}   // namespace ns_ExamineMenu_ComponentBuilderFunctor_operator_call

// @f4 0x140b2ff00
namespace ns_BSTEventSink_scalar_deleting_dtor_ShowingFeaturedItemVaultBoyEvent {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class ShowingFeaturedItemVaultBoyEvent;

template <class TEvent> class BSTEventSink;

template <class T> class BSTValueRequestEvent;

// src: RTTI (.?AV?$BSTEventSink@V?$BSTValueRequestEvent@VShowingFeaturedItemVaultBoyEvent@@@@@@)
template <>
class BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>* object, unsigned int flags)
{
    object->BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_ShowingFeaturedItemVaultBoyEvent

// @f4 0x140b2ff50
namespace ns_BSTValueEventSource_scalar_deleting_dtor_ShowingFeaturedItemVaultBoyEvent {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class ShowingFeaturedItemVaultBoyEvent;

template <class T> class BSTValueEventSource;

void BSTValueEventSource_ShowingFeaturedItemVaultBoyEvent_dtor(BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent>* object);  // BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent>'s destructor

// src: RTTI (slot 0 of BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent>'s vtable, .?AV?$BSTValueEventSource@VShowingFeaturedItemVaultBoyEvent@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent>* object, unsigned int flags)
{
    BSTValueEventSource_ShowingFeaturedItemVaultBoyEvent_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTValueEventSource_scalar_deleting_dtor_ShowingFeaturedItemVaultBoyEvent

// @f4 0x140b2ffb0
namespace ns_Scaleform_GFx_Value_ObjectInterface_ArrVisitor_scalar_deleting_dtor {
struct OwnedObject;

// The event sink's virtual table.
extern const void* const Scaleform_GFx_Value_ObjectInterface_ArrVisitor_vftable[];

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct ArrVisitor
{
    const void* const* vtable; // 0x00
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

void* Scaleform_GFx_Value_ObjectInterface_ArrVisitor_scalar_deleting_dtor(ArrVisitor* sink, uint32_t flags)
{
    sink->vtable = Scaleform_GFx_Value_ObjectInterface_ArrVisitor_vftable;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)sink, 0);
    }
    return sink;
}
}   // namespace ns_Scaleform_GFx_Value_ObjectInterface_ArrVisitor_scalar_deleting_dtor

// @f4 0x140b30000
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t Scaleform_GFx_Value_ObjectInterface_ArrVisitor_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* CheckItemSelectListFunc_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = Scaleform_GFx_Value_ObjectInterface_ArrVisitor_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x140b30050
namespace ns_ComponentCountVerifyFunc_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class ComponentCountVerifyFunc;

void ComponentCountVerifyFunc_dtor(ComponentCountVerifyFunc* object);  // ComponentCountVerifyFunc's destructor

// src: RTTI (slot 0 of ComponentCountVerifyFunc's vtable, .?AVComponentCountVerifyFunc@?A0xe745e2a6@@ (in an anonymous namespace in the original): its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ComponentCountVerifyFunc* object, unsigned int flags)
{
    ComponentCountVerifyFunc_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ComponentCountVerifyFunc_scalar_deleting_dtor

// @f4 0x140b300b0
extern "C" void ExamineMenu_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *ExamineMenu_scalar_deleting_dtor(unsigned int flag);
};

void *ObjectStub::ExamineMenu_scalar_deleting_dtor(unsigned int flag)
{
    ExamineMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}

// @f4 0x140b300f0
namespace ns_ExitCallback_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVICallback@ExamineConfirmMenu@@)
class ExamineConfirmMenu {
public:
    class ICallback {
    public:
        virtual ~ICallback() {}
    };
};

// src: RTTI (.?AVExitCallback@?A0xe745e2a6@@; in an anonymous namespace in the original)
class ExitCallback : public ExamineConfirmMenu::ICallback {
public:
    virtual ~ExitCallback() {}
};

// src: RTTI (slot 0 of ExitCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ExitCallback* object, unsigned int flags)
{
    object->ExitCallback::~ExitCallback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ExitCallback_scalar_deleting_dtor

// @f4 0x140b30140
namespace ns_ExamineMenu_FXExamineMenu_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void ExamineMenu_FXExamineMenu_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ExamineMenu_FXExamineMenu_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ExamineMenu_FXExamineMenu_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_ExamineMenu_FXExamineMenu_scalar_deleting_dtor

// @f4 0x140b301a0
namespace ns_ExamineMenu_FXExamineMenu_FXExamineSubMenu_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;extern int MemoryManager_Instance_uiinitFence;void MemoryManager_UpdateInitState(MemoryManager*,int*);
struct BSGFxShaderFXTarget{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void BSGFxShaderFXTarget_dtor();};struct FXExamineSubMenu:BSGFxShaderFXTarget{BSGFxShaderFXTarget member;FXExamineSubMenu* ExamineMenu_FXExamineMenu_FXExamineSubMenu_scalar_deleting_dtor(unsigned);};
FXExamineSubMenu* FXExamineSubMenu::ExamineMenu_FXExamineMenu_FXExamineSubMenu_scalar_deleting_dtor(unsigned flags){member.BSGFxShaderFXTarget_dtor();BSGFxShaderFXTarget::BSGFxShaderFXTarget_dtor();if(flags&1){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.Deallocate(this,false);}return this;}
}   // namespace ns_ExamineMenu_FXExamineMenu_FXExamineSubMenu_scalar_deleting_dtor

// @f4 0x140b30210
namespace ns_FindFormFunc_scalar_deleting_dtor {
namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* value, void* object);
    };

    bool IsManaged() const { return ((type >> 6) & 1) != 0; }

    void Reset()
    {
        if (IsManaged())
        {
            objectInterface->ObjectRelease(this, object);
            objectInterface = 0;
        }
        type = 0;
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    void* object;
};
}
}

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern const void* const Scaleform_GFx_Value_ObjectInterface_ArrVisitor_vftable[];

class MemoryManager
{
public:
    static MemoryManager* GetInstance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* object, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

struct FindFormFunc
{
    const void* const* visitorVtable;
    Scaleform::GFx::Value result;

    void* Destroy(unsigned int flags);
};

// src: PC_PDB_2019 0x140b30210 (FindFormFunc scalar deleting destructor)
void* FindFormFunc::Destroy(unsigned int flags)
{
    result.Reset();
    visitorVtable = Scaleform_GFx_Value_ObjectInterface_ArrVisitor_vftable;

    if ((flags & 1) != 0)
        MemoryManager::GetInstance()->Deallocate(this, false);

    return this;
}
}   // namespace ns_FindFormFunc_scalar_deleting_dtor

// @f4 0x140b302a0
namespace ns_InspectModeRepeatHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AUInspectModeRepeatHandler@?A0xe745e2a6@@; in an anonymous namespace in the original)
struct InspectModeRepeatHandler : public BSInputEventUser {
public:
    virtual ~InspectModeRepeatHandler() {}
};

// src: RTTI (slot 0 of InspectModeRepeatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(InspectModeRepeatHandler* object, unsigned int flags)
{
    object->InspectModeRepeatHandler::~InspectModeRepeatHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_InspectModeRepeatHandler_scalar_deleting_dtor

// @f4 0x140b302f0
namespace ns_ModConfirmCallback_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVICallback@ExamineConfirmMenu@@)
class ExamineConfirmMenu {
public:
    class ICallback {
    public:
        virtual ~ICallback() {}
    };
};

// src: RTTI (.?AVModConfirmCallback@?A0xe745e2a6@@; in an anonymous namespace in the original)
class ModConfirmCallback : public ExamineConfirmMenu::ICallback {
public:
    virtual ~ModConfirmCallback() {}
};

// src: RTTI (slot 0 of ModConfirmCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ModConfirmCallback* object, unsigned int flags)
{
    object->ModConfirmCallback::~ModConfirmCallback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ModConfirmCallback_scalar_deleting_dtor

// @f4 0x140b30340
namespace ns_RemoveUsedCountFunc_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class RemoveUsedCountFunc;

void RemoveUsedCountFunc_dtor(RemoveUsedCountFunc* object);  // RemoveUsedCountFunc's destructor

// src: RTTI (slot 0 of RemoveUsedCountFunc's vtable, .?AVRemoveUsedCountFunc@?A0xe745e2a6@@ (in an anonymous namespace in the original): its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(RemoveUsedCountFunc* object, unsigned int flags)
{
    RemoveUsedCountFunc_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_RemoveUsedCountFunc_scalar_deleting_dtor

// @f4 0x140b303a0
namespace ns_ScrapItemCallback_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVICallback@ExamineConfirmMenu@@)
class ExamineConfirmMenu {
public:
    class ICallback {
    public:
        virtual ~ICallback() {}
    };
};

// src: RTTI (.?AVScrapItemCallback@?A0xe745e2a6@@; in an anonymous namespace in the original)
class ScrapItemCallback : public ExamineConfirmMenu::ICallback {
public:
    virtual ~ScrapItemCallback() {}
};

// src: RTTI (slot 0 of ScrapItemCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ScrapItemCallback* object, unsigned int flags)
{
    object->ScrapItemCallback::~ScrapItemCallback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ScrapItemCallback_scalar_deleting_dtor

// @f4 0x140b303f0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSScrapArrayAllocator_Add {
// The same machine code as BSTArray<BSTTuple<BGSKeyword*,uint>,BSScrapArrayAllocator>::Add(BSTTuple<BGSKeyword*,uint>&) (0x14015f120); the declarations below are named after that copy's types.

// BSTTuple<BGSKeyword*,uint>
struct BSTTupleBGSKeywordUint {
    BSTTupleBGSKeywordUint(const BSTTupleBGSKeywordUint& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint32_t value1;
};
class ScrapHeap;

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSScrapArrayAllocator>
struct BSTTupleBGSKeywordUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSScrapArrayAllocator_Add(const BSTTupleBGSKeywordUint& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleBGSKeywordUintArrayScrap::BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSScrapArrayAllocator_Add(const BSTTupleBGSKeywordUint& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBGSKeywordUint));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleBGSKeywordUint*>(data)[index]) BSTTupleBGSKeywordUint(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSScrapArrayAllocator_Add

// @f4 0x140b30460  bscore/BSTArray.inl:602
namespace ns_BSTArray_BSTTuple_TESForm_unsigned_int_BSTArrayHeapAllocator_Add {
// BSTTuple<TESForm*,uint>
struct BSTTupleTESFormUint {
    BSTTupleTESFormUint(const BSTTupleTESFormUint& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<TESForm*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESFormUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTTupleTESFormUint&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BSTTupleTESFormUintArray::Add(BSTTupleTESFormUint&& amValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleTESFormUint));
    new (&static_cast<BSTTupleTESFormUint*>(data)[index]) BSTTupleTESFormUint(amValue);
    return index;
}
}   // namespace ns_BSTArray_BSTTuple_TESForm_unsigned_int_BSTArrayHeapAllocator_Add

// @f4 0x140b30580  shared/misc/VatsEffectControl.h:125
namespace ns_VatsEffectControl_AddEffectOccluder {

struct SmartPointer
{
    SmartPointer(const SmartPointer& other)
    {
        pointer = other.pointer;
        RefCounted* p = other.pointer;
        if (p)
            _InterlockedIncrement(&p->refCount);
        pointer = p;
    }

    RefCounted* pointer;
};

struct PointerArray : public BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

extern PointerArray VatsEffectControl_EffectOccluders;

void VatsEffectControl_AddEffectOccluder(const SmartPointer* aspOccluder)
{
    uint32_t capacity = VatsEffectControl_EffectOccluders.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&VatsEffectControl_EffectOccluders);
    uint32_t index = VatsEffectControl_EffectOccluders.base.AddUninitialized(functor, capacity, 8);
    if (index != 0xffffffff)
    {
        SmartPointer* slot = (SmartPointer*)VatsEffectControl_EffectOccluders.data + index;
        if (slot)
            new (slot) SmartPointer(*aspOccluder);
    }
}
}   // namespace ns_VatsEffectControl_AddEffectOccluder

// @f4 0x140b30600  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSComponent {
struct BSTTupleBGSComponentUchar;  // BSTTuple<BGSComponent*,uchar>

// BSTArray<BSTTuple<BGSComponent*,uchar>, BSTArrayHeapAllocator>
struct BSTTupleBGSComponentUcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBGSComponentUcharArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<BGSComponent*,uchar>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BGSComponent

// @f4 0x140b30640  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTTuple_TESForm {
struct BSTTupleTESFormUint;  // BSTTuple<TESForm*,uint>

// BSTArray<BSTTuple<TESForm*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESFormUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleTESFormUintArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<TESForm*,uint>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSTTuple_TESForm

// @f4 0x140b30680  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_ExamineMenu {
struct BSTTupleBSStringTChar1DynamicMemoryManagementPolExamineMenu_PropertyModInfo;  // BSTTuple<BSStringT<char,-1,DynamicMemoryManagementPol>,ExamineMenu::PropertyModInfo>
class ScrapHeap;

// BSTArray<BSTTuple<BSStringT<char,-1,DynamicMemoryManagementPol>,ExamineMenu::PropertyModInfo>, BSScrapArrayAllocator>
struct BSTTupleBSStringTChar1DynamicMemoryManagementPolExamineMenu_PropertyModInfoArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBSStringTChar1DynamicMemoryManagementPolExamineMenu_PropertyModInfoArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(BSTTuple<BSStringT<char,-1,DynamicMemoryManagementPol>,ExamineMenu::PropertyModInfo>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_ExamineMenu

// @f4 0x140b306c0  bscore/BSTValueEvent.h:412
namespace ns_BSTValueEventSource_ShowingFeaturedItemVaultBoyEvent_BroadcastEvent {
struct Request {
    uint8_t value;
    uint8_t hasValue;
};

struct Registry {
    char field_00[8];
};

struct Manager {
    char field_00[0x10];
    Registry registry;
};

struct LockedObject {
    char field_00[8];
    uint8_t value;
    uint8_t hasValue;
    char field_0a[2];
    BSSpinLock lock;
};

extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingFeaturedItemVaultBoyEvent;
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
Manager* BSTGlobalEvent_EventSource_ShowingFeaturedItemVaultBoyEvent_ctor(void* table, char* name);
void BSTEventSource_ShowingFeaturedItemVaultBoyEvent_Notify(Registry* registry, Request* request);

inline void Release(BSSpinLock* lock)
{
    if (lock) {
        lock->Unlock();
    }
}

// Sends a request carrying the object's value, if it has one, to the shared manager while holding the lock.
void BSTValueEventSource_ShowingFeaturedItemVaultBoyEvent_BroadcastEvent(LockedObject* object)
{
    BSSpinLock* lock = &object->lock;
    BSSpinLock_Lock(lock, 0);
    if (object->hasValue) {
        Request request;
        request.value = object->value;
        request.hasValue = 1;
        if (!BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent)
            BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent = BSTGlobalEvent_EventSource_ShowingFeaturedItemVaultBoyEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingFeaturedItemVaultBoyEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTEventSource_ShowingFeaturedItemVaultBoyEvent_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent->registry, &request);
    } else {
        Request request;
        request.hasValue = 0;
        if (!BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent)
            BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent = BSTGlobalEvent_EventSource_ShowingFeaturedItemVaultBoyEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingFeaturedItemVaultBoyEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTEventSource_ShowingFeaturedItemVaultBoyEvent_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent->registry, &request);
    }
    Release(lock);
}
}   // namespace ns_BSTValueEventSource_ShowingFeaturedItemVaultBoyEvent_BroadcastEvent

// @f4 0x140b30790  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSComponent_BSTArrayHeapAllocator_Clear {
struct BGSComponent;  // BGSComponent

// BSTArray<BGSComponent*, BSTArrayHeapAllocator>
struct BGSComponentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSComponentPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSComponent_BSTArrayHeapAllocator_Clear

// @f4 0x140b307c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTTuple_BGSComponent_unsigned_char_BSTArrayHeapAllocator_Clear {
struct BSTTupleBGSComponentUchar;  // BSTTuple<BGSComponent*,uchar>

// BSTArray<BSTTuple<BGSComponent*,uchar>, BSTArrayHeapAllocator>
struct BSTTupleBGSComponentUcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleBGSComponentUcharArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_BGSComponent_unsigned_char_BSTArrayHeapAllocator_Clear

// @f4 0x140b307f0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTTuple_TESForm_unsigned_int_BSTArrayHeapAllocator_Clear {
struct BSTTupleTESFormUint;  // BSTTuple<TESForm*,uint>

// BSTArray<BSTTuple<TESForm*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESFormUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleTESFormUintArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_TESForm_unsigned_int_BSTArrayHeapAllocator_Clear

// @f4 0x140b30ac0  game/interface/menus/WorkbenchMenuBase.h:104
void IMenu_HandleEvent();

void WorkbenchMenuBase_HandleEvent_ButtonEvent(void)
{
    IMenu_HandleEvent();
    return;
}

// @f4 0x140b30ad0  game/interface/menus/WorkbenchMenuBase.h:103
namespace ns_WorkbenchMenuBase_HandleEvent_ThumbstickEvent {
struct Inventory3DManager {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void target();
};
struct WorkbenchMenuBase {
    char m_pad_0[0x100];
    Inventory3DManager m_base;
};

void WorkbenchMenuBase_HandleEvent_ThumbstickEvent(WorkbenchMenuBase* self) { self->m_base.target(); }
}   // namespace ns_WorkbenchMenuBase_HandleEvent_ThumbstickEvent

// @f4 0x140b30ae0  bscore/BSTArray.inl:745
namespace ns_BSTArray_BSTTuple_NiAVObject_BGSKeyword_BSTArrayHeapAllocator_Insert {
class BGSKeyword;

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
    BSTTuple(const BSTTuple& other) : first(other.first), second(other.second) {}
};

inline void* operator new(size_t, void* where) { return where; }
inline void operator delete(void*, void*) {}

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray
{
public:
    Allocator allocator;
    BSTArrayBase base;

    bool Insert(unsigned int aiIndex, T const& aValue);
};

// src: PC_PDB_2019 0x140b30ae0
template <>
bool BSTArray<BSTTuple<NiAVObject*, BGSKeyword const*>, BSTArrayHeapAllocator>::Insert(
    unsigned int aiIndex,
    BSTTuple<NiAVObject*, BGSKeyword const*> const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    bool inserted = BSTArrayBase_InsertUninitialized(&base, functor, allocator.data, allocator.capacity, aiIndex, sizeof(BSTTuple<NiAVObject*, BGSKeyword const*>));
    if (inserted)
    {
        new (static_cast<BSTTuple<NiAVObject*, BGSKeyword const*>*>(allocator.data) + aiIndex)
            BSTTuple<NiAVObject*, BGSKeyword const*>(aValue);
    }
    return inserted;
}
}   // namespace ns_BSTArray_BSTTuple_NiAVObject_BGSKeyword_BSTArrayHeapAllocator_Insert

// @f4 0x140b30b60  bscore/BSTArray.inl:1024
namespace ns_BSTArray_InsertUninitialized_NiAVObject {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized_NiAVObject(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized_NiAVObject(uint32_t aiIndex)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, aiIndex, 16);
}
}   // namespace ns_BSTArray_InsertUninitialized_NiAVObject

// @f4 0x140b30bb0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_TESBoundObject {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArray_MoveItems_TESBoundObject(char* apThis, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	pArray->kBase.MoveItems(pArray->kAlloc.data, aiDestIndex, aiSrcIndex, aiCount, 0x10);
}
}   // namespace ns_BSTArray_MoveItems_TESBoundObject

// @f4 0x140b30be0  bscore/bstevent.h:207
namespace ns_BSTEventSource_ShowingFeaturedItemVaultBoyEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_ShowingFeaturedItemVaultBoyEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_ShowingFeaturedItemVaultBoyEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_ShowingFeaturedItemVaultBoyEvent_Notify

// @f4 0x140b30ee0  game/interface/menus/ExamineMenu.cpp:389
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ExitCallback_OnAccept(char* self)
{
    char* v1 = *reinterpret_cast<char**>((self + 0x8));
    *reinterpret_cast<uint8_t*>((v1 + 0x2F1)) = 0x1;
}

// @f4 0x140b30ef0  game/interface/menus/ExamineMenu.cpp:403
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ModConfirmCallback_OnAccept(char* self)
{
    char* v1 = *reinterpret_cast<char**>((self + 0x8));
    char* v2 = *reinterpret_cast<char**>(v1);
    (*reinterpret_cast<void (***)(char*, uint32_t)>(v1))[23](v1, 0);
}

// @f4 0x140b30f00  game/interface/menus/ExamineMenu.cpp:373
void ExamineMenu_ScrapCurrentItem(void*, uint32_t);

// src: reasoned name (a forwarding stub: it rearranges its arguments and tail-calls ExamineMenu_ScrapCurrentItem).
void ScrapItemCallback_OnAccept(void* self)
{
    ExamineMenu_ScrapCurrentItem(*reinterpret_cast<void**>(static_cast<char*>(self) + 0x8), *reinterpret_cast<uint32_t*>(static_cast<char*>(self) + 0x10));
}

// @f4 0x140b31090  bscore/bstevent.h:131
namespace ns_BSTEventSource_RegisterSink_ShowingFeaturedItemVaultBoyEvent {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink_ShowingFeaturedItemVaultBoyEvent(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_RegisterSink_ShowingFeaturedItemVaultBoyEvent

// @f4 0x140b31240  bscore/BSTArray.inl:1040
void BSTArray_Remove_TESBoundObject(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 0x8) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, index + count, base->size - index - count, 0x10);
        base->size -= count;
    }
}

// @f4 0x140b312b0  bscore/BSTArray.inl:1076
namespace ns_BSTArray_RemoveAt_TESBoundObject {
class TESBoundObject;

// A pair of values.  src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140b312b0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> aWhere)
{
    uint32_t index = IndexOf(aWhere);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSTTuple<TESBoundObject*, uint32_t> > BSTArray<BSTTuple<TESBoundObject*, uint32_t>, BSScrapArrayAllocator>::RemoveAt(BSTArrayIterator<BSTTuple<TESBoundObject*, uint32_t> >);
}   // namespace ns_BSTArray_RemoveAt_TESBoundObject

// @f4 0x140b31350  bscore/BSTArray.inl:1121
namespace ns_BSTArray_RemoveFast_BSTTuple_TESBoundObject_BSScrapArrayAllocator_BSTArrayIterator {
class ScrapHeap;
class TESBoundObject;
template<class A, class B> struct BSTTuple { A first; B second; };
typedef BSTTuple<TESBoundObject*, unsigned> ObjectCount;

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<ObjectCount, BSScrapArrayAllocator> ObjectCountArray;
typedef BSTArrayIterator<ObjectCount> ObjectCountIterator;

template<>
// src: PC_PDB_2019 0x140b31350
ObjectCountIterator ObjectCountArray::RemoveFast(ObjectCountIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(GetData(), index, size - moved, moved, sizeof(ObjectCount));
    --size;
    return ObjectCountIterator(*this, index);
}
}   // namespace ns_BSTArray_RemoveFast_BSTTuple_TESBoundObject_BSScrapArrayAllocator_BSTArrayIterator

// @f4 0x140b313e0  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_TESBoundObject(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, base->size - moveCount, moveCount, 0x10);
    base->size -= count;
}

// @f4 0x140b31440  game/interface/PipboyManager.h:101
struct RefHandle
{
    uint32_t handle;

    RefHandle& InventoryInterface_Handle_operator_assign(const RefHandle& other);
};

void InventoryInterface_Handle_dtor(RefHandle* handle);

struct HandleHolder
{
    uint8_t unk000[0x1bc];
    RefHandle target;
    uint32_t value;

    void PipboyManager_RequestItemInspection(RefHandle& newTarget, uint32_t newValue);
};

// Takes over the passed handle as the target together with its value, then releases the passed handle.
void HandleHolder::PipboyManager_RequestItemInspection(RefHandle& newTarget, uint32_t newValue)
{
    target.InventoryInterface_Handle_operator_assign(newTarget);
    value = newValue;
    InventoryInterface_Handle_dtor(&newTarget);
}

// @f4 0x140b31490  game/interface/menus/ExamineMenu.h:154
namespace ns_ExamineMenu_ComponentBuilderFunctor_ResetItems {
class TESObjectMISC;
// The object being reset.  src: reasoned name
struct ComponentBuilderFunctor
{
    BSTArrayHeapAllocator alloc;  // 0x00
    BSTArrayBase base;            // 0x10
    void* pObject;                  // 0x18
    unsigned int uiIndex;           // 0x20
    void ResetItems(TESObjectMISC* apObject);
};

// Resets the array and stores the new value.
// src: reasoned name
void ComponentBuilderFunctor::ResetItems(TESObjectMISC* apObject)
{
    pObject = apObject;
    uiIndex = 0;
    BSTArrayHeapAllocator* alloc = &this->alloc;
    if (alloc->data != NULL)
    {
        alloc->Deallocate();
        base.size = 0;
    }
}
}   // namespace ns_ExamineMenu_ComponentBuilderFunctor_ResetItems

// @f4 0x140b314c0  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_BSTTuple_TESBoundObject_BSScrapArrayAllocator {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_BSTTuple_TESBoundObject_BSScrapArrayAllocator(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_BSTTuple_TESBoundObject_BSScrapArrayAllocator(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 16);
}
}   // namespace ns_BSTArray_SetAllocSize_BSTTuple_TESBoundObject_BSScrapArrayAllocator

// @f4 0x140b31520  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSTTuple_NiAVObject_BGSKeyword_BSTArrayHeapAllocator_SetSize {
struct BSTTupleNiAVObjectBGSKeyword;  // BSTTuple<NiAVObject*,BGSKeyword*>
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<NiAVObject*,BGSKeyword*>, BSTArrayHeapAllocator>
struct BSTTupleNiAVObjectBGSKeywordArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSTTupleNiAVObjectBGSKeywordArray::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 16  /* sizeof(BSTTuple<NiAVObject*,BGSKeyword*>) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 16  /* sizeof(BSTTuple<NiAVObject*,BGSKeyword*>) */);
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_BSTTuple_NiAVObject_BGSKeyword_BSTArrayHeapAllocator_SetSize

// @f4 0x140b315b0  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_TESBoundObject_BSScrapArrayAllocator {
struct BSTTupleTESBoundObjectUint;  // BSTTuple<TESBoundObject*,uint>
class ScrapHeap;

// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<TESBoundObject*,uint>, BSScrapArrayAllocator>
struct BSTTupleTESBoundObjectUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSTTupleTESBoundObjectUintArrayScrap::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSScrapArrayAllocator_Allocate(this, aiNewSize, 16  /* sizeof(BSTTuple<TESBoundObject*,uint>) */);
        } else {
            result = BSScrapArrayAllocator_Reallocate(this, aiNewSize, size, 0, 0, 16  /* sizeof(BSTTuple<TESBoundObject*,uint>) */);
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_SetSize_TESBoundObject_BSScrapArrayAllocator

// @f4 0x140b316f0  game/interface/menus/ExamineMenu.cpp:301
namespace ns_InspectModeRepeatHandler_ShouldHandleEvent {
struct InputEvent;
struct Object2;
struct Object3;

struct InputEvent
{
    virtual void vf0();
    virtual void HasIDCode();
    virtual Object2* QUserEvent();
    uint8_t pad8[0x8];
    int eEventType; // +0x10
    uint8_t pad14[0x10];
    int eHandled; // +0x24
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

extern int UserEvents_QLTrigger_local_static_guard;
extern void* UserEvents_QLTrigger_LTriggerStr;
Object3* UserEvents_QRTrigger();
void* BSFixedString_ctor_char(void*, const char*);
void* atexit_atonexit(void (*)());
void atexit_UserEvents_QLTrigger_LTriggerStr();

bool InspectModeRepeatHandler_ShouldHandleEvent(void* apArg1, InputEvent* apEvent)
{
    if (apEvent->eHandled != ::InputEvent::HR_HANDLED_STOP && apEvent->eEventType == IET_BUTTON)
    {
        Object2* result = apEvent->QUserEvent();
        if ((UserEvents_QLTrigger_local_static_guard & 1) == 0)
        {
            UserEvents_QLTrigger_local_static_guard = UserEvents_QLTrigger_local_static_guard | 1;
            BSFixedString_ctor_char(&UserEvents_QLTrigger_LTriggerStr, "LTrigger");
            atexit_atonexit(atexit_UserEvents_QLTrigger_LTriggerStr);
        }
        if ((void*)result->m0 != (void*)UserEvents_QLTrigger_LTriggerStr)
        {
            Object3* result4 = (Object3*)UserEvents_QRTrigger();
            if (result->m0 != (void*)result4->m0)
            {
                return false;
            }
        }
        return true;
    }
    return false;
}
}   // namespace ns_InspectModeRepeatHandler_ShouldHandleEvent

// @f4 0x140b31780  bscore/bstevent.h:166
namespace ns_BSTEventSource_UnregisterSink_ShowingFeaturedItemVaultBoyEvent {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_UnregisterSink_ShowingFeaturedItemVaultBoyEvent

// @f4 0x140b31920  game/interface/menus/ExamineMenu.cpp:2971
namespace ns_CheckItemSelectListFunc_Visit {
struct MovieObjectInterface;
struct MovieValue;
void Scaleform_GFx_Value_ObjectInterface_GetMember(MovieObjectInterface* objectInterface, void* object,
    const char* name, MovieValue* result, bool displayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(MovieObjectInterface* objectInterface, MovieValue* value, void* object);

struct MovieValue
{
    MovieObjectInterface* objectInterface;
    uint32_t type;
    union
    {
        uint32_t count;
        void* object;
    } payload;
    uintptr_t auxiliaryData;

    MovieValue() : objectInterface(0), type(0) {}

    void GetMember(const char* name, MovieValue& result) const
    {
        Scaleform_GFx_Value_ObjectInterface_GetMember(objectInterface, payload.object, name, &result, (type & 0x8f) == 10);
    }

    void Clear()
    {
        if (static_cast<uint8_t>(type >> 6) & 1)
        {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, payload.object);
            objectInterface = 0;
        }
        type = 0;
    }
};

struct MovieEvent;

struct CheckItemSelectListFunc
{
    void* dispatch;
    bool satisfied;

    void CheckItemSelectListFunc_Visit(const MovieEvent* event, const MovieValue* value);
};

void CheckItemSelectListFunc::CheckItemSelectListFunc_Visit(const MovieEvent*, const MovieValue* val)
{
    MovieValue requiredCount;
    MovieValue accountedFor;
    val->GetMember("requiredCount", requiredCount);
    val->GetMember("accountedFor", accountedFor);
    satisfied = accountedFor.payload.count >= requiredCount.payload.count && satisfied;
    accountedFor.Clear();
    requiredCount.Clear();
}
}   // namespace ns_CheckItemSelectListFunc_Visit

// @f4 0x140b31a10  game/interface/menus/ExamineMenu.cpp:2803
namespace ns_ComponentCountVerifyFunc_Visit {
struct Movie;
struct Value;
struct ObjectInterface { void* methods; Movie* movie; };
bool Scaleform_GFx_Value_ObjectInterface_GetMember(ObjectInterface*, void*, const char*, Value*, bool);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(ObjectInterface*, void*, const char*, const Value*, bool);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface*, Value*, void*);
uint32_t Scaleform_GFx_Value_ObjectInterface_GetArraySize(ObjectInterface*, void*);
bool Scaleform_GFx_Value_ObjectInterface_GetElement(ObjectInterface*, void*, uint32_t, Value*);
bool Scaleform_GFx_Value_ObjectInterface_SetElement(ObjectInterface*, void*, uint32_t, const Value*);

struct Value {
    ObjectInterface* objectInterface;
    enum ValueType { Undefined, Boolean = 2, UInt = 4, Number = 5, DisplayObject = 10, Mask = 0x8f };
    ValueType type;
    union {
        bool boolean;
        uint32_t integer;
        double number;
        const char* string;
        const char** managedString;
        void* object;
    } data;
    void* DataAux;

    Value() : objectInterface(0), type(Undefined) {}
    bool IsManaged() const { return (static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0; }
    ValueType Type() const { return static_cast<ValueType>(type & Mask); }
    bool Get(const char* member, Value& result) const {
        return Scaleform_GFx_Value_ObjectInterface_GetMember(objectInterface, data.object, member, &result, (type & Mask) == DisplayObject);
    }
    void Set(const char* member, Value& value) {
        Scaleform_GFx_Value_ObjectInterface_SetMember(objectInterface, data.object, member, &value, Type() == DisplayObject);
    }
    void Clear() {
        if (IsManaged()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
            objectInterface = 0;
        }
        type = Undefined;
    }
    uint32_t Size() const { return Scaleform_GFx_Value_ObjectInterface_GetArraySize(objectInterface, data.object); }
    bool At(uint32_t index, Value& value) const { return Scaleform_GFx_Value_ObjectInterface_GetElement(objectInterface, data.object, index, &value); }
};

struct ComponentCountVerifyFunc {
    void* menu;
    uint32_t uiComponentSatisfiedCount;
    Value CategoryList;
    Value ComponentsEntryList;
    void Visit(void* context, Value* source);
};
void ComponentCountVerifyFunc::Visit(void* context, Value* val) {
    Value filterFlag, usedCount, name;
    val->Get("filterFlag", filterFlag);
    val->Get("text", name);
    val->Get("usedCount", usedCount);
    for (uint32_t i = 0; i < CategoryList.Size(); ++i) {
        if ((filterFlag.data.integer & (1u << i)) && usedCount.data.integer > 0) {
            Value accountedFor, currObj, requiredCount;
            CategoryList.At(i, currObj);
            currObj.Get("accountedFor", accountedFor);
            uint32_t previous = accountedFor.data.integer;
            uint32_t used = usedCount.data.integer;
            Value componentCountA, providedComponents;
            if (val->Get("componentCountA", componentCountA) && componentCountA.At(i, providedComponents))
                used *= providedComponents.data.integer;
            uint32_t accountedBeforeUpdate = accountedFor.data.integer;
            accountedFor.Clear();
            accountedFor.type = Value::UInt;
            accountedFor.data.integer = accountedBeforeUpdate + used;
            currObj.Get("requiredCount", requiredCount);
            if (previous < requiredCount.data.integer && accountedFor.data.integer >= requiredCount.data.integer)
                ++uiComponentSatisfiedCount;
            currObj.Set("accountedFor", accountedFor);
            Scaleform_GFx_Value_ObjectInterface_SetElement(CategoryList.objectInterface, CategoryList.data.object, i, &currObj);
            Value currComponent;
            ComponentsEntryList.At(i, currComponent);
            currComponent.Set("accountedFor", accountedFor);
            currComponent.Clear();
            providedComponents.Clear();
            componentCountA.Clear();
            requiredCount.Clear();
            currObj.Clear();
            accountedFor.Clear();
        }
    }
    name.Clear();
    usedCount.Clear();
    filterFlag.Clear();
}
}   // namespace ns_ComponentCountVerifyFunc_Visit

// @f4 0x140b31e70  game/interface/menus/ExamineMenu.cpp:631
namespace ns_FindFormFunc_Visit {
// Scaleform::GFx::Value layout (0x20 bytes) // src: CommonLibF4
struct Value
{
    void*        pObjectInterface;   // 00
    unsigned int Type;               // 08
    union
    {
        void*    pStringManaged;     // 10
        int32_t  IValue;
        void*    data;
    } mValue;
    size_t       DataAux;           // 18
};

// Scaleform::GFx::Value::ObjectInterface // src: CommonLibF4
struct Scaleform_GFx_Value_ObjectInterface
{
    // vtable at 00
    void* movieRoot; // 08
};


// FindFormFunc functor // src: PDB 1.10.155
struct FindFormFunc
{
    char*                    _vtable;        // 00
    Value      Item;           // 08
    TESForm*                 pForm;          // 28
    bool                     bfound;         // 30
    void Visit(uint32_t idx, const Value* val);
};

// Globals
extern "C" const char str_formID[];  // "formID"

// Callees
void Scaleform_GFx_Value_ObjectInterface_GetMember(Scaleform_GFx_Value_ObjectInterface* pObjectInterface,
                   void* pStringManaged,
                   const char* name,
                   Value* result,
                   bool isDObj);

void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Scaleform_GFx_Value_ObjectInterface* pObjectInterface,
                   Value* val,
                   void* pStringManaged);

void Scaleform_GFx_Value_operator_assign(Value* dst,
                   const Value* src);

// FindFormFunc_Visit: `anonymous namespace'::FindFormFunc::Visit // src: PDB 1.10.155
void FindFormFunc::Visit(
                   uint32_t idx,
                   const Value* val)
{
    void* pStringManaged = val->mValue.pStringManaged;
    Scaleform_GFx_Value_ObjectInterface* pObjectInterface =
        (Scaleform_GFx_Value_ObjectInterface*)val->pObjectInterface;

    Value formID;
    formID.pObjectInterface = nullptr;
    formID.Type = 0;

    const char* nameStr = str_formID;
    bool isDObj = (val->Type & 0x8F) == 10;

    Scaleform_GFx_Value_ObjectInterface_GetMember(pObjectInterface,
                  pStringManaged,
                  nameStr,
                  &formID,
                  isDObj);

    if (formID.mValue.IValue == pForm->iFormID)
    {
        bfound = true;
        Scaleform_GFx_Value_operator_assign(&Item, val);
    }

    if ((unsigned char)(formID.Type >> 6) & 1)
    {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease((Scaleform_GFx_Value_ObjectInterface*)formID.pObjectInterface,
                      &formID,
                      formID.mValue.pStringManaged);
    }
}
}   // namespace ns_FindFormFunc_Visit

// @f4 0x140b321e0  Scaleform/src/gfx/gfx_player.h:1082
namespace ns_Scaleform_GFx_Value_VisitElements_ExamineMenu {
void Scaleform_GFx_Value_ObjectInterface_VisitElements(char*, char*, void*, uint32_t, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void Scaleform_GFx_Value_VisitElements_ExamineMenu(char* self, void* visitor)
{
    char* v1 = *reinterpret_cast<char**>((self + 0x10));
    char* v2 = *reinterpret_cast<char**>(self);
    Scaleform_GFx_Value_ObjectInterface_VisitElements(v2, v1, visitor, 0, 0xFFFFFFFF);
}
}   // namespace ns_Scaleform_GFx_Value_VisitElements_ExamineMenu

// @f4 0x140b32210  Scaleform/src/gfx/gfx_player.h:1078
namespace ns_Scaleform_GFx_Value_VisitElements_uint {
void Scaleform_GFx_Value_ObjectInterface_VisitElements(char*, char*, void*, uint32_t, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void Scaleform_GFx_Value_VisitElements_uint(char* self, void* visitor, uint32_t idx, int count)
{
    char* v1 = *reinterpret_cast<char**>((self + 0x10));
    char* v2 = *reinterpret_cast<char**>(self);
    Scaleform_GFx_Value_ObjectInterface_VisitElements(v2, v1, visitor, idx, count);
}
}   // namespace ns_Scaleform_GFx_Value_VisitElements_uint

// @f4 0x142a837a0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_ExamineMenu {
extern float DEG_1_ExamineMenu;
extern float DEG_15_ExamineMenu;

// Derives one global setting from another at startup.
void init_DEG_15_ExamineMenu()
{
    DEG_15_ExamineMenu = DEG_1_ExamineMenu * 15.0f;
}
}   // namespace ns_init_DEG_15_ExamineMenu

// @f4 0x142a837c0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_ExamineMenu {
extern float DEG_TO_RAD_ExamineMenu;
extern float DEG_1_ExamineMenu;

void init_DEG_1_ExamineMenu()
{
    DEG_1_ExamineMenu = DEG_TO_RAD_ExamineMenu;
}
}   // namespace ns_init_DEG_1_ExamineMenu

// @f4 0x142a837e0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_ExamineMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ExamineMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ExamineMenu, 0);
}

// @f4 0x142a837f0  game/interface/menus/ExamineMenu.cpp:358
extern float InputRepeatHandler_fRepeatRate;
extern char atexit_InputRepeatHandler[];
void atexit_atonexit(void*);

void init_InputRepeatHandler()
{
	InputRepeatHandler_fRepeatRate = 0.016666f;
	atexit_atonexit(atexit_InputRepeatHandler);
}

// @f4 0x142a83870  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_ExamineMenu {
extern float fHk2BSScaleSC_ExamineMenu;
extern float fBS2HkScaleSC_ExamineMenu;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_ExamineMenu()
{
    fBS2HkScaleSC_ExamineMenu = 1.0f / fHk2BSScaleSC_ExamineMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ExamineMenu

// @f4 0x142a83cf0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ExamineMenu {
extern float DEG_15_ExamineMenu;
extern float fMaxAngleToConsiderForwardC_ExamineMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ExamineMenu()
{
    fMaxAngleToConsiderForwardC_ExamineMenu = DEG_15_ExamineMenu;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ExamineMenu

// @f4 0x142a83d10  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_ExamineMenu {
extern float DEG_1_ExamineMenu;
extern float fSmallAngleS_ExamineMenu;

void init_Movement_Constants_fSmallAngleS_ExamineMenu()
{
    fSmallAngleS_ExamineMenu = DEG_1_ExamineMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ExamineMenu

// @f4 0x142a83d30  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ExamineMenu {
extern float DEG_1_ExamineMenu;
extern float fSmallAngleSpeedS_ExamineMenu;

void init_Movement_Constants_fSmallAngleSpeedS_ExamineMenu()
{
    fSmallAngleSpeedS_ExamineMenu = DEG_1_ExamineMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ExamineMenu

// @f4 0x142a83d50  game/interface/menus/ExamineMenu.cpp:94
namespace ns_init_g_ExamineMenuFactory {
extern "C" void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern "C" char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
extern "C" void* UI_ctor(void* p);
extern "C" void UI_RegisterMenu(void* p, const char* name, void (*fn)(), int flags);
extern "C" void TMenuFactory_ExamineMenu_g_pExamineMenuNameA_CreateMenu();

void init_g_ExamineMenuFactory()
{
    void* p = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (!p) {
        p = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = p;
    }
    UI_RegisterMenu(p, "ExamineMenu", TMenuFactory_ExamineMenu_g_pExamineMenuNameA_CreateMenu, 0);
}
}   // namespace ns_init_g_ExamineMenuFactory

// @f4 0x142a83d90  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_ExamineMenu {
extern float fBS2HkScaleSC_ExamineMenu;
extern float vBS2HkScaleSC_ExamineMenu;
extern float vBS2HkScaleSC_m128_f32_1_ExamineMenu;
extern float vBS2HkScaleSC_m128_f32_2_ExamineMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_ExamineMenu()
{
    vBS2HkScaleSC_ExamineMenu = fBS2HkScaleSC_ExamineMenu;
    vBS2HkScaleSC_m128_f32_1_ExamineMenu = fBS2HkScaleSC_ExamineMenu;
    vBS2HkScaleSC_m128_f32_2_ExamineMenu = fBS2HkScaleSC_ExamineMenu;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ExamineMenu

// @f4 0x142a83dc0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_ExamineMenu {
extern float fHk2BSScaleSC_ExamineMenu;
extern float vHk2BSScaleSC_ExamineMenu;
extern float vHk2BSScaleSC_m128_f32_1_ExamineMenu;
extern float vHk2BSScaleSC_m128_f32_2_ExamineMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_ExamineMenu()
{
    vHk2BSScaleSC_ExamineMenu = fHk2BSScaleSC_ExamineMenu;
    vHk2BSScaleSC_m128_f32_1_ExamineMenu = fHk2BSScaleSC_ExamineMenu;
    vHk2BSScaleSC_m128_f32_2_ExamineMenu = fHk2BSScaleSC_ExamineMenu;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ExamineMenu

// @f4 0x142bcbfb0
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bcc070
namespace ns_atexit_InputRepeatHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSInputEventUser_vftable;
extern void* InputRepeatHandler;

void atexit_InputRepeatHandler()
{
    InputRepeatHandler = &BSInputEventUser_vftable;
}
}   // namespace ns_atexit_InputRepeatHandler
