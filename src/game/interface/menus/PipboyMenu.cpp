// Functions of game/interface/menus/PipboyMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <utility>
#include <string.h>
#include "Setting.h"
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include "shared/ManagedObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "types/UI.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "types/BSInputDeviceManager.h"
#include "types/MenuOpenCloseEvent.h"
#include "types/ControlMap.h"
#include "types/MenuCursor.h"
#include "types/PipboyDataManager.h"
#include "types/PipboyMenu.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/DEFAULT_OBJECT.h"
#include "enums/JobListManager.h"
#include "enums/UI_MESSAGE_TYPE.h"
#include "enums/UserEvents.h"
#include "types/ActionInput.h"

// @f4 0x140b92f20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyMenu_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PipboyMenu_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyMenu_lambda_3917b636_operator_call

// @f4 0x140b92f70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyMenu_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyMenu_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyMenu_lambda_4b841932_operator_call

// @f4 0x140b92fc0  shared/tesforms/character/BGSBaseAlias.h:166
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// PipboyMenu_lambda_2c66d7b2_operator_call: notify the optional object, then report success.
int PipboyMenu_lambda_2c66d7b2_operator_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}

// @f4 0x140b92ff0  shared/tesforms/character/BGSBaseAlias.h:166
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
int PipboyMenu_lambda_2c66d7b2_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x140b93020  game/interface/menus/PipboyMenu.cpp:254
namespace ns_PipboyMenu_ctor {
struct PipboyMenu;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object2
{
    void* m0;
    unsigned int m8;
};

class BSGFxShaderFXTarget;
struct PipboyMenu
{
    void* __restrict m0;
    uint8_t pad8[0x8];
    void* m10;
    uint8_t pad18[0x8];
    unsigned char m20;
    uint8_t pad21[0x1f];
    unsigned char m40;
    uint8_t pad41[0x17];
    unsigned int uiMenuFlags;
    uint8_t pad5c[0x8];
    unsigned char ucDepthPriority;
    uint8_t pad65[0xb];
    unsigned char m70;
    char pad71[0x7];
    unsigned int ShaderFXObjectsA_iAllocSize;
    uint8_t pad7c[0xc];
    BSGFxShaderFXTarget* pFilterHolder__Myptr;
    uint8_t pad90[0x50];
    void* me0;
    void* me8;
    unsigned char mf0;
    uint8_t padf1[0x1f];
    unsigned char m110;
    uint8_t pad111[0x1f];
    unsigned char m130;
    bool pad131[0x17];
    unsigned char m148;
    uint8_t pad149[0x17];
    unsigned char m160;
    uint8_t pad161[0x17];
    unsigned char m178;
    uint8_t pad179[0x17];
    unsigned char m190;
    uint8_t pad191[0x17];
    unsigned char m1a8;
    uint8_t pad1a9[0x17];
    unsigned char m1c0;
    uint8_t pad1c1[0x5f];
    unsigned char m220;
    uint8_t pad221[0x1f];
    uint8_t m240;
    uint8_t pad241[0x17];
    unsigned int m258;
    bool PerformFastTravelCheck;
};

struct Object3
{
    void* m0;
    uint8_t pad8[0x8];
    unsigned char m10;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    uint8_t pad0[0x18];
    unsigned char m18;
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object7
{
    uint8_t pad0[76];
    float m4c;
};

struct Object8
{
    uint8_t pad0[0x738];
    unsigned char m738;
};

struct StackObj50
{
    float m0;
    float m4;
    float m8;
    float mc;
};

struct StackObj60
{
    void* m0;
    void* m8;
};

extern Object5* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern Object6* BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher;
extern Object7* BSTSingletonSDMBase_pinstanceS_MenuCursor;
extern Object8* pPlayer_2;
extern float fGamepadCursorSpeedPipboy_G_uValue_str;
extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char PipboyMenu_vftable_SWFToCodeFunctionHandler[];
extern unsigned char PipboyMenu_vftable_BSInputEventUser[];
extern unsigned char PipboyMenu_vftable_MenuOpenCloseEvent[];
extern unsigned char PipboyMenu_vftable_IdleInputEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern void* volatile BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
extern void* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;
extern void* BSTSingletonSDMBase_pinstanceS_PipboyManager;
extern void* BSTSingletonSDMBase_pinstanceS_ControlMap;
extern void* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern "C" bool TESObjectREFR_GetInterior(void*);
void* BSTEventSource_MenuOpenCloseEvent_RegisterSink(void*, void*);
void* HUDMode_QPipboy();
void* SendHUDMessage_PushHudMode(void*);
void* BSGFxObject_make_unique_ptr_BSGFxShaderFXTarget_Scaleform_GFx_Value(void*, void*);
void GameMenuBase_ctor(void*);
void* GameMenuBase_SetUpButtonBar(void*, void*, const char*, int);
void* PipboyLogMenu_ctor(void*, Object2*, void*);
void* PipboyMapMenu_ctor(void*, Object2*, void*);
void* PipboyInventoryMenu_ctor(void*, Object2*, void*);
void* BSTArray_ForEach_lambda_08aa2a5f(void*, void*);
void* BSTEventSource_IdleInputEvent_RegisterSink(void*, void*);
void* PipboyPerksMenu_ctor(void*, Object2*, void*);
void* PipboyQuestMenu_ctor(void*, Object2*, void*);
void* PipboyRadioMenu_ctor(void*, Object2*, void*);
void* PipboyPlayerInfoMenu_ctor(void*, Object2*, void*);
void* PipboySpecialMenu_ctor(void*, Object2*, void*);
void* PipboyStatsMenu_ctor(void*, Object2*, void*);
void* PipboyWorkshopMenu_ctor(void*, Object2*, void*);
void* PipboyDataManager_RegisterSink(void*, void*, int);
void* PipboyManager_AddMenuToPipboy(void*, void*, void*, void*);
int PlayerCharacter_GetDifficultyLevel(void*) throw();
void* PlayerCamera_SetAllowAutoVanityMode(void*, unsigned char);
int BSTArrayBase_AddUninitialized(void*, void*, int, int);
void* ControlMap_PushInputContext(void*, int);
unsigned char BSInputDeviceManager_QUsingGamepad(void*);
void* BSScaleformManager_LoadMovie(void*, void*, void*, const char*, const char*, int, float);

void* PipboyMenu_ctor(PipboyMenu* apThis, void* unusedArg2)
{
    StackObj50 PipboyRenderArea;
    StackObj50 PipboyRenderAreaPowerArmor;
    void* tmp5;
    GameMenuBase_ctor(apThis);
    apThis->m0 = PipboyMenu_vftable_SWFToCodeFunctionHandler;
    apThis->m10 = PipboyMenu_vftable_BSInputEventUser;
    apThis->me0 = PipboyMenu_vftable_MenuOpenCloseEvent;
    apThis->me8 = PipboyMenu_vftable_IdleInputEvent;
    Object2* sub = (Object2*)&apThis->mf0;
    memset(sub, 0, 12);
    PipboyStatsMenu_ctor(&apThis->m110, sub, &apThis->m20);
    PipboySpecialMenu_ctor(&apThis->m130, sub, &apThis->m20);
    PipboyPerksMenu_ctor(&apThis->m148, sub, &apThis->m20);
    PipboyInventoryMenu_ctor(&apThis->m160, sub, &apThis->m20);
    PipboyQuestMenu_ctor(&apThis->m178, sub, &apThis->m20);
    PipboyWorkshopMenu_ctor(&apThis->m190, sub, &apThis->m20);
    PipboyLogMenu_ctor(&apThis->m1a8, sub, &apThis->m20);
    PipboyMapMenu_ctor(&apThis->m1c0, sub, &apThis->m20);
    PipboyRadioMenu_ctor(&apThis->m220, sub, &apThis->m20);
    PipboyPlayerInfoMenu_ctor(&apThis->m240, sub, &apThis->m20);
    apThis->uiMenuFlags |= 0xa0a101;
    apThis->m258 = 0;
    apThis->PerformFastTravelCheck = 0;
    if (BSInputDeviceManager_QUsingGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager) != 0)
    {
        apThis->uiMenuFlags |= 0x10000;
    }
    ControlMap_PushInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, UserEvents::ICI_BASIC_MENU_NAV);
    ControlMap_PushInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, UserEvents::ICI_THUMB_NAV);
    ControlMap_PushInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, UserEvents::ICI_VIRT_CONTROLLER);
    BSScaleformManager_LoadMovie(BSTSingletonSDMBase_pinstanceS_BSScaleformManager, apThis, &apThis->m40, "PipboyMenu", "root1.Menu_mc", 1, 0.0f);
    BSGFxObject_make_unique_ptr_BSGFxShaderFXTarget_Scaleform_GFx_Value(&apThis->pFilterHolder__Myptr, &apThis->m20);
    {
      __declspec(align(8)) Object3* sub2 = (Object3*)&apThis->m70;
      unsigned int value20 = apThis->ShaderFXObjectsA_iAllocSize;
      StackObj60 tmp;
      void* value21;
      value21 = apThis->pFilterHolder__Myptr;
      (&tmp.m0)[0] = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
      tmp.m8 = sub2;
      uint32_t result18 = BSTArrayBase_AddUninitialized(&sub2->m10, &tmp, value20, 8);
      void** p = (void**)sub2->m0 + result18;
      if (p != 0)
      {
          *p = value21;
      }
    }
    GameMenuBase_SetUpButtonBar(apThis, apThis->pFilterHolder__Myptr, "ButtonHintBar_mc", 2);
    apThis->ucDepthPriority = 8;
    SendHUDMessage_PushHudMode((HUDMode_QPipboy()));
    PlayerCamera_SetAllowAutoVanityMode(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 0);
    BSTEventSource_MenuOpenCloseEvent_RegisterSink(&BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->m18, &apThis->me0);
    BSTEventSource_IdleInputEvent_RegisterSink(&BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher->m20, &apThis->me8);
    BSTSingletonSDMBase_pinstanceS_MenuCursor->m4c = fGamepadCursorSpeedPipboy_G_uValue_str;
    PipboyRenderArea.m0 = 0.0375f;
    PipboyRenderArea.m4 = 0.9625f;
    PipboyRenderArea.m8 = 0.0f;
    PipboyRenderArea.mc = 1.0f;
    PipboyRenderAreaPowerArmor.m0 = 0.0f;
    PipboyRenderAreaPowerArmor.m4 = 1.0f;
    PipboyRenderAreaPowerArmor.m8 = 0.15f;
    PipboyRenderAreaPowerArmor.mc = 0.85f;
    PipboyManager_AddMenuToPipboy(BSTSingletonSDMBase_pinstanceS_PipboyManager, apThis, &PipboyRenderArea, &PipboyRenderAreaPowerArmor);
    PipboyDataManager_RegisterSink(BSTSingletonSDMBase_pinstanceS_PipboyDataManager, &apThis->m240, 9);
    apThis->PerformFastTravelCheck = !TESObjectREFR_GetInterior(pPlayer_2) && PlayerCharacter_GetDifficultyLevel(pPlayer_2) != 6;
    uint32_t tmp4;
    tmp4 = 0;
    tmp5 = &tmp4;
    BSTArray_ForEach_lambda_08aa2a5f(&pPlayer_2->m738, &tmp5);
    return apThis;
}
}   // namespace ns_PipboyMenu_ctor

