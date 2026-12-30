// Functions of game/interface/menus/ContainerMenuBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include <cstdint>
#include <stdint.h>
#include <string.h>
#include "BSTArray_inst.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <memory>
#include "shared/AllocatorStub.h"
#include "shared/Form.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/ReadWriteLock.h"
#include "shared/BSGFxShaderFXTarget.h"
#include "fields/ContainerMenuBase.h"
#include "types/TBO_InstanceData.h"
#include "types/TESWeightForm.h"
#include "types/InventoryUserUIInterfaceEntry.h"
#include "NiPoint2.h"
#include "types/InventoryUserUIInterface.h"
#include "types/ExtraDataList.h"
#include "enums/BSContainer.h"
#include "enums/UI_MESSAGE_TYPE.h"
#include "enums/UserEvents.h"

// @f4 0x140b095f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ContainerMenuBase_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool ContainerMenuBase_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_ContainerMenuBase_lambda_3917b636_operator_call

// @f4 0x140b09640  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ContainerMenuBase_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ContainerMenuBase_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_ContainerMenuBase_lambda_4b841932_operator_call

// @f4 0x140b096b0  game/interface/menus/ContainerMenuBase.cpp:68
namespace ns_DisableHeavyItemsFunc_SetContainerRef {
class DisableHeavyItemsFunc;
void DisableHeavyItemsFunc_FindEncumbrance(void*, uint32_t*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void DisableHeavyItemsFunc_SetContainerRef(DisableHeavyItemsFunc* self, char* arContainerRef)
{
    uint32_t l38;
    uint32_t v1 = *reinterpret_cast<uint32_t*>(arContainerRef);
    l38 = v1;
    DisableHeavyItemsFunc_FindEncumbrance(self, &l38);
}
}   // namespace ns_DisableHeavyItemsFunc_SetContainerRef

// @f4 0x140b096d0  game/interface/menus/ContainerMenuBase.cpp:77
// src: PC_PDB_2019 0x140b096d0
// DisableHeavyItemsFunc::IsItemTooHeavy (Game/Interface/Menus/ContainerMenuBase.cpp): an item stack is too heavy when
// moving all of it would push the destination over its carry weight; auiValidAmount gets how many still fit.

class TESBoundObject;

// src: PC_PDB_2019 (BGSInventoryItem, reduced)
class BGSInventoryItem
{
public:
    TBO_InstanceData* GetInstanceData(unsigned int auiStackID) const;

    TESBoundObject* pObject;
};


// src: PC_PDB_2019
class DisableHeavyItemsFunc
{
public:
    bool IsItemTooHeavy(const BGSInventoryItem& arItem, unsigned int auiStackID, unsigned int auiAmount,
                        unsigned int& auiValidAmount, bool abIsDestPlayer) const;

    float fPlayerCurrEncumbrance;
    float fPlayerMaxEncumbrance;
    float fContainerCurrEncumbrance;
    float fContainerMaxEncumbrance;
};

bool DisableHeavyItemsFunc::IsItemTooHeavy(const BGSInventoryItem& arItem, unsigned int auiStackID,
                                           unsigned int auiAmount, unsigned int& auiValidAmount,
                                           bool abIsDestPlayer) const
{
    float fCurrEncumbrance;
    float fMaxEncumbrance;
    if (abIsDestPlayer) {
        fCurrEncumbrance = fPlayerCurrEncumbrance;
        fMaxEncumbrance = fPlayerMaxEncumbrance;
    } else {
        fCurrEncumbrance = fContainerCurrEncumbrance;
        fMaxEncumbrance = fContainerMaxEncumbrance;
    }

    const TESForm* pForm = (const TESForm*)arItem.pObject;
    float fWeight = TESWeightForm::GetFormWeight(pForm, arItem.GetInstanceData(auiStackID));
    bool bTooHeavy = fWeight > 0.0f && (float)auiAmount * fWeight + fCurrEncumbrance > fMaxEncumbrance;
    if (bTooHeavy)
        auiValidAmount = (unsigned int)((fMaxEncumbrance - fCurrEncumbrance) / fWeight);
    else
        auiValidAmount = auiAmount;
    return bTooHeavy;
}

// @f4 0x140b0a090  game/interface/menus/ContainerMenuBase.cpp:640
namespace ns_ContainerMenuBase_dtor {
struct FXQuantityMenu {
    virtual void Unk_00(int);
};
struct BSGFxShaderFXTarget {
    virtual void Unk_00(int);
};
struct VObject3 {
    virtual void Unk_00(int);
};
struct VObject4 {
    virtual void Unk_00(int);
};
struct VObject5 {
    virtual void Unk_00(int);
};
struct VObject6 {
    virtual void Unk_00(int);
};
struct VObject7 {
    virtual void Unk_00(int);
};

extern unsigned char atexit_BSFixedString_QEmptyString_empty[];
extern unsigned char str_empty[];
extern unsigned char BSTEventSink_MenuOpenCloseEvent_vftable[];
extern unsigned char BSTEventSink_InvInterfaceStateChangeEvent_vftable[];
extern unsigned char ContainerMenuBase_vftable_SWFToCodeFunctionHandler[];
extern unsigned char ContainerMenuBase_vftable_BSInputEventUser[];
extern unsigned char ContainerMenuBase_vftable_InvInterfaceStateChangeEvent[];
extern unsigned char ContainerMenuBase_vftable_MenuOpenCloseEvent[];
extern int BSUntypedPointerHandle_21_5_hNull;
extern __int64 BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern __int64 BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern unsigned char BSFixedString_QEmptyString_empty[];
extern int BSFixedString_QEmptyString_local_static_guard;
extern __int64 BSTSingletonSDMBase_pinstanceS_ControlMap;
extern unsigned char strContainer3D[];
void BSTEventSource_MenuOpenCloseEvent_UnregisterSink(__int64, __int64);
__int64 HUDMode_QContainerMode();
void BSTEventSource_InvInterfaceStateChangeEvent_dtor(__int64);
void BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_Clear(__int64, unsigned char);
void SendHUDMessage_PopHudMode(__int64);
void Interface3D_Renderer_Release(__int64);
__int64 Interface3D_Renderer_GetByName(__int64);
void InventoryUserUIInterface_ClearEntries(__int64);
void BSTEventSource_InvInterfaceStateChangeEvent_UnregisterSink(__int64, __int64);
void GameMenuBase_dtor(__int64);
void Inventory3DManager_dtor(__int64);
void Inventory3DManager_End3D(__int64);
void BSTArrayBase_dtor(__int64);
void BSTArrayHeapAllocator_Deallocate(__int64);
void BSTArrayHeapAllocator_dtor(__int64);
void Rumble_AutoRumblePause_dtor(__int64);
void ControlMap_PopInputContext(__int64, int);
void BSFixedString_ctor_char(__int64, __int64);
void BSFixedString_operator_assign(__int64, __int64);
__int64 InterfaceStrings_QVignetteMenu();
void UIMessageQueue_AddMessage(__int64, __int64, int);
void atexit_atonexit(__int64);

void ContainerMenuBase_dtor(__int64 obj)
{
    *(__int64*)obj = (__int64)ContainerMenuBase_vftable_SWFToCodeFunctionHandler;
    *(__int64*)(obj + 0x10) = (__int64)ContainerMenuBase_vftable_BSInputEventUser;
    *(__int64*)(obj + 0xe0) = (__int64)ContainerMenuBase_vftable_InvInterfaceStateChangeEvent;
    *(__int64*)(obj + 0xe8) = (__int64)ContainerMenuBase_vftable_MenuOpenCloseEvent;
    __int64 value = BSTSingletonSDMBase_pinstanceS_ControlMap;
    ControlMap_PopInputContext(value, UserEvents::ICI_VIRT_CONTROLLER);
    __int64 value2 = obj + 416;
    BSTEventSource_InvInterfaceStateChangeEvent_UnregisterSink(value2, obj + 224);
    __int64 value3 = obj + 544;
    BSTEventSource_InvInterfaceStateChangeEvent_UnregisterSink(value3, obj + 224);
    __int64 value4 = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    BSTEventSource_MenuOpenCloseEvent_UnregisterSink(value4 + 24, obj + 232);
    InventoryUserUIInterface_ClearEntries(value2);
    InventoryUserUIInterface_ClearEntries(value3);
    SendHUDMessage_PopHudMode(HUDMode_QContainerMode());
    Inventory3DManager_End3D(obj + 672);
    unsigned int value5 = BSFixedString_QEmptyString_local_static_guard;
    if (((unsigned char)value5 & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard = value5 | 1;
        BSFixedString_ctor_char((__int64)BSFixedString_QEmptyString_empty, (__int64)str_empty);
        atexit_atonexit((__int64)atexit_BSFixedString_QEmptyString_empty);
    }
    BSFixedString_operator_assign(obj + 864, (__int64)BSFixedString_QEmptyString_empty);
    __int64 byName = Interface3D_Renderer_GetByName((__int64)strContainer3D);
    if (byName != 0) {
        Interface3D_Renderer_Release(byName);
    }
    *(int *)&((fields::ContainerMenuBase *)obj)->hContainerRef_iBits = (unsigned int)BSUntypedPointerHandle_21_5_hNull;
    __int64 value7 = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    UIMessageQueue_AddMessage(value7, InterfaceStrings_QVignetteMenu(), UIMT_HIDE);
    Rumble_AutoRumblePause_dtor(obj + 1044);
    if (*(__int64 *)&((fields::ContainerMenuBase *)obj)->PartialContainerUpdateList_pBuffer != 0) {
        BSTArrayHeapAllocator_Deallocate(obj + 1016);
        *(int *)&((fields::ContainerMenuBase *)obj)->PartialContainerUpdateList_iSize = 0;
    }
    BSTArrayBase_dtor(obj + 1032);
    BSTArrayHeapAllocator_dtor(obj + 1016);
    if (*(__int64 *)&((fields::ContainerMenuBase *)obj)->PartialPlayerUpdateList_pBuffer != 0) {
        BSTArrayHeapAllocator_Deallocate(obj + 992);
        *(int *)&((fields::ContainerMenuBase *)obj)->PartialPlayerUpdateList_iSize = 0;
    }
    BSTArrayBase_dtor(obj + 1008);
    BSTArrayHeapAllocator_dtor(obj + 992);
    Inventory3DManager_dtor(obj + 672);
    BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_Clear(value3 + 96, 1);
    BSTArrayBase_dtor(value3 + 112);
    BSTArrayHeapAllocator_dtor(value3 + 96);
    BSTEventSource_InvInterfaceStateChangeEvent_dtor(value3);
    BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_Clear(value2 + 96, 1);
    BSTArrayBase_dtor(value2 + 112);
    BSTArrayHeapAllocator_dtor(value2 + 96);
    BSTEventSource_InvInterfaceStateChangeEvent_dtor(value2);
    __int64 ptr = *(__int64 *)&((fields::ContainerMenuBase *)obj)->pQuantityMenu_mc__Myptr;
    if (ptr != 0) {
        *(__int64*)ptr;
        ((FXQuantityMenu*)ptr)->Unk_00(1);
    }
    __int64 ptr2 = *(__int64 *)&((fields::ContainerMenuBase *)obj)->pItemCard_mc__Myptr;
    if (ptr2 != 0) {
        *(__int64*)ptr2;
        ((BSGFxShaderFXTarget*)ptr2)->Unk_00(1);
    }
    __int64 ptr3 = *(__int64 *)&((fields::ContainerMenuBase *)obj)->pContainerInventory_mc__Myptr;
    if (ptr3 != 0) {
        *(__int64*)ptr3;
        ((VObject3*)ptr3)->Unk_00(1);
    }
    __int64 ptr4 = *(__int64 *)&((fields::ContainerMenuBase *)obj)->pPlayerInventory_mc__Myptr;
    if (ptr4 != 0) {
        *(__int64*)ptr4;
        ((VObject4*)ptr4)->Unk_00(1);
    }
    __int64 ptr5 = *(__int64 *)&((fields::ContainerMenuBase *)obj)->pContainerList_mc__Myptr;
    if (ptr5 != 0) {
        *(__int64*)ptr5;
        ((VObject5*)ptr5)->Unk_00(1);
    }
    __int64 ptr6 = *(__int64 *)&((fields::ContainerMenuBase *)obj)->pContainerBracketBackground_mc__Myptr;
    if (ptr6 != 0) {
        *(__int64*)ptr6;
        ((VObject6*)ptr6)->Unk_00(1);
    }
    __int64 ptr7 = *(__int64 *)&((fields::ContainerMenuBase *)obj)->pPlayerBracketBackground_mc__Myptr;
    if (ptr7 != 0) {
        *(__int64*)ptr7;
        ((VObject7*)ptr7)->Unk_00(1);
    }
    *(__int64*)(obj + 0xe8) = (__int64)BSTEventSink_MenuOpenCloseEvent_vftable;
    *(__int64*)(obj + 0xe0) = (__int64)BSTEventSink_InvInterfaceStateChangeEvent_vftable;
    GameMenuBase_dtor(obj);
}
}   // namespace ns_ContainerMenuBase_dtor

// @f4 0x140b0a800  game/interface/menus/ContainerMenuBase.cpp:679
namespace ns_ContainerMenuBase_PreDisplay {
struct ContainerMenuBase;

struct ContainerMenuBase
{
    uint8_t pad0[0x2a0];
    unsigned char m8; // +0x8
};

void Inventory3DManager_Display(void*);

void ContainerMenuBase_PreDisplay(ContainerMenuBase* apArg1)
{
    Inventory3DManager_Display(&apArg1->m8);
}
}   // namespace ns_ContainerMenuBase_PreDisplay

// @f4 0x140b0a820  game/interface/menus/ContainerMenuBase.cpp:667
namespace ns_ContainerMenuBase_AdvanceMovie {

struct Inventory3DManager { char unknown; };
extern const float fPipboyItemRotateSpeed_uValue_str;
extern float nsContainerMenuBase_FrameTimeDelta;
void Inventory3DManager_RotateModel(Inventory3DManager* state, const NiPoint2& update);

class GameMenuBase {
    char unknown[0x2a0];
public:
    void AdvanceMovie(float elapsed, unsigned frame);
};

struct BarterMenu : GameMenuBase {
    Inventory3DManager state;

