// Functions of game/interface/menus/VertibirdMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "shared/Collector.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/Form.h"
#include "enums/BSContainer.h"
#include "enums/UI_MESSAGE_TYPE.h"

// @f4 0x140be9460  bsmain/BSQueuedResourceCollection.h:216
namespace ns_VertibirdMenu_lambda_3917b636_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool VertibirdMenu_lambda_3917b636_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_VertibirdMenu_lambda_3917b636_operator_call

// @f4 0x140be94b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_VertibirdMenu_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool VertibirdMenu_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_VertibirdMenu_lambda_4b841932_operator_call

// @f4 0x140be9740  game/interface/menus/VertibirdMenu.cpp:58
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void* target, const char* name, int argument);

// Calls SWFToCodeFunctionHandler_MapCodeMethodToASFunction on target with the name "Land" and 0.  src: STRING "Land"
void CallLand(void* target)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(target, "Land", 0);
}

// @f4 0x140be9760  game/interface/menus/VertibirdMenu.cpp:84
namespace ns_VertibirdMenu_OnBeginFastTravel {
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

uint8_t UI_GetMenuOpen_BSFixedString(void*, void*);
void* InterfaceStrings_QVertibirdMenu();
void UIMessageQueue_AddMessage(void*, void*, int);

void VertibirdMenu_OnBeginFastTravel()
{
    void* value = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (UI_GetMenuOpen_BSFixedString(value, InterfaceStrings_QVertibirdMenu()) == 0) {
        void* value2 = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        UIMessageQueue_AddMessage(value2, InterfaceStrings_QVertibirdMenu(), UIMT_SHOW);
    }
}
}   // namespace ns_VertibirdMenu_OnBeginFastTravel

// @f4 0x140be97b0  game/interface/menus/VertibirdMenu.cpp:92
namespace ns_VertibirdMenu_OnEndFastTravel {
extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

void* InterfaceStrings_QVertibirdMenu();
void UIMessageQueue_AddMessage(void*, void*, int);

void VertibirdMenu_OnEndFastTravel()
{
    void* value = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    UIMessageQueue_AddMessage(value, InterfaceStrings_QVertibirdMenu(), UIMT_HIDE);
}
}   // namespace ns_VertibirdMenu_OnEndFastTravel

// @f4 0x140be97f0  game/ai/AIProcess.h:1380
namespace ns_VertibirdMenu_lambda_5766844a_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int VertibirdMenu_lambda_5766844a_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_VertibirdMenu_lambda_5766844a_operator_call

// @f4 0x140be9820  game/ai/AIProcess.h:1395
namespace ns_VertibirdMenu_lambda_7f167b6a_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int VertibirdMenu_lambda_7f167b6a_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_VertibirdMenu_lambda_7f167b6a_operator_call

// @f4 0x140be9850  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool VertibirdMenu_lambda_817ef81d_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x140be98d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_VertibirdMenu_lambda_ab43bddc_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool VertibirdMenu_lambda_ab43bddc_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_VertibirdMenu_lambda_ab43bddc_operator_call

// @f4 0x140be9980  bsmain/BSQueuedResourceCollection.h:251
namespace ns_VertibirdMenu_lambda_abbd7bd9_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool VertibirdMenu_lambda_abbd7bd9_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_VertibirdMenu_lambda_abbd7bd9_operator_call

// @f4 0x140be99a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_VertibirdMenu_lambda_abbd7bd9_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool VertibirdMenu_lambda_abbd7bd9_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_VertibirdMenu_lambda_abbd7bd9_helper_func_cdecl

// @f4 0x140be99f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_VertibirdMenu_lambda_a0ab6bad_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool VertibirdMenu_lambda_a0ab6bad_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_VertibirdMenu_lambda_a0ab6bad_operator_call