// @f4 0x140b933b0  game/interface/menus/PipboyMenu.cpp:299
namespace ns_PipboyMenu_dtor {
struct PipboyMenu;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct PipboyMenu
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0xc8];
    void* me0; // +0xe0
    void* me8; // +0xe8
    unsigned char mf0; // +0xf0
    uint8_t padf1[0x1f];
    void* m110; // +0x110
    uint8_t pad118[0x18];
    void* m130; // +0x130
    uint8_t pad138[0x10];
    void* m148; // +0x148
    uint8_t pad150[0x10];
    void* m160; // +0x160
    uint8_t pad168[0x10];
    void* m178; // +0x178
    uint8_t pad180[0x10];
    void* m190; // +0x190
    uint8_t pad198[0x10];
    void* m1a8; // +0x1a8
    uint8_t pad1b0[0x10];
    unsigned char m1c0; // +0x1c0
    uint8_t pad1c1[0x5f];
    void* m220; // +0x220
    uint8_t pad228[0x18];
    void* m240; // +0x240
    uint8_t pad248[0x11];
    unsigned char PipboyCursorEnabled; // +0x259
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

struct Object4
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object5
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

extern Object2* BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher;
extern Object3* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern Object4* BSTSingletonSDMBase_pinstanceS_PipboyManager;
extern unsigned char BSTEventSink_MenuOpenCloseEvent_vftable[];
extern unsigned char BSTEventSink_PipboyValueChangedEvent_vftable[];
extern unsigned char BSTEventSink_IdleInputEvent_vftable[];
extern unsigned char PipboyMenu_vftable_SWFToCodeFunctionHandler[];
extern unsigned char PipboyMenu_vftable_BSInputEventUser[];
extern unsigned char PipboyMenu_vftable_MenuOpenCloseEvent[];
extern unsigned char PipboyMenu_vftable_IdleInputEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern void* BSTSingletonSDMBase_pinstanceS_ControlMap;
extern void* BSTSingletonSDMBase_pinstanceS_MenuCursor;
void* BSTEventSource_MenuOpenCloseEvent_UnregisterSink(void*, void*);
void* HUDMode_QPipboy();
void* SendHUDMessage_PopHudMode(void*);
void GameMenuBase_dtor(void*);
void* PipboyMapMenu_dtor(void*);
void* PipboyMenu_RemoveAllDataListeners(void*);
void* BSTEventSource_IdleInputEvent_UnregisterSink(void*, void*);
void* PipboyStatsMenu_StopPerkSound(void*);
void* PlayerCamera_SetAllowAutoVanityMode(void*, unsigned char);
void* Inventory3DManager_ClearModel(void*);
void* ControlMap_PopInputContext(void*, int);
void* Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, Object5*, void*);
void* MenuCursor_UnregisterCursor(void*);
void* MenuCursor_RestoreDefaultGamepadCursorSpeed(void*);

void PipboyMenu_dtor(PipboyMenu* apThis)
{
    apThis->m0 = PipboyMenu_vftable_SWFToCodeFunctionHandler;
    apThis->m10 = PipboyMenu_vftable_BSInputEventUser;
    apThis->me0 = PipboyMenu_vftable_MenuOpenCloseEvent;
    apThis->me8 = PipboyMenu_vftable_IdleInputEvent;
    PipboyMenu_RemoveAllDataListeners(apThis);
    PipboyStatsMenu_StopPerkSound(&apThis->m110);
    if (BSTSingletonSDMBase_pinstanceS_MenuCursor != 0)
    {
        MenuCursor_RestoreDefaultGamepadCursorSpeed(BSTSingletonSDMBase_pinstanceS_MenuCursor);
        if (apThis->PipboyCursorEnabled != 0)
        {
            ControlMap_PopInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, UserEvents::ICI_LTHUMB_CURSOR);
            MenuCursor_UnregisterCursor(BSTSingletonSDMBase_pinstanceS_MenuCursor);
        }
    }
    if (BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher != 0)
    {
        BSTEventSource_IdleInputEvent_UnregisterSink(&BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher->m20, &apThis->me8);
    }
    BSTEventSource_MenuOpenCloseEvent_UnregisterSink(&BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->m18, &apThis->me0);
    PlayerCamera_SetAllowAutoVanityMode(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 1);
    ControlMap_PopInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, UserEvents::ICI_LEVELUPMENU_PREVNEXT);
    ControlMap_PopInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, UserEvents::ICI_BASIC_MENU_NAV);
    ControlMap_PopInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, UserEvents::ICI_THUMB_NAV);
    ControlMap_PopInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, UserEvents::ICI_VIRT_CONTROLLER);
    void* result13 = HUDMode_QPipboy();
    SendHUDMessage_PopHudMode(result13);
    PipboyMenu_RemoveAllDataListeners(apThis);
    if (BSTSingletonSDMBase_pinstanceS_PipboyManager != 0)
    {
        Inventory3DManager_ClearModel(&BSTSingletonSDMBase_pinstanceS_PipboyManager->m40);
    }
    apThis->m240 = BSTEventSink_PipboyValueChangedEvent_vftable;
    apThis->m220 = BSTEventSink_PipboyValueChangedEvent_vftable;
    PipboyMapMenu_dtor(&apThis->m1c0);
    apThis->m1a8 = BSTEventSink_PipboyValueChangedEvent_vftable;
    apThis->m190 = BSTEventSink_PipboyValueChangedEvent_vftable;
    apThis->m178 = BSTEventSink_PipboyValueChangedEvent_vftable;
    apThis->m160 = BSTEventSink_PipboyValueChangedEvent_vftable;
    apThis->m148 = BSTEventSink_PipboyValueChangedEvent_vftable;
    apThis->m130 = BSTEventSink_PipboyValueChangedEvent_vftable;
    apThis->m110 = BSTEventSink_PipboyValueChangedEvent_vftable;
    Object5* sub = (Object5*)&apThis->mf0;
    if ((((uint8_t)(sub->m8 >> 6) & 1)) != 0)
    {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(sub->m0, sub, sub->m10);
        sub->m0 = 0;
    }
    sub->m8 = 0;
    apThis->me8 = BSTEventSink_IdleInputEvent_vftable;
    apThis->me0 = BSTEventSink_MenuOpenCloseEvent_vftable;
    GameMenuBase_dtor(apThis);
}
}   // namespace ns_PipboyMenu_dtor

// @f4 0x140b93c10  game/interface/menus/PipboyMenu.cpp:1331
namespace ns_PipboyMenu_PreDisplay {


extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;  // the UI singleton (modding community: UI::GetSingleton)

// src: reasoned layout from this function: the Pipboy manager (flags at +0x1C6, +0x1C7, a count at +0x1A8)
struct PipboyStateView {
    uint8_t unk000[0x40];
    uint8_t unk040[0x168];   // 40
    uint32_t unk1A8;         // 1A8
    uint8_t unk1AC[0x1a];
    bool unk1C6;             // 1C6
    bool unk1C7;             // 1C7
};

// src: RTTI (.?AVPipboyMenu@@); fields from this function
struct PipboyMenu {
    uint8_t unk000[0x1c0];
    uint8_t unk1C0[8];       // 1C0
};

extern PipboyStateView* BSTSingletonSDMBase_pinstanceS_PipboyManager;    // the Pipboy manager
const BSFixedString& InterfaceStrings_QExamineMenu();     // the Pipboy menu's name
void Inventory3DManager_Display(void* value);          // a Pipboy manager update
void PipboyMapMenu_InitMapTextures(void* value);          // the menu's update

// src: RTTI (slot 5 of PipboyMenu's vtable); the function's name is not known. Unless the Pipboy menu is open with
// the manager idle (both flags clear and no count), updates the manager's +0x40 member and the menu's +0x1C0 member.
void PipboyMenu_PreDisplay(PipboyMenu* menu)
{
    UI* ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    bool open = ui->GetMenuOpen(InterfaceStrings_QExamineMenu());
    PipboyStateView* state = BSTSingletonSDMBase_pinstanceS_PipboyManager;
    if (!open || state->unk1C6 || state->unk1C7 || state->unk1A8) {
        Inventory3DManager_Display(state->unk040);
        PipboyMapMenu_InitMapTextures(menu->unk1C0);
    }
}
}   // namespace ns_PipboyMenu_PreDisplay

// @f4 0x140b93c80  game/interface/menus/PipboyMenu.cpp:1348
namespace ns_PipboyMenu_AdvanceMovie {
// A 2D point.  src: PC_PDB_2019 (class name)
class NiPoint2 {
public:
    NiPoint2(float x, float y) : x(x), y(y) {}
    float x;
    float y;
};

// Shows a 3D item in a menu.  src: PC_PDB_2019 (class name)
class Inventory3DManager {
public:
    // src: PC_PDB_2019 (bound name)
    void RotateModel(const NiPoint2& rotation);
};

// The Pip-Boy's manager.  src: PC_PDB_2019 (class name); layout src: reasoned (the item viewer at +40)
class PipboyManager {
public:
    uint8_t pad00[0x40];
    Inventory3DManager inv3DModelManager;   // +40
};
// The Pip-Boy manager.  src: PC_PDB_2019 (PipboyManager* pinstanceS)
extern PipboyManager* BSTSingletonSDMBase_pinstanceS_PipboyManager;

// How fast the Pip-Boy turns an item, per second.  src: PC_PDB_2019 (setting name)
extern SettingT<INISettingCollection> fPipboyItemRotateSpeed;
// The time the last frame took, in seconds.  src: reasoned
extern float appTimer_fDelta;

// The Pip-Boy's map page.  src: PC_PDB_2019 (class name)
class PipboyMapMenu {
public:
    // src: PC_PDB_2019 (bound name)
    void CheckForMapTexturesLoaded();
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual void ProcessMessage(void* message);
    // src: PC_PDB_2019 (bound name)
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    uint8_t pad08[0x1b8];
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The Pip-Boy.  src: PC_PDB_2019 (class name and layout)
class PipboyMenu : public GameMenuBase {
public:
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);

    PipboyMapMenu MapMenuObj;     // +1C0
};

// Advances the Pip-Boy: turns the shown item by its speed for this frame, checks the map's textures, advances the
// movie.
// src: PC_PDB_2019 0x140b93c80
void PipboyMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime)
{
    NiPoint2 point(fPipboyItemRotateSpeed.uValue.f * appTimer_fDelta, 0.0f);
    BSTSingletonSDMBase_pinstanceS_PipboyManager->inv3DModelManager.RotateModel(point);
    MapMenuObj.CheckForMapTexturesLoaded();
    IMenu::AdvanceMovie(afTimeDelta, auiTime);
}
}   // namespace ns_PipboyMenu_AdvanceMovie