    void ContainerMenuBase_AdvanceMovie(float elapsed, unsigned frame);
};

void BarterMenu::ContainerMenuBase_AdvanceMovie(float afTimeDelta, unsigned auiTime)
{
    AdvanceMovie(afTimeDelta, auiTime);
    nsContainerMenuBase_FrameTimeDelta = afTimeDelta;
    NiPoint2 point = { fPipboyItemRotateSpeed_uValue_str * afTimeDelta, 0.0f };
    Inventory3DManager_RotateModel(&state, point);
}
}   // namespace ns_ContainerMenuBase_AdvanceMovie

// @f4 0x140b0a880  game/interface/menus/ContainerMenuBase.cpp:685
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(char*, const char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ContainerMenuBase_MapCodeObjectFunctions(char* self)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(self, "PlaySound", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(self, "transferItem", 1);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(self, "onIntroAnimComplete", 2);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(self, "show3D", 3);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(self, "exitMenu", 4);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(self, "takeAllItems", 5);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(self, "getItemValue", 6);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(self, "updateItemPickpocketInfo", 7);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(self, "getSelectedItemEquippable", 8);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(self, "getSelectedItemEquipped", 9);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(self, "toggleSelectedItemEquipped", 0xA);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(self, "confirmInvest", 0xB);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(self, "sendXButton", 0xC);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(self, "sendYButton", 0xD);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(self, "updateSortButtonLabel", 0xF);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(self, "sortItems", 0x10);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(self, "inspectItem", 0x11);
}

// @f4 0x140b0aa00  game/interface/menus/ContainerMenuBase.cpp:811
namespace ns_ContainerMenuBase_ShouldHandleEvent {
typedef uint64_t (*Callback1R)(uint64_t);
extern uint64_t UserEvents_QRightStick(void);
extern uint64_t IMenu_ShouldHandleEvent(uint64_t, uint64_t);

uint8_t ContainerMenuBase_ShouldHandleEvent(int64_t self,int64_t *apEvent)
{
  int64_t *rightStick;
  int64_t *value2;
  char value3;

  if ((*(char *)(self + 0x41d) != '\0') || (*(char *)(self + 0x41c) != '\0')) {
    return 0;
  }
  rightStick = (int64_t *)UserEvents_QRightStick();
  value2 = (int64_t *)((Callback1R)(*(uint64_t *)(*apEvent + 0x10)))((uint64_t)(apEvent));
  if ((*value2 == *rightStick) || (value3 = (char)(IMenu_ShouldHandleEvent((uint64_t)(self), (uint64_t)(apEvent))), value3 != '\0')) {
    return 1;
  }
  return 0;
}
}   // namespace ns_ContainerMenuBase_ShouldHandleEvent

// @f4 0x140b0af60  game/interface/menus/ContainerMenuBase.cpp:171
namespace ns_ContainerMenuBase_ItemSorter_IncrementSort {
class ContainerMenuBase {
public:
    class ItemSorter {
    public:
        enum SORT_ON_FIELD {
            SOF_COUNT = 7
        };

        void IncrementSort();

        SORT_ON_FIELD CurrentSortA[14];
        unsigned int CurrentTab;
    };
};

// Mask per CurrentTab index (initialized data in .dataapr): 0xffffffff, 2, 4, 8, 0x200, 0x400, 0x800, 0x1000, ...
extern unsigned int nsContainerMenuUtils_ContainerFilterTabsA[];

static inline unsigned int GetSortFieldTabMask(ContainerMenuBase::ItemSorter::SORT_ON_FIELD aeField) {
    unsigned int uiMask = 0;
    switch (aeField) {
    case 0:
    case 5:
    case 6:
        uiMask = 0xFFFFFFFF;
        break;
    case 1:
        uiMask = 6;
        break;
    case 2:
    case 4:
        uiMask = 2;
        break;
    }
    return uiMask;
}

// src: PC_PDB_2019 0x140b0af60
void ContainerMenuBase::ItemSorter::IncrementSort() {
    unsigned int uiNewSort = SOF_COUNT;
    unsigned int uiField = CurrentSortA[CurrentTab];
    do {
        uiField = (uiField + 1) % SOF_COUNT;
        if ((GetSortFieldTabMask(static_cast<SORT_ON_FIELD>(uiField)) & nsContainerMenuUtils_ContainerFilterTabsA[CurrentTab]) > 0) {
            uiNewSort = uiField;
        }
    } while (uiNewSort == SOF_COUNT);
    CurrentSortA[CurrentTab] = static_cast<SORT_ON_FIELD>(uiNewSort);
}
}   // namespace ns_ContainerMenuBase_ItemSorter_IncrementSort

// @f4 0x140b0b010  game/interface/menus/ContainerMenuBase.cpp:191
namespace ns_ContainerMenuBase_ItemSorter_operator_call {
class InventoryUserUIInterfaceEntry {
public:
    unsigned int itemID;

    const unsigned short* GetStackIDs() const {
        return stackIDs.capacity & kInlineStackIDs ? stackIDs.local : stackIDs.heap;
    }

private:
    enum { kInlineStackIDs = 0x80000000u };

    struct StackIndexArray {
        unsigned int capacity;
        union {
            unsigned short local[4];
            unsigned short* heap;
        };
        unsigned int count;
    } stackIDs;
};

class ContainerMenuBase {
    class ItemSorter {
    public:
        int operator()(const InventoryUserUIInterfaceEntry& lhs, const InventoryUserUIInterfaceEntry& rhs) const;

    private:
        enum SORT_ON_FIELD {
            kSortByName,
        };

        static int Sort(unsigned int lhsItemID, unsigned int rhsItemID, unsigned int lhsStackID,
                        unsigned int rhsStackID, SORT_ON_FIELD sortField);

        SORT_ON_FIELD sortFields[14];
        unsigned int activeList;
    };
};

// src: PC_PDB_2019 0x140b0b010
int ContainerMenuBase::ItemSorter::operator()(const InventoryUserUIInterfaceEntry& lhs,
                                              const InventoryUserUIInterfaceEntry& rhs) const {
    const unsigned int rhsStackID = rhs.GetStackIDs()[0];
    const unsigned int lhsStackID = lhs.GetStackIDs()[0];
    const SORT_ON_FIELD field = sortFields[activeList];
    const unsigned int rhsItemID = rhs.itemID;
    return Sort(lhs.itemID, rhsItemID, lhsStackID, rhsStackID, field);
}
}   // namespace ns_ContainerMenuBase_ItemSorter_operator_call

// @f4 0x140b0b7a0  game/interface/menus/ContainerMenuBase.cpp:631
namespace ns_ContainerMenuBase_SetContainerRef {
void InventoryUserUIInterface_SetInventoryRef(char*, uint32_t*);
void DisableHeavyItemsFunc_FindEncumbrance(void*, uint32_t*);
void BSTEventSource_InvInterfaceStateChangeEvent_RegisterSink(char*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ContainerMenuBase_SetContainerRef(char* self, char* ahContainerRef)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>(ahContainerRef);
    *reinterpret_cast<uint32_t*>((self + 0x428)) = value1;
    {
        uint32_t out1 = value1;
        DisableHeavyItemsFunc_FindEncumbrance((self + 0x418), &out1);
    }
    uint32_t value3 = *reinterpret_cast<uint32_t*>((self + 0x428));
    {
        uint32_t out1 = value3;
        InventoryUserUIInterface_SetInventoryRef((self + 0x220), &out1);
    }
    BSTEventSource_InvInterfaceStateChangeEvent_RegisterSink((self + 0x220), (self + 0xE0));
}
}   // namespace ns_ContainerMenuBase_SetContainerRef

// @f4 0x140b0b810  game/interface/menus/ContainerMenuBase.cpp:624
void BSGFxShaderFXTarget_SetToHUDColor(char*, bool);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ContainerMenuBase_SetContainerMenuMode(char* self, uint32_t aeMode)
{
    uint32_t value1 = aeMode - 1;
    *reinterpret_cast<uint32_t*>((self + 0x410)) = aeMode;
    char* value2 = *reinterpret_cast<char**>((self + 0x178));
    bool value3 = value1 <= 1;
    BSGFxShaderFXTarget_SetToHUDColor(value2, value3);
}

// @f4 0x140b0ba00  game/interface/menus/ContainerMenuBase.cpp:1030
namespace ns_ContainerMenuBase_GetPlayerOwnsItem {

struct BSAutoReadLock
{
    explicit BSAutoReadLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->LockForRead(); }
    ~BSAutoReadLock() throw()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

class TESBoundObject;
struct BGSInventoryItem
{
    TESBoundObject* pObject;
    void* spStackData;
};

struct Holder
{
    char pad00[0x58];
    BGSInventoryItem* entries;           // 0x58
    uint32_t capacity;                  // 0x60
    char pad64[4];
    uint32_t count;                     // 0x68
    char pad6c[0x78 - 0x6c];
    BSReadWriteLock lock;     // 0x78

    BGSInventoryItem* begin() const { return count == 0 ? 0 : entries; }
    BGSInventoryItem* end() const { return count == 0 ? 0 : entries + count; }
};

struct Player
{
    char pad00[0xf8];
    Holder* holder;           // 0xf8
};

struct Closure
{
    BGSInventoryItem* target;
    bool* found;
};

struct Visitor
{
    void* context;
    Closure* closure;
};

struct Manager;

extern Player* pPlayer_2;

Manager* TESObjectREFR_HasContainer(Player* ref) throw();
void* BGSInventoryItem_GetScratchItem() throw();
void TESContainer_ForEachContainerObject_lambda_b3c08ac7(Manager* manager, Visitor* visitor) throw();

bool ContainerMenuBase_GetPlayerOwnsItem(BGSInventoryItem* target)
{
    bool found = false;
    Closure closure = { target, &found };
    Player* player = pPlayer_2;
    Holder* holder = player->holder;
    if (holder)
    {
        BSAutoReadLock guard(&holder->lock);
        BGSInventoryItem* it = holder->begin();
        BGSInventoryItem* last = holder->end();
        for (; it != last; ++it)
        {
            if (it == closure.target)
                *closure.found = true;
            if (*closure.found)
                break;
        }
    }
    else
    {
        Manager* manager = TESObjectREFR_HasContainer(player);
        if (manager)
        {
            Visitor visitor = { BGSInventoryItem_GetScratchItem(), &closure };
            TESContainer_ForEachContainerObject_lambda_b3c08ac7(manager, &visitor);
        }
    }
    return found;
}
}   // namespace ns_ContainerMenuBase_GetPlayerOwnsItem

// @f4 0x140b0bae0  game/interface/menus/ContainerMenuBase.cpp:1061
extern "C" void* InterfaceStrings_QExamineMenu();

extern "C" uint32_t ContainerMenuBase_ProcessEvent(void* self, void* arg)
{
    void* result = InterfaceStrings_QExamineMenu();
    uint64_t value = *reinterpret_cast<uint64_t*>(result);
    if (*reinterpret_cast<uint64_t*>(arg) == value && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(arg) + 8) == 0) {
        uint8_t* obj = reinterpret_cast<uint8_t*>(self) - 0xE8;
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Func)(void*, void*);
        Func func = reinterpret_cast<Func>(vtable[0xE8 / 8]);
        func(obj, nullptr);
    }
    return 0;
}

// @f4 0x140b0bb30  game/interface/menus/ContainerMenuBase.cpp:980
namespace ns_ContainerMenuBase_ConfirmInvestment {
class ContainerMenuBase;

// src: RTTI (slot 20 of ContainerMenuBase's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ContainerMenuBase_ConfirmInvestment(ContainerMenuBase* object)
{
}
}   // namespace ns_ContainerMenuBase_ConfirmInvestment

// @f4 0x140b0bb40  game/interface/menus/ContainerMenuBase.cpp:986
namespace ns_ContainerMenuBase_GetDisplayBarterValues {
class ContainerMenuBase;

bool ContainerMenuBase_GetDisplayBarterValues(const ContainerMenuBase*)
{
    return false;
}
}   // namespace ns_ContainerMenuBase_GetDisplayBarterValues

// @f4 0x140b0bb50  game/interface/menus/ContainerMenuBase.cpp:1010
namespace ns_ContainerMenuBase_GetCanEquipItem {
class BarterMenu;

bool ContainerMenuBase_GetCanEquipItem(const BarterMenu*)
{
    return false;
}
}   // namespace ns_ContainerMenuBase_GetCanEquipItem

// @f4 0x140b0bb60  game/interface/menus/ContainerMenuBase.cpp:1016
namespace ns_ContainerMenuBase_GetIsItemEquipped {
class BarterMenu;

bool ContainerMenuBase_GetIsItemEquipped(const BarterMenu*)
{
    return false;
}
}   // namespace ns_ContainerMenuBase_GetIsItemEquipped

// @f4 0x140b0bb70  game/interface/menus/ContainerMenuBase.cpp:1022
namespace ns_ContainerMenuBase_ToggleItemEquipped {
class BarterMenu;

// src: RTTI (slot 25 of BarterMenu's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ContainerMenuBase_ToggleItemEquipped(BarterMenu* object)
{
}
}   // namespace ns_ContainerMenuBase_ToggleItemEquipped

// @f4 0x140b0bb80  game/interface/menus/ContainerMenuBase.cpp:1002
namespace ns_ContainerMenuBase_GetItemValue {
// A small array that keeps up to N elements in place; the top bit of the first word marks local storage.
template <class T, int N> class BSTSmallArray
{
public:
	uint32_t uiCapacity;
	union
	{
		T* pHeap;
		T Local[N];
	};
	uint32_t uiSize;

	const T* GetData() const { return (uiCapacity & 0x80000000) ? Local : pHeap; }
	const T& operator[](uint32_t auiIndex) const { return GetData()[auiIndex]; }
};

struct InventoryUserUIInterfaceEntry
{
	uint32_t uiHandleID;
	BSTSmallArray<uint16_t, 1> StackIndex;
};

extern const InventoryUserUIInterfaceEntry InventoryUserUIInterface_INVALID_ENTRY;

class InventoryUserUIInterface
{
public:
	const InventoryUserUIInterfaceEntry* EntryData() const
	{
		return *(const InventoryUserUIInterfaceEntry* const*)(this + 0x60);
	}
	uint32_t EntryCount() const { return *(const uint32_t*)(this + 0x70); }
	bool Suppressed() const { return *(const bool*)(this + 0x78); }