// @f4 0x140be9a40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_VertibirdMenu_lambda_a0ab6bad_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool VertibirdMenu_lambda_a0ab6bad_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_VertibirdMenu_lambda_a0ab6bad_helper_func_cdecl

// @f4 0x140be9ac0  game/ai/AIProcess.h:1441
namespace ns_VertibirdMenu_lambda_5513b457_operator_call {
// src: modding community (TESForm, formType at 0x1A)
struct TESForm
{
    uint64_t vtable;
    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t formType;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* array, TESForm* const& form);

struct FormTypeFilter
{
    const uint8_t* formType;
    void** array;
};

uint32_t VertibirdMenu_lambda_5513b457_operator_call(const FormTypeFilter* filter, TESForm* const& arEquippedItem)
{
    if (arEquippedItem->formType == *filter->formType)
    {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*filter->array, arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_VertibirdMenu_lambda_5513b457_operator_call

// @f4 0x140be9b00  game/ai/AIProcess.h:1453
namespace ns_VertibirdMenu_lambda_642c3c25_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int VertibirdMenu_lambda_642c3c25_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_VertibirdMenu_lambda_642c3c25_operator_call

// @f4 0x140be9b40  game/ai/AIProcess.h:1441
namespace ns_VertibirdMenu_lambda_9f98d7c0_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t VertibirdMenu_lambda_9f98d7c0_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_VertibirdMenu_lambda_9f98d7c0_operator_call

// @f4 0x140be9b70  bsmenu/tmenufactory.h:39
namespace ns_TMenuFactory_VertibirdMenu_g_pVertibirdMenuNameA_ctor {
extern unsigned char g_pVertibirdMenuNameA[];
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern unsigned char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer[];

void TMenuFactory_VertibirdMenu_g_pVertibirdMenuNameA_CreateMenu();
void* UI_ctor(void*);
void UI_RegisterMenu(void*, void*, void (*)(), void*);

void* TMenuFactory_VertibirdMenu_g_pVertibirdMenuNameA_ctor(void* object, void* apfStaticUpdate)
{
    if (BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer == 0) {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    }
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, g_pVertibirdMenuNameA, TMenuFactory_VertibirdMenu_g_pVertibirdMenuNameA_CreateMenu, apfStaticUpdate);
    return object;
}
}   // namespace ns_TMenuFactory_VertibirdMenu_g_pVertibirdMenuNameA_ctor

// @f4 0x140be9be0
// Scaleform memory heap: only its Free slot (vtable +0x60) is used here
struct ScaleformMemoryHeapVtbl {
    void* unk00[12];
    void (*Free)(void* heap, void* memory);
};
struct ScaleformMemoryHeap {
    ScaleformMemoryHeapVtbl* vtbl;
};
// Scaleform::Memory::pGlobalHeap
extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// VertibirdMenu: a GameMenuBase (vtable at +0) that is also a BSInputEventUser (vtable at +0x10).  src: RTTI
struct VertibirdMenu {
    const void* const* vtable;
    void* unk08;
    const void* const* inputEventUserVtable;
};

// vtables of VertibirdMenu and of its BSInputEventUser subobject (src: RTTI)
extern const void* const VertibirdMenu_vftable_SWFToCodeFunctionHandler[];
extern const void* const VertibirdMenu_vftable_BSInputEventUser[];
// GameMenuBase destructor
void GameMenuBase_dtor(VertibirdMenu* menu);

// src: RTTI: scalar deleting destructor of VertibirdMenu (vtable slot 0)
VertibirdMenu* VertibirdMenu_ScalarDeletingDestructor(VertibirdMenu* menu, uint32_t flags)
{
    menu->vtable = VertibirdMenu_vftable_SWFToCodeFunctionHandler;
    menu->inputEventUserVtable = VertibirdMenu_vftable_BSInputEventUser;
    GameMenuBase_dtor(menu);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->vtbl->Free(Scaleform_Memory_pGlobalHeap, menu);
    }
    return menu;
}