// @f4 0x140b93d00  game/interface/menus/PipboyMenu.cpp:1342
namespace ns_PipboyMenu_CanAdvanceMovie {
uint8_t JobListManager_CheckState(uint32_t);
uint8_t IMenu_CanAdvanceMovie();

bool PipboyMenu_CanAdvanceMovie()
{
    if (IMenu_CanAdvanceMovie() != 0) {
        if (JobListManager_CheckState(JobListManager::RS_JOBS) == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_PipboyMenu_CanAdvanceMovie

// @f4 0x140b93d30  game/interface/menus/PipboyMenu.cpp:336
namespace ns_PipboyMenu_MapCodeObjectFunctions {

class PipboyMenu : public SWFToCodeFunctionHandler {
public:
    void MapCodeObjectFunctions();
};

void PipboyMenu::MapCodeObjectFunctions()
{
    MapCodeMethodToASFunction("PlaySound", 0);
    MapCodeMethodToASFunction("PlaySmallTransition", 1);
    MapCodeMethodToASFunction("PopulatePipboyInfoObj", 2);
    MapCodeMethodToASFunction("onNewPage", 3);
    MapCodeMethodToASFunction("onNewTab", 4);
    MapCodeMethodToASFunction("toggleMovementToDirectional", 40);
    MapCodeMethodToASFunction("UseStimpak", 5);
    MapCodeMethodToASFunction("UseRadaway", 6);
    MapCodeMethodToASFunction("ShowPerksMenu", 7);
    MapCodeMethodToASFunction("PlayPerkSound", 8);
    MapCodeMethodToASFunction("StopPerkSound", 9);
    MapCodeMethodToASFunction("onPerksTabOpen", 10);
    MapCodeMethodToASFunction("onPerksTabClose", 11);
    MapCodeMethodToASFunction("SelectItem", 12);
    MapCodeMethodToASFunction("onInvItemSelection", 13);
    MapCodeMethodToASFunction("updateItem3D", 14);
    MapCodeMethodToASFunction("SetQuickkey", 15);
    MapCodeMethodToASFunction("ItemDrop", 16);
    MapCodeMethodToASFunction("SortItemList", 17);
    MapCodeMethodToASFunction("ExamineItem", 18);
    MapCodeMethodToASFunction("onComponentViewToggle", 19);
    MapCodeMethodToASFunction("ToggleComponentFavorite", 20);
    MapCodeMethodToASFunction("onShowHotKeys", 39);
    MapCodeMethodToASFunction("onQuestSelection", 22);
    MapCodeMethodToASFunction("SetQuestActive", 21);
    MapCodeMethodToASFunction("ShowQuestOnMap", 23);
    MapCodeMethodToASFunction("ShowWorkshopOnMap", 24);
    MapCodeMethodToASFunction("RegisterMap", 25);
    MapCodeMethodToASFunction("UnregisterMap", 26);
    MapCodeMethodToASFunction("FastTravel", 29);
    MapCodeMethodToASFunction("HasSetPlayerMarkerRequest", 32);
    MapCodeMethodToASFunction("SetPlayerMarker", 33);
    MapCodeMethodToASFunction("ClearPlayerMarker", 34);
    MapCodeMethodToASFunction("onSwitchBetweenWorldLocalMap", 35);
    MapCodeMethodToASFunction("CenterMarkerRequest", 36);
    MapCodeMethodToASFunction("onModalOpen", 37);
    MapCodeMethodToASFunction("CheckHardcoreModeFastTravel", 30);
    MapCodeMethodToASFunction("RefreshMapMarkers", 31);
    MapCodeMethodToASFunction("ToggleRadioStationActiveStatus", 38);
}
}   // namespace ns_PipboyMenu_MapCodeObjectFunctions

// @f4 0x140b94e10  game/interface/menus/PipboyMenu.cpp:1403

struct Local18;
struct Type;

struct Local18
{
	void* p0;
};

struct Member738_Type
{
	char data[0x8];
};

struct Type
{
	char pad00[0x738];
	Member738_Type k738;
};

extern Type* pPlayer_2;
void BSTArray_ForEach_lambda_08aa2a5f(void*, void*);

void PipboyMenu::RefreshMapMarkers(unsigned int auiArg1)
{
	Local18 kLocal18;
	kLocal18.p0 = &auiArg1;
	BSTArray_ForEach_lambda_08aa2a5f(&pPlayer_2->k738, &kLocal18);
}


// @f4 0x140b94e50  game/interface/menus/PipboyMenu.cpp:1191
namespace ns_PipboyMenu_ShouldHandleEvent {
bool JobListManager_CheckState(uint32_t mode);

struct MenuState {
    uint8_t unk00[0x1a8];
    uint32_t pendingCount;
    uint8_t unk1ac[0x1a];
    bool busy;
    bool locked;
};

extern MenuState* BSTSingletonSDMBase_pinstanceS_PipboyManager;

struct PipboyMenu {
    bool PipboyMenu_ShouldHandleEvent();

    uint8_t unk00[0x248];
    uint8_t openCount;
};

// True when no menu blocks the action.
bool PipboyMenu::PipboyMenu_ShouldHandleEvent() {
    return !JobListManager_CheckState(JobListManager::RS_JOBS) && !(openCount > 0) && !BSTSingletonSDMBase_pinstanceS_PipboyManager->busy && !BSTSingletonSDMBase_pinstanceS_PipboyManager->locked && !BSTSingletonSDMBase_pinstanceS_PipboyManager->pendingCount;
}
}   // namespace ns_PipboyMenu_ShouldHandleEvent

// @f4 0x140b95210  game/interface/menus/PipboyMenu.cpp:1198
namespace ns_PipboyMenu_HandleEvent_ThumbstickEvent {
// src: PC_PDB_2019 (event hierarchy and thumbstick fields)
enum DIRECTION_VAL
{
    DIRECTION_NONE = 0
};

class InputEvent
{
public:
    virtual ~InputEvent();

    void* inputDevice;
    InputEvent* next;
    uint64_t eventData18;
    uint32_t eventData20;
    mutable uint32_t handled;
};

class IDEvent : public InputEvent
{
public:
    const char* userEvent;
    uint32_t idCode;
    uint32_t eventData34;
};

class ThumbstickEvent : public IDEvent
{
public:
    enum THUMBSTICK_ID
    {
        kLeftStick = 11,
        kRightStick = 12
    };

    float fXValue;
    float fYValue;
    DIRECTION_VAL ePrevDir;
    DIRECTION_VAL eCurrDir;

    DIRECTION_VAL GetDirection() const throw()
    {
        return ePrevDir == DIRECTION_NONE && eCurrDir != DIRECTION_NONE
                   ? eCurrDir
                   : DIRECTION_NONE;
    }
};

// src: PC_PDB_2019 (input callback names)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent* event);
    virtual void OnKinectEvent(const class KinectEvent* event);
    virtual void OnDeviceConnectEvent(const class DeviceConnectEvent* event);
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);
};


// src: reasoned name (gamepad availability is queried before examining an item)
class BSGamepadDevice
{
public:
    virtual ~BSGamepadDevice();
    virtual void Initialize();
    virtual void Poll(float timeDelta);
    virtual void Release();
    virtual void GetButtonNameFromID();
    virtual void GetButtonIDFromName();
    virtual void GetKeyCodeFromID();
    virtual void Reset();
    virtual void DeviceSlot08();
    virtual void DeviceSlot09();
    virtual void DeviceSlot10();
    virtual bool IsEnabled() const;
};

BSGamepadDevice* BSInputDeviceManager_QGamepad(BSInputDeviceManager* manager);

// src: RTTI (event-sink and input-user bases)
class PipboyAnimationSink
{
public:
    virtual ~PipboyAnimationSink();
};

class PipboyManager : public PipboyAnimationSink, public BSInputEventUser
{
public:
    // The intervening manager state has not been identified.
    uint64_t state010;
    uint64_t state018;
    uint64_t state020;
    uint64_t state028;
    uint64_t state030;
    uint64_t state038;
    uint64_t state040;
    uint64_t state048;
    uint64_t state050;
    uint64_t state058;
    uint64_t state060;
    uint64_t state068;
    uint64_t state070;
    uint64_t state078;
    uint64_t state080;
    uint64_t state088;
    uint64_t state090;
    uint64_t state098;
    uint64_t state0A0;
    uint64_t state0A8;
    uint64_t state0B0;
    uint64_t state0B8;
    uint64_t state0C0;
    uint64_t state0C8;
    uint64_t state0D0;
    uint64_t state0D8;
    uint64_t state0E0;
    uint64_t state0E8;
    uint64_t state0F0;
    uint64_t state0F8;
    uint64_t state100;
    uint64_t state108;
    uint64_t state110;
    uint64_t state118;
    uint64_t state120;
    uint64_t state128;
    uint64_t state130;
    uint64_t state138;
    uint64_t state140;
    uint64_t state148;
    uint64_t state150;
    uint64_t state158;
    uint64_t state160;
    uint64_t state168;
    uint64_t state170;
    uint64_t state178;
    uint64_t state180;
    uint64_t state188;
    uint64_t state190;
    uint64_t state198;
    uint64_t state1A0;
    uint32_t examineMode;
};

namespace Scaleform
{
namespace GFx
{
// src: PC_PDB_2019 (class and called members)
class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0,
        VT_Int = 4,
        VT_DisplayObject = 10,
        VTF_Managed = 0x40,
        VTF_TypeMask = 0x8F
    };

    class ObjectInterface
    {
    public:
        bool Invoke(void* object, Value* result, const char* name, const Value* args,
                    uint64_t argCount, bool isDisplayObject) throw(); // Q14: The call needs no cleanup frame.
        void ObjectRelease(Value* value, void* object) throw(); // Q14: The call needs no cleanup frame.
    };

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union
    {
        void* pObject;
        int IValue;
    } Data;
    uintptr_t DataAux;

    Value() throw() : pObjectInterface(0), Type(VT_Undefined) {}

    void SetInt(int value) throw()
    {
        if (IsManagedValue())
            pObjectInterface->ObjectRelease(this, Data.pObject);
        Type = VT_Int;
        Data.IValue = value;
    }

    ~Value() throw()
    {
        if (IsManagedValue())
            pObjectInterface->ObjectRelease(this, Data.pObject);
    }

    bool IsManagedValue() const throw()
    {
        return (Type & VTF_Managed) != 0;
    }

    bool IsDisplayObject() const
    {
        return (Type & VTF_TypeMask) == VT_DisplayObject;
    }

    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount) const throw()
    {
        return pObjectInterface->Invoke(Data.pObject, result, name, args, argCount,
                                        IsDisplayObject());
    }
};
}
}

// src: RTTI (submenu classes) and PC_PDB_2019 (member names and layout)
class PipboySubMenu
{
public:
    virtual ~PipboySubMenu();
    Scaleform::GFx::Value* menuObj;
    Scaleform::GFx::Value* dataObj;
};

class PipboyStatsMenu : public PipboySubMenu
{
    void* statsState;
};

class PipboySpecialMenu : public PipboySubMenu {};
class PipboyPerksMenu : public PipboySubMenu {};

class PipboyInventoryMenu : public PipboySubMenu
{
public:
    bool ExamineCurrentItem(int itemIndex);
};

class PipboyQuestMenu : public PipboySubMenu {};
class PipboyWorkshopMenu : public PipboySubMenu {};
class PipboyLogMenu : public PipboySubMenu {};

class PipboyMapMenu : public PipboySubMenu
{
public:
    void OnLeftStickInput(float x, float y);
    void OnRightStickInput(float x, float y);
};

// src: RTTI (menu function handler)
class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();
    uint32_t refCount;
    Scaleform::GFx::Value menuObj;
};

// src: PC_PDB_2019 (size of the menu base)
class GameMenuBase : public SWFToCodeFunctionHandler
{
    // The intervening menu state has not been identified.
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint64_t state60;
    uint64_t state68;
    uint64_t state70;
    uint64_t state78;
    uint64_t state80;
    uint64_t state88;
    uint64_t state90;
    uint64_t state98;
    uint64_t stateA0;
    uint64_t stateA8;
    uint64_t stateB0;
    uint64_t stateB8;
    uint64_t stateC0;
    uint64_t stateC8;
    };