	const InventoryUserUIInterfaceEntry& GetEntry(int aiIndex) const
	{
		if (!Suppressed() && aiIndex >= 0 && (uint32_t)aiIndex < EntryCount())
			return EntryData()[(uint32_t)aiIndex];
		return InventoryUserUIInterface_INVALID_ENTRY;
	}
};

class BGSInventoryItem
{
public:
	int GetInventoryValue(uint32_t auiStackID, bool abUseBaseValue) const;
};

class BGSInventoryInterface
{
public:
	const BGSInventoryItem* RequestInventoryItem(const uint32_t& auiHandleID) const;
};

extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

class ContainerMenuBase
{
public:
	virtual ~ContainerMenuBase();

	const InventoryUserUIInterface& PlayerInv() const { return *(const InventoryUserUIInterface*)((const char*)this + 0x1a0); }
	const InventoryUserUIInterface& ContainerInv() const { return *(const InventoryUserUIInterface*)((const char*)this + 0x220); }

protected:
	virtual unsigned int GetItemValue(int aItemIndex, bool aInContainer);
};

// src: PC_PDB_2019 0x140b0bb80
unsigned int ContainerMenuBase::GetItemValue(int aItemIndex, bool aInContainer)
{
	const InventoryUserUIInterfaceEntry& entry = aInContainer ? ContainerInv().GetEntry(aItemIndex) : PlayerInv().GetEntry(aItemIndex);
	const BGSInventoryItem* pitem = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(entry.uiHandleID);
	if (pitem)
		return pitem->GetInventoryValue(entry.StackIndex[0], false);
	return 0;
}
}   // namespace ns_ContainerMenuBase_GetItemValue

// @f4 0x140b0bc40  game/interface/menus/ContainerMenuBase.cpp:994
namespace ns_ContainerMenuBase_GetInventoryItemByListIndex {
class InventoryUserUIInterfaceEntry;
extern "C" uint8_t InventoryUserUIInterface_INVALID_ENTRY[];

void* ContainerMenuBase_GetInventoryItemByListIndex(uint8_t* self, uint8_t abInContainer, int32_t auiIndex)
{
    if (abInContainer) {
        if (!self[0x298] && auiIndex >= 0 && static_cast<uint32_t>(auiIndex) < *reinterpret_cast<uint32_t*>(self + 0x290)) {
            return *reinterpret_cast<uint8_t**>(self + 0x280) + static_cast<uint32_t>(auiIndex) * 0x20ULL;
        }
    } else {
        if (!self[0x218] && auiIndex >= 0 && static_cast<uint32_t>(auiIndex) < *reinterpret_cast<uint32_t*>(self + 0x210)) {
            return *reinterpret_cast<uint8_t**>(self + 0x200) + static_cast<uint32_t>(auiIndex) * 0x20ULL;
        }
    }
    return InventoryUserUIInterface_INVALID_ENTRY;
}
}   // namespace ns_ContainerMenuBase_GetInventoryItemByListIndex

// @f4 0x140b0c100  game/interface/menus/ContainerMenuBase.cpp:903
namespace ns_ContainerMenuBase_UpdateItemPickpocketInfo {
class BarterMenu;

// src: RTTI (slot 31 of BarterMenu's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ContainerMenuBase_UpdateItemPickpocketInfo(BarterMenu* object)
{
}
}   // namespace ns_ContainerMenuBase_UpdateItemPickpocketInfo

// @f4 0x140b0c2d0  game/interface/menus/ContainerMenuBase.cpp:847
struct ContainerMenuBase_ClampItemAmountByWeight_Part
{
    void DisableHeavyItemsFunc_IsItemTooHeavy(void* a, void* b, void* c, void* d, bool flag);
    uint8_t data[8];
};

// Reasoned: forwards to the part at 0x418.
struct ContainerMenuBase_ClampItemAmountByWeight_Owner
{
    void ContainerMenuBase_ClampItemAmountByWeight(void* a, void* b, void* c, void* d, bool flag);

    uint8_t            unk000[0x418];
    ContainerMenuBase_ClampItemAmountByWeight_Part part; // 0x418
};

void ContainerMenuBase_ClampItemAmountByWeight_Owner::ContainerMenuBase_ClampItemAmountByWeight(void* a, void* b, void* c, void* d, bool flag)
{
    part.DisableHeavyItemsFunc_IsItemTooHeavy(a, b, c, d, flag);
}

// @f4 0x140b0c2f0  game/interface/menus/ContainerMenuBase.cpp:909
namespace ns_ContainerMenuBase_UpdateList_Helper {

struct Value {
    void* first;                    // 00
    uint64_t unk08;
    uint64_t second;                // 10
};

struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;              // 10
};

struct ContainerMenuBase {
    uint8_t unk000[0xf0];
    uint8_t first[0x3c];            // f0
    uint8_t second[4];              // 12c
    void UpdateList_Helper(InventoryUserUIInterface& target, PointerArray* array, Value* source, uint64_t key, bool useFirst);
};

void InventoryUserUIInterface_UpdateInventory_Partial_ContainerMenuBase(InventoryUserUIInterface* target, PointerArray* array, uint64_t key, void* slot);
void Scaleform_GFx_Value_ObjectInterface_RemoveElements(void* first, uint64_t second, uint32_t a, uint32_t b);
void InventoryUserUIInterface_ClearEntries(InventoryUserUIInterface* target);
void InventoryUserUIInterface_AddEntries_ContainerMenuBase(InventoryUserUIInterface* target, uint64_t key, void* slot);

void ContainerMenuBase::UpdateList_Helper(InventoryUserUIInterface& arInvInterface, PointerArray* arPartialUpdateArray, Value* arListArray, uint64_t arValidFunc, bool aContainer)
{
    if (arPartialUpdateArray->base.size != 0) {
        InventoryUserUIInterface_UpdateInventory_Partial_ContainerMenuBase(&arInvInterface, arPartialUpdateArray, arValidFunc, aContainer ? first : second);
        if (arPartialUpdateArray->allocator.data) {
            arPartialUpdateArray->allocator.Deallocate();
            arPartialUpdateArray->base.size = 0;
        }
    } else {
        Scaleform_GFx_Value_ObjectInterface_RemoveElements(arListArray->first, arListArray->second, 0, 0xffffffff);
        void* slot = aContainer ? first : second;
        InventoryUserUIInterface_ClearEntries(&arInvInterface);
        InventoryUserUIInterface_AddEntries_ContainerMenuBase(&arInvInterface, arValidFunc, slot);
        arInvInterface.bEntriesInvalid = 0;
    }
}
}   // namespace ns_ContainerMenuBase_UpdateList_Helper

// @f4 0x140b0c3c0  game/interface/menus/ContainerMenuBase.cpp:965
namespace ns_ContainerMenuBase_ShowCurrent3D {
extern "C" void Inventory3DManager_StoreModelXRotation(void* self);
extern "C" void Inventory3DManager_LoadInventoryItem_InventoryUserUIInterfaceEntry(void* self, void* ptr);
extern "C" float nsContainerMenuBase_CurrentZoom;

struct ContainerMenuBase {
    void* vtable;
};

extern "C" void ContainerMenuBase_ShowCurrent3D(ContainerMenuBase* self, int aiSelectedIndex, bool abInContainer)
{
    void* rbx;
    if (aiSelectedIndex != -1) {
        void** vtbl = *reinterpret_cast<void***>(self);
        rbx = reinterpret_cast<void*(*)(ContainerMenuBase*, uint8_t, int)>(vtbl[0x1b])(self, abInContainer, aiSelectedIndex);
    } else {
        rbx = nullptr;
    }
    Inventory3DManager_StoreModelXRotation(reinterpret_cast<uint8_t*>(self) + 0x2a0);
    if (rbx != nullptr) {
        Inventory3DManager_LoadInventoryItem_InventoryUserUIInterfaceEntry(reinterpret_cast<uint8_t*>(self) + 0x2a0, rbx);
    }
    nsContainerMenuBase_CurrentZoom = 0.0f;
}
}   // namespace ns_ContainerMenuBase_ShowCurrent3D

// @f4 0x140b0c630  game/ai/AIProcess.h:1380
namespace ns_ContainerMenuBase_lambda_0635c13c_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int ContainerMenuBase_lambda_0635c13c_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_ContainerMenuBase_lambda_0635c13c_operator_call

// @f4 0x140b0c660  game/ai/AIProcess.h:1395
namespace ns_ContainerMenuBase_lambda_6f7e1503_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int ContainerMenuBase_lambda_6f7e1503_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_ContainerMenuBase_lambda_6f7e1503_operator_call

// @f4 0x140b0c680  shared/tesforms/character/BGSBaseAlias.h:166
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// ContainerMenuBase_lambda_de12c324_operator_call: notify the optional object, then report success.
int ContainerMenuBase_lambda_de12c324_operator_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}

// @f4 0x140b0c6b0  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int ContainerMenuBase_lambda_de12c324_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x140b0c6e0  game/interface/menus/ContainerMenuBase.cpp:206
uint64_t BGSInventoryItem_GetDisplayFullName_uint(uint64_t, uint32_t);

uint32_t ContainerMenuBase_lambda_617a4a14_operator_call(uint64_t self, uint64_t apItem1, uint64_t auiStackID1, uint64_t apItem2, uint64_t auiStackID2)
{
    uint32_t result;
    const uint64_t callResult191 = BGSInventoryItem_GetDisplayFullName_uint(apItem1, static_cast<uint32_t>(auiStackID1));
    const uint64_t callResult341 = BGSInventoryItem_GetDisplayFullName_uint(apItem2, static_cast<uint32_t>(auiStackID2));
    if (!(callResult191 == 0)) {
        if (!(callResult341 == 0)) {
            result = static_cast<uint32_t>(strncmp(reinterpret_cast<const char*>(callResult191), reinterpret_cast<const char*>(callResult341), static_cast<size_t>(0x104)));
        } else {
            result = (static_cast<uint32_t>(callResult341) | 0xffffffffu);
        }
    } else {
        result = static_cast<uint32_t>(callResult341 != 0);
    }
    return result;
}

// @f4 0x140b0c760  game/interface/menus/ContainerMenuBase.cpp:214
namespace ns_ContainerMenuBase_lambda_617a4a14_helper_func_cdecl {
// Returns the display text stored in an extra-data list at the given index, or NULL.
extern "C" const char* BGSInventoryItem_GetDisplayFullName_uint(const void* list, int index);

// ContainerMenuBase_lambda_617a4a14_helper_func_cdecl: compare the display text of two extra-data entries.
// A missing left entry is ordered by whether the right entry has text; a missing
// right entry sorts after a present left entry; otherwise compare up to 260 chars.
int ContainerMenuBase_lambda_617a4a14_helper_func_cdecl(const void* apItem1, int auiStackID1, const void* apItem2, int auiStackID2)
{
    const char* leftText = BGSInventoryItem_GetDisplayFullName_uint(apItem1, auiStackID1);
    const char* rightText = BGSInventoryItem_GetDisplayFullName_uint(apItem2, auiStackID2);
    if (leftText)
    {
        if (rightText)
            return strncmp(leftText, rightText, 260);
        return -1;
    }
    return rightText != 0;
}
}   // namespace ns_ContainerMenuBase_lambda_617a4a14_helper_func_cdecl

// @f4 0x140b0c800  game/interface/menus/ContainerMenuBase.cpp:218
namespace ns_ContainerMenuBase_lambda_0a5a10cb_operator_call {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned int m20;
};

Object* BGSInventoryItem_GetStackAt(void*, uint32_t);