struct MenuOpenCloseEvent;
struct IdleInputEvent;


class PipboyMenu : public GameMenuBase,
                   public BSTEventSink<MenuOpenCloseEvent>,
                   public BSTEventSink<IdleInputEvent>
{
public:
    virtual void HandleEvent(const ThumbstickEvent* apEvent);

    Scaleform::GFx::Value DataObj;
    PipboyStatsMenu StatsMenuObj;
    PipboySpecialMenu SpecialMenuObj;
    PipboyPerksMenu PerksMenuObj;
    PipboyInventoryMenu InventoryMenuObj;
    PipboyQuestMenu QuestMenuObj;
    PipboyWorkshopMenu WorkshopMenuObj;
    PipboyLogMenu LogMenuObj;
    PipboyMapMenu MapMenuObj;
};

enum MEM_CONTEXT
{
    kPipboyMenuMemContext = 0x44
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PC_PDB_2019 (memory-context scope)
class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) throw() : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext() throw()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

extern PipboyManager* BSTSingletonSDMBase_pinstanceS_PipboyManager;
extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern unsigned CurrPage;
extern bool bleftDebounce;
extern const float fPipboyDeadZone_uValue_str;
extern const __m128 xmm_7fffffff7fffffff7fffffff7fffffff;

// src: reasoned name (clear the sign bit of the thumbstick axis)
static inline float StickMagnitude(float position)
{
    return _mm_cvtss_f32(_mm_and_ps(_mm_set_ss(position), xmm_7fffffff7fffffff7fffffff7fffffff));
}

enum
{
    kInventoryPage = 1,
    kMapPage = 3,
    kEventHandled = 2
};

// src: PC_PDB_2019 0x140b95210
void PipboyMenu::HandleEvent(const ThumbstickEvent* apEvent)
{
    if (apEvent->idCode == ThumbstickEvent::kRightStick &&
        CurrPage == kInventoryPage && BSTSingletonSDMBase_pinstanceS_PipboyManager->examineMode == 0 &&
        BSInputDeviceManager_QGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager) && BSInputDeviceManager_QGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager)->IsEnabled())
    {
        InventoryMenuObj.ExamineCurrentItem(-1);
    }

    if (BSTSingletonSDMBase_pinstanceS_PipboyManager->ShouldHandleEvent(apEvent))
    {
        BSTSingletonSDMBase_pinstanceS_PipboyManager->OnThumbstickEvent(apEvent);
        apEvent->handled = kEventHandled;
        return;
    }

    if (apEvent->idCode == ThumbstickEvent::kLeftStick)
    {
        if (CurrPage == kMapPage)
        {
            MapMenuObj.OnLeftStickInput(apEvent->fXValue, apEvent->fYValue);
        }
        else if (!bleftDebounce && StickMagnitude(apEvent->fXValue) > fPipboyDeadZone_uValue_str)
        {
            AutoMemContext context(kPipboyMenuMemContext);
            menuObj.Invoke(!(apEvent->fXValue >= 0.0f) ? "gotoPrevTab" : "gotoNextTab", 0, 0, 0);
            bleftDebounce = true;
        }

        if (StickMagnitude(apEvent->fXValue) >= fPipboyDeadZone_uValue_str)
        {
            apEvent->handled = kEventHandled;
            return;
        }

        apEvent->handled = kEventHandled;
        bleftDebounce = false;
        return;
    }
    else
    {
        if (CurrPage == kMapPage)
            MapMenuObj.OnRightStickInput(apEvent->fXValue, apEvent->fYValue);

        if (apEvent->ePrevDir == DIRECTION_NONE && apEvent->eCurrDir != DIRECTION_NONE &&
            menuObj.IsDisplayObject())
        {
            AutoMemContext context(kPipboyMenuMemContext);
            Scaleform::GFx::Value directionVal;
            directionVal.SetInt(apEvent->GetDirection());
            menuObj.Invoke("onRightThumbstickInput", 0, &directionVal, 1);
        }
    }

    apEvent->handled = kEventHandled;
}
}   // namespace ns_PipboyMenu_HandleEvent_ThumbstickEvent

// @f4 0x140b954e0  game/interface/menus/PipboyMenu.cpp:1251
namespace ns_PipboyMenu_HandleEvent_MouseMoveEvent {
class MouseMoveEvent;
class PipboyMenu;
extern "C" void* BSTSingletonSDMBase_pinstanceS_PipboyManager;

struct Vtbl {
    void* unk00;
    bool (*fn08)(void*);
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void (*fn30)(void*, void*);
};

extern "C" void PipboyMenu_HandleEvent(PipboyMenu* self, void* apEvent)
{
    uint8_t* obj = reinterpret_cast<uint8_t*>(BSTSingletonSDMBase_pinstanceS_PipboyManager);
    Vtbl* vtbl = *reinterpret_cast<Vtbl**>(obj + 8);
    if (!vtbl->fn08(obj + 8)) {
        return;
    }
    uint8_t* obj2 = reinterpret_cast<uint8_t*>(BSTSingletonSDMBase_pinstanceS_PipboyManager);
    Vtbl* vtbl2 = *reinterpret_cast<Vtbl**>(obj2 + 8);
    vtbl2->fn30(obj2 + 8, apEvent);
}
}   // namespace ns_PipboyMenu_HandleEvent_MouseMoveEvent

// @f4 0x140b95530  game/interface/menus/PipboyMenu.cpp:1315
void BSFixedString_ctor_char(char**, const char*);
void atexit_atonexit(char*);
char* InterfaceStrings_QPipboyMenu();
void UIMessageQueue_AddMessage(char*, char*, uint32_t);
extern char atexit_UserEvents_QCancel_CancelStr[];
extern char atexit_UserEvents_QPipboy_PipboyStr[];
extern char* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern char* UserEvents_QCancel_CancelStr;
extern char* UserEvents_QPipboy_PipboyStr;
extern uint32_t UserEvents_QCancel_local_static_guard;
extern uint32_t UserEvents_QPipboy_local_static_guard;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool PipboyMenu_OnButtonEventRelease(char* self, char* arEventName)
{
    uint32_t value1 = UserEvents_QCancel_local_static_guard;
    if ((value1 & 1) == 0) {
        uint32_t value2 = value1 | 1;
        UserEvents_QCancel_local_static_guard = value2;
        BSFixedString_ctor_char(&UserEvents_QCancel_CancelStr, "Cancel");
        atexit_atonexit(atexit_UserEvents_QCancel_CancelStr);
    }
    char* value6 = UserEvents_QCancel_CancelStr;
    char* value7 = *reinterpret_cast<char**>(arEventName);
    if (value7 != value6) {
        uint32_t value8 = UserEvents_QPipboy_local_static_guard;
        if ((value8 & 1) == 0) {
            uint32_t value9 = value8 | 1;
            UserEvents_QPipboy_local_static_guard = value9;
            BSFixedString_ctor_char(&UserEvents_QPipboy_PipboyStr, "Pipboy");
            atexit_atonexit(atexit_UserEvents_QPipboy_PipboyStr);
        }
        char* value13 = UserEvents_QPipboy_PipboyStr;
        char* value14 = *reinterpret_cast<char**>(arEventName);
        if (value14 != value13) {
            return false;
        }
        char* value15 = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        char* result16 = InterfaceStrings_QPipboyMenu();
        UIMessageQueue_AddMessage(value15, result16, UIMT_HIDE);
        return true;
    }
    char* value18 = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    char* result19 = InterfaceStrings_QPipboyMenu();
    UIMessageQueue_AddMessage(value18, result19, UIMT_HIDE);
    return true;
}

// @f4 0x140b955f0  game/interface/menus/PipboyMenu.cpp:852
namespace ns_PipboyMenu_ProcessEvent_IdleInputEvent {
extern void* BSTSingletonSDMBase_pinstanceS_PlayerControls;
void PlayerControls_DoAction(void* dispatcher, int command, int argument);

class PipboyMenu  // src: RTTI
{
public:
    int ProcessEvent(const bool& state);
};

int PipboyMenu::ProcessEvent(const bool& arEvent)
{
    if (arEvent) {
        PlayerControls_DoAction(BSTSingletonSDMBase_pinstanceS_PlayerControls, DO_ACTION_IDLE, ActionInput::AP_TRY);
    } else {
        PlayerControls_DoAction(BSTSingletonSDMBase_pinstanceS_PlayerControls, DO_ACTION_IDLE_STOP, ActionInput::AP_TRY);
    }
    return Continue;
}
}   // namespace ns_PipboyMenu_ProcessEvent_IdleInputEvent