int ContainerMenuBase_lambda_0a5a10cb_operator_call(void* apArg1, void* apItem1, uint32_t auiStackID1, void* apItem2, uint32_t auiStackID2)
{
    int result = 0;
    Object* stack1 = BGSInventoryItem_GetStackAt(apItem1, auiStackID1);
    Object* stack2 = BGSInventoryItem_GetStackAt(apItem2, auiStackID2);
    if (stack1 != 0 && stack2 != 0)
    {
        unsigned int count2 = stack2->m20;
        unsigned int count1 = stack1->m20;
        if (count2 > count1)
        {
            result = result + 1;
        }
        else
        {
            int neg = -1;
            if (count1 > count2)
            {
                result = neg;
            }
        }
    }
    return result;
}
}   // namespace ns_ContainerMenuBase_lambda_0a5a10cb_operator_call

// @f4 0x140b0c880  game/interface/menus/ContainerMenuBase.cpp:235
namespace ns_ContainerMenuBase_lambda_0a5a10cb_helper_func_cdecl {
struct Item { char pad00[0x20]; uint32_t value; };
Item* BGSInventoryItem_GetStackAt(void* container, uint32_t key);
int ContainerMenuBase_lambda_0a5a10cb_helper_func_cdecl(void* apItem1, uint32_t auiStackID1, void* apItem2, uint32_t auiStackID2)
{
    int result = 0;
    Item* first = BGSInventoryItem_GetStackAt(apItem1, auiStackID1);
    Item* second = BGSInventoryItem_GetStackAt(apItem2, auiStackID2);
    if (first && second) { if (second->value > first->value) result = 1; else if (first->value > second->value) result = -1; }
    return result;
}
}   // namespace ns_ContainerMenuBase_lambda_0a5a10cb_helper_func_cdecl

// @f4 0x140b0c970  game/interface/menus/ContainerMenuBase.cpp:252
namespace ns_ContainerMenuBase_lambda_0310f5cb_operator_call {
extern "C" int BGSInventoryItem_GetInventoryValue_uint(void* self, uint32_t a, uint32_t b);

extern "C" int ContainerMenuBase_lambda_0310f5cb_operator_call(void* self, void* apItem1, uint32_t auiStackID1, void* apItem2, uint32_t auiStackID2)
{
    int uint = BGSInventoryItem_GetInventoryValue_uint(apItem1, auiStackID1, 0);
    int uint2 = BGSInventoryItem_GetInventoryValue_uint(apItem2, auiStackID2, 0);
    if (uint2 > uint) {
        return 1;
    }
    return (uint <= uint2) ? 0 : -1;
}
}   // namespace ns_ContainerMenuBase_lambda_0310f5cb_operator_call

// @f4 0x140b0c9d0  game/interface/menus/ContainerMenuBase.cpp:260
namespace ns_ContainerMenuBase_lambda_0310f5cb_helper_func_cdecl {
// ContainerMenuBase_lambda_0310f5cb_helper_func_cdecl: sort comparator. Looks up the value of each side under its own key and orders
// by descending value: 1 when the right side's value is greater, -1 when the left side's is,
// and 0 when they are equal.

struct ValueSource;

int BGSInventoryItem_GetInventoryValue_uint(ValueSource* a_source, unsigned int a_key, int a_unk);

int ContainerMenuBase_lambda_0310f5cb_helper_func_cdecl(ValueSource* apItem1, unsigned int auiStackID1, ValueSource* apItem2, unsigned int auiStackID2)
{
    int lhs = BGSInventoryItem_GetInventoryValue_uint(apItem1, auiStackID1, 0);
    int rhs = BGSInventoryItem_GetInventoryValue_uint(apItem2, auiStackID2, 0);
    if (rhs > lhs) {
        return 1;
    }
    return lhs > rhs ? -1 : 0;
}
}   // namespace ns_ContainerMenuBase_lambda_0310f5cb_helper_func_cdecl

// @f4 0x140b0cc40  game/interface/menus/ContainerMenuBase.cpp:281
void ContainerMenuBase_lambda_45b371ad_operator_call(uint32_t, void*, uint32_t, void*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ContainerMenuBase_lambda_45b371ad_helper_func_cdecl(void* apItem1, uint32_t auiStackID1, void* apItem2, uint32_t auiStackID2)
{
    ContainerMenuBase_lambda_45b371ad_operator_call(0, apItem1, auiStackID1, apItem2, auiStackID2);
}

// @f4 0x140b0cc80  game/interface/menus/ContainerMenuBase.cpp:285
namespace ns_ContainerMenuBase_lambda_6b86165f_operator_call {
// addr: 0x140b0cc80
// src: reasoned, PC_PDB_2019 0x140b0cc80
// ContainerMenuBase sort comparator lambda, orders two inventory items by an instance data value


class TBO_InstanceData
{
public:
    virtual void Slot00();
    virtual void GetKeywordData();
    virtual void DeleteKeywordData();
    virtual void CreateKeywordData();
    virtual void GetBlockBashData();
    virtual void DeleteBlockBashData();
    virtual void CreateBlockBashData();
    virtual void GetEnchantmentArray();
    virtual void DeleteEnchantmentArray();
    virtual void CreateEnchantmentArray();
    virtual void GetMaterialSwapArray();
    virtual void DeleteMaterialSwapArray();
    virtual void CreateMaterialSwapArray();
    virtual void GetWeight();
    virtual void Slot14();
    virtual uint32_t GetValue() const;   // 0x78
};

class BGSInventoryItem
{
public:
    TBO_InstanceData* BGSInventoryItem_GetInstanceData(uint32_t auiStackID) const;
};

struct ContainerMenuBaseLambda
{
    int ContainerMenuBase_lambda_6b86165f_operator_call(const BGSInventoryItem* apItem1, uint32_t auiStackID1, const BGSInventoryItem* apItem2, uint32_t auiStackID2) const;
};

int ContainerMenuBaseLambda::ContainerMenuBase_lambda_6b86165f_operator_call(const BGSInventoryItem* apItem1, uint32_t auiStackID1, const BGSInventoryItem* apItem2, uint32_t auiStackID2) const
{
    TBO_InstanceData* pData1 = apItem1 ? apItem1->BGSInventoryItem_GetInstanceData(auiStackID1) : 0;
    TBO_InstanceData* pData2 = apItem2 ? apItem2->BGSInventoryItem_GetInstanceData(auiStackID2) : 0;
    int iResult = 0;
    if (pData1 && pData2)
    {
        uint32_t uiValue1 = pData1->GetValue();
        uint32_t uiValue2 = pData2->GetValue();
        if (uiValue2 > uiValue1)
            return 1;
        if (uiValue1 > uiValue2)
            iResult = -1;
    }
    return iResult;
}
}   // namespace ns_ContainerMenuBase_lambda_6b86165f_operator_call

// @f4 0x140b0cd20  game/interface/menus/ContainerMenuBase.cpp:306
namespace ns_ContainerMenuBase_lambda_6b86165f_helper_func_cdecl {
void ContainerMenuBase_lambda_6b86165f_operator_call(uint32_t, void*, uint32_t, void*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ContainerMenuBase_lambda_6b86165f_helper_func_cdecl(void* apItem1, uint32_t auiStackID1, void* apItem2, uint32_t auiStackID2)
{
    ContainerMenuBase_lambda_6b86165f_operator_call(0, apItem1, auiStackID1, apItem2, auiStackID2);
}
}   // namespace ns_ContainerMenuBase_lambda_6b86165f_helper_func_cdecl

// @f4 0x140b0cdb0  game/interface/menus/ContainerMenuBase.cpp:1089
namespace ns_ContainerMenuBase_lambda_3a6dacf1_operator_call {
namespace BSContainer {
	enum ForEachResult {
		kStop = 0,
		kContinue = 1
	};
}

bool ExtraDataList_HasQuestObjectAlias(const ExtraDataList* a_list);

struct Stack {
	void* dispatch;
	uint64_t referenceState;
	Stack* next;
	ExtraDataList* extra;
};

struct ComponentCount;
class MiscItem;

template<class T>
T* CheckedCast(TESForm* form)
{
	if (form && form->cFormType == T::kFormType)
		return static_cast<T*>(form);
	return nullptr;
}

class MiscItem : public TESForm {
public:
	static const uint8_t kFormType = 0x23;
	uint8_t pad20[0x138];
	BSTArray<ComponentCount, BSTArrayHeapAllocator>* componentData;
};

struct InventoryItem {
	TESForm* object;
	Stack* extraDataList;
};

struct ContainerItemLambda {
	bool* result;

	BSContainer::ForEachResult operator()(const InventoryItem& arItem);
};

// src: PC_PDB_2019 0x140b0cdb0
BSContainer::ForEachResult ContainerItemLambda::operator()(const InventoryItem& arItem)
{
	bool* flag = result;
	Stack* entry = arItem.extraDataList;
	while (entry) {
		if (!ExtraDataList_HasQuestObjectAlias(entry->extra)) {
			TESForm* form = arItem.object;
			MiscItem* misc = (form && form->cFormType == 0x23) ? CheckedCast<MiscItem>(form) : nullptr;
			if (misc && misc->componentData && misc->componentData->size != 0)
				*flag = true;
		}
		entry = entry->next;
		if (*flag == false)
			continue;
		break;
	}
	return *result ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace ns_ContainerMenuBase_lambda_3a6dacf1_operator_call

// @f4 0x140b0ce80  game/interface/menus/ContainerMenuBase.cpp:1090
namespace ns_ContainerMenuBase_lambda_007edd8b_operator_call {
// addr: 0x140b0ce80
// src: public symbol PC_PDB_2019 0x140b0ce80
// <lambda_007edd8bc19650df6939ae95c9b3146a>::operator()
// ContainerMenuBase: flags a misc item that carries components unless the
// stack is a quest object alias, and keeps iterating while the flag is clear.

class LocalExtraDataList
{
public:
    // ExtraDataList::HasQuestObjectAlias
    bool ExtraDataList_HasQuestObjectAlias() const;
};

// component array header of a misc item
struct ComponentArray
{
    char pad00[0x10];
    unsigned int uiSize;
};

struct LocalTESForm
{
    char pad00[0x1a];
    unsigned char ucFormType;
};

struct TESObjectMISC : LocalTESForm
{
    char pad1b[0x158 - 0x1b];
    ComponentArray* pComponents;
};

// null-preserving downcast
inline TESObjectMISC* StaticCastMisc(LocalTESForm* apForm)
{
    if (!apForm)
        return 0;
    return (TESObjectMISC*)apForm;
}

struct ItemStack
{
    char pad00[0x18];
    LocalExtraDataList* pExtra;
};

// lambda capture block
struct ContainerLambda
{
    LocalTESForm** ppForm;
    bool* pbFound;

    unsigned int ContainerMenuBase_lambda_007edd8b_operator_call(ItemStack* arStack);
};

unsigned int ContainerLambda::ContainerMenuBase_lambda_007edd8b_operator_call(ItemStack* arStack)
{
    if (!arStack->pExtra->ExtraDataList_HasQuestObjectAlias())
    {
        LocalTESForm* pForm = *ppForm;
        TESObjectMISC* pMisc = (pForm && pForm->ucFormType == 0x23) ? StaticCastMisc(pForm) : 0;
        if (pMisc && pMisc->pComponents && pMisc->pComponents->uiSize != 0)
            *pbFound = true;
    }
    return *pbFound == false;
}
}   // namespace ns_ContainerMenuBase_lambda_007edd8b_operator_call

// @f4 0x140b0cf00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ContainerMenuBase_lambda_c3cf1505_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool ContainerMenuBase_lambda_c3cf1505_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_ContainerMenuBase_lambda_c3cf1505_operator_call

// @f4 0x140b0cf80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ContainerMenuBase_lambda_a34cd73c_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool ContainerMenuBase_lambda_a34cd73c_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_ContainerMenuBase_lambda_a34cd73c_operator_call

// @f4 0x140b0d000  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ContainerMenuBase_lambda_a0dd75eb_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool ContainerMenuBase_lambda_a0dd75eb_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_ContainerMenuBase_lambda_a0dd75eb_operator_call

// @f4 0x140b0d080  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ContainerMenuBase_lambda_ebad1f36_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool ContainerMenuBase_lambda_ebad1f36_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiTexture(&BSTSingletonSDMBase_pinstanceS_BSTextureDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_ContainerMenuBase_lambda_ebad1f36_operator_call

// @f4 0x140b0d100  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ContainerMenuBase_lambda_9c02b029_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool ContainerMenuBase_lambda_9c02b029_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSShaderData(&BSTSingletonSDMBase_pinstanceS_BSMaterialDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_ContainerMenuBase_lambda_9c02b029_operator_call

// @f4 0x140b0d190  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ContainerMenuBase_lambda_c0ded55a_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ContainerMenuBase_lambda_c0ded55a_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ContainerMenuBase_lambda_c0ded55a_operator_call

// @f4 0x140b0d1b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ContainerMenuBase_lambda_c0ded55a_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool ContainerMenuBase_lambda_c0ded55a_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ContainerMenuBase_lambda_c0ded55a_helper_func_cdecl

// @f4 0x140b0d200  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ContainerMenuBase_lambda_78ce9aba_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ContainerMenuBase_lambda_78ce9aba_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_ContainerMenuBase_lambda_78ce9aba_operator_call

// @f4 0x140b0d250  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ContainerMenuBase_lambda_78ce9aba_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ContainerMenuBase_lambda_78ce9aba_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_ContainerMenuBase_lambda_78ce9aba_helper_func_cdecl

// @f4 0x140b0d2b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ContainerMenuBase_lambda_d778071f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ContainerMenuBase_lambda_d778071f_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_ContainerMenuBase_lambda_d778071f_operator_call

// @f4 0x140b0d300  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ContainerMenuBase_lambda_d778071f_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140b0d360  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ContainerMenuBase_lambda_750f171f_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool ContainerMenuBase_lambda_750f171f_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_ContainerMenuBase_lambda_750f171f_operator_call

// @f4 0x140b0d380  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ContainerMenuBase_lambda_750f171f_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool ContainerMenuBase_lambda_750f171f_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_ContainerMenuBase_lambda_750f171f_helper_func_cdecl

// @f4 0x140b0d3b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ContainerMenuBase_lambda_1406d895_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool ContainerMenuBase_lambda_1406d895_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_ContainerMenuBase_lambda_1406d895_operator_call

// @f4 0x140b0d3d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ContainerMenuBase_lambda_1406d895_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool ContainerMenuBase_lambda_1406d895_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_ContainerMenuBase_lambda_1406d895_helper_func_cdecl

// @f4 0x140b0d440  game/ai/AIProcess.h:1441
namespace ns_ContainerMenuBase_lambda_5dd57bdf_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int ContainerMenuBase_lambda_5dd57bdf_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_ContainerMenuBase_lambda_5dd57bdf_operator_call

// @f4 0x140b0d480  game/ai/AIProcess.h:1453
namespace ns_ContainerMenuBase_lambda_3421db50_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int ContainerMenuBase_lambda_3421db50_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_ContainerMenuBase_lambda_3421db50_operator_call

// @f4 0x140b0d4a0  game/interface/InventoryUserUIInterface.h:253
namespace ns_ContainerMenuBase_lambda_d2e32f9e_operator_call {
char* BGSInventoryInterface_GetObjectA(char*);
extern char* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool ContainerMenuBase_lambda_d2e32f9e_operator_call()
{
    char* value1 = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
    char* result2 = BGSInventoryInterface_GetObjectA(value1);
    bool value3 = result2 == 0;
    return value3;
}
}   // namespace ns_ContainerMenuBase_lambda_d2e32f9e_operator_call

// @f4 0x140b0d4d0  game/interface/InventoryUserUIInterface.h:253
namespace ns_ContainerMenuBase_lambda_d2e32f9e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

void* BGSInventoryInterface_GetObjectA(void* singleton, void* object);

bool ContainerMenuBase_lambda_d2e32f9e_helper_func_cdecl(void* arEntry)
{
    return BGSInventoryInterface_GetObjectA(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, arEntry) == nullptr;
}
}   // namespace ns_ContainerMenuBase_lambda_d2e32f9e_helper_func_cdecl

// @f4 0x140b0d530  game/interface/InventoryUserUIInterface.h:263
namespace ns_ContainerMenuBase_lambda_1726fa33_operator_call {
extern "C" void* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern "C" void* BGSInventoryInterface_GetObjectA(void* self);
extern "C" void InventoryUserUIUtils_ShouldPerformPartialUpdate(void* self, void* a, uint32_t b, uint32_t c);

extern "C" void ContainerMenuBase_lambda_1726fa33_operator_call(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t* rbx = *reinterpret_cast<uint8_t**>(p + 0x10);
    uint8_t* rdi = *reinterpret_cast<uint8_t**>(p + 0x8);
    void* obj = BGSInventoryInterface_GetObjectA(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface);
    uint32_t r9 = *rbx;
    uint32_t r8 = *rdi;
    void* rdx = *reinterpret_cast<void**>(p);
    InventoryUserUIUtils_ShouldPerformPartialUpdate(obj, rdx, r8, r9);
}
}   // namespace ns_ContainerMenuBase_lambda_1726fa33_operator_call

// @f4 0x140b0d5a0  game/interface/InventoryUserUIInterface.h:269
namespace ns_ContainerMenuBase_lambda_7fe1c1d2_operator_call {
// Lambda comparing an inventory item with its successor (src: PDB 1.10.155).

// src: PDB 1.10.155 - BGSInventoryItem::Stack
struct IValidFunc
{
    virtual bool dtr_Stack(const void** auiStackID, unsigned int a3) = 0; // src: PDB 1.10.155
};

// Two consecutive BGSInventoryItem records: item[0] then item[1].
struct InventoryItemPair
{
    const void* pObject;        // +0x00 item[0].pObject
    IValidFunc* pStack;     // +0x08 item[0].spStackData.pPtr
    const void* pNextObject;    // +0x10 item[1].pObject
    IValidFunc* pNextStack; // +0x18 item[1].spStackData.pPtr
};

extern "C" bool InventoryUserUIUtils_ShouldPerformPartialUpdate(const void* aStackID, const void* aItems, bool aStackHasVtable,
                              bool aNextHasVtable);

bool ContainerMenuBase_lambda_7fe1c1d2_operator_call(InventoryItemPair* arItem, const void** auiStackID, unsigned int a3)
{
    if (InventoryUserUIUtils_ShouldPerformPartialUpdate(*auiStackID, arItem->pObject, *(const bool*)arItem->pStack,
                      *(const bool*)arItem->pNextObject))
    {
        if (arItem->pNextStack->dtr_Stack(auiStackID, a3))
            return true;
    }
    return false;
}
}   // namespace ns_ContainerMenuBase_lambda_7fe1c1d2_operator_call

// @f4 0x140b0d730  game/ai/AIProcess.h:1441
namespace ns_ContainerMenuBase_lambda_a18ae243_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int ContainerMenuBase_lambda_a18ae243_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_ContainerMenuBase_lambda_a18ae243_operator_call

// @f4 0x140b0d790  game/interface/InventoryUserUIInterface.h:213
namespace ns_ContainerMenuBase_lambda_ae555a86_operator_call {
struct Registry;
struct Target;

// A pair handed to the target: a kind (1) and a running count.
struct CountEntry
{
	int m_kind;   // 00
	int m_count;  // 04

	CountEntry(int a_kind, int a_count) : m_kind(a_kind), m_count(a_count) {}
};

extern Registry* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
void* BGSInventoryInterface_GetObjectA(Registry* a_registry, void* a_item);
void BSTEventSource_InvInterfaceStateChangeEvent_Notify(Target* a_target, const CountEntry& a_entry);

// A visitor over items: a running count and the target that receives an entry for each item not yet registered.
struct CountingVisitor
{
	void* m_unk00;                // 00
	int* m_count;                 // 08
	Target* m_target;   // 10

	int ContainerMenuBase_lambda_ae555a86_operator_call(void* a_item, bool* a_notRegistered);
};

// Looks a_item up in the registry BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface and reports whether it is missing; a missing item hands the target an
// entry of kind 1 with the current count, a registered one bumps the count. Always returns 1 (go on).
int CountingVisitor::ContainerMenuBase_lambda_ae555a86_operator_call(void* iter, bool* abRemove)
{
	*abRemove = BGSInventoryInterface_GetObjectA(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, iter) == 0;
	int*& count = m_count;
	if (*abRemove) {
		BSTEventSource_InvInterfaceStateChangeEvent_Notify(m_target, CountEntry(1, *count));
	} else {
		++*count;
	}
	return BSContainer::Continue;
}
}   // namespace ns_ContainerMenuBase_lambda_ae555a86_operator_call

// @f4 0x140b0d820  game/interface/InventoryUserUIInterface.h:213
namespace ns_ContainerMenuBase_lambda_59b55d5b_operator_call {
// src: PC_PDB_2019 0x140b0d820

struct InvInterfaceStateChangeEvent {
    uint32_t type;
    uint32_t count;
};

struct SubContext {
    void* array;
    bool* flag1;
    bool* flag2;
};

struct CaptureContext {
    SubContext* sub;
    uint32_t* counter;
    void* eventSource;

    uint32_t operator()(const uint32_t& iter, bool& abRemove) const;
};

extern void* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

void* BGSInventoryInterface_GetObjectA(void* inventory, const uint32_t& iter);
bool InventoryUserUIUtils_ShouldPerformPartialUpdate(void* boundObject, void* array, bool flag1, bool flag2);
void BSTEventSource_InvInterfaceStateChangeEvent_Notify(void* eventSource, const InvInterfaceStateChangeEvent& event);

uint32_t CaptureContext::operator()(const uint32_t& iter, bool& abRemove) const
{
    if (abRemove = InventoryUserUIUtils_ShouldPerformPartialUpdate(BGSInventoryInterface_GetObjectA(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, iter), sub->array, *sub->flag1, *sub->flag2)) {
        InvInterfaceStateChangeEvent newRemoveEvent;
        newRemoveEvent.count = *counter;
        newRemoveEvent.type = 1;
        BSTEventSource_InvInterfaceStateChangeEvent_Notify(eventSource, newRemoveEvent);
    } else {
        ++(*counter);
    }
    return 1;
}
}   // namespace ns_ContainerMenuBase_lambda_59b55d5b_operator_call

// @f4 0x140b0dff0  game/interface/InventoryUserUIInterface.h:311
namespace ns_ContainerMenuBase_lambda_24ffc356_operator_call {
class TESBoundObject;
struct Stack {
  ExtraDataList *GetExtra() const { return extra; }
  char stackState[0x18];
  ExtraDataList *extra;
};
struct InventoryItem {
  TESBoundObject *object;
};
struct IValidFunc {
  virtual bool Accept(InventoryItem &, unsigned);
};
extern bool InventoryUserUIUtils_ShouldPerformPartialUpdate(const TESBoundObject *, void *, bool, bool);
struct UpdateFilter {
  void *items;
  bool *updateWeapons, *updateArmor;
  IValidFunc *filter;
  bool accept(InventoryItem &item, unsigned index) const {
    const TESBoundObject *object = item.object;
    return InventoryUserUIUtils_ShouldPerformPartialUpdate(object, items, *updateWeapons, *updateArmor) &&
           filter->Accept(item, index);
  }
};
extern char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[], BSTArrayBase_IAllocatorFunctor_vftable[], BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(void *);
struct AllocFunctor {
  const void *vtable;
  void *allocator;
};
struct StackIndices {
  unsigned capacity : 31, local : 1;
  union {
    unsigned short buffer[4];
    unsigned short *heap;
  };
  BSTArrayBase base;
  StackIndices() : capacity(0), local(1) { BSTArrayBase_ctor(&base); }
  void push(const unsigned short &value) {
    AllocFunctor grow = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable, this};
    unsigned index = base.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(grow), capacity, 2);
    grow.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u)
      new ((local ? buffer : heap) + index) unsigned short(value);
  }
};
extern void BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_ctor_HUDQuickContainerDataModel(StackIndices *, const StackIndices *);
struct EntryInfo {
  Stack *stack;
  StackIndices indices;
};
struct EntryList {
  void *scrapHeap;
  EntryInfo *data;
  unsigned capacity;
  unsigned allocatorState;
  BSTArrayBase base;
  void append(const EntryInfo &newEntryInfo) {
    AllocFunctor grow = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    unsigned index = base.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(grow), capacity,
        sizeof(EntryInfo));
    grow.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u) {
      EntryInfo *dest = data + index;
      if (dest) {
        dest->stack = newEntryInfo.stack;
        BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_ctor_HUDQuickContainerDataModel(&dest->indices, &newEntryInfo.indices);
      }
    }
  }
};
enum VisitControl { Continue = 1 };
struct CollectInventoryStacks {
  EntryList &entries;
  unsigned short &stackIndex;
  UpdateFilter &update;
  InventoryItem &item;
  VisitControl operator()(Stack &arStack) const;
};
// src: PC_PDB_2019 0x140b0dff0
VisitControl CollectInventoryStacks::operator()(Stack &arStack) const {
  bool found = false;
  EntryInfo *entry = !entries.base.size ? 0 : entries.data;
  EntryInfo *end = !entries.base.size ? 0 : entries.data + entries.base.size;
  for (; entry != end; ++entry) {
    if (!arStack.GetExtra()->CompareListForUI(*entry->stack->GetExtra())) {
      entry->indices.push(stackIndex);
      found = true;
    }
  }
  if (!found && update.accept(item, stackIndex)) {
    EntryInfo newEntryInfo;

    newEntryInfo.stack = &arStack;
    newEntryInfo.indices.push(stackIndex);
    entries.append(newEntryInfo);
    if (newEntryInfo.indices.local || newEntryInfo.indices.heap) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(&newEntryInfo.indices);
      newEntryInfo.indices.base.size = 0;
    }
    BSTArrayBase_dtor(&newEntryInfo.indices.base);
  }
  ++stackIndex;
  return Continue;
}
}   // namespace ns_ContainerMenuBase_lambda_24ffc356_operator_call

// @f4 0x140b0e580  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_ContainerMenuBase {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_ContainerMenuBase(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_ContainerMenuBase

// @f4 0x140b0ec10  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_18b0deeb {
// One entry of the array scanned below.  src: reasoned name
struct ArrayItem {
    void* first;   // +0x00
    void* second;  // +0x08
};

// What the scan reports on: the item it looks for and where to record a hit.
// src: reasoned name
struct ScanRequest {
    ArrayItem* target;  // +0x00
    uint8_t* found;     // +0x08
};

// The table that owns the array and the lock that guards it.  src: reasoned name
struct ItemTable {
    char pad000[0x58];
    ArrayItem* items;    // +0x58
    char pad060[8];
    uint32_t count;      // +0x68
    char pad06c[0x0c];
    BSSpinLock lock;     // +0x78
};

extern "C" void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern "C" void BSReadWriteLock_UnlockRead(BSSpinLock* lock);

// Holds the spin lock for the length of the enclosing scope.  src: reasoned name
class LockGuard {
public:
    LockGuard(BSSpinLock& lock) : m_lock(&lock) { BSReadWriteLock_LockForRead(m_lock); }
    ~LockGuard()
    {
        if (m_lock != NULL)
            BSReadWriteLock_UnlockRead(m_lock);
    }