// @f4 0x140b95620  game/interface/menus/PipboyMenu.cpp:872
namespace ns_PipboyMenu_ProcessEvent_MenuOpenCloseEvent {
// src: PC_PDB_2019 0x140b95620
// Real name: PipboyMenu::ProcessEvent

extern "C" void PipboyInventoryMenu_DisableItem3D(void*);
extern "C" bool PipboyManager_QPipboyActive(void*);
extern "C" void Inventory3DManager_EnableRendering(void*, void*);
extern "C" void Inventory3DManager_DisableRendering(void*, void*);
extern "C" void* BSFixedString_ctor_char(void*, const char*);
extern "C" void* InterfaceStrings_QBookMenu();
extern "C" void* InterfaceStrings_QConsole();
extern "C" void* InterfaceStrings_QExamineMenu();
extern "C" void* InterfaceStrings_QLevelUpMenu();
extern "C" void* InterfaceStrings_QPipboyHolotapeMenu();
extern "C" void* InterfaceStrings_QTerminalMenu();
extern "C" void IMenu_SetMenuCanBeVisible(void*, bool);
extern "C" int atexit(void (*)());

enum BSEventNotifyControl { kContinue = 0 };
class PipboyMenu {
public:
    virtual BSEventNotifyControl ProcessEvent(MenuOpenCloseEvent const& arEvent, BSTEventSource<MenuOpenCloseEvent>*);
    unsigned char pad[608];
};

// The menu base this event sink is embedded in, seen from PipboyMenu::this - 0xe0.
struct MenuBaseView {
    unsigned char pad0[0x258];
    unsigned char DisableInputCounter;        // +0x258
    unsigned char pad1[2];
    bool bPipboyHiddenByAnotherMenu;          // +0x25b
};

// The player-facing part of the menu object, from the PipboyMenu pointer.
struct PipboyMenuView {
    unsigned char pad0[0x17b];
    bool bPipboyHidden;                       // +0x17b
};

extern "C" void* BSTSingletonSDMBase_pinstanceS_PipboyManager;               // PipboyManager* pinstanceS
extern "C" BSFixedString strExamineMenuDisable;       // BSFixedString strExamineMenuDisable
extern "C" unsigned int S20_PipboyMenu;        // init guard
extern "C" char str_ExamineMenuDisable[];              // "ExamineMenuDisable"
extern "C" void atexit_PipboyMenu_ProcessEvent_strExamineMenuDisable();              // exit-time destructor

BSEventNotifyControl PipboyMenu::ProcessEvent(MenuOpenCloseEvent const& arEvent, BSTEventSource<MenuOpenCloseEvent>* /*formal*/) {
    void* const pEvent = (void*)&arEvent;
    void* r8 = *(void**)InterfaceStrings_QBookMenu();
    if (*(void**)pEvent != r8) {
        r8 = *(void**)InterfaceStrings_QConsole();
        if (*(void**)pEvent != r8) {
            void* rcx = *(void**)InterfaceStrings_QExamineMenu();
            if (*(void**)pEvent != rcx) {
                rcx = *(void**)InterfaceStrings_QLevelUpMenu();
                if (*(void**)pEvent != rcx) {
                    rcx = *(void**)InterfaceStrings_QPipboyHolotapeMenu();
                    if (*(void**)pEvent != rcx) {
                        rcx = *(void**)InterfaceStrings_QTerminalMenu();
                        if (*(void**)pEvent != rcx) return kContinue;
                    }
                }
            }
        }
    }
    MenuBaseView* const pMenu = (MenuBaseView*)((char*)this - 0xe0);
    PipboyMenuView* const pView = (PipboyMenuView*)this;
    if (arEvent.bOpening)
        pMenu->DisableInputCounter++;
    else if (pMenu->DisableInputCounter)
        pMenu->DisableInputCounter--;

    if (*(void**)pEvent != *(void**)InterfaceStrings_QExamineMenu() &&
        *(void**)pEvent != *(void**)InterfaceStrings_QPipboyHolotapeMenu())
        return kContinue;

    if (!(S20_PipboyMenu & 1)) {
        S20_PipboyMenu |= 1;
        BSFixedString_ctor_char(&strExamineMenuDisable, str_ExamineMenuDisable);
        atexit(&atexit_PipboyMenu_ProcessEvent_strExamineMenuDisable);
    }

    if (arEvent.bOpening && *(void**)pEvent == *(void**)InterfaceStrings_QPipboyHolotapeMenu()) {
        Inventory3DManager_DisableRendering((char*)BSTSingletonSDMBase_pinstanceS_PipboyManager + 0x40, &strExamineMenuDisable);
        PipboyInventoryMenu_DisableItem3D((char*)this + 0x80);
        pView->bPipboyHidden = 1;
        IMenu_SetMenuCanBeVisible(pMenu, !pMenu->bPipboyHiddenByAnotherMenu && PipboyManager_QPipboyActive(BSTSingletonSDMBase_pinstanceS_PipboyManager));
    } else if (!arEvent.bOpening) {
        Inventory3DManager_EnableRendering((char*)BSTSingletonSDMBase_pinstanceS_PipboyManager + 0x40, &strExamineMenuDisable);
        pView->bPipboyHidden = 0;
        IMenu_SetMenuCanBeVisible(pMenu, !pMenu->bPipboyHiddenByAnotherMenu && PipboyManager_QPipboyActive(BSTSingletonSDMBase_pinstanceS_PipboyManager));
    }
    return kContinue;
}
}   // namespace ns_PipboyMenu_ProcessEvent_MenuOpenCloseEvent

// @f4 0x140b957c0  game/interface/menus/PipboyMenu.cpp:1390
namespace ns_PipboyMenu_UpdateStoredPipboyPage {
void BSFixedString_ctor_char(char**, const char*);
void atexit_atonexit(char*);
char* UserEvents_QQuickData();
char* UserEvents_QQuickMap(char*);
char* UserEvents_QQuickRadio(char*);
extern char atexit_UserEvents_QQuickInventory_QuickInventoryStr[];
extern char atexit_UserEvents_QQuickStats_QuickStatsStr[];
extern char* UserEvents_QQuickInventory_QuickInventoryStr;
extern char* UserEvents_QQuickStats_QuickStatsStr;
extern uint32_t CurrPage;
extern uint32_t UserEvents_QQuickInventory_local_static_guard;
extern uint32_t UserEvents_QQuickStats_local_static_guard;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PipboyMenu_UpdateStoredPipboyPage(char* arEventName)
{
    uint32_t value1 = UserEvents_QQuickStats_local_static_guard;
    if ((value1 & 1) == 0) {
        uint32_t value2 = value1 | 1;
        UserEvents_QQuickStats_local_static_guard = value2;
        BSFixedString_ctor_char(&UserEvents_QQuickStats_QuickStatsStr, "QuickStats");
        atexit_atonexit(atexit_UserEvents_QQuickStats_QuickStatsStr);
    }
    char* value6 = UserEvents_QQuickStats_QuickStatsStr;
    char* value7 = *reinterpret_cast<char**>(arEventName);
    if (value7 == value6) {
        CurrPage = 0;
        return;
    }
    uint32_t value8 = UserEvents_QQuickInventory_local_static_guard;
    if ((value8 & 1) == 0) {
        uint32_t value9 = value8 | 1;
        UserEvents_QQuickInventory_local_static_guard = value9;
        BSFixedString_ctor_char(&UserEvents_QQuickInventory_QuickInventoryStr, "QuickInventory");
        atexit_atonexit(atexit_UserEvents_QQuickInventory_QuickInventoryStr);
    }
    char* value13 = UserEvents_QQuickInventory_QuickInventoryStr;
    char* value14 = *reinterpret_cast<char**>(arEventName);
    if (value14 == value13) {
        CurrPage = 1;
        return;
    }
    char* result15 = UserEvents_QQuickData();
    char* value16 = *reinterpret_cast<char**>(result15);
    char* value17 = *reinterpret_cast<char**>(arEventName);
    if (value17 == value16) {
        CurrPage = 2;
        return;
    }
    char* result18 = UserEvents_QQuickMap(value16);
    char* value19 = *reinterpret_cast<char**>(result18);
    char* value20 = *reinterpret_cast<char**>(arEventName);
    if (value20 == value19) {
        CurrPage = 3;
        return;
    }
    char* result21 = UserEvents_QQuickRadio(value19);
    uint32_t value22 = CurrPage;
    char* value23 = *reinterpret_cast<char**>(result21);
    char* value24 = *reinterpret_cast<char**>(arEventName);
    uint32_t value25 = value24 == value23 ? 4 : value22;
    CurrPage = value25;
}
}   // namespace ns_PipboyMenu_UpdateStoredPipboyPage

// @f4 0x140b958d0  game/interface/menus/PipboyMenu.cpp:940
namespace ns_PipboyMenu_RefreshCursor {
namespace UserEvents
{
    enum INPUT_CONTEXT_ID { kContextPipboy = 5 };
}


bool BSInputDeviceManager_QUsingGamepad(BSInputDeviceManager* self);

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern ControlMap* BSTSingletonSDMBase_pinstanceS_ControlMap;
extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern MenuCursor* BSTSingletonSDMBase_pinstanceS_MenuCursor;
extern unsigned CurrPage;

class GameMenuBase
{
public:
    char pad00[0x58];
    unsigned int uiMenuFlags;           // 0x58
};

class PipboyMenu : public GameMenuBase
{
public:
    void RefreshCursor();

    char pad5c[0x259 - 0x5c];
    bool PipboyCursorEnabled;           // 0x259
    bool ShowingModalMessage;           // 0x25a
};

// src: PC_PDB_2019 0x140b958d0
void PipboyMenu::RefreshCursor()
{
    bool bShowCursor = false;
    if (CurrPage == 3 && !ShowingModalMessage)
        bShowCursor = true;
    if (!BSInputDeviceManager_QUsingGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager))
        bShowCursor = true;

    if (bShowCursor != PipboyCursorEnabled)
    {
        PipboyCursorEnabled = bShowCursor;
        if (bShowCursor)
        {
            if (BSInputDeviceManager_QUsingGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager))
                BSTSingletonSDMBase_pinstanceS_ControlMap->PushInputContext(UserEvents::kContextPipboy);
            uiMenuFlags |= 4;
        }
        else
        {
            uiMenuFlags &= ~4u;
            if (BSInputDeviceManager_QUsingGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager))
                BSTSingletonSDMBase_pinstanceS_ControlMap->PopInputContext(UserEvents::kContextPipboy);
        }
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->RefreshCursor();
        if (PipboyCursorEnabled && BSInputDeviceManager_QUsingGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager))
            BSTSingletonSDMBase_pinstanceS_MenuCursor->CenterCursor();
    }
}
}   // namespace ns_PipboyMenu_RefreshCursor

// @f4 0x140b959f0  game/interface/menus/PipboyMenu.cpp:984
namespace ns_PipboyMenu_ShouldProcessInput {
struct GlobalState {
    uint8_t unk000[0x1a8];
    int unk1a8;
    uint8_t unk1ac[0x1c6 - 0x1ac];
    uint8_t flag1c6;
    uint8_t flag1c7;
};

struct PipboyMenu {
    uint8_t unk000[0x258];
    uint8_t DisableInputCounter;
    bool ShouldProcessInput();
};

extern GlobalState* BSTSingletonSDMBase_pinstanceS_PipboyManager;

bool PipboyMenu::ShouldProcessInput()
{
    if (DisableInputCounter > 0)
        goto fail;

    {
        GlobalState* g = BSTSingletonSDMBase_pinstanceS_PipboyManager;
        if (g->flag1c6 != 0)
            goto fail;
        if (g->flag1c7 != 0)
            goto fail;
        if (g->unk1a8 != 0)
            goto fail;
    }

    return true;

fail:
    return false;
}
}   // namespace ns_PipboyMenu_ShouldProcessInput

// @f4 0x140b95a30  game/interface/menus/PipboyMenu.cpp:825
namespace ns_PipboyMenu_UpdatePipboyData {
void PipboyMenu_RefreshCursor(char*);
void Scaleform_GFx_Value_ObjectInterface_Invoke(char*, char*, uint32_t, const char*, char*, char*, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PipboyMenu_UpdatePipboyData(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x110));
    (*reinterpret_cast<void (***)(char*)>((self + 0x110)))[2]((self + 0x110));
    char* value3 = *reinterpret_cast<char**>((self + 0x130));
    (*reinterpret_cast<void (***)(char*)>((self + 0x130)))[2]((self + 0x130));
    char* value5 = *reinterpret_cast<char**>((self + 0x148));
    (*reinterpret_cast<void (***)(char*)>((self + 0x148)))[2]((self + 0x148));
    char* value7 = *reinterpret_cast<char**>((self + 0x160));
    (*reinterpret_cast<void (***)(char*)>((self + 0x160)))[2]((self + 0x160));
    char* value9 = *reinterpret_cast<char**>((self + 0x178));
    (*reinterpret_cast<void (***)(char*)>((self + 0x178)))[2]((self + 0x178));
    char* value11 = *reinterpret_cast<char**>((self + 0x190));
    (*reinterpret_cast<void (***)(char*)>((self + 0x190)))[2]((self + 0x190));
    char* value13 = *reinterpret_cast<char**>((self + 0x1A8));
    (*reinterpret_cast<void (***)(char*)>((self + 0x1A8)))[2]((self + 0x1A8));
    char* value15 = *reinterpret_cast<char**>((self + 0x1C0));
    (*reinterpret_cast<void (***)(char*)>((self + 0x1C0)))[2]((self + 0x1C0));
    char* value17 = *reinterpret_cast<char**>((self + 0x220));
    (*reinterpret_cast<void (***)(char*)>((self + 0x220)))[2]((self + 0x220));
    char* value19 = *reinterpret_cast<char**>((self + 0x240));
    (*reinterpret_cast<void (***)(char*)>((self + 0x240)))[2]((self + 0x240));
    PipboyMenu_RefreshCursor(self);
    uint32_t value22 = *reinterpret_cast<uint32_t*>((self + 0x28));
    char* value23 = *reinterpret_cast<char**>((self + 0x30));
    char* value24 = *reinterpret_cast<char**>((self + 0x20));
    uint32_t value25 = value22 & 0x8f;
    bool value26 = value25 == 0xA;
    Scaleform_GFx_Value_ObjectInterface_Invoke(value24, value23, 0, "InvalidateData", 0, 0, value26);
}
}   // namespace ns_PipboyMenu_UpdatePipboyData

// @f4 0x140b95b10  game/interface/menus/PipboyMenu.cpp:734
namespace ns_PipboyMenu_OnLeavePage {
// Leaves a Pip-Boy page: notifies the page change, then releases the data bindings of that page's sub-menus.

// src: PC_PDB_2019 (class name)
class PipboySubMenu {
public:
    virtual ~PipboySubMenu();

    uint64_t rDataObj;
    uint64_t rMenuObj;
};

// src: PC_PDB_2019 (class name)
class PipboyStatsMenu : public PipboySubMenu {
public:
    uint64_t unk18;
};

// src: PC_PDB_2019 (class name)
class PipboySpecialMenu : public PipboySubMenu {
};

// src: PC_PDB_2019 (class name)
class PipboyPerksMenu : public PipboySubMenu {
};

// src: PC_PDB_2019 (class name)
class PipboyInventoryMenu : public PipboySubMenu {
};

// src: PC_PDB_2019 (class name)
class PipboyQuestMenu : public PipboySubMenu {
};

// src: PC_PDB_2019 (class name)
class PipboyWorkshopMenu : public PipboySubMenu {
};

// src: PC_PDB_2019 (class name)
class PipboyLogMenu : public PipboySubMenu {
};

// src: PC_PDB_2019 (class name)
class PipboyMapMenu : public PipboySubMenu {
public:
    uint64_t WorldMapTexture_spGamebryoTexture_m_pObject;
    uint64_t unk20;
    uint64_t WorldMapTexture_TexturePath_pData;
    uint64_t MapPageObj_pObjectInterface;
    uint64_t unk38;
    uint64_t MapPageObj_mValue;
    uint64_t MapPageObj_DataAux;
    uint64_t unk50;
    uint64_t unk58;
};

// src: PC_PDB_2019 (class name)
class PipboyRadioMenu : public PipboySubMenu {
public:
    // src: PC_PDB_2019 0x140b9b250
    void ToggleRadioMode();

    // Set while the radio page shows the alternate mode.  src: reasoned name
    bool radioModeActive;
};

// src: PC_PDB_2019 (class name)

// Releases the data bindings registered for a sub-menu of the given page slot.
void PipboyDataManager_UnregisterSink(PipboyDataManager* manager, PipboySubMenu* menu, uint32_t slot);

// Sends the page-change event for the given page.
void ProcessTutorialEvent(uint32_t page);

extern PipboyDataManager* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;

// src: PC_PDB_2019 (class name)
class Inventory3DManager {
public:
    // src: PC_PDB_2019 0x14128c6e0
    void ClearModel();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t LoadedModelsA_pBuffer;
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
    uint64_t spLoadTask_m_pObject;
    uint64_t pTempRef;
    uint64_t spOriginalExtra_pPtr;
    uint64_t str3DRendererName_pData;
    uint64_t QueuedDisplayItem_pObject;
    uint64_t QueuedDisplayItem_spStackData_pPtr;
    uint64_t unkD8;
    uint64_t pItemBase;
    uint8_t DisableInputUserCount;
};

// src: PC_PDB_2019 (class name)
class PipboyManager {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t spDebugModeGeom_m_pObject;
    Inventory3DManager inventory3DManager;
};

extern PipboyManager* BSTSingletonSDMBase_pinstanceS_PipboyManager;

// src: PC_PDB_2019 (class name)
namespace UserEvents {
    // src: PC_PDB_2019 (enum name)
    enum INPUT_CONTEXT_ID {
    };
}


extern ControlMap* BSTSingletonSDMBase_pinstanceS_ControlMap;

// src: PC_PDB_2019 (class name)
class PipboyMenu {
private:
    void OnLeavePage(uint32_t page);

public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t MenuObj_pObjectInterface;
    uint64_t unk28;
    uint64_t MenuObj_mValue;
    uint64_t MenuObj_DataAux;
    uint64_t pUIMovie_pObject;
    uint64_t CustomRendererName_pData;
    uint64_t MenuName_pData;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t ShaderFXObjectsA_pBuffer;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t pFilterHolder__Myptr;
    uint64_t pButtonHintBar_mc__Myptr;
    uint64_t CachedColorFXInfosA_pBuffer;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t CachedBackgroundFXInfosA_pBuffer;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t MenuHUDMode_AlignedBuffer;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t DataObj_pObjectInterface;
    uint64_t unkF8;
    uint64_t DataObj_mValue;
    uint64_t DataObj_DataAux;
    PipboyStatsMenu statsMenu;
    PipboySpecialMenu specialMenu;
    PipboyPerksMenu perksMenu;
    PipboyInventoryMenu inventoryMenu;
    PipboyQuestMenu questMenu;
    PipboyWorkshopMenu workshopMenu;
    PipboyLogMenu logMenu;
    PipboyMapMenu mapMenu;
    PipboyRadioMenu radioMenu;
};

// src: PC_PDB_2019 0x140b95b10
void PipboyMenu::OnLeavePage(uint32_t aPage)
{
    ProcessTutorialEvent(aPage);
    switch (aPage) {
    case 0:
        PipboyDataManager_UnregisterSink(BSTSingletonSDMBase_pinstanceS_PipboyDataManager, &statsMenu, PipboyDataManager::STATS);
        PipboyDataManager_UnregisterSink(BSTSingletonSDMBase_pinstanceS_PipboyDataManager, &specialMenu, PipboyDataManager::SPECIAL);
        PipboyDataManager_UnregisterSink(BSTSingletonSDMBase_pinstanceS_PipboyDataManager, &perksMenu, PipboyDataManager::PERKS);
        BSTSingletonSDMBase_pinstanceS_ControlMap->PopInputContext(::UserEvents::ICI_LEVELUPMENU_PREVNEXT);
        break;
    case 1:
        ++BSTSingletonSDMBase_pinstanceS_PipboyManager->inventory3DManager.DisableInputUserCount;
        BSTSingletonSDMBase_pinstanceS_PipboyManager->inventory3DManager.ClearModel();
        PipboyDataManager_UnregisterSink(BSTSingletonSDMBase_pinstanceS_PipboyDataManager, &inventoryMenu, PipboyDataManager::INVENTORY);
        break;
    case 2:
        PipboyDataManager_UnregisterSink(BSTSingletonSDMBase_pinstanceS_PipboyDataManager, &questMenu, PipboyDataManager::QUEST);
        PipboyDataManager_UnregisterSink(BSTSingletonSDMBase_pinstanceS_PipboyDataManager, &workshopMenu, PipboyDataManager::WORKSHOP);
        PipboyDataManager_UnregisterSink(BSTSingletonSDMBase_pinstanceS_PipboyDataManager, &logMenu, PipboyDataManager::LOG);
        break;
    case 3:
        PipboyDataManager_UnregisterSink(BSTSingletonSDMBase_pinstanceS_PipboyDataManager, &mapMenu, PipboyDataManager::MAP);
        break;
    case 4:
        if (radioMenu.radioModeActive) {
            radioMenu.ToggleRadioMode();
        }
        PipboyDataManager_UnregisterSink(BSTSingletonSDMBase_pinstanceS_PipboyDataManager, &radioMenu, PipboyDataManager::RADIO);
        break;
    }
}
}   // namespace ns_PipboyMenu_OnLeavePage

// @f4 0x140b95ca0  game/interface/menus/PipboyMenu.cpp:771
namespace ns_PipboyMenu_OnEnterPage {
// Stand-in for the menu base classes (GameMenuBase and two event sinks), 0xf0 bytes.
struct PipboyMenuBases
{
    void* vtbl;  // +0x00
    uint64_t unk08;  // +0x08
    uint64_t unk10;  // +0x10
    uint64_t unk18;  // +0x18
    uint64_t unk20;  // +0x20
    uint64_t unk28;  // +0x28
    uint64_t unk30;  // +0x30
    uint64_t unk38;  // +0x38
    uint64_t unk40;  // +0x40
    uint64_t unk48;  // +0x48
    uint64_t unk50;  // +0x50
    uint64_t unk58;  // +0x58
    uint64_t unk60;  // +0x60
    uint64_t unk68;  // +0x68
    uint64_t unk70;  // +0x70
    uint64_t unk78;  // +0x78
    uint64_t unk80;  // +0x80
    uint64_t unk88;  // +0x88
    uint64_t unk90;  // +0x90
    uint64_t unk98;  // +0x98
    uint64_t unka0;  // +0xa0
    uint64_t unka8;  // +0xa8
    uint64_t unkb0;  // +0xb0
    uint64_t unkb8;  // +0xb8
    uint64_t unkc0;  // +0xc0
    uint64_t unkc8;  // +0xc8
    uint64_t unkd0;  // +0xd0
    uint64_t unkd8;  // +0xd8
    uint64_t unke0;  // +0xe0
    uint64_t unke8;  // +0xe8
};

namespace Scaleform { namespace GFx {
class Value
{
public:
    void* pObjectInterface;  // +0x00
    uint32_t Type;  // +0x08
    void* pData;  // +0x10
    void* DataAux;  // +0x18
};
} }

// Common shape of the page objects: vtable, then two pointers.
class PipboySubMenu
{
public:
    void* vtbl;  // +0x00
    void* rDataObj;  // +0x08
    void* rMenuObj;  // +0x10
};

class PipboyStatsMenu : public PipboySubMenu
{
public:
    void* unk18;  // +0x18
};

class PipboySpecialMenu : public PipboySubMenu
{
};

class PipboyPerksMenu : public PipboySubMenu
{
};

class PipboyInventoryMenu : public PipboySubMenu
{
};

class PipboyQuestMenu : public PipboySubMenu
{
};

class PipboyWorkshopMenu : public PipboySubMenu
{
};

class PipboyLogMenu : public PipboySubMenu
{
};

class PipboyPlayerInfoMenu : public PipboySubMenu
{
};

class PipboyMapMenu : public PipboySubMenu
{
public:
    uint64_t WorldMapTexture_spGamebryoTexture_m_pObject;  // +0x18
    uint64_t unk20;  // +0x20
    uint64_t WorldMapTexture_TexturePath_pData;  // +0x28
    uint64_t MapPageObj_pObjectInterface;  // +0x30
    uint64_t unk38;  // +0x38
    uint64_t MapPageObj_mValue;  // +0x40
    uint64_t MapPageObj_DataAux;  // +0x48
    uint64_t unk50;  // +0x50
    uint64_t unk58;  // +0x58
    bool CheckFastTravel(unsigned int aiIndex);
};

class PipboyRadioMenu : public PipboySubMenu
{
public:
    bool bRadioModeOn;  // +0x18
    void ToggleRadioMode();
};

enum DEFAULT_OBJECT
{
    DEFAULT_OBJECT_PIPBOY_STATS = 0x7e,
    DEFAULT_OBJECT_PIPBOY_INVENTORY = 0x7f,
    DEFAULT_OBJECT_PIPBOY_DATA = 0x80,
    DEFAULT_OBJECT_PIPBOY_MAP = 0x81
};

class ActionInput
{
public:
    enum ACTIONPRIORITY
    {
        ACTIONPRIORITY_0 = 0,
        ACTIONPRIORITY_1 = 1,
        ACTIONPRIORITY_2 = 2
    };
};

class PlayerControls
{
public:
    bool DoAction(DEFAULT_OBJECT aeAction, ActionInput::ACTIONPRIORITY aePriority);
};

class PipboyManager
{
public:
    void* vtbl;  // +0x000