    BSSpinLock* m_lock;
};

// Takes the table's lock, records whether the requested item is in the array,
// and releases the lock again.  src: reasoned name
void ScanItems(ItemTable* self, ScanRequest* arFunctor)
{
    LockGuard guard(self->lock);

    ArrayItem* begin, *end;
    begin = end = NULL;
    if (self->count != 0) {
        begin = self->items;
        end = begin + self->count;
    }

    for (ArrayItem* item = begin; item != end; ++item) {
        if (item == arFunctor->target)
            *arFunctor->found = 1;
        if (*arFunctor->found)
            break;
    }
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_18b0deeb

// @f4 0x140b0ec90  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3a6dacf1 {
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

uint32_t ContainerMenuBase_lambda_3a6dacf1_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3a6dacf1(EntryArray* entries, void* functor)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = ContainerMenuBase_lambda_3a6dacf1_operator_call(functor, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3a6dacf1

// @f4 0x140b0ed00  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_3a6dacf1 {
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

    void BGSInventoryList_ForEach_lambda_3a6dacf1(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3a6dacf1(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3a6dacf1 on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_3a6dacf1(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3a6dacf1(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_3a6dacf1

// @f4 0x140b0ed50  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3dafc956 {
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

uint32_t ContainerMenuBase_lambda_3dafc956_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3dafc956(EntryArray* entries, void* functor)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = ContainerMenuBase_lambda_3dafc956_operator_call(functor, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3dafc956

// @f4 0x140b0edc0  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_3dafc956 {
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

    void BGSInventoryList_ForEach_lambda_3dafc956(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3dafc956(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3dafc956 on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_3dafc956(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3dafc956(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_3dafc956

// @f4 0x140b0ee10  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_dfe16f1f {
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

uint32_t ContainerMenuBase_lambda_dfe16f1f_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_dfe16f1f(EntryArray* entries, void* functor)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = ContainerMenuBase_lambda_dfe16f1f_operator_call(functor, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_dfe16f1f

// @f4 0x140b0ee80  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_dfe16f1f {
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

    void BGSInventoryList_ForEach_lambda_dfe16f1f(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_dfe16f1f(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_dfe16f1f on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_dfe16f1f(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_dfe16f1f(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_dfe16f1f

// @f4 0x140b0eed0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_26f6d9d0 {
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

uint32_t ContainerMenuBase_lambda_dfe16f1f_operator_call(void* owner, BGSInventoryItem* target);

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
        result = ContainerMenuBase_lambda_dfe16f1f_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_26f6d9d0(TESContainer* list, Holder* arFunc)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->uiNumContainerObjects; ++index) {
        result = ApplyRecord(list->pContainerObjectsA[index], arFunc);
        if (result != 1)
            index = list->uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_26f6d9d0

// @f4 0x140b0ef60  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_3e64961e {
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

uint32_t ContainerMenuBase_lambda_3a6dacf1_operator_call(void* owner, BGSInventoryItem* target);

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
        result = ContainerMenuBase_lambda_3a6dacf1_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_3e64961e(TESContainer* list, Holder* arFunc)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->uiNumContainerObjects; ++index) {
        result = ApplyRecord(list->pContainerObjectsA[index], arFunc);
        if (result != 1)
            index = list->uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_3e64961e

// @f4 0x140b0eff0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_b3c08ac7 {
// addr: 0x140b0eff0
// src: PC_PDB_2019 0x140b0eff0
// src: public symbol name, PC_PDB_2019 0x140b0eff0
// TESContainer::ForEachContainerObject, instantiated for a functor that
// records each object into an entry and stops once the entry is found.

enum ForEachResult { kStop = 0, kContinue = 1 };

class TESBoundObject;
struct ContainerObject {
    uint32_t iCount;
    TESBoundObject* pObj;
};

struct Stack {
    uint8_t pad[0x20];
    uint32_t uiCount;
};

struct BGSInventoryItem {
    TESBoundObject* pObject;
    Stack* spStackData;
};

struct FoundCheck {
    BGSInventoryItem* pTarget;
    bool* pbFound;
};

struct ContainerFunc {
    BGSInventoryItem* pEntry;
    FoundCheck* pCheck;
};

struct TESContainer {
    void* vtbl;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

ForEachResult TESContainer_ForEachContainerObject_lambda_b3c08ac7(TESContainer* self, ContainerFunc& arFunc) {
    ForEachResult eResult = kContinue;
    for (uint32_t i = 0; i < self->uiNumContainerObjects; ++i) {
        ContainerObject* pObject = self->pContainerObjectsA[i];
        ForEachResult eLocal = kContinue;
        if (pObject) {
            uint32_t uiCount = pObject->iCount;
            BGSInventoryItem* pEntry = arFunc.pEntry;
            pEntry->pObject = pObject->pObj;
            if (pEntry->spStackData) pEntry->spStackData->uiCount = uiCount < 1u ? 1u : uiCount;
            FoundCheck* pCheck = arFunc.pCheck;
            if (arFunc.pEntry == pCheck->pTarget) *pCheck->pbFound = true;
            eLocal = (ForEachResult)!*pCheck->pbFound;
        }
        eResult = eLocal;
        if (eLocal != kContinue) i = self->uiNumContainerObjects;
    }
    return eResult;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_b3c08ac7

// @f4 0x140b0f080  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_d8c9897b {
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

uint32_t ContainerMenuBase_lambda_3dafc956_operator_call(void* owner, BGSInventoryItem* target);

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
        result = ContainerMenuBase_lambda_3dafc956_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_d8c9897b(TESContainer* list, Holder* arFunc)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->uiNumContainerObjects; ++index) {
        result = ApplyRecord(list->pContainerObjectsA[index], arFunc);
        if (result != 1)
            index = list->uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_d8c9897b

// @f4 0x140b0f110  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_18b0deeb {
extern "C" void BGSInventoryList_ForEach_lambda_18b0deeb(void* self, void* param);
extern "C" void* TESObjectREFR_HasContainer(void* self);
extern "C" void* BGSInventoryItem_GetScratchItem();
extern "C" void TESContainer_ForEachContainerObject_lambda_b3c08ac7(void* self, void* param);

class BGSInventoryList;

extern "C" void TESObjectREFR_ForEachInventoryItem_lambda_18b0deeb(TESObjectREFR* self, void* arFunctor, uint8_t abSkipIfOriginalContainer)
{
    void* p = self->pInventoryList;
    if (p != nullptr) {
        BGSInventoryList_ForEach_lambda_18b0deeb(p, arFunctor);
        return;
    }
    if (abSkipIfOriginalContainer != 0) {
        return;
    }
    void* obj = TESObjectREFR_HasContainer(self);
    if (obj != nullptr) {
        void* v = BGSInventoryItem_GetScratchItem();
        void* local[2];
        local[0] = v;
        local[1] = arFunctor;
        TESContainer_ForEachContainerObject_lambda_b3c08ac7(obj, local);
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_18b0deeb

// @f4 0x140b0f330  shared/misc/BGSInventoryItem.h:265
namespace ns_BGSInventoryItem_ForEachStack_lambda_007edd8b {
// src: PC_PDB_2019 0x140b0f330 (declaration types; members are read and written at byte offsets)

struct LocalTESForm
{
    uint8_t unk00[0x1a];
    uint8_t formType;  // 1A

    // Checked downcast: the form itself when its type is T's, otherwise null.
    template <class T>
    T* As()
    {
        if (formType == T::kFormType)
            return static_cast<T*>(this);
        return 0;
    }
};

struct TESBoundObject : LocalTESForm
{
};

// BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>>
struct ComponentArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct TESObjectMISC : TESBoundObject
{
    enum { kFormType = 0x23 };

    uint8_t unk1b[0x158 - 0x1b];
    ComponentArray* componentData;  // 158
};


// BGSInventoryItem::Stack
struct Stack
{
    uint8_t unk00[0x10];
    Stack* spNextStack;  // 10
    ExtraDataList* spExtra;                // 18
};

// Lambda: note whether a stack that is not a quest item belongs to a misc item with components.
struct FindScrappableStack
{
    TESBoundObject*& object;
    bool& found;

    uint32_t operator()(Stack* stack) const
    {
        if (!stack->spExtra->HasQuestObjectAlias()) {
            LocalTESForm* form = object;
            TESObjectMISC* misc = (form && form->formType == TESObjectMISC::kFormType)
                ? form->As<TESObjectMISC>() : 0;
            if (misc && misc->componentData && misc->componentData->size != 0) {
                found = true;
            }
        }
        return !found;  // continue while nothing was found
    }
};

// BGSInventoryItem
struct BGSInventoryItem
{
    TESBoundObject* pObject;      // 00
    Stack* spStackData;   // 08

    // ForEachStack: call the functor on each stack until it asks to stop.
    uint32_t BGSInventoryItem_ForEachStack_lambda_007edd8b(FindScrappableStack& functor) const;
};

uint32_t BGSInventoryItem::BGSInventoryItem_ForEachStack_lambda_007edd8b(FindScrappableStack& arFunctor) const
{
    uint32_t result = 1;
    for (Stack* stack = spStackData; result == 1 && stack; stack = stack->spNextStack) {
        result = arFunctor(stack);
    }
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_007edd8b

// @f4 0x140b0f3b0  shared/misc/BGSInventoryItem.h:265
namespace ns_BGSInventoryItem_ForEachStack_lambda_24ffc356 {
class TESBoundObject;
struct Stack {
  ExtraDataList *GetExtra() const { return extra; }
  char stackState[0x10];
  Stack *pNextStack;
  ExtraDataList *extra;
};
struct InventoryItem {
  TESBoundObject *object;
};
struct IValidFunc {
  virtual bool Accept(InventoryItem &, unsigned);
};
extern bool InventoryUserUIUtils_ShouldPerformPartialUpdate(const TESBoundObject *, void *, bool, bool);
struct UpdateFilter {
  void *items;
  bool *updateWeapons, *updateArmor;
  IValidFunc *filter;
  bool accept(InventoryItem &item, unsigned index) const {
    const TESBoundObject *object = item.object;
    return InventoryUserUIUtils_ShouldPerformPartialUpdate(object, items, *updateWeapons, *updateArmor) &&
           filter->Accept(item, index);
  }
};
extern char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[], BSTArrayBase_IAllocatorFunctor_vftable[], BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(void *);
struct AllocFunctor {
  const void *vtable;
  void *allocator;
};
struct StackIndices {
  unsigned capacity : 31, local : 1;
  union {
    unsigned short buffer[4];
    unsigned short *heap;
  };
  BSTArrayBase base;
  StackIndices() : capacity(0), local(1) { BSTArrayBase_ctor(&base); }
  void push(const unsigned short &value) {
    AllocFunctor grow = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable, this};
    unsigned index = base.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(grow), capacity, 2);
    grow.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u)
      new ((local ? buffer : heap) + index) unsigned short(value);
  }
};
extern void BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_ctor_HUDQuickContainerDataModel(StackIndices *, const StackIndices *);
struct EntryInfo {
  Stack *stack;
  StackIndices indices;
};
struct EntryList {
  void *scrapHeap;
  EntryInfo *data;
  unsigned capacity;
  unsigned allocatorState;
  BSTArrayBase base;
  void append(const EntryInfo &newEntryInfo) {
    AllocFunctor grow = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    unsigned index = base.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(grow), capacity,
        sizeof(EntryInfo));
    grow.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u) {
      EntryInfo *dest = data + index;
      if (dest) {
        dest->stack = newEntryInfo.stack;
        BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_ctor_HUDQuickContainerDataModel(&dest->indices, &newEntryInfo.indices);
      }
    }
  }
};
enum VisitControl { Continue = 1 };
struct lambda_24ffc3563a4f51455df628a8d59cdda0 {
  EntryList &entries;
  unsigned short &stackIndex;
  UpdateFilter &update;
  InventoryItem &item;
  VisitControl operator()(Stack &arStack) const;
};
inline VisitControl lambda_24ffc3563a4f51455df628a8d59cdda0::operator()(Stack &arStack) const {
  bool found = false;
  EntryInfo *entry = !entries.base.size ? 0 : entries.data;
  EntryInfo *end = !entries.base.size ? 0 : entries.data + entries.base.size;
  for (; entry != end; ++entry) {
    if (!arStack.GetExtra()->CompareListForUI(*entry->stack->GetExtra())) {
      entry->indices.push(stackIndex);
      found = true;
    }
  }
  if (!found && update.accept(item, stackIndex)) {
    EntryInfo newEntryInfo;

    newEntryInfo.stack = &arStack;
    newEntryInfo.indices.push(stackIndex);
    entries.append(newEntryInfo);
    if (newEntryInfo.indices.local || newEntryInfo.indices.heap) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(&newEntryInfo.indices);
      newEntryInfo.indices.base.size = 0;
    }
    BSTArrayBase_dtor(&newEntryInfo.indices.base);
  }
  ++stackIndex;
  return Continue;
}

class BGSInventoryItem {
public:
  template <class T> VisitControl ForEachStack(const T &arFunctor) const;
  TESBoundObject *pObject;
  Stack *pStackData;
};

// src: PC_PDB_2019 0x140b0f3b0
template <class T> VisitControl BGSInventoryItem::ForEachStack(const T &arFunctor) const {
  VisitControl eResult = Continue;
  for (Stack *pStack = pStackData; eResult == Continue && pStack; pStack = pStack->pNextStack)
    eResult = arFunctor(*pStack);
  return eResult;
}
template VisitControl BGSInventoryItem::ForEachStack<lambda_24ffc3563a4f51455df628a8d59cdda0>(const lambda_24ffc3563a4f51455df628a8d59cdda0 &) const;
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_24ffc356

// @f4 0x140b0f990  game/interface/InventoryUserUIInterface.h:210
namespace ns_InventoryUserUIInterface_RemoveEntries_lambda_d2e32f9e {

// src: PDB 1.10.155
struct InvInterfaceStateChangeEvent {
    uint32_t type;
    uint32_t value;
};


// src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() const
    {
        return size == 0 ? nullptr : (T*)data;
    }

    T* end() const
    {
        return size == 0 ? nullptr : (T*)data + size;
    }
};

extern "C" unsigned __int64 BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

extern "C" {
void* BGSInventoryInterface_GetObjectA(void* self, const void* handle);
void BSTEventSource_InvInterfaceStateChangeEvent_Notify(void* self, const InvInterfaceStateChangeEvent* event);
void BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_Remove(void* self, uint32_t index, uint32_t count);
}

// src: PDB 1.10.155
struct RemovalFunctor {
    bool operator()(const void* handle) const
    {
        return BGSInventoryInterface_GetObjectA((void*)BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, handle) == nullptr;
    }
};

// src: PDB 1.10.155
struct InventoryUserUIInterface {
    uint8_t pad58[0x58];
    void* hInventoryRef;
    BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> StackedEntriesA;
    bool bEntriesInvalid;

    void RemoveEntries(const RemovalFunctor& arRemovalFunc);
};

// src: PC_PDB_2019 0x140af6d50
void InventoryUserUIInterface::RemoveEntries(const RemovalFunctor& arRemovalFunc)
{
    int flag = 0;
    uint32_t removedCount = 0;
    InvInterfaceStateChangeEvent event;
    event.type = 0;
    bool cond;
    const RemovalFunctor* funcPtr = &arRemovalFunc;

    InventoryUserUIInterfaceEntry* current = this->StackedEntriesA.begin();
    for (;;)
    {
        flag |= 1;
        InventoryUserUIInterfaceEntry* end = this->StackedEntriesA.end();
        cond = current != end;
        if ((flag & 1) != 0) {
            flag &= ~1;
        }
        if (!cond) {
            break;
        }

        bool* pCond = &cond;
        *pCond = (*funcPtr)(current);
        if (cond)
        {
            event.type = 1;
            event.value = removedCount;
            BSTEventSource_InvInterfaceStateChangeEvent_Notify(this, &event);

            uint32_t index = (uint32_t)(((char*)current - (char*)this->StackedEntriesA.data) >> 5);
            BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_Remove(&this->StackedEntriesA, index, 1);
            if (this->StackedEntriesA.size == 0) {
                current = nullptr;
            } else {
                current = (InventoryUserUIInterfaceEntry*)this->StackedEntriesA.data + index;
            }
        }
        else
        {
            ++removedCount;
            ++current;
        }
    }
}
}   // namespace ns_InventoryUserUIInterface_RemoveEntries_lambda_d2e32f9e

// @f4 0x140b0fa70  game/interface/InventoryUserUIInterface.h:179
namespace ns_InventoryUserUIInterface_UpdateInventory_Full_ContainerMenuBase {
void InventoryUserUIInterface_ClearEntries(char*);
void InventoryUserUIInterface_AddEntries_ContainerMenuBase(char*, void*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void InventoryUserUIInterface_UpdateInventory_Full_ContainerMenuBase(char* self, void* arValidationFunc, void* arSortingFunc)
{
    InventoryUserUIInterface_ClearEntries(self);
    InventoryUserUIInterface_AddEntries_ContainerMenuBase(self, arValidationFunc, arSortingFunc);
    *((self + 0x78)) = 0x0;
}
}   // namespace ns_InventoryUserUIInterface_UpdateInventory_Full_ContainerMenuBase

// @f4 0x140b0fbe0  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_char_20 {
struct BSGFxShaderFXTarget {
    virtual void* Destroy(unsigned int flags);
};

BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* source, void* argument);
void* MemoryManager_Allocate(void* heap, unsigned __int64 size, unsigned int alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Constructs a new object from a source and stores it in a smart-pointer slot, releasing the old one.
void BSGFxObject_make_unique_ptr_char_20(BSGFxShaderFXTarget** arPointer, char* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    BSGFxShaderFXTarget* created;
    if (memory) {
        if (arParam1)
            arParam1 += 8;
        created = BSGFxShaderFXTarget_ctor_Value_char(memory, arParam1, arParam2);
    } else {
        created = 0;
    }
    void* self = &arPointer;
    if (arPointer != self) {
        if (created != *arPointer) {
            if (*arPointer)
                (*arPointer)->Destroy(1);
            *arPointer = created;
        }
    } else if (created) {
        created->Destroy(1);
    }
}
}   // namespace ns_BSGFxObject_make_unique_ptr_char_20

// @f4 0x140b0fcb0  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_char_25 {
struct HeapManager;
struct UiMovie;
struct UiValue;

struct UiValueOwner
{
    const void* dispatch;
    unsigned char valueStorage[1];

    const UiValue* GetValue() const
    {
        return reinterpret_cast<const UiValue*>(valueStorage);
    }
};


extern HeapManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* heap, int32_t* state);
BSGFxShaderFXTarget* MemoryManager_Allocate(HeapManager* heap, size_t bytes, uint32_t alignment, bool aligned);
BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Value_char(BSGFxShaderFXTarget* storage, const UiValue* value, UiMovie* movie);

void BSGFxObject_make_unique_ptr_char_25(std::unique_ptr<BSGFxShaderFXTarget>& arPointer, const UiValueOwner* arParam1, UiMovie* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    BSGFxShaderFXTarget* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    arPointer = std::unique_ptr<BSGFxShaderFXTarget>(
        storage ? BSGFxShaderFXTarget_ctor_Value_char(storage, arParam1 ? arParam1->GetValue() : 0, arParam2) : 0);
}
}   // namespace ns_BSGFxObject_make_unique_ptr_char_25

// @f4 0x140b0fd80  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_char_27 {
struct BSGFxShaderFXTarget {
    virtual void* Destroy(unsigned int flags);
};

BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* source, void* argument);
void* MemoryManager_Allocate(void* heap, unsigned __int64 size, unsigned int alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Constructs a new object from a source and stores it in a smart-pointer slot, releasing the old one.
void BSGFxObject_make_unique_ptr_char_27(BSGFxShaderFXTarget** arPointer, char* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    BSGFxShaderFXTarget* created;
    if (memory) {
        if (arParam1)
            arParam1 += 8;
        created = BSGFxShaderFXTarget_ctor_Value_char(memory, arParam1, arParam2);
    } else {
        created = 0;
    }
    void* self = &arPointer;
    if (arPointer != self) {
        if (created != *arPointer) {
            if (*arPointer)
                (*arPointer)->Destroy(1);
            *arPointer = created;
        }
    } else if (created) {
        created->Destroy(1);
    }
}
}   // namespace ns_BSGFxObject_make_unique_ptr_char_27

// @f4 0x140b0fe50  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_char_30 {
struct BSGFxShaderFXTarget {
    virtual void* Destroy(unsigned int flags);
};

BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* source, void* argument);
void* MemoryManager_Allocate(void* heap, unsigned __int64 size, unsigned int alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Constructs a new object from a source and stores it in a smart-pointer slot, releasing the old one.
void BSGFxObject_make_unique_ptr_char_30(BSGFxShaderFXTarget** arPointer, char* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    BSGFxShaderFXTarget* created;
    if (memory) {
        if (arParam1)
            arParam1 += 8;
        created = BSGFxShaderFXTarget_ctor_Value_char(memory, arParam1, arParam2);
    } else {
        created = 0;
    }
    void* self = &arPointer;
    if (arPointer != self) {
        if (created != *arPointer) {
            if (*arPointer)
                (*arPointer)->Destroy(1);
            *arPointer = created;
        }
    } else if (created) {
        created->Destroy(1);
    }
}
}   // namespace ns_BSGFxObject_make_unique_ptr_char_30

// @f4 0x140b0ff20  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_char_54 {
struct HeapManager;
struct UiMovie;
struct UiValue;

struct UiValueOwner
{
    const void* dispatch;
    unsigned char valueStorage[1];

    const UiValue* GetValue() const
    {
        return reinterpret_cast<const UiValue*>(valueStorage);
    }
};


extern HeapManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* heap, int32_t* state);
BSGFxShaderFXTarget* MemoryManager_Allocate(HeapManager* heap, size_t bytes, uint32_t alignment, bool aligned);
BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Value_char(BSGFxShaderFXTarget* storage, const UiValue* value, UiMovie* movie);

void BSGFxObject_make_unique_ptr_char_54(std::unique_ptr<BSGFxShaderFXTarget>& arPointer, const UiValueOwner* arParam1, UiMovie* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    BSGFxShaderFXTarget* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    arPointer = std::unique_ptr<BSGFxShaderFXTarget>(
        storage ? BSGFxShaderFXTarget_ctor_Value_char(storage, arParam1 ? arParam1->GetValue() : 0, arParam2) : 0);
}
}   // namespace ns_BSGFxObject_make_unique_ptr_char_54

// @f4 0x140b0fff0  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_char_60 {
struct BSGFxShaderFXTarget {
    virtual void* Destroy(unsigned int flags);
};

BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* source, void* argument);
void* MemoryManager_Allocate(void* heap, unsigned __int64 size, unsigned int alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Constructs a new object from a source and stores it in a smart-pointer slot, releasing the old one.
void BSGFxObject_make_unique_ptr_char_60(BSGFxShaderFXTarget** arPointer, char* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    BSGFxShaderFXTarget* created;
    if (memory) {
        if (arParam1)
            arParam1 += 8;
        created = BSGFxShaderFXTarget_ctor_Value_char(memory, arParam1, arParam2);
    } else {
        created = 0;
    }
    void* self = &arPointer;
    if (arPointer != self) {
        if (created != *arPointer) {
            if (*arPointer)
                (*arPointer)->Destroy(1);
            *arPointer = created;
        }
    } else if (created) {
        created->Destroy(1);
    }
}
}   // namespace ns_BSGFxObject_make_unique_ptr_char_60

// @f4 0x140b100c0  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_Movie_22 {
struct BSGFxShaderFXTarget {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    BSGFxShaderFXTarget* object;

    Holder(BSGFxShaderFXTarget* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Movie(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Movie_22(Holder* arPointer, void* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    arPointer->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Movie(memory, arParam1, arParam2) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Movie_22

// @f4 0x140b10180  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_ContainerMenuBase {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

struct BSGFxShaderFXTarget;

// src: PDB 1.10.155 (ContainerMenuBase::FXQuantityMenu)
struct FXQuantityMenu
{
    virtual ~FXQuantityMenu() {}
};

extern "C"
{
    void MemoryManager_UpdateInitState(unsigned char* aBuffer, unsigned* aState);
    FXQuantityMenu* MemoryManager_Allocate(unsigned char* aBuffer, unsigned aSize, int aAlign, int aClear);
    FXQuantityMenu* ContainerMenuBase_FXQuantityMenu_ctor(FXQuantityMenu* aSelf, BSGFxShaderFXTarget* aTarget, const char (*aName)[24]);
}

// BSGFxObject::make_unique_ptr<ContainerMenuBase::FXQuantityMenu,BSGFxShaderFXTarget,char const [24]>  // src: PDB 1.10.155
void BSGFxObject_make_unique_ptr_ContainerMenuBase(std::unique_ptr<FXQuantityMenu>* arPointer, BSGFxShaderFXTarget* arParam1, const char (*arParam2)[24])
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    FXQuantityMenu* allocated = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x2C0, 0, 0);
    FXQuantityMenu* created = allocated ? ContainerMenuBase_FXQuantityMenu_ctor(allocated, arParam1, arParam2) : nullptr;

    std::unique_ptr<FXQuantityMenu> local(created);
    *arPointer = std::move(local);
}
}   // namespace ns_BSGFxObject_make_unique_ptr_ContainerMenuBase

// @f4 0x140b10240  bscore/BSTArray.inl:43
namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_ctor_ContainerMenuBase {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_TESBoundObject_BSTArrayHeapAllocator_ctor_ContainerMenuBase(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_ctor_ContainerMenuBase

// @f4 0x140b102b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_dtor_ContainerMenuBase {
struct TESBoundObject;  // TESBoundObject
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESBoundObject*, BSTArrayHeapAllocator>
struct TESBoundObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TESBoundObject_BSTArrayHeapAllocator_dtor_ContainerMenuBase();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESBoundObjectPtrArray::BSTArray_TESBoundObject_BSTArrayHeapAllocator_dtor_ContainerMenuBase()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_dtor_ContainerMenuBase

// @f4 0x140b10320
namespace ns_ContainerMenuBase_FXQuantityMenu_dtor {
// ContainerMenuBase_FXQuantityMenu_dtor: releases the three trailing subobjects, then the object itself.
// src: reasoned from the call pattern — BSGFxShaderFXTarget_dtor is called on self+0x210,
// self+0x160 and self+0xb0 before the tail call on self.
void BSGFxShaderFXTarget_dtor(char* object);

void ContainerMenuBase_FXQuantityMenu_dtor(char* self) {
    BSGFxShaderFXTarget_dtor(self + 0x210);
    BSGFxShaderFXTarget_dtor(self + 0x160);
    BSGFxShaderFXTarget_dtor(self + 0xb0);
    BSGFxShaderFXTarget_dtor(self);
}
}   // namespace ns_ContainerMenuBase_FXQuantityMenu_dtor

// @f4 0x140b10360  VC/Memory:1381
struct Base {
    virtual void* ScalarDtor(uint32_t flags) = 0;
};

struct Ptr {
    Base* p;

    // src: reasoned name
    Ptr* __fastcall MoveAssign(Ptr* rhs);
};

Ptr* __fastcall Ptr::MoveAssign(Ptr* rhs) {
    if (this != rhs) {
        Base* np = rhs->p;
        rhs->p = 0;
        Base* cur = p;
        if (np != cur) {
            if (cur) {
                cur->ScalarDtor(1);
            }
            p = np;
        }
    }
    return this;
}

// @f4 0x140b10420
namespace ns_BSTEventSink_InvInterfaceStateChangeEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct InvInterfaceStateChangeEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UInvInterfaceStateChangeEvent@@@@)
template <>
class BSTEventSink<InvInterfaceStateChangeEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<InvInterfaceStateChangeEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<InvInterfaceStateChangeEvent>* object, unsigned int flags)
{
    object->BSTEventSink<InvInterfaceStateChangeEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_InvInterfaceStateChangeEvent_scalar_deleting_dtor

// @f4 0x140b10470
namespace ns_ContainerMenuBase_scalar_deleting_dtor {
extern "C" void ContainerMenuBase_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ContainerMenuBase
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *ContainerMenuBase_scalar_deleting_dtor(unsigned int flag);
};

void *ContainerMenuBase::ContainerMenuBase_scalar_deleting_dtor(unsigned int flag)
{
    ContainerMenuBase_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_ContainerMenuBase_scalar_deleting_dtor

// @f4 0x140b104b0
namespace ns_ContainerMenuBase_FXQuantityMenu_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Memberb0
{
	char data[0xb0];
};

struct BSGFxShaderFXTarget
{
	char data[0xb0];
};

struct Member210
{
	char data[0x8];
};

struct FXQuantityMenu
{
	char pad00[0xb0];
	Memberb0 Label_tf;
	BSGFxShaderFXTarget Value_tf;
	Member210 QuantityBracketHolder_mc;
};
void BSGFxShaderFXTarget_dtor(void* apThis);

FXQuantityMenu* ContainerMenuBase_FXQuantityMenu_scalar_deleting_dtor(FXQuantityMenu* apThis, unsigned int auiFlags)
{
	BSGFxShaderFXTarget_dtor(&apThis->QuantityBracketHolder_mc);
	BSGFxShaderFXTarget_dtor(&apThis->Value_tf);
	BSGFxShaderFXTarget_dtor(&apThis->Label_tf);
	BSGFxShaderFXTarget_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_ContainerMenuBase_FXQuantityMenu_scalar_deleting_dtor

// @f4 0x140b10530  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_Clear_ContainerMenuBase {
class TESBoundObject;

// BSTArray<TESBoundObject*, BSTArrayHeapAllocator>: the allocator block, a spare word, then the element count.
// src: modding community (array layout)
struct TESBoundObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the elements are plain pointers, so only the block may need freeing.
// src: BSTArray.h (the array clear shared by every element type)
void BSTArray_TESBoundObject_BSTArrayHeapAllocator_Clear(TESBoundObjectPtrArray* self, bool abFreeMemory)
{
    if (self->data != nullptr) {
        if (abFreeMemory) {
            self->Deallocate();
        }
        self->size = 0;
    }
}
}   // namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_Clear_ContainerMenuBase

// @f4 0x140b10560  game/interface/Inventory3DManager.h:154
namespace ns_Inventory3DManager_ClearInterface3DRenderer {
// The object whose field at +0xc0 is assigned.  src: reasoned name
struct Inventory3DManager {
    char pad00[0xc0];
    char fieldC0;   // +0xc0
    void ClearInterface3DRenderer();
};

// The static fixed string storage and its guard.  src: reasoned name
extern "C" char BSFixedString_QEmptyString_empty[];
extern "C" int BSFixedString_QEmptyString_local_static_guard;

// The empty string literal and the destructor registration.  src: reasoned name
extern "C" char str_empty[];
extern "C" char atexit_BSFixedString_QEmptyString_empty[];

void BSFixedString_ctor_char(void* string, const char* text);
void atexit_atonexit(void* destructor);
void BSFixedString_operator_assign(void* destination, void* source);

// Assigns the shared static name to the owner's field.  src: reasoned name
void Inventory3DManager::ClearInterface3DRenderer()
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }

    BSFixedString_operator_assign(&fieldC0, BSFixedString_QEmptyString_empty);
}
}   // namespace ns_Inventory3DManager_ClearInterface3DRenderer

// @f4 0x140b10620  bsdevices/UserEventDefines.h:191
namespace ns_UserEvents_QRightStick {
extern int UserEvents_QRightStick_local_static_guard;
extern unsigned char UserEvents_QRightStick_RightStickStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QRightStick_RightStickStr();

void* UserEvents_QRightStick()
{
    if ((UserEvents_QRightStick_local_static_guard & 1) == 0)
    {
        UserEvents_QRightStick_local_static_guard = UserEvents_QRightStick_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QRightStick_RightStickStr, "RightStick");
        atexit_atonexit(atexit_UserEvents_QRightStick_RightStickStr);
    }
    return UserEvents_QRightStick_RightStickStr;
}
}   // namespace ns_UserEvents_QRightStick

// @f4 0x140b10680  bscore/bstevent.h:131
namespace ns_BSTEventSource_InvInterfaceStateChangeEvent_RegisterSink {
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
void BSTEventSource_InvInterfaceStateChangeEvent_RegisterSink(RegistrationLists* lists, void* pSink)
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
}   // namespace ns_BSTEventSource_InvInterfaceStateChangeEvent_RegisterSink

// @f4 0x140b10830  Scaleform/src/gfx/gfx_player.h:946
namespace ns_Scaleform_GFx_Value_SetBoolean {
extern "C" void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* a, void* b, void* c);

struct Value {
    void* ptr00;
    uint32_t flags08;
    uint32_t pad0c;
    uint8_t byte10;
};

extern "C" void Scaleform_GFx_Value_SetBoolean(Value* self, bool v)
{
    uint32_t eax = self->flags08;
    uint8_t bit = static_cast<uint8_t>(eax >> 6) & 1;
    if (bit) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(self->ptr00, self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10));
        self->ptr00 = nullptr;
        self->flags08 = 2;
        self->byte10 = v;
        return;
    }
    self->flags08 = 2;
    self->byte10 = v;
}
}   // namespace ns_Scaleform_GFx_Value_SetBoolean

// @f4 0x140b108c0  Scaleform/src/gfx/gfx_player.h:948
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VTC_ManagedBit = 0x40
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    // Scaleform::GFx::Value::SetUInt  // src: modding community (Buffout 4 PDB)
    void SetUInt(uint32_t v);

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// src: modding community (Buffout 4 PDB)
void Scaleform::GFx::Value::SetUInt(uint32_t v)
{
    if (IsManagedValue()) {
        ReleaseManagedValue();
    }
    Type = VT_UInt;
    mValue.UIValue = v;
}

// @f4 0x140b10920  bscore/bstevent.h:166
namespace ns_BSTEventSource_InvInterfaceStateChangeEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_InvInterfaceStateChangeEvent(void* array, uint32_t index, uint32_t count);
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
            BSTArray_RemoveFast_InvInterfaceStateChangeEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_InvInterfaceStateChangeEvent_UnregisterSink

// @f4 0x140b10b20  VC/Memory:1432
struct Deletable
{
	virtual void* Dtor(unsigned int auiFlags);
};

void std_unique_ptr_reset_ContainerMenuBase(Deletable** apThis, Deletable* apObject)
{
	if (apObject != *apThis)
	{
		if (*apThis)
			(*apThis)->Dtor(1);
		*apThis = apObject;
	}
}

// @f4 0x142a82d30  bscore/bscoremath.h:47
namespace ns_init_DEG_15_ContainerMenuBase {
extern float DEG_1_ContainerMenuBase;
extern float DEG_15_ContainerMenuBase;

// Derives one global setting from another at startup.
void init_DEG_15_ContainerMenuBase()
{
    DEG_15_ContainerMenuBase = DEG_1_ContainerMenuBase * 15.0f;
}
}   // namespace ns_init_DEG_15_ContainerMenuBase

// @f4 0x142a82d50  bscore/bscoremath.h:44
namespace ns_init_DEG_1_ContainerMenuBase {
extern float DEG_TO_RAD_ContainerMenuBase;
extern float DEG_1_ContainerMenuBase;

void init_DEG_1_ContainerMenuBase()
{
    DEG_1_ContainerMenuBase = DEG_TO_RAD_ContainerMenuBase;
}
}   // namespace ns_init_DEG_1_ContainerMenuBase

// @f4 0x142a82d70  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_ContainerMenuBase[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ContainerMenuBase()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ContainerMenuBase, 0);
}

// @f4 0x142a82d80  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_ContainerMenuBase {
extern float fHk2BSScaleSC_ContainerMenuBase;
extern float fBS2HkScaleSC_ContainerMenuBase;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_ContainerMenuBase()
{
    fBS2HkScaleSC_ContainerMenuBase = 1.0f / fHk2BSScaleSC_ContainerMenuBase;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ContainerMenuBase

// @f4 0x142a83040  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ContainerMenuBase {
extern float DEG_15_ContainerMenuBase;
extern float fMaxAngleToConsiderForwardC_ContainerMenuBase;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ContainerMenuBase()
{
    fMaxAngleToConsiderForwardC_ContainerMenuBase = DEG_15_ContainerMenuBase;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ContainerMenuBase

// @f4 0x142a83060  bsanimation/AnimationSpeedInformation.h:148
extern float DEG_15_ContainerMenuBase;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_ContainerMenuBase;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ContainerMenuBase()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_ContainerMenuBase = DEG_15_ContainerMenuBase;
}

// @f4 0x142a83080  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_ContainerMenuBase {
extern float DEG_1_ContainerMenuBase;
extern float fSmallAngleS_ContainerMenuBase;

void init_Movement_Constants_fSmallAngleS_ContainerMenuBase()
{
    fSmallAngleS_ContainerMenuBase = DEG_1_ContainerMenuBase;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ContainerMenuBase

// @f4 0x142a830a0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ContainerMenuBase {
extern float DEG_1_ContainerMenuBase;
extern float fSmallAngleSpeedS_ContainerMenuBase;

void init_Movement_Constants_fSmallAngleSpeedS_ContainerMenuBase()
{
    fSmallAngleSpeedS_ContainerMenuBase = DEG_1_ContainerMenuBase;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ContainerMenuBase

// @f4 0x142a832d0  game/interface/menus/ContainerMenuBase.cpp:512
namespace ns_init_nsContainerMenuBase_strContainer3D {
class BSFixedString;

extern BSFixedString strContainer3D;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_nsContainerMenuBase_strContainer3D();

// src: The initializer's string literal supplies the name.
void InitializeContainer3DFixedString()
{
    BSFixedString_ctor_char(&strContainer3D, "Container3D");
    atexit_atonexit(atexit_nsContainerMenuBase_strContainer3D);
}
}   // namespace ns_init_nsContainerMenuBase_strContainer3D

// @f4 0x142a83300  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_ContainerMenuBase {
extern float fBS2HkScaleSC_ContainerMenuBase;
extern float vBS2HkScaleSC_ContainerMenuBase;
extern float vBS2HkScaleSC_m128_f32_1_ContainerMenuBase;
extern float vBS2HkScaleSC_m128_f32_2_ContainerMenuBase;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_ContainerMenuBase()
{
    vBS2HkScaleSC_ContainerMenuBase = fBS2HkScaleSC_ContainerMenuBase;
    vBS2HkScaleSC_m128_f32_1_ContainerMenuBase = fBS2HkScaleSC_ContainerMenuBase;
    vBS2HkScaleSC_m128_f32_2_ContainerMenuBase = fBS2HkScaleSC_ContainerMenuBase;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ContainerMenuBase

// @f4 0x142a83330  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_ContainerMenuBase {
extern float fHk2BSScaleSC_ContainerMenuBase;
extern float vHk2BSScaleSC_ContainerMenuBase;
extern float vHk2BSScaleSC_m128_f32_1_ContainerMenuBase;
extern float vHk2BSScaleSC_m128_f32_2_ContainerMenuBase;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_ContainerMenuBase()
{
    vHk2BSScaleSC_ContainerMenuBase = fHk2BSScaleSC_ContainerMenuBase;
    vHk2BSScaleSC_m128_f32_1_ContainerMenuBase = fHk2BSScaleSC_ContainerMenuBase;
    vHk2BSScaleSC_m128_f32_2_ContainerMenuBase = fHk2BSScaleSC_ContainerMenuBase;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ContainerMenuBase

// @f4 0x142bcbac0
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

// @f4 0x142bcbb80
namespace ns_atexit_UserEvents_QRightStick_RightStickStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QRightStick_RightStickStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QRightStick_RightStickStr() { BSFixedString_dtor(&UserEvents_QRightStick_RightStickStr); }
}   // namespace ns_atexit_UserEvents_QRightStick_RightStickStr

// @f4 0x142bcbe50
namespace ns_atexit_nsContainerMenuBase_strContainer3D {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strContainer3D;
void BSFixedString_dtor(void *object);

void atexit_nsContainerMenuBase_strContainer3D() { BSFixedString_dtor(&strContainer3D); }
}   // namespace ns_atexit_nsContainerMenuBase_strContainer3D