    uint64_t unk008;  // +0x008
    uint64_t unk010;  // +0x010
    uint64_t unk018;  // +0x018
    uint64_t unk020;  // +0x020
    uint64_t unk028;  // +0x028
    uint64_t unk030;  // +0x030
    uint64_t spDebugModeGeom_m_pObject;  // +0x038
    uint64_t unk040;  // +0x040
    uint64_t unk048;  // +0x048
    uint64_t unk050;  // +0x050
    uint64_t unk058;  // +0x058
    uint64_t unk060;  // +0x060
    uint64_t unk068;  // +0x068
    uint64_t _3DModelManager_LoadedModelsA_pBuffer;  // +0x070
    uint64_t unk078;  // +0x078
    uint64_t unk080;  // +0x080
    uint64_t unk088;  // +0x088
    uint64_t unk090;  // +0x090
    uint64_t unk098;  // +0x098
    uint64_t unk0a0;  // +0x0a0
    uint64_t unk0a8;  // +0x0a8
    uint64_t unk0b0;  // +0x0b0
    uint64_t unk0b8;  // +0x0b8
    uint64_t unk0c0;  // +0x0c0
    uint64_t unk0c8;  // +0x0c8
    uint64_t unk0d0;  // +0x0d0
    uint64_t unk0d8;  // +0x0d8
    uint64_t unk0e0;  // +0x0e0
    uint64_t _3DModelManager_spLoadTask_m_pObject;  // +0x0e8
    uint64_t _3DModelManager_pTempRef;  // +0x0f0
    uint64_t _3DModelManager_spOriginalExtra_pPtr;  // +0x0f8
    uint64_t _3DModelManager_str3DRendererName_pData;  // +0x100
    uint64_t _3DModelManager_QueuedDisplayItem_pObject;  // +0x108
    uint64_t _3DModelManager_QueuedDisplayItem_spStackData_pPtr;  // +0x110
    uint64_t unk118;  // +0x118
    uint64_t _3DModelManager_pItemBase;  // +0x120
    uint8_t _3DModelManager_DisableInputUserCount;  // +0x128
};


extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern PipboyDataManager* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
extern PipboyManager* BSTSingletonSDMBase_pinstanceS_PipboyManager;

// PipboyDataManager::UnregisterSink(rSink, aeGroup)
void PipboyDataManager_RegisterSink(PipboyDataManager* apManager, PipboySubMenu& rSink, unsigned int aeGroup);
// anonymous-namespace ProcessTutorialEvent(auiPageLeft)
void ProcessTutorialEvent(unsigned int auiPageLeft);

class PipboyMenu : public PipboyMenuBases
{
public:
    Scaleform::GFx::Value DataObj;  // +0xf0
    PipboyStatsMenu StatsMenuObj;  // +0x110
    PipboySpecialMenu SpecialMenuObj;  // +0x130
    PipboyPerksMenu PerksMenuObj;  // +0x148
    PipboyInventoryMenu InventoryMenuObj;  // +0x160
    PipboyQuestMenu QuestMenuObj;  // +0x178
    PipboyWorkshopMenu WorkshopMenuObj;  // +0x190
    PipboyLogMenu LogMenuObj;  // +0x1a8
    PipboyMapMenu MapMenuObj;  // +0x1c0
    PipboyRadioMenu RadioMenuObj;  // +0x220
    PipboyPlayerInfoMenu PlayerInfoMenuObj;  // +0x240
    uint8_t DisableInputCounter;  // +0x258
    bool PipboyCursorEnabled;  // +0x259
    bool ShowingModalMessage;  // +0x25a
    bool bPipboyHiddenByAnotherMenu;  // +0x25b
    bool PerformFastTravelCheck;  // +0x25c

private:
    void OnEnterPage(unsigned int aPage);
};

// src: PC_PDB_2019 0x140b95ca0
void PipboyMenu::OnEnterPage(unsigned int aPage)
{
    ProcessTutorialEvent(5);
    switch (aPage)
    {
    case 0:
        BSTSingletonSDMBase_pinstanceS_PlayerControls->DoAction(DEFAULT_OBJECT_PIPBOY_STATS, ActionInput::ACTIONPRIORITY_2);
        PipboyDataManager_RegisterSink(BSTSingletonSDMBase_pinstanceS_PipboyDataManager, StatsMenuObj, PipboyDataManager::STATS);
        PipboyDataManager_RegisterSink(BSTSingletonSDMBase_pinstanceS_PipboyDataManager, SpecialMenuObj, PipboyDataManager::SPECIAL);
        PipboyDataManager_RegisterSink(BSTSingletonSDMBase_pinstanceS_PipboyDataManager, PerksMenuObj, PipboyDataManager::PERKS);
        break;
    case 1:
        BSTSingletonSDMBase_pinstanceS_PlayerControls->DoAction(DEFAULT_OBJECT_PIPBOY_INVENTORY, ActionInput::ACTIONPRIORITY_2);
        if (BSTSingletonSDMBase_pinstanceS_PipboyManager->_3DModelManager_DisableInputUserCount)
        {
            --BSTSingletonSDMBase_pinstanceS_PipboyManager->_3DModelManager_DisableInputUserCount;
        }
        PipboyDataManager_RegisterSink(BSTSingletonSDMBase_pinstanceS_PipboyDataManager, InventoryMenuObj, PipboyDataManager::INVENTORY);
        break;
    case 2:
        BSTSingletonSDMBase_pinstanceS_PlayerControls->DoAction(DEFAULT_OBJECT_PIPBOY_DATA, ActionInput::ACTIONPRIORITY_2);
        PipboyDataManager_RegisterSink(BSTSingletonSDMBase_pinstanceS_PipboyDataManager, QuestMenuObj, PipboyDataManager::QUEST);
        PipboyDataManager_RegisterSink(BSTSingletonSDMBase_pinstanceS_PipboyDataManager, WorkshopMenuObj, PipboyDataManager::WORKSHOP);
        PipboyDataManager_RegisterSink(BSTSingletonSDMBase_pinstanceS_PipboyDataManager, LogMenuObj, PipboyDataManager::LOG);
        break;
    case 3:
        BSTSingletonSDMBase_pinstanceS_PlayerControls->DoAction(DEFAULT_OBJECT_PIPBOY_MAP, ActionInput::ACTIONPRIORITY_2);
        PipboyDataManager_RegisterSink(BSTSingletonSDMBase_pinstanceS_PipboyDataManager, MapMenuObj, PipboyDataManager::MAP);
        if (PerformFastTravelCheck)
        {
            MapMenuObj.CheckFastTravel((unsigned int)-1);
            PerformFastTravelCheck = false;
        }
        break;
    case 4:
        if (!RadioMenuObj.bRadioModeOn)
        {
            RadioMenuObj.ToggleRadioMode();
        }
        PipboyDataManager_RegisterSink(BSTSingletonSDMBase_pinstanceS_PipboyDataManager, RadioMenuObj, PipboyDataManager::RADIO);
        break;
    }
}
}   // namespace ns_PipboyMenu_OnEnterPage

// @f4 0x140b95e70  game/interface/menus/PipboyMenu.cpp:916
namespace ns_PipboyMenu_DoInitAnimation {
extern uint32_t CurrPage;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerControls;

void PlayerControls_DoAction(void* object, uint32_t value, uint32_t count);

void PipboyMenu_DoInitAnimation()
{
    uint32_t value;

    switch (CurrPage)
    {
    case 0:
        value = 0x7e;
        break;
    case 1:
        value = 0x7f;
        break;
    case 2:
        value = 0x80;
        break;
    case 3:
        value = 0x81;
        break;
    case 4:
        value = 0x85;
        break;
    default:
        return;
    }

    PlayerControls_DoAction(BSTSingletonSDMBase_pinstanceS_PlayerControls, value, ActionInput::AP_TRY);
}
}   // namespace ns_PipboyMenu_DoInitAnimation

// @f4 0x140b95f60  game/interface/menus/PipboyMenu.cpp:1359
namespace ns_PipboyMenu_RemoveAllDataListeners {
// The manager the slots are registered with (a global pointer); PipboyDataManager_UnregisterSink hands a slot to its list for an index
// below 11.
struct SlotManager;

extern SlotManager* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;

// A registered slot of three pointers.
struct Slot
{
	void* m_first;   // 00
	void* m_second;  // 08
	void* m_third;   // 10
};

void PipboyDataManager_UnregisterSink(SlotManager* a_manager, Slot* a_slot, int a_index);

// An object with ten slots: indices 0 to 6 at +0x110 to +0x1c0, index 8 at +0x220 and 9 at +0x240.
struct PipboyMenu
{
	uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;  // 000-03F
	uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;  // 040-07F
	uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;  // 080-0BF
	uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;  // 0C0-0FF
	uint64_t unk100, unk108;                                                  // 100-10F
	Slot     StatsMenuObj;   // 110
	uint64_t StatsMenuObj_hPerkSound;    // 128
	Slot     SpecialMenuObj;   // 130
	Slot     PerksMenuObj;   // 148
	Slot     InventoryMenuObj;   // 160
	Slot     QuestMenuObj;   // 178
	Slot     WorkshopMenuObj;   // 190
	Slot     LogMenuObj;   // 1A8
	Slot     MapMenuObj;   // 1C0
	uint64_t unk1D8, unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218;  // 1D8-21F
	Slot     RadioMenuObj;   // 220
	uint64_t unk238;    // 238
	Slot     PlayerInfoMenuObj;   // 240

	void PipboyMenu_RemoveAllDataListeners();
};

// Registers the ten slots with the manager, 8 before 7.
void PipboyMenu::PipboyMenu_RemoveAllDataListeners()
{
	PipboyDataManager_UnregisterSink(BSTSingletonSDMBase_pinstanceS_PipboyDataManager, &StatsMenuObj, PipboyDataManager::STATS);
	PipboyDataManager_UnregisterSink(BSTSingletonSDMBase_pinstanceS_PipboyDataManager, &SpecialMenuObj, PipboyDataManager::SPECIAL);
	PipboyDataManager_UnregisterSink(BSTSingletonSDMBase_pinstanceS_PipboyDataManager, &PerksMenuObj, PipboyDataManager::PERKS);
	PipboyDataManager_UnregisterSink(BSTSingletonSDMBase_pinstanceS_PipboyDataManager, &InventoryMenuObj, PipboyDataManager::INVENTORY);
	PipboyDataManager_UnregisterSink(BSTSingletonSDMBase_pinstanceS_PipboyDataManager, &QuestMenuObj, PipboyDataManager::QUEST);
	PipboyDataManager_UnregisterSink(BSTSingletonSDMBase_pinstanceS_PipboyDataManager, &WorkshopMenuObj, PipboyDataManager::WORKSHOP);
	PipboyDataManager_UnregisterSink(BSTSingletonSDMBase_pinstanceS_PipboyDataManager, &LogMenuObj, PipboyDataManager::LOG);
	PipboyDataManager_UnregisterSink(BSTSingletonSDMBase_pinstanceS_PipboyDataManager, &RadioMenuObj, PipboyDataManager::RADIO);
	PipboyDataManager_UnregisterSink(BSTSingletonSDMBase_pinstanceS_PipboyDataManager, &MapMenuObj, PipboyDataManager::MAP);
	PipboyDataManager_UnregisterSink(BSTSingletonSDMBase_pinstanceS_PipboyDataManager, &PlayerInfoMenuObj, PipboyDataManager::PLAYER_INFO);
}
}   // namespace ns_PipboyMenu_RemoveAllDataListeners

// @f4 0x140b96070  game/interface/menus/PipboyMenu.cpp:867
namespace ns_PipboyMenu_UpdateSitWaitVisibility {
extern "C" void* BSTSingletonSDMBase_pinstanceS_PipboyManager;
extern "C" bool PipboyManager_QPipboyActive(void* self);
extern "C" void IMenu_SetMenuCanBeVisible(void* self, bool flag);


extern "C" void PipboyMenu_UpdateSitWaitVisibility(PipboyMenu* self)
{
    if (self->bPipboyHiddenByAnotherMenu == 0) {
        if (PipboyManager_QPipboyActive(BSTSingletonSDMBase_pinstanceS_PipboyManager)) {
            IMenu_SetMenuCanBeVisible(self, true);
            return;
        }
    }
    IMenu_SetMenuCanBeVisible(self, false);
}
}   // namespace ns_PipboyMenu_UpdateSitWaitVisibility

// @f4 0x140b960c0  game/interface/menus/PipboyMenu.cpp:725
void PipboyMenu_RefreshCursor(char*);
void PipboyManager_TriggerScreenEffect(char*, uint32_t);
extern char* BSTSingletonSDMBase_pinstanceS_PipboyManager;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PipboyMenu_SetShowingModalMessage(char* self, uint8_t abShow)
{
    *((self + 0x25A)) = abShow;
    PipboyMenu_RefreshCursor(self);
    char* value2 = BSTSingletonSDMBase_pinstanceS_PipboyManager;
    PipboyManager_TriggerScreenEffect(value2, 3);
}

// @f4 0x140b960f0  game/interface/menus/PipboyMenu.cpp:153
namespace ns_ProcessTutorialEvent {
struct PageEventEntry {
    unsigned short key;
    const char* eventName;
    PageEventEntry* next;
};

extern void BSCRC32_GenerateCRC_2(unsigned* hash, unsigned key, unsigned seed);

struct OverwriteExisting {};

struct PageEventMap {
    unsigned reserved;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    PageEventEntry* end;
    void* allocator;
    PageEventEntry* entries;

    bool BSTScatterTableKernel_SetAt_ushort_char_NoOpPreviousValueFunctor(PageEventEntry*, unsigned, const unsigned short&, const char* const&, const OverwriteExisting&);
    void BSTScatterTableBase_Rehash_ushort_char();

    unsigned size() const { return capacity - freeCount; }

    void insert(const unsigned short& key, const char* const& name)
    {
        unsigned hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        const unsigned bucketHash = hash;
        OverwriteExisting overwrite;
        while (!BSTScatterTableKernel_SetAt_ushort_char_NoOpPreviousValueFunctor(entries, bucketHash, key, name, overwrite))
            BSTScatterTableBase_Rehash_ushort_char();
    }

    bool find(unsigned short key, const char*& result) const
    {
        unsigned hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        PageEventEntry* match = 0;
        if (entries) {
            PageEventEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        match = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
        const bool found = match != 0;
        if (found)
            result = match->eventName;
        return found;
    }
};

struct EventString {
    const char* data;
};
struct PageEvent {
    EventString name;
    void* sender;
};
struct PageEventSource {};
struct MenuManager {
    unsigned char menuState[0x120];
    PageEventSource pageEvents;
};
extern PageEventMap PipboyTutorialEventMap_at_8;
extern unsigned CurrPage;
extern unsigned StoredTabs[];
extern MenuManager* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern EventString* BSFixedString_ctor_char(EventString*, const char*);
extern void BSFixedString_ctor_2(EventString*, const EventString*);
extern void BSFixedString_dtor(EventString*);
extern void BSTEventSource_TutorialEvent_Notify(PageEventSource*, const PageEvent*);

void ProcessTutorialEvent(unsigned auiPageLeft)
{
    if (!PipboyTutorialEventMap_at_8.size()) {
        PipboyTutorialEventMap_at_8.insert(0x000, "OnEnterPipBoyStatusPage");
        PipboyTutorialEventMap_at_8.insert(0x100, "OnEnterPipBoyInvWeaponsPage");
        PipboyTutorialEventMap_at_8.insert(0x101, "OnEnterPipBoyInvApparelPage");
        PipboyTutorialEventMap_at_8.insert(0x102, "OnEnterPipBoyInvAidPage");
        PipboyTutorialEventMap_at_8.insert(0x200, "OnEnterPipBoyDataQuestPage");
        PipboyTutorialEventMap_at_8.insert(0x300, "OnEnterPipBoyMapPage");
        PipboyTutorialEventMap_at_8.insert(0x400, "OnEnterPipBoyRadioPage");
        PipboyTutorialEventMap_at_8.insert(0x0ff, "OnExitPipBoyStatTab");
        PipboyTutorialEventMap_at_8.insert(0x1ff, "OnExitPipBoyInvTab");
        PipboyTutorialEventMap_at_8.insert(0x2ff, "OnExitPipBoyDataTab");
        PipboyTutorialEventMap_at_8.insert(0x3ff, "OnExitPipBoyMapTab");
        PipboyTutorialEventMap_at_8.insert(0x4ff, "OnExitPipBoyRadioTab");
    }
    const char* eventName = 0;
    {
        EventString name;
        PageEvent event;
        EventString* acquired;
        if (auiPageLeft < 5) {
            if (!PipboyTutorialEventMap_at_8.find(
                    static_cast<unsigned short>((static_cast<unsigned char>(auiPageLeft) << 8) | 0xff),
                    eventName))
                return;
            acquired = BSFixedString_ctor_char(&name, eventName);
        } else {
            const unsigned active = CurrPage;
            if (!PipboyTutorialEventMap_at_8.find(
                    static_cast<unsigned short>((static_cast<unsigned char>(active) << 8) |
                                                static_cast<unsigned char>(StoredTabs[active])),
                    eventName))
                return;
            acquired = BSFixedString_ctor_char(&name, eventName);
        }
        BSFixedString_ctor_2(&event.name, acquired);
        event.sender = 0;
        BSTEventSource_TutorialEvent_Notify(&BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->pageEvents, &event);
        BSFixedString_dtor(&event.name);
        BSFixedString_dtor(&name);
    }
}
}   // namespace ns_ProcessTutorialEvent

// @f4 0x140b96960  game/interface/menus/PipboyMenu.cpp:198
namespace ns_nsPipboyMenu_ResetPipboyState {
extern "C" void* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
extern "C" uint32_t CurrPage;
extern "C" uint64_t StoredTabs;
extern "C" uint64_t StoredTabs_2;
extern "C" uint32_t StoredTabs_4;
extern "C" void PipboyDataManager_Clear(void* self);
extern "C" void PipboyDataManager_Populate(void* self, uint8_t flag);
extern "C" void PipboyInventoryMenu_ClearStoredSelections();

extern "C" void nsPipboyMenu_ResetPipboyState(bool abNewGame)
{
    PipboyDataManager_Clear(BSTSingletonSDMBase_pinstanceS_PipboyDataManager);
    PipboyDataManager_Populate(BSTSingletonSDMBase_pinstanceS_PipboyDataManager, abNewGame);
    CurrPage = 0;
    StoredTabs = 0;
    StoredTabs_2 = 0;
    StoredTabs_4 = 0;
    PipboyInventoryMenu_ClearStoredSelections();
}
}   // namespace ns_nsPipboyMenu_ResetPipboyState

// @f4 0x140b96af0  game/interface/menus/PipboyMenu.cpp:1405
namespace ns_PipboyMenu_lambda_08aa2a5f_operator_call {
struct Object;
struct Object2;
struct Object3;
struct NiRefObject;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);
void* TESObjectREFR_GetMapMarkerData(void*);
void* TravelMarkerStateChange_NotifyOfChange(void*, void*, int, int);

int PipboyMenu_lambda_08aa2a5f_operator_call(Object* apArg1, void* aMapMarker)
{
    void* spref;
    spref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(aMapMarker, &spref);
    void* value8 = spref;
    if (spref != 0)
    {
        Object3* value2 = (Object3*)spref;
        void* result2 = TESObjectREFR_GetMapMarkerData(spref);
        if (result2 != 0)
        {
            TravelMarkerStateChange_NotifyOfChange(aMapMarker, result2, apArg1->m0->m0, 0);
        }
        NiRefObject* sub = (NiRefObject*)&value2->m20;
        long result4 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
        if (((result4 - 1) & 0x3ff) == 0)
        {
            sub->DeleteThis();
        }
        value8 = value2;
    }
    return BSContainer::Continue;
}
}   // namespace ns_PipboyMenu_lambda_08aa2a5f_operator_call

// @f4 0x140b96b90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyMenu_lambda_dc7ed4b8_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool PipboyMenu_lambda_dc7ed4b8_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyMenu_lambda_dc7ed4b8_operator_call

// @f4 0x140b96c10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyMenu_lambda_fc69a33e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool PipboyMenu_lambda_fc69a33e_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyMenu_lambda_fc69a33e_operator_call

// @f4 0x140b96c90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyMenu_lambda_84c130cc_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PipboyMenu_lambda_84c130cc_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyMenu_lambda_84c130cc_operator_call

// @f4 0x140b96d10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyMenu_lambda_00bb7fc2_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool PipboyMenu_lambda_00bb7fc2_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyMenu_lambda_00bb7fc2_operator_call

// @f4 0x140b96d90  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool PipboyMenu_lambda_74acd47f_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x140b96e20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyMenu_lambda_adf36b61_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyMenu_lambda_adf36b61_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyMenu_lambda_adf36b61_operator_call

// @f4 0x140b96e70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyMenu_lambda_adf36b61_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyMenu_lambda_adf36b61_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyMenu_lambda_adf36b61_helper_func_cdecl

// @f4 0x140b96ef0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyMenu_lambda_ee9bf4be_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PipboyMenu_lambda_ee9bf4be_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboyMenu_lambda_ee9bf4be_operator_call

// @f4 0x140b96f10  bsmain/BSQueuedResourceCollection.h:251
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PipboyMenu_lambda_ee9bf4be_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, sink);
    return true;
}

// @f4 0x140b96f40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyMenu_lambda_75c29e4f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyMenu_lambda_75c29e4f_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyMenu_lambda_75c29e4f_operator_call

// @f4 0x140b96f90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyMenu_lambda_75c29e4f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyMenu_lambda_75c29e4f_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyMenu_lambda_75c29e4f_helper_func_cdecl

// @f4 0x140b96ff0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyMenu_lambda_11da5daa_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool PipboyMenu_lambda_11da5daa_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_PipboyMenu_lambda_11da5daa_operator_call
