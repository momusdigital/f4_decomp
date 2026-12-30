// Functions of game/interface/menus/CreationClubMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <string.h>
#include <stdlib.h>
#include "BSSpinLock.h"
#include "Setting.h"
#include <functional>
#include "BSReadWriteLock.h"
#include "BSTArray_inst.h"
#include <type_traits>
#include <new>
#include <vector>
#include <stdint.h>
#include <cstdint>
#include <memory>
#include <intrin.h>
#include "shared/AllocatorStub.h"
#include "shared/CopyableBlock.h"
#include "shared/Interface.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/PoolState.h"
#include "shared/RefStub.h"
#include "shared/SearchValue.h"
#include "shared/SourceStruct.h"
#include "shared/Thunk.h"
#include "shared/stbi__context.h"
#include "shared/stbi__png.h"
#include "shared/stbi_io_callbacks.h"
#include "shared/BSTArrayIterator.h"
#include "shared/ReadWriteLock.h"
#include "shared/FixedLengthMemoryManagementPol.h"
#include "BSScaleformExternalTexture.h"
#include "types/stbi__zhuffman.h"
#include "types/stbi__zbuf.h"
#include "types/stbi__pngchunk.h"
#include "types/ScrapHeap.h"
#include "types/BSGameDataSystemUtility.h"
#include "enums/BSContainer.h"
#include "enums/BSGraphics.h"
#include "enums/BSPlatform.h"
#include "enums/CreationClub.h"
#include "enums/UI_MESSAGE_TYPE.h"
#include "enums/UserEvents.h"
#include "shared/BSSystemFile.h"

// @f4 0x140b46030  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CreationClubMenu_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool CreationClubMenu_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_CreationClubMenu_lambda_3917b636_operator_call

// @f4 0x140b46080  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CreationClubMenu_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CreationClubMenu_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CreationClubMenu_lambda_4b841932_operator_call

// @f4 0x140b460d0  game/interface/menus/CreationClubMenu.cpp:3544
namespace ns_CreationClubMenu_ctor {
// Builds the Creation Club menu: loads its movie, finds the panel clips it drives and
// registers each of them for the menu's shared panel updates.

extern const void* const CreationClubMenu_vftable_SWFToCodeFunctionHandler[];   // CreationClubMenu vtable  src: RTTI
extern const void* const CreationClubMenu_vftable_BSInputEventUser[];   // its input-user vtable
extern const void* const CreationClubMenu_vftable[];   // its event-sink vtable

// The value a menu keeps for its root ActionScript object.
struct Value
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// The object owning the event source the menu listens to.
struct MenuEventSourceOwner
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* eventSource;   // 0x18
};

// The array of panel clips the menu updates together (a BSTArray of pointers).
struct MenuPanelArray
{
    BSTArrayHeapAllocator allocator;   // 0x00
    BSTArrayBase base;                 // 0x10

    void Push(void* panel)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, 8);
        void** slot = (void**)allocator.data + index;
        if (slot)
            *slot = panel;
    }
};

// A base-class part of the menu: its vtable pointer and the field after it.
struct MenuVtablePart
{
    const void* const* vtable;   // 0x00
    void* unk08;
};

// The event-sink base part of the menu.
struct MenuEventSinkPart
{
    const void* const* vtable;   // 0x00
};

// The menu's layout as this constructor writes it.
class BSGFxShaderFXTarget;
class ButtonHintBar;
struct CreationClubMenu
{
    const void* const* vtable;            // 0x00
    void* unk08;
    MenuVtablePart inputUser;             // 0x10
    Value MenuObj;            // 0x20
    void* pUIMovie;                        // 0x40
    void* CustomRendererName;
    void* MenuName;
    uint32_t uiMenuFlags;                   // 0x58
    uint32_t AdvanceWithoutRenderCount;
    uint32_t unk60;
    uint8_t ucDepthPriority;                // 0x64
    uint32_t eInputContext;                // 0x68
    MenuPanelArray ShaderFXObjectsA;                // 0x70
    void* pFilterHolder;                  // 0x88
    ButtonHintBar* pButtonHintBar_mc;
    void* CachedColorFXInfosA_pBuffer;
    void* unka0;
    void* unka8;
    void* CachedBackgroundFXInfosA_pBuffer;
    void* unkb8;
    void* unkc0;
    void* CachedQuadsLock;
    void* MenuHUDMode_AlignedBuffer;
    void* unkd8;
    MenuEventSinkPart eventSink;          // 0xe0
    void* pHeaderPanel;                         // 0xe8
    void* pWalletPanel;                         // 0xf0
    void* pCategoryListPanel;                   // 0xf8
    void* pDetailsPanel;                        // 0x100
    void* pCCButtons;                        // 0x108
};

extern void* BSTSingletonSDMBase_pinstanceS_ControlMap;
extern uint8_t CreationClub_bHasInitPurchaseCallback;
extern MenuEventSourceOwner* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern float fSteamPollInterval_uValue_str;
extern float fSteamPollDuration_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;
extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern char NiColor_WHITE;

void GameMenuBase_ctor(CreationClubMenu* menu);
void ControlMap_PushInputContext(void* manager, int flags);
void BSTEventSource_MenuOpenCloseEvent_RegisterSink(void* source, void* sink);
bool BSScaleformManager_LoadMovie(void* scaleformManager, CreationClubMenu* menu, void** movie, const char* fileName, const char* rootPath, int scaleMode, float backgroundAlpha);
void BSGFxObject_make_unique_ptr_Movie_22(void** out, void* movie, const char* path);
void BSGFxObject_make_unique_ptr_Value_10(void** out, Value* root, const char* name);
void BSGFxObject_make_unique_ptr_Value_16(void** out, Value* root, const char* name);
void BSGFxObject_make_unique_ptr_Value_11(void** out, Value* root, const char* name);
void BSGFxObject_make_unique_ptr_Value_13(void** out, Value* root, const char* name);
void GameMenuBase_SetUpButtonBar(CreationClubMenu* menu, void* buttonHintBar, const char* name, int count);
void BSGFxShaderFXTarget_CreateAndSetFiltersToColor_NiColor(void* clip, const void* key, float value);
void* InterfaceStrings_QCreationClubMenu();
void UIMessageQueue_AddMessage(void* manager, void* message, int type);

CreationClubMenu* CreationClubMenu_ctor(CreationClubMenu* menu)
{
    GameMenuBase_ctor(menu);
    menu->vtable = CreationClubMenu_vftable_SWFToCodeFunctionHandler;
    MenuVtablePart* inputUser = &menu->inputUser;
    inputUser->vtable = CreationClubMenu_vftable_BSInputEventUser;
    MenuEventSinkPart* eventSink = &menu->eventSink;
    eventSink->vtable = CreationClubMenu_vftable;
    menu->pHeaderPanel = 0;
    menu->pWalletPanel = 0;
    menu->pCategoryListPanel = 0;
    menu->pDetailsPanel = 0;
    menu->pCCButtons = 0;
    menu->eInputContext = UserEvents::ICI_MAINMENU;
    ControlMap_PushInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, UserEvents::ICI_CREATION_CLUB);
    menu->uiMenuFlags |= 0x8008409;
    menu->ucDepthPriority = 14;
    CreationClub_bHasInitPurchaseCallback = CreationClub_bHasInitPurchaseCallback ? CreationClub_bHasInitPurchaseCallback : 1;
    BSTEventSource_MenuOpenCloseEvent_RegisterSink(&BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->eventSource, &menu->eventSink);

    if (fSteamPollInterval_uValue_str > 60.0f)
        fSteamPollInterval_uValue_str = 60.0f;
    else if (!(fSteamPollInterval_uValue_str >= 5.0f))
        fSteamPollInterval_uValue_str = 5.0f;
    if (fSteamPollDuration_uValue_str > 300.0f)
        fSteamPollDuration_uValue_str = 300.0f;
    else if (!(fSteamPollDuration_uValue_str >= 0.0f))
        fSteamPollDuration_uValue_str = 0.0f;

    if (BSScaleformManager_LoadMovie(BSTSingletonSDMBase_pinstanceS_BSScaleformManager, menu, &menu->pUIMovie, "Main_CreationClub", "root1.CreationClub_mc", 1, 0.0f))
    {
        BSGFxObject_make_unique_ptr_Movie_22(&menu->pFilterHolder, menu->pUIMovie, "root1.CreationClub_mc");
        BSGFxObject_make_unique_ptr_Value_10(&menu->pHeaderPanel, &menu->MenuObj, "Header_mc");
        menu->ShaderFXObjectsA.Push(menu->pHeaderPanel);
        BSGFxObject_make_unique_ptr_Value_10(&menu->pWalletPanel, &menu->MenuObj, "Wallet_mc");
        menu->ShaderFXObjectsA.Push(menu->pWalletPanel);
        BSGFxObject_make_unique_ptr_Value_16(&menu->pCategoryListPanel, &menu->MenuObj, "CategoryList_mc");
        menu->ShaderFXObjectsA.Push(menu->pCategoryListPanel);
        BSGFxObject_make_unique_ptr_Value_11(&menu->pDetailsPanel, &menu->MenuObj, "Details_mc");
        menu->ShaderFXObjectsA.Push(menu->pDetailsPanel);
        BSGFxObject_make_unique_ptr_Value_13(&menu->pCCButtons, &menu->MenuObj, "CCButtons_mc");
        menu->ShaderFXObjectsA.Push(menu->pCCButtons);
        GameMenuBase_SetUpButtonBar(menu, menu->pFilterHolder, "ButtonHintBar_mc", 3);
        BSGFxShaderFXTarget_CreateAndSetFiltersToColor_NiColor(menu->pHeaderPanel, &NiColor_WHITE, 1.0f);
        BSGFxShaderFXTarget_CreateAndSetFiltersToColor_NiColor(menu->pWalletPanel, &NiColor_WHITE, 1.0f);
        BSGFxShaderFXTarget_CreateAndSetFiltersToColor_NiColor(menu->pCategoryListPanel, &NiColor_WHITE, 1.0f);
        BSGFxShaderFXTarget_CreateAndSetFiltersToColor_NiColor(menu->pDetailsPanel, &NiColor_WHITE, 1.0f);
        BSGFxShaderFXTarget_CreateAndSetFiltersToColor_NiColor(menu->pCCButtons, &NiColor_WHITE, 1.0f);
    }
    else
    {
        void* messageQueue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        UIMessageQueue_AddMessage(messageQueue, InterfaceStrings_QCreationClubMenu(), UIMT_HIDE);
    }
    return menu;
}
}   // namespace ns_CreationClubMenu_ctor

// @f4 0x140b464e0  game/interface/menus/CreationClubMenu.cpp:3593
namespace ns_CreationClubMenu_dtor {
struct CreationClubMenu;
struct Object2;
struct BSGFxShaderFXTarget;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct CreationClubMenu
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0xc8];
    void* me0; // +0xe0
    Object7* pHeaderPanel; // +0xe8
    Object6* pWalletPanel; // +0xf0
    Object5* pCategoryListPanel; // +0xf8
    Object4* pDetailsPanel; // +0x100
    BSGFxShaderFXTarget* pCCButtons; // +0x108
};

struct Object2
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

struct BSGFxShaderFXTarget
{
    virtual void* vf0(int);
};

struct Object4
{
    virtual void* vf0(int);
};

struct Object5
{
    virtual void* vf0(int);
};

struct Object6
{
    virtual void* vf0(int);
};

struct Object7
{
    virtual void* vf0(int);
};

extern Object2* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern int CreationClub_ManagerObj_Type;
extern unsigned char BSTEventSink_MenuOpenCloseEvent_vftable[];
extern unsigned char CreationClubMenu_vftable_SWFToCodeFunctionHandler[];
extern unsigned char CreationClubMenu_vftable_BSInputEventUser[];
extern unsigned char CreationClubMenu_vftable[];
extern unsigned char CreationClub_bIsClosing;
extern void* BSTSingletonSDMBase_pinstanceS_ControlMap;
extern void* CreationClub_ManagerObj;
extern void* CreationClub_ManagerObj_mValue_IValue;
void* BSTEventSource_MenuOpenCloseEvent_UnregisterSink(void*, void*);
void GameMenuBase_dtor(void*);
void* CreationClub_CleanupRequests();
void* CreationClub_CleanupGFxValues();
void* CreationClub_CleanupTextureData();
void* ControlMap_PopInputContext(void*, int);
void* Scaleform_GFx_Value_ObjectInterface_Invoke(void*, void*, int, const char*, __int64, __int64, unsigned char);

void CreationClubMenu_dtor(CreationClubMenu* apArg1)
{
    apArg1->m0 = CreationClubMenu_vftable_SWFToCodeFunctionHandler;
    apArg1->m10 = CreationClubMenu_vftable_BSInputEventUser;
    apArg1->me0 = CreationClubMenu_vftable;
    BSTEventSource_MenuOpenCloseEvent_UnregisterSink(&BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->m18, &apArg1->me0);
    ControlMap_PopInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, UserEvents::ICI_CREATION_CLUB);
    if (CreationClub_bIsClosing == 0)
    {
        Scaleform_GFx_Value_ObjectInterface_Invoke(CreationClub_ManagerObj, CreationClub_ManagerObj_mValue_IValue, 0, "onConfirmCloseManager", 0, 0, ((CreationClub_ManagerObj_Type & 0x8f) == 0xa));
        CreationClub_CleanupRequests();
        CreationClub_CleanupGFxValues();
        CreationClub_CleanupTextureData();
    }
    CreationClub_bIsClosing = 0;
    if (apArg1->pCCButtons != 0)
    {
        apArg1->pCCButtons->vf0(1);
    }
    if (apArg1->pDetailsPanel != 0)
    {
        apArg1->pDetailsPanel->vf0(1);
    }
    if (apArg1->pCategoryListPanel != 0)
    {
        apArg1->pCategoryListPanel->vf0(1);
    }
    if (apArg1->pWalletPanel != 0)
    {
        apArg1->pWalletPanel->vf0(1);
    }
    if (apArg1->pHeaderPanel != 0)
    {
        apArg1->pHeaderPanel->vf0(1);
    }
    apArg1->me0 = BSTEventSink_MenuOpenCloseEvent_vftable;
    GameMenuBase_dtor(apArg1);
}
}   // namespace ns_CreationClubMenu_dtor

// @f4 0x140b46630  game/interface/menus/CreationClubMenu.cpp:3639
namespace ns_CreationClubMenu_MapCodeObjectFunctions {
// Registers the menu's ActionScript callbacks; the index is what the callback dispatcher receives.
struct CreationClubMenu
{
    void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(const char* name, uint32_t index);
    void MapCodeObjectFunctions();
};

void CreationClubMenu::MapCodeObjectFunctions()
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("InitCreationClub", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("confirmCloseManager", 1);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("attemptCloseManager", 2);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("startEditText", 3);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("endEditText", 4);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("onLoginScreenOpen", 5);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("onLoginScreenClose", 6);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("attemptLogin", 7);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("PopulateEULA", 8);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("AcceptLegalDoc", 9);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("createQuickAccount", 10);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("EnterDetailsScreen", 11);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("EnterCreditsScreen", 12);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("PurchaseMod", 13);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("PlayCancelSound", 14);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("PlayOKSound", 15);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("PlayFocusSound", 16);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("PlayTabLeftSound", 17);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("PlayTabRightSound", 18);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("PlayPopupSound", 19);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("LoadThumbnail", 20);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("UnregisterImage", 21);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("onDisplayImage", 22);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("DownloadCreation", 23);
}
}   // namespace ns_CreationClubMenu_MapCodeObjectFunctions

// @f4 0x140b46d10  game/interface/menus/CreationClubMenu.cpp:3843
extern "C" void CreationClubMenu_OnRightStickInput(void* self, float xmm1, float xmm2);

struct CreationClubMenu_HandleEvent_Struct {
    uint8_t unk00[0x24];
    uint32_t unk24;
    uint8_t unk28[0x08];
    uint32_t unk30;
    uint8_t unk34[0x04];
    float unk38;
    float unk3c;
};

extern "C" void CreationClubMenu_HandleEvent(void* self, CreationClubMenu_HandleEvent_Struct* obj)
{
    if (obj->unk30 == 0xC) {
        float f1 = obj->unk38;
        float f2 = obj->unk3c;
        CreationClubMenu_OnRightStickInput(reinterpret_cast<uint8_t*>(self) - 0x10, f1, f2);
    }
    obj->unk24 = 2;
}

// @f4 0x140b46d60  game/interface/menus/CreationClubMenu.cpp:3834
namespace ns_CreationClubMenu_AdvanceMovie {
struct CreationClubMenu;
extern unsigned int CreationClub_ManagerObj_Type;

void IMenu_AdvanceMovie(CreationClubMenu* menu, float elapsed, unsigned int time);
void CreationClub_HandleAsyncCallbackResults();
void CreationClub_HandleQueuedActions();
void CreationClub_PollStoreDialog();

void CreationClubMenu_AdvanceMovie(CreationClubMenu* menu, float afTimeDelta, unsigned int auiTime) {
    IMenu_AdvanceMovie(menu, afTimeDelta, auiTime);
    const unsigned int kUpdateState = 10;
    const unsigned int kStateMask = 0x8F;
    const unsigned int state = CreationClub_ManagerObj_Type & kStateMask;
    if (state == kUpdateState) {
        CreationClub_HandleAsyncCallbackResults();
        CreationClub_HandleQueuedActions();
        CreationClub_PollStoreDialog();
    }
}
}   // namespace ns_CreationClubMenu_AdvanceMovie

// @f4 0x140b46da0  game/interface/menus/CreationClubMenu.cpp:3871
namespace ns_CreationClubMenu_UpdateCreationClub {
extern "C" uint32_t CreationClub_ManagerObj_Type;
extern "C" void CreationClub_HandleAsyncCallbackResults();
extern "C" void CreationClub_HandleQueuedActions();
extern "C" void CreationClub_PollStoreDialog();

// src: reasoned name
void CreationClubMenu_UpdateCreationClub()
{
    if ((CreationClub_ManagerObj_Type & 0x8f) == 0xa)
    {
        CreationClub_HandleAsyncCallbackResults();
        CreationClub_HandleQueuedActions();
        CreationClub_PollStoreDialog();
    }
}
}   // namespace ns_CreationClubMenu_UpdateCreationClub

// @f4 0x140b46de0  game/interface/menus/CreationClubMenu.cpp:3858
namespace ns_CreationClubMenu_UpdateCreationClub_RenderLock {
// src: reasoned name

void CreationClub_ProcessPendingImageLoads();
void* CreationClub_TryCleanUpTextureData();

void* CreationClubMenu_UpdateCreationClub_RenderLock()
{
    CreationClub_ProcessPendingImageLoads();
    return CreationClub_TryCleanUpTextureData();
}
}   // namespace ns_CreationClubMenu_UpdateCreationClub_RenderLock

// @f4 0x140b46e00  game/interface/menus/CreationClubMenu.cpp:3864
namespace ns_CreationClubMenu_PreDisplay {
// src: reasoned name

void CreationClub_ProcessPendingImageLoads();
void* CreationClub_TryCleanUpTextureData();

void* CreationClubMenu_PreDisplay()
{
    CreationClub_ProcessPendingImageLoads();
    return CreationClub_TryCleanUpTextureData();
}
}   // namespace ns_CreationClubMenu_PreDisplay

// @f4 0x140b46f30  game/interface/menus/CreationClubMenu.cpp:3885
char* InterfaceStrings_QConsoleNativeUIMenu();
void CreationClub_HandleStorePurchasesComplete(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t CreationClubMenu_ProcessEvent(char* self, char* arEvent)
{
    char* value1 = *reinterpret_cast<char**>((self - 0xA0));
    if (value1 != 0) {
        char* result2 = InterfaceStrings_QConsoleNativeUIMenu();
        char* value3 = *reinterpret_cast<char**>(result2);
        char* value4 = *reinterpret_cast<char**>(arEvent);
        if (value4 == value3) {
            uint8_t value5 = *((arEvent + 0x8));
            if (value5 == 0) {
                CreationClub_HandleStorePurchasesComplete(value3);
            }
        }
    }
    return 0;
}

// @f4 0x140b46f70  sdk/stb/stb_image.h:1054
namespace ns_stbi_load_from_memory_CreationClubMenu {
uint8_t* stbi_load_flip_CreationClubMenu(stbi__context* s, int* x, int* y, int* comp, int req_comp);  // stbi__load_flip

// stbi__start_mem: reads from a memory buffer.
inline void StartMem(stbi__context* s, const uint8_t* buffer, int len)
{
    s->io.read = 0;
    s->read_from_callbacks = 0;
    s->img_buffer = s->img_buffer_original = (uint8_t*)buffer;
    s->img_buffer_end = (uint8_t*)buffer + len;
}

// stbi_load_from_memory
uint8_t* stbi_load_from_memory_CreationClubMenu(const uint8_t* buffer, int len, int* x, int* y, int* comp, int req_comp)
{
    stbi__context s;
    StartMem(&s, buffer, len);
    return stbi_load_flip_CreationClubMenu(&s, x, y, comp, req_comp);
}
}   // namespace ns_stbi_load_from_memory_CreationClubMenu

// @f4 0x140b46fe0  sdk/stb/stb_image.h:908
namespace ns_stbi_image_free_CreationClubMenu {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// stbi_image_free: releases an image returned by the loader (STBI_FREE is the game heap).  src: stb_image (public domain library)
void stbi_image_free_CreationClubMenu(void* retval_from_stbi_load)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, retval_from_stbi_load, false);
}
}   // namespace ns_stbi_image_free_CreationClubMenu

// @f4 0x140b47030  sdk/stb/stb_image.h:3832
namespace ns_stbi_zlib_decode_malloc_guesssize_headerflag_CreationClubMenu {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* initState);

inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}


int stbi_parse_zlib_CreationClubMenu(stbi__zbuf* a, int parse_header);

// src: reasoned
char* stbi_zlib_decode_malloc_guesssize_headerflag_CreationClubMenu(const char* buffer, int len, int initial_size, int* outlen, int parse_header)
{
    stbi__zbuf a;
    char* p = (char*)GetMemoryManager().Allocate((size_t)initial_size, 0, false);
    if (p == 0) return 0;
    a.zbuffer = (unsigned char*)buffer;
    a.zbuffer_end = (unsigned char*)buffer + len;
    a.zout_start = p;
    a.zout = p;
    a.zout_end = p + initial_size;
    a.z_expandable = 1;
    if (stbi_parse_zlib_CreationClubMenu(&a, parse_header)) {
        if (outlen) *outlen = (int)(a.zout - a.zout_start);
        return a.zout_start;
    }
    GetMemoryManager().Deallocate(a.zout_start, false);
    return 0;
}
}   // namespace ns_stbi_zlib_decode_malloc_guesssize_headerflag_CreationClubMenu

// @f4 0x140b47140  sdk/stb/stb_image.h:1200
namespace ns_stbi_refill_buffer_CreationClubMenu {
// stbi__refill_buffer: reads the next block from the callbacks; at end of input, supplies a single zero byte.
void stbi_refill_buffer_CreationClubMenu(stbi__context* s)
{
    int n = (s->io.read)(s->io_user_data, (char*)s->buffer_start, s->buflen);
    if (n == 0)
    {
        s->read_from_callbacks = 0;
        s->img_buffer = s->buffer_start;
        s->img_buffer_end = s->buffer_start + 1;
        *s->img_buffer = 0;
    }
    else
    {
        s->img_buffer = s->buffer_start;
        s->img_buffer_end = s->buffer_start + n;
    }
}
}   // namespace ns_stbi_refill_buffer_CreationClubMenu

// @f4 0x140b47200  sdk/stb/stb_image.h:4488
namespace ns_stbi_png_test_CreationClubMenu {
int stbi_check_png_header_CreationClubMenu(stbi__context* s);  // stbi__check_png_header

// stbi__rewind: back to the start of the input.
inline void Rewind(stbi__context* s)
{
    s->img_buffer = s->img_buffer_original;
}

// stbi__png_test: whether the input starts with a PNG signature (the input is rewound either way).
int stbi_png_test_CreationClubMenu(stbi__context* s)
{
    int r = stbi_check_png_header_CreationClubMenu(s);
    Rewind(s);
    return r;
}
}   // namespace ns_stbi_png_test_CreationClubMenu

// @f4 0x140b47230  sdk/stb/stb_image.h:4481
namespace ns_stbi_png_load_CreationClubMenu {
uint8_t* stbi_do_png_CreationClubMenu(stbi__png* p, int* x, int* y, int* comp, int req_comp);  // stbi__do_png

// stbi__png_load
uint8_t* stbi_png_load_CreationClubMenu(stbi__context* s, int* x, int* y, int* comp, int req_comp)
{
    stbi__png p;
    p.s = s;
    return stbi_do_png_CreationClubMenu(&p, x, y, comp, req_comp);
}
}   // namespace ns_stbi_png_load_CreationClubMenu

// @f4 0x140b47270  sdk/stb/stb_image.h:888
namespace ns_stbi_malloc_CreationClubMenu {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// stbi__malloc: allocates from the game heap (STBI_MALLOC).  src: stb_image (public domain library)
void* stbi_malloc_CreationClubMenu(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}
}   // namespace ns_stbi_malloc_CreationClubMenu

// @f4 0x140b472c0  sdk/stb/stb_image.h:928
namespace ns_stbi_load_main_CreationClubMenu {
extern const char* stbi_g_failure_reason_CreationClubMenu;  // stbi__g_failure_reason

int stbi_check_png_header_CreationClubMenu(stbi__context* s);                                                       // stbi__check_png_header
uint8_t* stbi_do_png_CreationClubMenu(stbi__png* p, int* x, int* y, int* comp, int req_comp);             // stbi__do_png

// stbi__rewind: back to the start of the input.
inline void Rewind(stbi__context* s)
{
    s->img_buffer = s->img_buffer_original;
}

// stbi__png_test: whether the input starts with a PNG signature (the input is rewound either way).
inline int PngTest(stbi__context* s)
{
    int r = stbi_check_png_header_CreationClubMenu(s);
    Rewind(s);
    return r;
}

// stbi__png_load
inline uint8_t* PngLoad(stbi__context* s, int* x, int* y, int* comp, int req_comp)
{
    stbi__png p;
    p.s = s;
    return stbi_do_png_CreationClubMenu(&p, x, y, comp, req_comp);
}

// stbi__load_main (PNG only): decodes the image, or fails with "unknown image type".
uint8_t* stbi_load_main_CreationClubMenu(stbi__context* s, int* x, int* y, int* comp, int req_comp)
{
    if (PngTest(s))
        return PngLoad(s, x, y, comp, req_comp);
    stbi_g_failure_reason_CreationClubMenu = "unknown image type";
    return 0;
}
}   // namespace ns_stbi_load_main_CreationClubMenu

// @f4 0x140b47350  sdk/stb/stb_image.h:968
namespace ns_stbi_load_flip_CreationClubMenu {
extern int stbi_vertically_flip_on_load_CreationClubMenu;  // stbi__vertically_flip_on_load

uint8_t* stbi_load_main_CreationClubMenu(stbi__context* s, int* x, int* y, int* comp, int req_comp);  // stbi__load_main

// stbi__load_flip: loads the image, flipping it vertically when that option is set.
uint8_t* stbi_load_flip_CreationClubMenu(stbi__context* s, int* x, int* y, int* comp, int req_comp)
{
    uint8_t* result = stbi_load_main_CreationClubMenu(s, x, y, comp, req_comp);

    if (stbi_vertically_flip_on_load_CreationClubMenu && result != 0)
    {
        int w = *x, h = *y;
        int depth = req_comp ? req_comp : *comp;
        int row, col, z;
        uint8_t temp;

        for (row = 0; row < (h >> 1); row++)
        {
            for (col = 0; col < w; col++)
            {
                for (z = 0; z < depth; z++)
                {
                    temp = result[(row * w + col) * depth + z];
                    result[(row * w + col) * depth + z] = result[((h - row - 1) * w + col) * depth + z];
                    result[((h - row - 1) * w + col) * depth + z] = temp;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_stbi_load_flip_CreationClubMenu

// @f4 0x140b47440  sdk/stb/stb_image.h:1216
namespace ns_stbi_get8_CreationClubMenu {
void stbi_refill_buffer_CreationClubMenu(stbi__context* s);  // stbi__refill_buffer

// stbi__get8: the next input byte, or 0 past the end.
uint8_t stbi_get8_CreationClubMenu(stbi__context* s)
{
    if (s->img_buffer < s->img_buffer_end)
        return *s->img_buffer++;
    if (s->read_from_callbacks)
    {
        stbi_refill_buffer_CreationClubMenu(s);
        return *s->img_buffer++;
    }
    return 0;
}
}   // namespace ns_stbi_get8_CreationClubMenu

// @f4 0x140b474a0  sdk/stb/stb_image.h:1239
namespace ns_stbi_skip_CreationClubMenu {
// stbi__skip: skips n input bytes (to the end when n is negative).
void stbi_skip_CreationClubMenu(stbi__context* s, int n)
{
    if (n < 0)
    {
        s->img_buffer = s->img_buffer_end;
        return;
    }
    if (s->io.read)
    {
        int blen = (int)(s->img_buffer_end - s->img_buffer);
        if (blen < n)
        {
            s->img_buffer = s->img_buffer_end;
            (s->io.skip)(s->io_user_data, n - blen);
            return;
        }
    }
    s->img_buffer += n;
}
}   // namespace ns_stbi_skip_CreationClubMenu

// @f4 0x140b47500  sdk/stb/stb_image.h:1256
namespace ns_stbi_getn_CreationClubMenu {
// stbi__getn: reads n bytes into buffer; returns whether all of them were available.
int stbi_getn_CreationClubMenu(stbi__context* s, uint8_t* buffer, int n)
{
    if (s->io.read)
    {
        int blen = (int)(s->img_buffer_end - s->img_buffer);
        if (blen < n)
        {
            int res, count;
            memcpy(buffer, s->img_buffer, blen);
            count = (s->io.read)(s->io_user_data, (char*)buffer + blen, n - blen);
            res = (count == (n - blen));
            s->img_buffer = s->img_buffer_end;
            return res;
        }
    }
    if (s->img_buffer + n <= s->img_buffer_end)
    {
        memcpy(buffer, s->img_buffer, n);
        s->img_buffer += n;
        return 1;
    }
    else
        return 0;
}
}   // namespace ns_stbi_getn_CreationClubMenu

// @f4 0x140b475d0  sdk/stb/stb_image.h:1280
namespace ns_stbi_get16be_CreationClubMenu {
void stbi_refill_buffer_CreationClubMenu(stbi__context* s);  // stbi__refill_buffer

// stbi__get8 (stbi_inline): the next input byte, or 0 past the end.
__forceinline uint8_t Get8(stbi__context* s)
{
    if (s->img_buffer < s->img_buffer_end)
        return *s->img_buffer++;
    if (s->read_from_callbacks)
    {
        stbi_refill_buffer_CreationClubMenu(s);
        return *s->img_buffer++;
    }
    return 0;
}

// stbi__get16be: a big-endian 16-bit value.
int stbi_get16be_CreationClubMenu(stbi__context* s)
{
    int z = Get8(s);
    return (z << 8) + Get8(s);
}
}   // namespace ns_stbi_get16be_CreationClubMenu

// @f4 0x140b47690  sdk/stb/stb_image.h:1286
namespace ns_stbi_get32be_CreationClubMenu {
struct stbi__context;

int stbi_get16be_CreationClubMenu(stbi__context* s);  // stbi__get16be

// stbi__get32be: a big-endian 32-bit value.  src: stb_image (public domain library)
uint32_t stbi_get32be_CreationClubMenu(stbi__context* s)
{
    uint32_t z = stbi_get16be_CreationClubMenu(s);
    return (z << 16) + stbi_get16be_CreationClubMenu(s);
}
}   // namespace ns_stbi_get32be_CreationClubMenu

// @f4 0x140b476f0  sdk/stb/stb_image.h:1323
namespace ns_stbi_convert_format_CreationClubMenu {
// src: stb_image (public domain / MIT, Sean Barrett), stbi_convert_format_CreationClubMenu: converts
// an 8-bit image between 1-4 channels, using the game's memory manager.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern const char* stbi_g_failure_reason_CreationClubMenu;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

static inline void* stbi_malloc(uint64_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

static inline void stbi_free(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(memory, false);
}

static inline uint8_t compute_y(int r, int g, int b)
{
    return (uint8_t)(((r * 77) + (g * 150) + (29 * b)) >> 8);
}

uint8_t* stbi_convert_format_CreationClubMenu(uint8_t* data, int img_n, int req_comp, unsigned int x, unsigned int y)
{
    int i, j;
    uint8_t* good;

    if (req_comp == img_n)
        return data;

    good = (uint8_t*)stbi_malloc(req_comp * x * y);
    if (good == 0) {
        stbi_free(data);
        stbi_g_failure_reason_CreationClubMenu = "outofmem";
        return 0;
    }

    for (j = 0; j < (int)y; ++j) {
        uint8_t* src = data + j * x * img_n;
        uint8_t* dest = good + j * x * req_comp;

        switch (img_n * 8 + req_comp) {
        case 1 * 8 + 2:
            for (i = x - 1; i >= 0; --i, src += 1, dest += 2) dest[0] = src[0], dest[1] = 255;
            break;
        case 1 * 8 + 3:
            for (i = x - 1; i >= 0; --i, src += 1, dest += 3) dest[0] = dest[1] = dest[2] = src[0];
            break;
        case 1 * 8 + 4:
            for (i = x - 1; i >= 0; --i, src += 1, dest += 4) dest[0] = dest[1] = dest[2] = src[0], dest[3] = 255;
            break;
        case 2 * 8 + 1:
            for (i = x - 1; i >= 0; --i, src += 2, dest += 1) dest[0] = src[0];
            break;
        case 2 * 8 + 3:
            for (i = x - 1; i >= 0; --i, src += 2, dest += 3) dest[0] = dest[1] = dest[2] = src[0];
            break;
        case 2 * 8 + 4:
            for (i = x - 1; i >= 0; --i, src += 2, dest += 4) dest[0] = dest[1] = dest[2] = src[0], dest[3] = src[1];
            break;
        case 3 * 8 + 4:
            for (i = x - 1; i >= 0; --i, src += 3, dest += 4) dest[0] = src[0], dest[1] = src[1], dest[2] = src[2], dest[3] = 255;
            break;
        case 3 * 8 + 1:
            for (i = x - 1; i >= 0; --i, src += 3, dest += 1) dest[0] = compute_y(src[0], src[1], src[2]);
            break;
        case 3 * 8 + 2:
            for (i = x - 1; i >= 0; --i, src += 3, dest += 2) dest[0] = compute_y(src[0], src[1], src[2]), dest[1] = 255;
            break;
        case 4 * 8 + 1:
            for (i = x - 1; i >= 0; --i, src += 4, dest += 1) dest[0] = compute_y(src[0], src[1], src[2]);
            break;
        case 4 * 8 + 2:
            for (i = x - 1; i >= 0; --i, src += 4, dest += 2) dest[0] = compute_y(src[0], src[1], src[2]), dest[1] = src[3];
            break;
        case 4 * 8 + 3:
            for (i = x - 1; i >= 0; --i, src += 4, dest += 3) dest[0] = src[0], dest[1] = src[1], dest[2] = src[2];
            break;
        default:
            break;
        }
    }

    stbi_free(data);
    return good;
}
}   // namespace ns_stbi_convert_format_CreationClubMenu

// @f4 0x140b47c60  sdk/stb/stb_image.h:3473
namespace ns_stbi_zbuild_huffman_CreationClubMenu {

// stb_image zlib decoder state.  src: stb_image

extern const char* stbi_g_failure_reason_CreationClubMenu;  // stbi__g_failure_reason

// stbi__bitreverse16 (stbi_inline)
static inline int BitReverse16(int n)
{
    n = ((n & 0xAAAA) >> 1) | ((n & 0x5555) << 1);
    n = ((n & 0xCCCC) >> 2) | ((n & 0x3333) << 2);
    n = ((n & 0xF0F0) >> 4) | ((n & 0x0F0F) << 4);
    n = ((n & 0xFF00) >> 8) | ((n & 0x00FF) << 8);
    return n;
}

// stbi__bit_reverse (stbi_inline)
static inline int BitReverse(int v, int bits)
{
    return BitReverse16(v) >> (16 - bits);
}

// Records why decoding failed and returns 0.
inline int Fail(const char* reason)
{
    stbi_g_failure_reason_CreationClubMenu = reason;
    return 0;
}

// stbi__zbuild_huffman: builds the canonical Huffman table (and the 9-bit fast table) from code lengths.
int stbi_zbuild_huffman_CreationClubMenu(stbi__zhuffman* z, uint8_t* sizelist, int num)
{
    int i, k = 0;
    int code, next_code[16], sizes[17];

    // memset(sizes, 0, sizeof(sizes)) in stb; split in two so it is expanded inline here.
    memset(sizes, 0, 32);
    memset(sizes + 8, 0, 36);
    memset(z->fast, 0, sizeof(z->fast));
    for (i = 0; i < num; ++i)
        ++sizes[sizelist[i]];
    sizes[0] = 0;
    for (i = 1; i < 16; ++i)
        if (sizes[i] > (1 << i))
            return Fail("bad sizes");
    code = 0;
    for (i = 1; i < 16; ++i)
    {
        next_code[i] = code;
        z->firstcode[i] = (uint16_t)code;
        z->firstsymbol[i] = (uint16_t)k;
        code = (code + sizes[i]);
        if (sizes[i])
            if (code - 1 >= (1 << i))
                return Fail("bad codelengths");
        z->maxcode[i] = code << (16 - i);
        code <<= 1;
        k += sizes[i];
    }
    z->maxcode[16] = 0x10000;
    for (i = 0; i < num; ++i)
    {
        int s = sizelist[i];
        if (s)
        {
            int c = next_code[s] - z->firstcode[s] + z->firstsymbol[s];
            uint16_t fastv = (uint16_t)((s << 9) | i);
            z->size[c] = (uint8_t)s;
            z->value[c] = (uint16_t)i;
            if (s <= 9)
            {
                int j = BitReverse(next_code[s], s);
                while (j < (1 << 9))
                {
                    z->fast[j] = fastv;
                    j += (1 << s);
                }
            }
            ++next_code[s];
        }
    }
    return 1;
}
}   // namespace ns_stbi_zbuild_huffman_CreationClubMenu

// @f4 0x140b47fc0  sdk/stb/stb_image.h:3565
namespace ns_stbi_zhuffman_decode_slowpath_CreationClubMenu {


// stbi__bitreverse16 (stbi_inline)
__forceinline int BitReverse16(int n)
{
    n = ((n & 0xAAAA) >> 1) | ((n & 0x5555) << 1);
    n = ((n & 0xCCCC) >> 2) | ((n & 0x3333) << 2);
    n = ((n & 0xF0F0) >> 4) | ((n & 0x0F0F) << 4);
    n = ((n & 0xFF00) >> 8) | ((n & 0x00FF) << 8);
    return n;
}

// stbi__bit_reverse (stbi_inline)
__forceinline int BitReverse(int v, int bits)
{
    return BitReverse16(v) >> (16 - bits);
}

// stbi__zhuffman_decode_slowpath: decodes a code longer than the fast table covers.
int stbi_zhuffman_decode_slowpath_CreationClubMenu(stbi__zbuf* a, stbi__zhuffman* z)
{
    int b, s, k;
    k = BitReverse(a->code_buffer, 16);
    for (s = 9 + 1;; ++s)
        if (k < z->maxcode[s])
            break;
    if (s == 16)
        return -1;
    b = (k >> (16 - s)) - z->firstcode[s] + z->firstsymbol[s];
    a->code_buffer >>= s;
    a->num_bits -= s;
    return z->value[b];
}
}   // namespace ns_stbi_zhuffman_decode_slowpath_CreationClubMenu

// @f4 0x140b48130  sdk/stb/stb_image.h:3597
namespace ns_stbi_zexpand_CreationClubMenu {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern const char* stbi_g_failure_reason_CreationClubMenu;  // stbi__g_failure_reason

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Reallocate_uint(MemoryManager* manager, void* memory, size_t size, uint32_t alignment, bool aligned);

// Resizes a game-heap block, setting the heap up first if needed (STBI_REALLOC).
inline void* GameHeapRealloc(void* memory, size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Reallocate_uint(&MemoryManager_Instance_cbuffer, memory, size, 0, false);
}


// stbi__zexpand: makes room for n more output bytes, doubling the buffer as needed.
int stbi_zexpand_CreationClubMenu(stbi__zbuf* z, char* zout, int n)
{
    char* q;
    int cur, limit;
    z->zout = zout;
    if (!z->z_expandable)
    {
        stbi_g_failure_reason_CreationClubMenu = "output buffer limit";
        return 0;
    }
    cur = (int)(z->zout - z->zout_start);
    limit = (int)(z->zout_end - z->zout_start);
    while (cur + n > limit)
        limit *= 2;
    q = (char*)GameHeapRealloc(z->zout_start, limit);
    if (q == 0)
    {
        stbi_g_failure_reason_CreationClubMenu = "outofmem";
        return 0;
    }
    z->zout_start = q;
    z->zout = q + cur;
    z->zout_end = q + limit;
    return 1;
}
}   // namespace ns_stbi_zexpand_CreationClubMenu

// @f4 0x140b48230  sdk/stb/stb_image.h:3629
namespace ns_stbi_parse_huffman_block_CreationClubMenu {


extern const char* stbi_g_failure_reason_CreationClubMenu;  // stbi__g_failure_reason
extern int stbi_zlength_base_CreationClubMenu[31];      // stbi__zlength_base
extern int stbi_zlength_extra_CreationClubMenu[31];      // stbi__zlength_extra
extern int stbi_zdist_base_CreationClubMenu[32];      // stbi__zdist_base
extern int stbi_zdist_extra_CreationClubMenu[32];      // stbi__zdist_extra

int stbi_zhuffman_decode_slowpath_CreationClubMenu(stbi__zbuf* a, stbi__zhuffman* z);   // stbi__zhuffman_decode_slowpath
int stbi_zexpand_CreationClubMenu(stbi__zbuf* z, char* zout, int n);  // stbi__zexpand

// stbi__zget8 (stbi_inline)
__forceinline uint8_t ZGet8(stbi__zbuf* z)
{
    if (z->zbuffer >= z->zbuffer_end)
        return 0;
    return *z->zbuffer++;
}

// stbi__fill_bits
static void FillBits(stbi__zbuf* z)
{
    do
    {
        z->code_buffer |= (uint32_t)ZGet8(z) << z->num_bits;
        z->num_bits += 8;
    } while (z->num_bits <= 24);
}

// stbi__zreceive (stbi_inline)
__forceinline uint32_t ZReceive(stbi__zbuf* z, int n)
{
    uint32_t k;
    if (z->num_bits < n)
        FillBits(z);
    k = z->code_buffer & ((1 << n) - 1);
    z->code_buffer >>= n;
    z->num_bits -= n;
    return k;
}

// stbi__zhuffman_decode (stbi_inline)
__forceinline int ZHuffmanDecode(stbi__zbuf* a, stbi__zhuffman* z)
{
    int b, s;
    if (a->num_bits < 16)
        FillBits(a);
    b = z->fast[a->code_buffer & ((1 << 9) - 1)];
    if (b)
    {
        s = b >> 9;
        a->code_buffer >>= s;
        a->num_bits -= s;
        return b & 511;
    }
    return stbi_zhuffman_decode_slowpath_CreationClubMenu(a, z);
}

// Records why decoding failed and returns 0.
inline int Fail(const char* reason)
{
    stbi_g_failure_reason_CreationClubMenu = reason;
    return 0;
}

// stbi__parse_huffman_block: decodes one Huffman-coded deflate block into the output.
int stbi_parse_huffman_block_CreationClubMenu(stbi__zbuf* a)
{
    char* zout = a->zout;
    for (;;)
    {
        int z = ZHuffmanDecode(a, &a->z_length);
        if (z < 256)
        {
            if (z < 0)
                return Fail("bad huffman code");
            if (zout >= a->zout_end)
            {
                if (!stbi_zexpand_CreationClubMenu(a, zout, 1))
                    return 0;
                zout = a->zout;
            }
            *zout++ = (char)z;
        }
        else
        {
            uint8_t* p;
            int len, dist;
            if (z == 256)
            {
                a->zout = zout;
                return 1;
            }
            z -= 257;
            len = stbi_zlength_base_CreationClubMenu[z];
            if (stbi_zlength_extra_CreationClubMenu[z])
                len += ZReceive(a, stbi_zlength_extra_CreationClubMenu[z]);
            z = ZHuffmanDecode(a, &a->z_distance);
            if (z < 0)
                return Fail("bad huffman code");
            dist = stbi_zdist_base_CreationClubMenu[z];
            if (stbi_zdist_extra_CreationClubMenu[z])
                dist += ZReceive(a, stbi_zdist_extra_CreationClubMenu[z]);
            if (zout - a->zout_start < dist)
                return Fail("bad dist");
            if (zout + len > a->zout_end)
            {
                if (!stbi_zexpand_CreationClubMenu(a, zout, len))
                    return 0;
                zout = a->zout;
            }
            p = (uint8_t*)(zout - dist);
            if (dist == 1)
            {
                uint8_t v = *p;
                if (len)
                {
                    do
                        *zout++ = v;
                    while (--len);
                }
            }
            else
            {
                if (len)
                {
                    do
                        *zout++ = *p++;
                    while (--len);
                }
            }
        }
    }
}
}   // namespace ns_stbi_parse_huffman_block_CreationClubMenu

// @f4 0x140b48550  sdk/stb/stb_image.h:3671
#pragma push_macro("STBI__ZFAST_BITS")
#pragma push_macro("STBI__ZFAST_MASK")
#pragma push_macro("stbi__err")
namespace ns_stbi_compute_huffman_codes_CreationClubMenu {
// stb_image's zlib decoder: reads the dynamic Huffman code lengths of a deflate block.
// src: the "bad codelengths" string in the executable; this is stb_image's stbi__compute_huffman_codes.

typedef unsigned char stbi_uc;
typedef unsigned short stbi__uint16;

#define STBI__ZFAST_BITS 9
#define STBI__ZFAST_MASK ((1 << STBI__ZFAST_BITS) - 1)



extern const char* stbi_g_failure_reason_CreationClubMenu;  // stbi__g_failure_reason
// length_dezigzag: { 16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15 }
extern stbi_uc length_dezigzag_CreationClubMenu[19];

int stbi_zbuild_huffman_CreationClubMenu(stbi__zhuffman* z, stbi_uc* sizelist, int num);  // stbi__zbuild_huffman
int stbi_zhuffman_decode_slowpath_CreationClubMenu(stbi__zbuf* a, stbi__zhuffman* z);               // stbi__zhuffman_decode_slowpath

static int stbi__err(const char* str)
{
    stbi_g_failure_reason_CreationClubMenu = str;
    return 0;
}

#define stbi__err(x, y) stbi__err(x)

__forceinline static stbi_uc stbi__zget8(stbi__zbuf* z)
{
    if (z->zbuffer >= z->zbuffer_end) return 0;
    return *z->zbuffer++;
}

static void stbi__fill_bits(stbi__zbuf* z)
{
    do {
        z->code_buffer |= (unsigned int)stbi__zget8(z) << z->num_bits;
        z->num_bits += 8;
    } while (z->num_bits <= 24);
}

__forceinline static unsigned int stbi__zreceive(stbi__zbuf* z, int n)
{
    unsigned int k;
    if (z->num_bits < n) stbi__fill_bits(z);
    k = z->code_buffer & ((1 << n) - 1);
    z->code_buffer >>= n;
    z->num_bits -= n;
    return k;
}

__forceinline static int stbi__zhuffman_decode(stbi__zbuf* a, stbi__zhuffman* z)
{
    int b, s;
    if (a->num_bits < 16) stbi__fill_bits(a);
    b = z->fast[a->code_buffer & STBI__ZFAST_MASK];
    if (b) {
        s = b >> 9;
        a->code_buffer >>= s;
        a->num_bits -= s;
        return b & 511;
    }
    return stbi_zhuffman_decode_slowpath_CreationClubMenu(a, z);
}

int stbi_compute_huffman_codes_CreationClubMenu(stbi__zbuf* a)
{
    stbi__zhuffman z_codelength;
    stbi_uc lencodes[286 + 32 + 137];  // padding for maximum single op
    stbi_uc codelength_sizes[19];
    int i, n;

    int hlit = stbi__zreceive(a, 5) + 257;
    int hdist = stbi__zreceive(a, 5) + 1;
    int hclen = stbi__zreceive(a, 4) + 4;

    memset(codelength_sizes, 0, sizeof(codelength_sizes));
    for (i = 0; i < hclen; ++i) {
        int s = stbi__zreceive(a, 3);
        codelength_sizes[length_dezigzag_CreationClubMenu[i]] = (stbi_uc)s;
    }
    if (!stbi_zbuild_huffman_CreationClubMenu(&z_codelength, codelength_sizes, 19)) return 0;

    n = 0;
    while (n < hlit + hdist) {
        int c = stbi__zhuffman_decode(a, &z_codelength);
        if (c >= 19 || c < 0) return stbi__err("bad codelengths", "Corrupt PNG");
        if (c < 16)
            lencodes[n++] = (stbi_uc)c;
        else if (c == 16) {
            c = stbi__zreceive(a, 2) + 3;
            memset(lencodes + n, lencodes[n - 1], c);
            n += c;
        } else if (c == 17) {
            c = stbi__zreceive(a, 3) + 3;
            memset(lencodes + n, 0, c);
            n += c;
        } else {
            c = stbi__zreceive(a, 7) + 11;
            memset(lencodes + n, 0, c);
            n += c;
        }
    }
    if (n != hlit + hdist) return stbi__err("bad codelengths", "Corrupt PNG");
    if (!stbi_zbuild_huffman_CreationClubMenu(&a->z_length, lencodes, hlit)) return 0;
    if (!stbi_zbuild_huffman_CreationClubMenu(&a->z_distance, lencodes + hlit, hdist)) return 0;
    return 1;
}
}   // namespace ns_stbi_compute_huffman_codes_CreationClubMenu
#pragma pop_macro("STBI__ZFAST_BITS")
#pragma pop_macro("STBI__ZFAST_MASK")
#pragma pop_macro("stbi__err")

// @f4 0x140b48980  sdk/stb/stb_image.h:3717
namespace ns_stbi_parse_uncomperssed_block_CreationClubMenu {

extern const char* stbi_g_failure_reason_CreationClubMenu;  // stbi__g_failure_reason

int stbi_zexpand_CreationClubMenu(stbi__zbuf* z, char* zout, int n);  // stbi__zexpand

// stbi__zget8 (stbi_inline): the next compressed byte, or 0 past the end.
__forceinline uint8_t ZGet8(stbi__zbuf* z)
{
    if (z->zbuffer >= z->zbuffer_end)
        return 0;
    return *z->zbuffer++;
}

// stbi__fill_bits: tops the bit buffer up to more than 24 bits.
static void FillBits(stbi__zbuf* z)
{
    do
    {
        z->code_buffer |= (uint32_t)ZGet8(z) << z->num_bits;
        z->num_bits += 8;
    } while (z->num_bits <= 24);
}

// stbi__zreceive (stbi_inline): takes the next n bits.
__forceinline uint32_t ZReceive(stbi__zbuf* z, int n)
{
    uint32_t k;
    if (z->num_bits < n)
        FillBits(z);
    k = z->code_buffer & ((1 << n) - 1);
    z->code_buffer >>= n;
    z->num_bits -= n;
    return k;
}

// Records why decoding failed and returns 0.
inline int Fail(const char* reason)
{
    stbi_g_failure_reason_CreationClubMenu = reason;
    return 0;
}

// stbi__parse_uncompressed_block: copies a stored deflate block to the output.
int stbi_parse_uncomperssed_block_CreationClubMenu(stbi__zbuf* a)
{
    uint8_t header[4];
    int len, nlen, k;
    if (a->num_bits & 7)
        ZReceive(a, a->num_bits & 7);
    k = 0;
    while (a->num_bits > 0)
    {
        header[k++] = (uint8_t)(a->code_buffer & 255);
        a->code_buffer >>= 8;
        a->num_bits -= 8;
    }
    while (k < 4)
        header[k++] = ZGet8(a);
    len = header[1] * 256 + header[0];
    nlen = header[3] * 256 + header[2];
    if (nlen != (len ^ 0xffff))
        return Fail("zlib corrupt");
    if (a->zbuffer + len > a->zbuffer_end)
        return Fail("read past buffer");
    if (a->zout + len > a->zout_end)
        if (!stbi_zexpand_CreationClubMenu(a, a->zout, len))
            return 0;
    memcpy(a->zout, a->zbuffer, len);
    a->zbuffer += len;
    a->zout += len;
    return 1;
}
}   // namespace ns_stbi_parse_uncomperssed_block_CreationClubMenu

// @f4 0x140b48b00  sdk/stb/stb_image.h:3746
namespace ns_stbi_parse_zlib_header_CreationClubMenu {

extern const char* stbi_g_failure_reason_CreationClubMenu;  // stbi__g_failure_reason

// stbi__zget8: the next compressed byte, or 0 past the end.
inline uint8_t ZGet8(stbi__zbuf* z)
{
    if (z->zbuffer >= z->zbuffer_end)
        return 0;
    return *z->zbuffer++;
}

// Records why decoding failed and returns 0.
inline int Fail(const char* reason)
{
    stbi_g_failure_reason_CreationClubMenu = reason;
    return 0;
}

// stbi__parse_zlib_header: checks the CMF/FLG pair of a zlib stream.
int stbi_parse_zlib_header_CreationClubMenu(stbi__zbuf* a)
{
    int cmf = ZGet8(a);
    int cm = cmf & 15;
    int flg = ZGet8(a);
    if ((cmf * 256 + flg) % 31 != 0)
        return Fail("bad zlib header");
    if (flg & 32)
        return Fail("no preset dict");
    if (cm != 8)
        return Fail("bad compression");
    return 1;
}
}   // namespace ns_stbi_parse_zlib_header_CreationClubMenu

// @f4 0x140b48bb0  sdk/stb/stb_image.h:3761
namespace ns_stbi_init_zdefaults_CreationClubMenu {
extern uint8_t stbi_zdefault_length_CreationClubMenu[288];  // stbi__zdefault_length
extern uint8_t stbi_zdefault_distance_CreationClubMenu[32];   // stbi__zdefault_distance

// stbi__init_zdefaults: code lengths of the fixed deflate Huffman tables.  src: stb_image (public domain library)
void stbi_init_zdefaults_CreationClubMenu()
{
    int i;
    for (i = 0; i <= 143; ++i) stbi_zdefault_length_CreationClubMenu[i] = 8;
    for (; i <= 255; ++i) stbi_zdefault_length_CreationClubMenu[i] = 9;
    for (; i <= 279; ++i) stbi_zdefault_length_CreationClubMenu[i] = 7;
    for (; i <= 287; ++i) stbi_zdefault_length_CreationClubMenu[i] = 8;

    for (i = 0; i <= 31; ++i) stbi_zdefault_distance_CreationClubMenu[i] = 5;
}
}   // namespace ns_stbi_init_zdefaults_CreationClubMenu

// @f4 0x140b48c70  sdk/stb/stb_image.h:3772
namespace ns_stbi_parse_zlib_CreationClubMenu {


extern uint8_t stbi_zdefault_length_CreationClubMenu[288];  // stbi__zdefault_length
extern uint8_t stbi_zdefault_distance_CreationClubMenu[32];   // stbi__zdefault_distance

int stbi_parse_zlib_header_CreationClubMenu(stbi__zbuf* a);                                         // stbi__parse_zlib_header
int stbi_parse_uncomperssed_block_CreationClubMenu(stbi__zbuf* a);                                         // stbi__parse_uncompressed_block
void stbi_init_zdefaults_CreationClubMenu();                                                     // stbi__init_zdefaults
int stbi_zbuild_huffman_CreationClubMenu(stbi__zhuffman* z, uint8_t* sizelist, int num);        // stbi__zbuild_huffman
int stbi_compute_huffman_codes_CreationClubMenu(stbi__zbuf* a);                                         // stbi__compute_huffman_codes
int stbi_parse_huffman_block_CreationClubMenu(stbi__zbuf* a);                                         // stbi__parse_huffman_block

// stbi__zget8 (stbi_inline)
__forceinline uint8_t ZGet8(stbi__zbuf* z)
{
    if (z->zbuffer >= z->zbuffer_end)
        return 0;
    return *z->zbuffer++;
}

// stbi__fill_bits
static void FillBits(stbi__zbuf* z)
{
    do
    {
        z->code_buffer |= (uint32_t)ZGet8(z) << z->num_bits;
        z->num_bits += 8;
    } while (z->num_bits <= 24);
}

// stbi__zreceive (stbi_inline)
__forceinline uint32_t ZReceive(stbi__zbuf* z, int n)
{
    uint32_t k;
    if (z->num_bits < n)
        FillBits(z);
    k = z->code_buffer & ((1 << n) - 1);
    z->code_buffer >>= n;
    z->num_bits -= n;
    return k;
}

// stbi__parse_zlib: inflates every deflate block of the stream.
int stbi_parse_zlib_CreationClubMenu(stbi__zbuf* a, int parse_header)
{
    int final, type;
    if (parse_header)
        if (!stbi_parse_zlib_header_CreationClubMenu(a))
            return 0;
    a->num_bits = 0;
    a->code_buffer = 0;
    do
    {
        final = ZReceive(a, 1);
        type = ZReceive(a, 2);
        if (type == 0)
        {
            if (!stbi_parse_uncomperssed_block_CreationClubMenu(a))
                return 0;
        }
        else if (type == 3)
        {
            return 0;
        }
        else
        {
            if (type == 1)
            {
                if (!stbi_zdefault_distance_CreationClubMenu[31])
                    stbi_init_zdefaults_CreationClubMenu();
                if (!stbi_zbuild_huffman_CreationClubMenu(&a->z_length, stbi_zdefault_length_CreationClubMenu, 288))
                    return 0;
                if (!stbi_zbuild_huffman_CreationClubMenu(&a->z_distance, stbi_zdefault_distance_CreationClubMenu, 32))
                    return 0;
            }
            else
            {
                if (!stbi_compute_huffman_codes_CreationClubMenu(a))
                    return 0;
            }
            if (!stbi_parse_huffman_block_CreationClubMenu(a))
                return 0;
        }
    } while (!final);
    return 1;
}
}   // namespace ns_stbi_parse_zlib_CreationClubMenu

// @f4 0x140b48e00  sdk/stb/stb_image.h:3904
namespace ns_stbi_get_chunk_header_CreationClubMenu {


int stbi_get16be_CreationClubMenu(stbi__context* s);  // stbi__get16be

// stbi__get32be: a big-endian 32-bit value.
static uint32_t Get32be(stbi__context* s)
{
    uint32_t z = stbi_get16be_CreationClubMenu(s);
    return (z << 16) + stbi_get16be_CreationClubMenu(s);
}

// stbi__get_chunk_header: reads a chunk's length and type.
stbi__pngchunk stbi_get_chunk_header_CreationClubMenu(stbi__context* s)
{
    stbi__pngchunk c;
    c.length = Get32be(s);
    c.type = Get32be(s);
    return c;
}
}   // namespace ns_stbi_get_chunk_header_CreationClubMenu

// @f4 0x140b48e60  sdk/stb/stb_image.h:3912
namespace ns_stbi_check_png_header_CreationClubMenu {

extern const char* stbi_g_failure_reason_CreationClubMenu;          // stbi__g_failure_reason
extern const uint8_t png_sig_CreationClubMenu[8];     // png_sig: 137 80 78 71 13 10 26 10

// stbi__refill_buffer: reads the next block from the callbacks; at end of input, supplies a single zero byte.
static void RefillBuffer(stbi__context* s)
{
    int n = (s->io.read)(s->io_user_data, (char*)s->buffer_start, s->buflen);
    if (n == 0)
    {
        s->read_from_callbacks = 0;
        s->img_buffer = s->buffer_start;
        s->img_buffer_end = s->buffer_start + 1;
        *s->img_buffer = 0;
    }
    else
    {
        s->img_buffer = s->buffer_start;
        s->img_buffer_end = s->buffer_start + n;
    }
}

// stbi__get8: the next input byte, or 0 past the end.
inline uint8_t Get8(stbi__context* s)
{
    if (s->img_buffer < s->img_buffer_end)
        return *s->img_buffer++;
    if (s->read_from_callbacks)
    {
        RefillBuffer(s);
        return *s->img_buffer++;
    }
    return 0;
}

// stbi__check_png_header: verifies the eight-byte PNG signature.
int stbi_check_png_header_CreationClubMenu(stbi__context* s)
{
    for (int i = 0; i < 8; ++i)
    {
        if (Get8(s) != png_sig_CreationClubMenu[i])
        {
            stbi_g_failure_reason_CreationClubMenu = "bad png sig";
            return 0;
        }
    }
    return 1;
}
}   // namespace ns_stbi_check_png_header_CreationClubMenu

// @f4 0x140b48f60  sdk/stb/stb_image.h:3948
// stbi__paeth: the PNG Paeth predictor.  src: stb_image (public domain library)
int stbi_paeth_CreationClubMenu(int a, int b, int c)
{
    int p = a + b - c;
    int pa = abs(p - a);
    int pb = abs(p - b);
    int pc = abs(p - c);
    if (pa <= pb && pa <= pc)
        return a;
    if (pb <= pc)
        return b;
    return c;
}

// @f4 0x140b48fd0  sdk/stb/stb_image.h:3962
namespace ns_stbi_create_png_image_raw_CreationClubMenu {
// src: stb_image by Sean Barrett (public domain / MIT licence), stbi__create_png_image_raw:
// undoes the PNG row filters into the output image, then expands 1/2/4-bit rows to bytes.
// The allocation goes through the game's memory manager.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern const char* stbi_g_failure_reason_CreationClubMenu;                 // stbi__g_failure_reason
extern unsigned char first_row_filter_CreationClubMenu[5];            // first_row_filter
extern unsigned char stbi_depth_scale_table_CreationClubMenu[9];            // stbi__depth_scale_table
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

typedef unsigned char stbi_uc;
typedef unsigned int stbi__uint32;

static inline void* stbi__malloc(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

static inline int stbi__err(const char* str)
{
    stbi_g_failure_reason_CreationClubMenu = str;
    return 0;
}



enum {
    STBI__F_none = 0,
    STBI__F_sub = 1,
    STBI__F_up = 2,
    STBI__F_avg = 3,
    STBI__F_paeth = 4,
    // synthetic filters used for first scanline to avoid needing a dummy row of 0s
    STBI__F_avg_first,
    STBI__F_paeth_first
};

static inline int stbi__paeth(int a, int b, int c)
{
    int p = a + b - c;
    int pa = abs(p - a);
    int pb = abs(p - b);
    int pc = abs(p - c);
    if (pa <= pb && pa <= pc) return a;
    if (pb <= pc) return b;
    return c;
}

static inline stbi_uc STBI__BYTECAST(int x) { return (stbi_uc) (x & 255); } // truncate int to byte without warnings

// src: PC_PDB_2019 0x140b48fd0
int stbi__create_png_image_raw(stbi__png* a, stbi_uc* raw, stbi__uint32 raw_len, int out_n, stbi__uint32 x, stbi__uint32 y, int depth, int color)
{
    stbi__context* s = a->s;
    stbi__uint32 i, j, stride = x * out_n;
    stbi__uint32 img_len, img_width_bytes;
    int k;
    int img_n = s->img_n; // copy it into a local for later

    a->out = (stbi_uc*) stbi__malloc(x * y * out_n); // extra bytes to write off the end into
    if (!a->out) return stbi__err("outofmem");

    img_width_bytes = (((img_n * x * depth) + 7) >> 3);
    img_len = (img_width_bytes + 1) * y;
    if (s->img_x == x && s->img_y == y) {
        if (raw_len != img_len) return stbi__err("not enough pixels");
    } else { // interlaced:
        if (raw_len < img_len) return stbi__err("not enough pixels");
    }

    for (j = 0; j < y; ++j) {
        stbi_uc* cur = a->out + stride * j;
        stbi_uc* prior = cur - stride;
        int filter = *raw++;
        int filter_bytes = img_n;
        int width = x;
        if (filter > 4)
            return stbi__err("invalid filter");

        if (depth < 8) {
            cur += x * out_n - img_width_bytes; // store output to the rightmost img_len bytes, so we can decode in place
            filter_bytes = 1;
            width = img_width_bytes;
        }

        // if first row, use special filter that doesn't sample previous row
        if (j == 0) filter = first_row_filter_CreationClubMenu[filter];

        // handle first byte explicitly
        for (k = 0; k < filter_bytes; ++k) {
            switch (filter) {
            case STBI__F_none       : cur[k] = raw[k]; break;
            case STBI__F_sub        : cur[k] = raw[k]; break;
            case STBI__F_up         : cur[k] = STBI__BYTECAST(raw[k] + prior[k]); break;
            case STBI__F_avg        : cur[k] = STBI__BYTECAST(raw[k] + (prior[k] >> 1)); break;
            case STBI__F_paeth      : cur[k] = STBI__BYTECAST(raw[k] + stbi__paeth(0, prior[k], 0)); break;
            case STBI__F_avg_first  : cur[k] = raw[k]; break;
            case STBI__F_paeth_first: cur[k] = raw[k]; break;
            }
        }

        if (depth == 8) {
            if (img_n != out_n)
                cur[img_n] = 255; // first pixel
            raw += img_n;
            cur += out_n;
            prior += out_n;
        } else {
            raw += 1;
            cur += 1;
            prior += 1;
        }

        // this is a little gross, so that we don't switch per-pixel or per-component
        if (depth < 8 || img_n == out_n) {
            int nk = (width - 1) * img_n;
            switch (filter) {
            // "none" filter turns into a memcpy here; make that explicit.
            case STBI__F_none:         memcpy(cur, raw, nk); break;
            case STBI__F_sub: for (k = 0; k < nk; ++k) cur[k] = STBI__BYTECAST(raw[k] + cur[k - filter_bytes]); break;
            case STBI__F_up: for (k = 0; k < nk; ++k) cur[k] = STBI__BYTECAST(raw[k] + prior[k]); break;
            case STBI__F_avg: for (k = 0; k < nk; ++k) cur[k] = STBI__BYTECAST(raw[k] + ((prior[k] + cur[k - filter_bytes]) >> 1)); break;
            case STBI__F_paeth: for (k = 0; k < nk; ++k) cur[k] = STBI__BYTECAST(raw[k] + stbi__paeth(cur[k - filter_bytes], prior[k], prior[k - filter_bytes])); break;
            case STBI__F_avg_first: for (k = 0; k < nk; ++k) cur[k] = STBI__BYTECAST(raw[k] + (cur[k - filter_bytes] >> 1)); break;
            case STBI__F_paeth_first: for (k = 0; k < nk; ++k) cur[k] = STBI__BYTECAST(raw[k] + stbi__paeth(cur[k - filter_bytes], 0, 0)); break;
            }
            raw += nk;
        } else {
            switch (filter) {
            case STBI__F_none:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k) cur[k] = raw[k]; break;
            case STBI__F_sub:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k) cur[k] = STBI__BYTECAST(raw[k] + cur[k - out_n]); break;
            case STBI__F_up:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k) cur[k] = STBI__BYTECAST(raw[k] + prior[k]); break;
            case STBI__F_avg:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k) cur[k] = STBI__BYTECAST(raw[k] + ((prior[k] + cur[k - out_n]) >> 1)); break;
            case STBI__F_paeth:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k) cur[k] = STBI__BYTECAST(raw[k] + stbi__paeth(cur[k - out_n], prior[k], prior[k - out_n])); break;
            case STBI__F_avg_first:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k) cur[k] = STBI__BYTECAST(raw[k] + (cur[k - out_n] >> 1)); break;
            case STBI__F_paeth_first:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k) cur[k] = STBI__BYTECAST(raw[k] + stbi__paeth(cur[k - out_n], 0, 0)); break;
            }
        }
    }

    // we make a separate pass to expand bits to pixels; for performance,
    // this could run two scanlines behind the above code, so it won't
    // intefere with filtering but will still be in the cache.
    if (depth < 8) {
        for (j = 0; j < y; ++j) {
            stbi_uc* cur = a->out + stride * j;
            stbi_uc* in  = a->out + stride * j + x * out_n - img_width_bytes;
            // unpack 1/2/4-bit into a 8-bit buffer. allows us to keep the common 8-bit path optimal at minimal cost for 1/2/4-bit
            // png guarante byte alignment, if width is not multiple of 8/4/2 we'll decode dummy trailing data that will be skipped in the later loop
            stbi_uc scale = (color == 0) ? stbi_depth_scale_table_CreationClubMenu[depth] : 1; // scale grayscale values to 0..255 range

            // note that the final byte might overshoot and write more data than desired.
            // we can allocate enough data that this never writes out of memory, but it
            // could also overwrite the next scanline. can it overwrite non-empty data
            // on the next scanline? yes, consider 1-pixel-wide scanlines with 1-bit-per-pixel.
            // so we need to explicitly clamp the final ones

            if (depth == 4) {
                for (k = x * img_n; k >= 2; k -= 2, ++in) {
                    *cur++ = scale * ((*in >> 4)       );
                    *cur++ = scale * ((*in     ) & 0x0f);
                }
                if (k > 0) *cur++ = scale * ((*in >> 4)       );
            } else if (depth == 2) {
                for (k = x * img_n; k >= 4; k -= 4, ++in) {
                    *cur++ = scale * ((*in >> 6)       );
                    *cur++ = scale * ((*in >> 4) & 0x03);
                    *cur++ = scale * ((*in >> 2) & 0x03);
                    *cur++ = scale * ((*in     ) & 0x03);
                }
                if (k > 0) *cur++ = scale * ((*in >> 6)       );
                if (k > 1) *cur++ = scale * ((*in >> 4) & 0x03);
                if (k > 2) *cur++ = scale * ((*in >> 2) & 0x03);
            } else if (depth == 1) {
                for (k = x * img_n; k >= 8; k -= 8, ++in) {
                    *cur++ = scale * ((*in >> 7)       );
                    *cur++ = scale * ((*in >> 6) & 0x01);
                    *cur++ = scale * ((*in >> 5) & 0x01);
                    *cur++ = scale * ((*in >> 4) & 0x01);
                    *cur++ = scale * ((*in >> 3) & 0x01);
                    *cur++ = scale * ((*in >> 2) & 0x01);
                    *cur++ = scale * ((*in >> 1) & 0x01);
                    *cur++ = scale * ((*in     ) & 0x01);
                }
                if (k > 0) *cur++ = scale * ((*in >> 7)       );
                if (k > 1) *cur++ = scale * ((*in >> 6) & 0x01);
                if (k > 2) *cur++ = scale * ((*in >> 5) & 0x01);
                if (k > 3) *cur++ = scale * ((*in >> 4) & 0x01);
                if (k > 4) *cur++ = scale * ((*in >> 3) & 0x01);
                if (k > 5) *cur++ = scale * ((*in >> 2) & 0x01);
                if (k > 6) *cur++ = scale * ((*in >> 1) & 0x01);
            }
            if (img_n != out_n) {
                // insert alpha = 255
                stbi_uc* cur = a->out + stride * j;
                int i;
                if (img_n == 1) {
                    for (i = x - 1; i >= 0; --i) {
                        cur[i * 2 + 1] = 255;
                        cur[i * 2 + 0] = cur[i];
                    }
                } else {
                    for (i = x - 1; i >= 0; --i) {
                        cur[i * 4 + 3] = 255;
                        cur[i * 4 + 2] = cur[i * 3 + 2];
                        cur[i * 4 + 1] = cur[i * 3 + 1];
                        cur[i * 4 + 0] = cur[i * 3 + 0];
                    }
                }
            }
        }
    }

    return 1;
}
}   // namespace ns_stbi_create_png_image_raw_CreationClubMenu

// @f4 0x140b49d10  sdk/stb/stb_image.h:4140
namespace ns_stbi_create_png_image_CreationClubMenu {
struct ImageHeader {
    unsigned int width;
    unsigned int height;
    int bitsPerPixel;
};

struct Image {
    ImageHeader* header;
    uint8_t field_08[16];
    uint8_t* pixels;
};

struct HeapManager;

extern int MemoryManager_Instance_uiinitFence;
extern HeapManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(HeapManager* heap, int* initState);
void* MemoryManager_Allocate(HeapManager* heap, size_t size, unsigned int alignment, bool flag);
void MemoryManager_Deallocate(HeapManager* heap, void* memory, int alignment);
int stbi_create_png_image_raw_CreationClubMenu(Image* image, uint8_t* source, int remaining, int elementSize, int columns, int rows, int param5, int param6);

static inline void* AllocMemory(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

static inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Interlaced image: decode seven passes and scatter each into the full-size buffer.
int stbi_create_png_image_CreationClubMenu(Image* a, uint8_t* image_data, int image_data_len, int out_n, int depth, int color, int interlaced)
{
    if (interlaced == 0)
        return stbi_create_png_image_raw_CreationClubMenu(a, image_data, image_data_len, out_n, a->header->width, a->header->height, depth, color);

    size_t totalSize = a->header->height * a->header->width * out_n;
    uint8_t* buffer = static_cast<uint8_t*>(AllocMemory(totalSize));

    for (int pass = 0; pass < 7; ++pass) {
        const int xorig[7] = { 0, 4, 0, 2, 0, 1, 0 };
        const int yorig[7] = { 0, 0, 4, 0, 2, 0, 1 };
        const int xspc[7] = { 8, 8, 4, 4, 2, 2, 1 };
        const int yspc[7] = { 8, 8, 8, 4, 4, 2, 2 };

        int columns = (a->header->width - xorig[pass] + xspc[pass] - 1) / xspc[pass];
        int rows = (a->header->height - yorig[pass] + yspc[pass] - 1) / yspc[pass];
        if (columns && rows) {
            unsigned int passSize = (((a->header->bitsPerPixel * columns * depth + 7) >> 3) + 1) * rows;
            if (!stbi_create_png_image_raw_CreationClubMenu(a, image_data, image_data_len, out_n, columns, rows, depth, color)) {
                FreeMemory(buffer);
                return 0;
            }

            for (int row = 0; row < rows; ++row) {
                for (int column = 0; column < columns; ++column) {
                    memcpy(
                        buffer + (row * yspc[pass] + yorig[pass]) * a->header->width * out_n + (column * xspc[pass] + xorig[pass]) * out_n,
                        a->pixels + (row * columns + column) * out_n,
                        out_n);
                }
            }

            FreeMemory(a->pixels);
            image_data += passSize;
            image_data_len -= passSize;
        }
    }
    a->pixels = buffer;
    return 1;
}
}   // namespace ns_stbi_create_png_image_CreationClubMenu

// @f4 0x140b4a0c0  sdk/stb/stb_image.h:4182
namespace ns_stbi_compute_transparency_CreationClubMenu {
// stbi__compute_transparency: clears alpha where the pixel equals the tRNS colour tc.
int stbi_compute_transparency_CreationClubMenu(stbi__png* z, uint8_t tc[3], int out_n)
{
    stbi__context* s = z->s;
    uint32_t i, pixel_count = s->img_x * s->img_y;
    uint8_t* p = z->out;

    if (out_n == 2)
    {
        for (i = 0; i < pixel_count; ++i)
        {
            p[1] = (p[0] == tc[0] ? 0 : 255);
            p += 2;
        }
    }
    else
    {
        for (i = 0; i < pixel_count; ++i)
        {
            if (p[0] == tc[0] && p[1] == tc[1] && p[2] == tc[2])
                p[3] = 0;
            p += 4;
        }
    }
    return 1;
}
}   // namespace ns_stbi_compute_transparency_CreationClubMenu

// @f4 0x140b4a140  sdk/stb/stb_image.h:4207
namespace ns_stbi_expand_png_palette_CreationClubMenu {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern const char* stbi_g_failure_reason_CreationClubMenu;  // stbi__g_failure_reason

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Allocates from the game heap, setting the heap up first if needed (STBI_MALLOC).
inline void* GameHeapAlloc(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Returns memory to the game heap, setting the heap up first if needed (STBI_FREE).
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}



// stbi__expand_png_palette: replaces the palette indices in out with 3- or 4-byte palette colours.
int stbi_expand_png_palette_CreationClubMenu(stbi__png* a, uint8_t* palette, int len, int pal_img_n)
{
    uint32_t i, pixel_count = a->s->img_x * a->s->img_y;
    uint8_t *p, *temp_out, *orig = a->out;

    p = (uint8_t*)GameHeapAlloc(pixel_count * pal_img_n);
    if (p == 0)
    {
        stbi_g_failure_reason_CreationClubMenu = "outofmem";
        return 0;
    }

    temp_out = p;

    if (pal_img_n == 3)
    {
        for (i = 0; i < pixel_count; ++i)
        {
            int n = orig[i] * 4;
            p[0] = palette[n];
            p[1] = palette[n + 1];
            p[2] = palette[n + 2];
            p += 3;
        }
    }
    else
    {
        for (i = 0; i < pixel_count; ++i)
        {
            int n = orig[i] * 4;
            p[0] = palette[n];
            p[1] = palette[n + 1];
            p[2] = palette[n + 2];
            p[3] = palette[n + 3];
            p += 4;
        }
    }
    GameHeapFree(a->out);
    a->out = temp_out;

    (void)len;

    return 1;
}
}   // namespace ns_stbi_expand_png_palette_CreationClubMenu

// @f4 0x140b4a2b0  sdk/stb/stb_image.h:4257
namespace ns_stbi_de_iphone_CreationClubMenu {
extern int stbi_unpremultiply_on_load_CreationClubMenu;  // stbi__unpremultiply_on_load

// stbi__de_iphone: turns Apple's BGR(A) PNGs into RGB(A), unpremultiplying alpha when asked.
void stbi_de_iphone_CreationClubMenu(stbi__png* z)
{
    stbi__context* s = z->s;
    uint32_t i, pixel_count = s->img_x * s->img_y;
    uint8_t* p = z->out;

    if (s->img_out_n == 3)
    {
        for (i = 0; i < pixel_count; ++i)
        {
            uint8_t t = p[0];
            p[0] = p[2];
            p[2] = t;
            p += 3;
        }
    }
    else
    {
        if (stbi_unpremultiply_on_load_CreationClubMenu)
        {
            for (i = 0; i < pixel_count; ++i)
            {
                uint8_t a = p[3];
                uint8_t t = p[0];
                if (a)
                {
                    p[0] = p[2] * 255 / a;
                    p[1] = p[1] * 255 / a;
                    p[2] = t * 255 / a;
                }
                else
                {
                    p[0] = p[2];
                    p[2] = t;
                }
                p += 4;
            }
        }
        else
        {
            for (i = 0; i < pixel_count; ++i)
            {
                uint8_t t = p[0];
                p[0] = p[2];
                p[2] = t;
                p += 4;
            }
        }
    }
}
}   // namespace ns_stbi_de_iphone_CreationClubMenu

// @f4 0x140b4a380  sdk/stb/stb_image.h:4301
namespace ns_stbi_parse_png_file_CreationClubMenu {
// PNG header and chunk parser from the image loader.
// src: stb_image (public domain), stbi__parse_png_file

typedef unsigned char stbi_uc;
typedef unsigned int stbi__uint32;




extern const char *stbi_g_failure_reason_CreationClubMenu;
extern int stbi_de_iphone_flag_CreationClubMenu;
extern const unsigned char stbi_depth_scale_table_CreationClubMenu[9];
extern char str_XXXX_PNG_chunk_not_known[];

void stbi_refill_buffer_CreationClubMenu(stbi__context *s);
unsigned int stbi_get16be_CreationClubMenu(stbi__context *s);
int stbi_getn_CreationClubMenu(stbi__context *s, stbi_uc *out, int len);
void stbi_skip_CreationClubMenu(stbi__context *s, int n);
int stbi_check_png_header_CreationClubMenu(stbi__context *s);
void *stbi_zlib_decode_malloc_guesssize_headerflag_CreationClubMenu(void *data, int len, int raw_len, int *out_len, int flag);
int stbi_create_png_image_CreationClubMenu(stbi__png *z, stbi_uc *expanded, stbi__uint32 raw_len, int out_n, int depth, int color, int interlace);
int stbi_compute_transparency_CreationClubMenu(stbi__png *z, stbi_uc *tc, int out_n);
int stbi_de_iphone_CreationClubMenu(stbi__png *z);
int stbi_expand_png_palette_CreationClubMenu(stbi__png *z, stbi_uc *palette, stbi__uint32 pal_len, int out_n);
void *ourRealloc(void *p, unsigned int size);
void ourFree_BGSProcedureRange(void *p);

static inline stbi__uint32 stbi__get16be(stbi__context *s)
{
    return stbi_get16be_CreationClubMenu(s);
}

static inline stbi__uint32 stbi__get32be(stbi__context *s)
{
    stbi__uint32 z = stbi__get16be(s);
    return (z << 16) + stbi__get16be(s);
}

static inline stbi__pngchunk stbi__get_chunk_header(stbi__context *s)
{
    stbi__pngchunk c;
    c.length = stbi__get32be(s);
    c.type = stbi__get32be(s);
    return c;
}

static inline void stbi__skip_local(stbi__context *s, int n)
{
    if (n < 0) {
        s->img_buffer = s->img_buffer_end;
        return;
    }
    if (s->io.read) {
        int blen = (int)(s->img_buffer_end - s->img_buffer);
        if (blen < n) {
            s->img_buffer = s->img_buffer_end;
            ((void (*)(void *, int))s->io.skip)(s->io_user_data, n - blen);
            return;
        }
    }
    s->img_buffer += n;
}

static inline int stbi__err(const char *str, const char *detail)
{
    stbi_g_failure_reason_CreationClubMenu = str;
    return 0;
}

int stbi_parse_png_file_CreationClubMenu(stbi__png *z, int scan, int req_comp)
{
    stbi_uc palette[1024], pal_img_n = 0;
    stbi_uc has_trans = 0, tc[3];
    stbi__uint32 ioff = 0, idata_limit = 0, i, pal_len = 0;
    int first = 1, k, interlace = 0, color = 0, depth = 0, is_iphone = 0;
    stbi__context *s = z->s;

    z->expanded = 0;
    z->idata = 0;
    z->out = 0;

    if (!stbi_check_png_header_CreationClubMenu(s)) return 0;

    if (scan == 1) return 1;

    for (;;) {
        stbi__pngchunk c = stbi__get_chunk_header(s);
        switch (c.type) {
        case 0x43674249u: // CgBI
            is_iphone = 1;
            stbi__skip_local(s, c.length);
            break;
        case 0x49484452u: { // IHDR
            int comp, filter;
            if (!first) return stbi__err("multiple IHDR", "Corrupt PNG");
            first = 0;
            if (c.length != 13) return stbi__err("bad IHDR len", "Corrupt PNG");
            s->img_x = stbi__get32be(s);
            if (s->img_x > (1u << 24)) return stbi__err("too large", "Very large image (corrupt?)");
            s->img_y = stbi__get32be(s);
            if (s->img_y > (1u << 24)) return stbi__err("too large", "Very large image (corrupt?)");
            {
                stbi_uc value;
                if (s->img_buffer < s->img_buffer_end) {
                    value = *s->img_buffer++;
                } else if (s->read_from_callbacks) {
                    stbi_refill_buffer_CreationClubMenu(s);
                    value = *s->img_buffer++;
                } else {
                    value = 0;
                }
                depth = value;
            }
            if (depth != 1 && depth != 2 && depth != 4 && depth != 8)
                return stbi__err("1/2/4/8-bit only", "PNG not supported: 1/2/4/8-bit only");
            {
                stbi_uc value;
                if (s->img_buffer < s->img_buffer_end) {
                    value = *s->img_buffer++;
                } else if (s->read_from_callbacks) {
                    stbi_refill_buffer_CreationClubMenu(s);
                    value = *s->img_buffer++;
                } else {
                    value = 0;
                }
                color = value;
            }
            if (color > 6) return stbi__err("bad ctype", "Corrupt PNG");
            if (color == 3) pal_img_n = 3;
            else if (color & 1) return stbi__err("bad ctype", "Corrupt PNG");
            {
                stbi_uc value;
                if (s->img_buffer < s->img_buffer_end) {
                    value = *s->img_buffer++;
                } else if (s->read_from_callbacks) {
                    stbi_refill_buffer_CreationClubMenu(s);
                    value = *s->img_buffer++;
                } else {
                    value = 0;
                }
                comp = value;
            }
            if (comp) return stbi__err("bad comp method", "Corrupt PNG");
            {
                stbi_uc value;
                if (s->img_buffer < s->img_buffer_end) {
                    value = *s->img_buffer++;
                } else if (s->read_from_callbacks) {
                    stbi_refill_buffer_CreationClubMenu(s);
                    value = *s->img_buffer++;
                } else {
                    value = 0;
                }
                filter = value;
            }
            if (filter) return stbi__err("bad filter method", "Corrupt PNG");
            {
                stbi_uc value;
                if (s->img_buffer < s->img_buffer_end) {
                    value = *s->img_buffer++;
                } else if (s->read_from_callbacks) {
                    stbi_refill_buffer_CreationClubMenu(s);
                    value = *s->img_buffer++;
                } else {
                    value = 0;
                }
                interlace = value;
            }
            if (interlace > 1) return stbi__err("bad interlace method", "Corrupt PNG");
            if (!s->img_x || !s->img_y) return stbi__err("0-pixel image", "Corrupt PNG");
            if (!pal_img_n) {
                s->img_n = (color & 2 ? 3 : 1) + (color & 4 ? 1 : 0);
                if ((1u << 30) / s->img_x / s->img_n < s->img_y)
                    return stbi__err("too large", "Image too large to decode");
                if (scan == 2) return 1;
            } else {
                s->img_n = 1;
                if ((1u << 30) / s->img_x / 4 < s->img_y)
                    return stbi__err("too large", "Corrupt PNG");
            }
            break;
        }
        case 0x504c5445u: { // PLTE
            if (first) return stbi__err("first not IHDR", "Corrupt PNG");
            if (c.length > 256 * 3) return stbi__err("invalid PLTE", "Corrupt PNG");
            pal_len = c.length / 3;
            if (pal_len * 3 != c.length) return stbi__err("invalid PLTE", "Corrupt PNG");
            for (i = 0; i < pal_len; ++i) {
                stbi_uc *p = palette + i * 4;
                stbi_uc *greenInput, *blueInput;
                {
                    stbi_uc value;
                    if (s->img_buffer < s->img_buffer_end) {
                        value = *s->img_buffer++;
                    } else if (s->read_from_callbacks) {
                        stbi_refill_buffer_CreationClubMenu(s);
                        value = *s->img_buffer++;
                    } else {
                        value = 0;
                    }
                    greenInput = s->img_buffer;
                    p[0] = value;
                }
                {
                    stbi_uc value;
                    if (greenInput < s->img_buffer_end) {
                        value = *greenInput;
                        s->img_buffer = greenInput + 1;
                    } else if (s->read_from_callbacks) {
                        stbi_refill_buffer_CreationClubMenu(s);
                        value = *s->img_buffer++;
                    } else {
                        value = 0;
                    }
                    blueInput = s->img_buffer;
                    p[1] = value;
                }
                {
                    stbi_uc value;
                    if (blueInput < s->img_buffer_end) {
                        value = *blueInput;
                        s->img_buffer = blueInput + 1;
                    } else if (s->read_from_callbacks) {
                        stbi_refill_buffer_CreationClubMenu(s);
                        value = *s->img_buffer++;
                    } else {
                        value = 0;
                    }
                    p[2] = value;
                }
                p[3] = 255;
            }
            break;
        }
        case 0x74524e53u: { // tRNS
            if (first) return stbi__err("first not IHDR", "Corrupt PNG");
            if (z->idata) return stbi__err("tRNS after IDAT", "Corrupt PNG");
            if (pal_img_n) {
                if (scan == 2) { s->img_n = 4; return 1; }
                if (pal_len == 0) return stbi__err("tRNS before PLTE", "Corrupt PNG");
                if (c.length > pal_len) return stbi__err("bad tRNS len", "Corrupt PNG");
                pal_img_n = 4;
                for (i = 0; i < c.length; ++i)
                    {
                        stbi_uc value;
                        if (s->img_buffer < s->img_buffer_end) {
                            value = *s->img_buffer++;
                        } else if (s->read_from_callbacks) {
                            stbi_refill_buffer_CreationClubMenu(s);
                            value = *s->img_buffer++;
                        } else {
                            value = 0;
                        }
                        palette[i * 4 + 3] = value;
                    }
            } else {
                if (!(s->img_n & 1)) return stbi__err("tRNS with alpha", "Corrupt PNG");
                if (c.length != (stbi__uint32)s->img_n * 2)
                    return stbi__err("bad tRNS len", "Corrupt PNG");
                has_trans = 1;
                for (k = 0; k < s->img_n; ++k)
                    tc[k] = (stbi_uc)(stbi_get16be_CreationClubMenu(s) & 255) * stbi_depth_scale_table_CreationClubMenu[depth];
            }
            break;
        }
        case 0x49444154u: { // IDAT
            if (first) return stbi__err("first not IHDR", "Corrupt PNG");
            if (pal_img_n && !pal_len) return stbi__err("no PLTE", "Corrupt PNG");
            if (scan == 2) { s->img_n = pal_img_n; return 1; }
            if ((int)(ioff + c.length) < (int)ioff) return 0;
            if (ioff + c.length > idata_limit) {
                stbi_uc *p;
                if (idata_limit == 0) idata_limit = c.length > 4096 ? c.length : 4096;
                while (ioff + c.length > idata_limit)
                    idata_limit *= 2;
                p = (stbi_uc *)ourRealloc(z->idata, idata_limit);
                if (p == 0) return stbi__err("outofmem", "Out of memory");
                z->idata = p;
            }
            if (!stbi_getn_CreationClubMenu(s, z->idata + ioff, c.length))
                return stbi__err("outofdata", "Corrupt PNG");
            ioff += c.length;
            break;
        }
        case 0x49454e44u: { // IEND
            stbi__uint32 raw_len, bpl;
            if (first) return stbi__err("first not IHDR", "Corrupt PNG");
            if (scan != 0) return 1;
            if (z->idata == 0) return stbi__err("no IDAT", "Corrupt PNG");
            bpl = (s->img_x * depth + 7) / 8;
            raw_len = bpl * s->img_y * s->img_n + s->img_y;
            z->expanded = (stbi_uc *)stbi_zlib_decode_malloc_guesssize_headerflag_CreationClubMenu(z->idata, ioff, raw_len, (int *)&raw_len, !is_iphone);
            if (z->expanded == 0) return 0;
            ourFree_BGSProcedureRange(z->idata);
            z->idata = 0;
            if ((req_comp == s->img_n + 1 && req_comp != 3 && !pal_img_n) || has_trans)
                s->img_out_n = s->img_n + 1;
            else
                s->img_out_n = s->img_n;
            if (!stbi_create_png_image_CreationClubMenu(z, z->expanded, raw_len, s->img_out_n, depth, color, interlace))
                return 0;
            if (has_trans)
                if (!stbi_compute_transparency_CreationClubMenu(z, tc, s->img_out_n)) return 0;
            if (is_iphone && stbi_de_iphone_flag_CreationClubMenu && s->img_out_n > 2)
                stbi_de_iphone_CreationClubMenu(z);
            if (pal_img_n) {
                s->img_n = pal_img_n;
                s->img_out_n = pal_img_n;
                if (req_comp >= 3) s->img_out_n = req_comp;
                if (!stbi_expand_png_palette_CreationClubMenu(z, palette, pal_len, s->img_out_n))
                    return 0;
            }
            ourFree_BGSProcedureRange(z->expanded);
            z->expanded = 0;
            return 1;
        }
        default:
            if (first) return stbi__err("first not IHDR", "Corrupt PNG");
            if ((c.type & (1u << 29)) == 0) {
                str_XXXX_PNG_chunk_not_known[0] = (char)(c.type >> 24);
                str_XXXX_PNG_chunk_not_known[1] = (char)(c.type >> 16);
                str_XXXX_PNG_chunk_not_known[2] = (char)(c.type >> 8);
                str_XXXX_PNG_chunk_not_known[3] = (char)(c.type >> 0);
                return stbi__err(str_XXXX_PNG_chunk_not_known, "PNG not supported: unknown PNG chunk type");
            }
            stbi_skip_CreationClubMenu(s, c.length);
            break;
        }
        stbi__get32be(s);
    }
}
}   // namespace ns_stbi_parse_png_file_CreationClubMenu

// @f4 0x140b4ad90  sdk/stb/stb_image.h:4458
namespace ns_stbi_do_png_CreationClubMenu {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern const char* stbi_g_failure_reason_CreationClubMenu;  // stbi__g_failure_reason

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed (STBI_FREE).
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}



enum
{
    STBI__SCAN_load = 0
};

int stbi_parse_png_file_CreationClubMenu(stbi__png* z, int scan, int req_comp);                                          // stbi__parse_png_file
uint8_t* stbi_convert_format_CreationClubMenu(uint8_t* data, int img_n, int req_comp, uint32_t x, uint32_t y);           // stbi__convert_format

// stbi__do_png: decodes the PNG, converting it to req_comp channels when asked.
uint8_t* stbi_do_png_CreationClubMenu(stbi__png* p, int* x, int* y, int* n, int req_comp)
{
    uint8_t* result = 0;
    if (req_comp < 0 || req_comp > 4)
    {
        stbi_g_failure_reason_CreationClubMenu = "bad req_comp";
        return 0;
    }
    if (stbi_parse_png_file_CreationClubMenu(p, STBI__SCAN_load, req_comp))
    {
        result = p->out;
        p->out = 0;
        if (req_comp && req_comp != p->s->img_out_n)
        {
            result = stbi_convert_format_CreationClubMenu(result, p->s->img_out_n, req_comp, p->s->img_x, p->s->img_y);
            p->s->img_out_n = req_comp;
            if (result == 0)
                return result;
        }
        *x = p->s->img_x;
        *y = p->s->img_y;
        if (n)
            *n = p->s->img_out_n;
    }
    GameHeapFree(p->out);
    p->out = 0;
    GameHeapFree(p->expanded);
    p->expanded = 0;
    GameHeapFree(p->idata);
    p->idata = 0;

    return result;
}
}   // namespace ns_stbi_do_png_CreationClubMenu

// @f4 0x140b4af20  game/interface/menus/CreationClubMenu.cpp:131
namespace ns_CreationClubPluginUtility_GetManifestFilepath {
struct Value;

struct ObjectInterface
{
    bool Scaleform_GFx_Value_ObjectInterface_GetMember(void* object, const char* name, Value* value, bool isDisplayObject) const throw();
    void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value* value, void* object) throw();
};

struct Value
{
    ObjectInterface* objectInterface;
    uint32_t type;
    union
    {
        void* object;
        int32_t intValue;
        const char* string;
        const char** managedString;
    };
    uint64_t dataAux;

    Value() : objectInterface(0), type(0)
    {
    }

    ~Value()
    {
        if (IsManaged())
        {
            objectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, object);
            objectInterface = 0;
        }
        type = 0;
    }

    bool IsManaged() const
    {
        return (type & 0x40) != 0;
    }

    uint32_t GetType() const
    {
        return type & 0x8F;
    }

    bool IsDisplayObject() const
    {
        return GetType() == 10;
    }

    int32_t GetInt() const
    {
        return intValue;
    }

    const char* GetString() const
    {
        return IsManaged() ? *managedString : string;
    }

    bool GetMember(const char* name, Value* value) const
    {
        return objectInterface->Scaleform_GFx_Value_ObjectInterface_GetMember(object, name, value, IsDisplayObject());
    }
};

struct ManifestMembers
{
    Value contentId;
    Value version;
};

struct BSFixedString
{
    const void* entry;

    BSFixedString& BSFixedString_operator_shl(const char* text) throw();
};

struct ManifestPathString
{
    char buffer[0x104];
    char* data;
    uint16_t size;
    uint16_t capacity;

    ManifestPathString() : data(0), size(0), capacity(0)
    {
    }

    void BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(const char* format, ...) throw();

    const char* c_str() const
    {
        return data ? data : "";
    }
};

struct BSGameDataSystemUtility
{
    void** vtable;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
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
    uint64_t pcCacheDrivePartitionPrefixesA;
    uint64_t unk440;
    uint32_t uiAttributes;
    char dataPath[0x104];
};

BSGameDataSystemUtility* BSGameDataSystemUtility_QInstance() throw();

extern const char* sCreationsDownloadDirectory_uValue_str;

// Builds the manifest path of a Creation Club entry from its contentId and version members.
void CreationClubPluginUtility_GetManifestFilepath(const Value* arModDataObj, BSFixedString& arManifestFile)
{
    ManifestPathString strmanifestFilename;
    ManifestMembers contentIdVal;
    const char* id = 0;
    int32_t number = 0;
    bool found = false;
    if (arModDataObj->GetMember("contentId", &contentIdVal.contentId) && arModDataObj->GetMember("localVersion", &contentIdVal.version) && contentIdVal.version.GetType() == 3)
    {
        number = contentIdVal.version.GetInt();
        id = contentIdVal.contentId.GetString();
        found = true;
    }
    else if (arModDataObj->GetMember("contentId", &contentIdVal.contentId) && arModDataObj->GetMember("version", &contentIdVal.version) && contentIdVal.version.GetType() == 3)
    {
        number = contentIdVal.version.GetInt();
        id = contentIdVal.contentId.GetString();
        found = true;
    }
    if (found)
    {
        const char* prefix = sCreationsDownloadDirectory_uValue_str;
        const char* dataPath = BSGameDataSystemUtility_QInstance()->dataPath;
        strmanifestFilename.BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF("%s%s/%s-%d.manifest", dataPath, prefix, id, number);
    }
    arManifestFile.BSFixedString_operator_shl(strmanifestFilename.c_str());
}
}   // namespace ns_CreationClubPluginUtility_GetManifestFilepath

// @f4 0x140b4b730  game/interface/menus/CreationClubMenu.cpp:746
namespace ns_CreationClub_StandardBnetCallbackFn {
// The registry lock.  src: reasoned name
extern "C" BSSpinLock CreationClub_AsyncLogLock;

// One registered object; the identifier sits after its header.  src: reasoned name
struct RegisteredObject {
    char pad00[0x14];
    uint32_t id;      // +0x14
};

extern "C" void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern "C" void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
extern "C" void* CreationClub_GetAsyncRequestByID(void* key);

// Stores the identifier on the object registered under the given key.
void CreationClub_StandardBnetCallbackFn(uint32_t aeResult, void* aRequestID)
{
    BSReadWriteLock_LockForRead(&CreationClub_AsyncLogLock);
    RegisteredObject* object = (RegisteredObject*)CreationClub_GetAsyncRequestByID(aRequestID);
    if (object != NULL)
        object->id = aeResult;
    BSReadWriteLock_UnlockRead(&CreationClub_AsyncLogLock);
}
}   // namespace ns_CreationClub_StandardBnetCallbackFn

// @f4 0x140b4b780  game/interface/menus/CreationClubMenu.cpp:771
namespace ns_CreationClub_BnetStringListCallbackFn {
struct Entry
{
    uint8_t unknown000[8];
    void* value;
    uint8_t unknown010[4];
    uint32_t index;
};

extern uint32_t CreationClub_AsyncRequestLog_iSize;
extern Entry** CreationClub_AsyncRequestLog;
extern unsigned char CreationClub_AsyncLogLock[];

void BSReadWriteLock_LockForRead(void* object);
void BSReadWriteLock_UnlockRead(void* object);

void CreationClub_BnetStringListCallbackFn(uint32_t aeResult, void* aRequestID)
{
    BSReadWriteLock_LockForRead(&CreationClub_AsyncLogLock);
    uint32_t count = CreationClub_AsyncRequestLog_iSize;
    uint32_t found = -1;
    uint32_t i = 0;
    if (count != 0)
    {
        Entry** entries = CreationClub_AsyncRequestLog;
        Entry** it = entries;
        do
        {
            if (found != -1)
                break;
            Entry* entry = *it;
            if (entry->value == aRequestID)
                found = i;
            ++i;
            ++it;
        } while (i < count);
        if (found != -1)
        {
            Entry* result = entries[found];
            result->index = aeResult;
        }
    }
    BSReadWriteLock_UnlockRead(&CreationClub_AsyncLogLock);
}
}   // namespace ns_CreationClub_BnetStringListCallbackFn

// @f4 0x140b4b800  game/interface/menus/CreationClubMenu.cpp:783
namespace ns_CreationClub_BnetInt32CallbackFn {
void BSReadWriteLock_LockForRead(char*);
char* CreationClub_GetAsyncRequestByID(char*);
void BSReadWriteLock_UnlockRead(char*);
extern char CreationClub_AsyncLogLock[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void CreationClub_BnetInt32CallbackFn(uint32_t aeResult, char* aRequestID, int aiInt32)
{
    BSReadWriteLock_LockForRead(CreationClub_AsyncLogLock);
    char* result2 = CreationClub_GetAsyncRequestByID(aRequestID);
    if (result2 != 0) {
        *reinterpret_cast<uint32_t*>((result2 + 0x14)) = aeResult;
        *reinterpret_cast<uint32_t*>((result2 + 0x20)) = aiInt32;
    }
    BSReadWriteLock_UnlockRead(CreationClub_AsyncLogLock);
}
}   // namespace ns_CreationClub_BnetInt32CallbackFn

// @f4 0x140b4b860  game/interface/menus/CreationClubMenu.cpp:1287
namespace ns_CreationClub_BnetCreationCallbackFn {
char* CreationClub_GetAsyncRequestByID(char*);
void BSPlatform_BSCreation_operator_assign(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void CreationClub_BnetCreationCallbackFn(uint32_t aeResult, char* aRequestID, char* arCreation)
{
    char* result1 = CreationClub_GetAsyncRequestByID(aRequestID);
    if (result1 != 0) {
        *reinterpret_cast<uint32_t*>((result1 + 0x14)) = aeResult;
        BSPlatform_BSCreation_operator_assign((result1 + 0x30), arCreation);
    }
}
}   // namespace ns_CreationClub_BnetCreationCallbackFn

// @f4 0x140b4b8a0  game/interface/menus/CreationClubMenu.cpp:1298
namespace ns_CreationClub_BnetCreationListCallbackFn {
void BSReadWriteLock_LockForRead(char*);
char* CreationClub_GetAsyncRequestByID(char*);
void BSTArray_CopyTo_BSCreation(char*, char*);
void BSReadWriteLock_UnlockRead(char*);
extern char CreationClub_AsyncLogLock[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void CreationClub_BnetCreationListCallbackFn(uint32_t aeResult, char* aRequestID, char* arCreations)
{
    BSReadWriteLock_LockForRead(CreationClub_AsyncLogLock);
    char* result2 = CreationClub_GetAsyncRequestByID(aRequestID);
    if (result2 != 0) {
        BSTArray_CopyTo_BSCreation(arCreations, (result2 + 0x20));
        *reinterpret_cast<uint32_t*>((result2 + 0x14)) = aeResult;
    }
    BSReadWriteLock_UnlockRead(CreationClub_AsyncLogLock);
}
}   // namespace ns_CreationClub_BnetCreationListCallbackFn

// @f4 0x140b4bc30  game/interface/menus/CreationClubMenu.cpp:1665
namespace ns_CreationClub_GetLegalDocsCallbackFn {
// The Creation Club keeps its pending asynchronous requests in a locked array; each request carries
// the id the platform answers with and the result code it reports back.  src: reasoned name
struct AsyncModRequest {
    void* vtable;
    uint64_t requestID;   // +0x08
    uint32_t pad10;
    int32_t result;       // +0x14
};

struct AsyncModRequestArray {
    AsyncModRequest** data;
    uint32_t capacity;
    uint32_t capacityPad;
    uint32_t size;
};

struct CreationList {
    void* data;
    uint32_t capacity;
    uint32_t capacityPad;
    uint32_t size;
};


extern AsyncModRequestArray CreationClub_AsyncRequestLog;
extern CreationList CreationClub_LegalDocsA;
extern ReadWriteLock CreationClub_AsyncLogLock;

void BSReadWriteLock_LockForRead(ReadWriteLock* lock);   // BSReadWriteLock::LockRead
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);   // BSReadWriteLock::UnlockRead
void BSTArray_CopyTo_BSLegalDocument(const CreationList* from, CreationList* to);

// Called back when a creation-list request finishes: copies the received creations and stores the
// result code on the matching pending request.  src: reasoned name
void OnCreationListReceived(int32_t aeResult, uint64_t aRequestID, const CreationList* arDocumentList)
{
    BSReadWriteLock_LockForRead(&CreationClub_AsyncLogLock);
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < CreationClub_AsyncRequestLog.size && index == 0xFFFFFFFF; ++i) {
        if (CreationClub_AsyncRequestLog.data[i]->requestID == aRequestID)
            index = i;
    }
    if (index != 0xFFFFFFFF) {
        if (arDocumentList->size != 0)
            BSTArray_CopyTo_BSLegalDocument(arDocumentList, &CreationClub_LegalDocsA);
        CreationClub_AsyncRequestLog.data[index]->result = aeResult;
    }
    BSReadWriteLock_UnlockRead(&CreationClub_AsyncLogLock);
}
}   // namespace ns_CreationClub_GetLegalDocsCallbackFn

// @f4 0x140b4bce0  game/interface/menus/CreationClubMenu.cpp:757
namespace ns_CreationClub_StringStringBnetCallbackFn {
struct Entry {
    char pad0[8];
    void* key;
    char pad10[4];
    uint32_t value;
    char pad18[8];
    char a[0x10];
    char b[0x10];
};

extern char CreationClub_AsyncLogLock;
extern Entry** CreationClub_AsyncRequestLog;
extern uint32_t CreationClub_AsyncRequestLog_iSize;

void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
void BSStringT_char_1_DynamicMemoryManagementPol_Set(void* dst, void* src, int flag);

void CreationClub_StringStringBnetCallbackFn(uint32_t aeResult, void* aRequestID, void* apString1, void* apString2) {
    BSReadWriteLock_LockForRead(&CreationClub_AsyncLogLock);
    uint32_t n = CreationClub_AsyncRequestLog_iSize;
    uint32_t found = 0xffffffff;
    for (uint32_t i = 0; i < n && found == 0xffffffff; ++i) {
        if (CreationClub_AsyncRequestLog[i]->key == aRequestID)
            found = i;
    }
    if (found != 0xffffffff) {
        Entry* e = CreationClub_AsyncRequestLog[found];
        e->value = aeResult;
        BSStringT_char_1_DynamicMemoryManagementPol_Set(e->a, apString1, 0);
        BSStringT_char_1_DynamicMemoryManagementPol_Set(e->b, apString2, 0);
    }
    BSReadWriteLock_UnlockRead(&CreationClub_AsyncLogLock);
}
}   // namespace ns_CreationClub_StringStringBnetCallbackFn

// @f4 0x140b4beb0  game/interface/menus/CreationClubMenu.cpp:897
#pragma push_macro("SF_INLINE")
namespace ns_CreationClub_InitCreationClubMenu {
// The game's heap.  src: PC_PDB_2019 (class name)
// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        virtual ~ObjectInterface();
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);

        // The movie the values belong to.  src: modding community (Scaleform SDK: pMovieRoot)
        class Movie* pMovieRoot;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // Scaleform::GFx::Movie::CreateObject  // src: PC_PDB_2019 0x1420ff480 (the shared symbol map does not bind its
    // decorated name)
    void CreateObject(Value* value, const char* className, const Value* args, unsigned int argCount);
};

}  // namespace GFx
}  // namespace Scaleform

namespace BSPlatform {
    namespace BizInt {
        // What a tracking event reports.  src: PC_PDB_2019 (enum name); values src: reasoned
        enum ClientTrackingEventType {
            kEventCreationClubOpened = 1,
        };
    }
    // The Bethesda.net service.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        // src: PC_PDB_2019 (bound name)
        void SubmitBizIntClientTrackingEvent(BizInt::ClientTrackingEventType type);
    };
}
// The Bethesda.net service object.  src: PC_PDB_2019 (BSPlatform::BSBethesdaPlatform* pinstanceS)
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;

// How often the menu polls Steam.  src: PC_PDB_2019 (setting name)
extern SettingT<INISettingCollection> fSteamPollDuration;

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // The menu's movie values and state.  src: reasoned
    extern Scaleform::GFx::Value CreationClub_ManagerObj;
    extern Scaleform::GFx::Value CreationClub_LoginObj;
    extern Scaleform::GFx::Value CreationClub_CreationDataMap;
    extern Scaleform::GFx::Value CreationClub_LibraryPluginArray;
    extern float CreationClub_fSteamPollDurationTimer;
    extern int CreationClub_ModDataInitState;
    extern unsigned int CreationClub_QueuedActions;

    // src: PC_PDB_2019 (bound names)
    void ShowSpinnerText(const char* text);
    void InitCreationClubMenu(Scaleform::GFx::Value& arManagerObj, Scaleform::GFx::Value& arLoginObj, Scaleform::GFx::Value& arPluginArray);
}

// Keeps the menu's movie values, makes its data object and shows the start-up spinner.  src: PC_PDB_2019 0x140b4beb0
void CreationClub::InitCreationClubMenu(Scaleform::GFx::Value& arManagerObj, Scaleform::GFx::Value& arLoginObj, Scaleform::GFx::Value& arPluginArray)
{
    BSTSingletonSDMBase_pinstanceS_BSPlatform->SubmitBizIntClientTrackingEvent(BSPlatform::BizInt::kEventCreationClubOpened);
    CreationClub_ManagerObj = arManagerObj;
    CreationClub_LoginObj = arLoginObj;
    CreationClub_LibraryPluginArray = arPluginArray;
    CreationClub_fSteamPollDurationTimer = fSteamPollDuration.uValue.f;
    CreationClub_ManagerObj.pObjectInterface->pMovieRoot->CreateObject(&CreationClub_CreationDataMap, 0, 0, 0);
    CreationClub_ModDataInitState = 0;
    ShowSpinnerText("$Initializing...");
    CreationClub_QueuedActions |= 1;
}
}   // namespace ns_CreationClub_InitCreationClubMenu
#pragma pop_macro("SF_INLINE")

// @f4 0x140b4c350  game/interface/menus/CreationClubMenu.cpp:1112
namespace ns_CreationClub_ShowSpinnerText {
struct GFxObjectInterface;
struct GFxValue;

bool Scaleform_GFx_Value_ObjectInterface_Invoke(GFxObjectInterface* objectInterface, void* object, GFxValue* result, const char* name,
                   const GFxValue* args, uint64_t argCount, bool isDisplayObject) throw();
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(GFxObjectInterface* objectInterface, GFxValue* value, const void* data) throw();

// Scaleform value: interface pointer, type tag (bit 6 marks managed values) and data.
struct GFxValue
{
    enum
    {
        kType_Null = 1,
        kType_String = 6,
        kType_DisplayObject = 10,
        kTypeMask = 0x8f,
        kManagedBit = 0x40,
    };

    GFxObjectInterface* objectInterface;  // 0x00
    uint32_t type;                        // 0x08
    const void* data;                     // 0x10

    GFxValue(const char* string) : objectInterface(0), type(kType_String), data(string) {}
    ~GFxValue()
    {
        if (IsManaged())
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, data);
    }

    uint32_t GetType() const { return type & kTypeMask; }
    bool IsManaged() const { return (type >> 6) & 1; }
    bool IsDisplayObject() const { return GetType() == kType_DisplayObject; }

    bool Invoke(const char* name, GFxValue* result, const GFxValue* args, uint64_t argCount)
    {
        return Scaleform_GFx_Value_ObjectInterface_Invoke(objectInterface, (void*)data, result, name, args, argCount, IsDisplayObject());
    }
};

extern GFxValue CreationClub_LoginObj;

// Calls ShowSpinner on the global movie object with the given text, when the object is set.
void CreationClub_ShowSpinnerText(const char* astrText)
{
    if (CreationClub_LoginObj.GetType() > GFxValue::kType_Null)
    {
        GFxValue spinnerTextVal(astrText);
        CreationClub_LoginObj.Invoke("ShowSpinner", 0, &spinnerTextVal, 1);
    }
}
}   // namespace ns_CreationClub_ShowSpinnerText

// @f4 0x140b4c8e0  game/interface/menus/CreationClubMenu.cpp:1184
namespace ns_CreationClub_ReturnToLoginAfterFailure {
extern char str_empty[];        // the empty string a null string falls back to
extern const char str_STEAM[];  // "_STEAM"
extern const char str_CClubMenu_AsyncRequestHandler_Did_not_ha[];  // "CClubMenu.AsyncRequestHandler: Did not handle: %s [ART: %u]"
extern const char str_BackToLogin[];  // "BackToLogin"
extern const char str_ShowLoginScreen_AfterFailure[];  // "ShowLoginScreen_AfterFailure"

extern const char* BSPlatform_BSBethesdaPlatform_GetBNetResultString(int aResult) throw();
extern void BSPlatform_BSBethesdaPlatform_LogClientErrorToBNet(unsigned int auLevel, unsigned __int64 auType, __int64 aResult, const char* apFormat,
                          const char* apMessage, unsigned int auType2) throw();
extern void BSPlatform_BSBethesdaPlatform_Logout(void* apPlatform) throw();
extern void BSPlatform_BSBethesdaPlatform_CancelRequest(void* apPlatform, __int64 auiRequestID) throw();
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock* apLock) throw();
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock* apLock) throw();
extern void BSStringT_char_1_DynamicMemoryManagementPol_Set(void* apString, const char* apSource, unsigned int auiLength) throw();
extern void* BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(void* apString, const char* apSource) throw();
extern bool Scaleform_GFx_Value_ObjectInterface_Invoke(void* apObjectInterface, void* apData, void* apMovie, const char* apMethod, void* apArgs,
                          unsigned __int64 auiNumArgs, bool abIsDisplayObject) throw();
extern void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* apObjectInterface, void* apValue, void* apData) throw();

namespace BSPlatform
{
// src: PDB 1.10.155
enum BNetResult
{
    kBNetResult_None = 0
};
}

namespace CreationClub
{
// src: PDB 1.10.155
enum ASYNC_REQUEST_TYPE : unsigned int
{
    kAsyncRequest_None = 0
};
}

namespace Scaleform
{
namespace GFx
{

// A Scaleform value: a managed payload plus its type. Q5: not in the shared headers yet.
class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0,
        VT_String = 6,
        VT_DisplayObject = 0xA
    };

    union ValueUnion
    {
        const char* pString;
        void* pData;
    };

    bool IsManagedValue() const { return (Type >> 6) & 1; }
    bool IsDisplayObject() const { return (Type & 0x8F) == VT_DisplayObject; }

    void SetString(const char* apString)
    {
        pObjectInterface = 0;
        Type = VT_String;
        mValue.pString = apString;
    }

    void ReleaseManagedValue()
    {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
        pObjectInterface = 0;
    }

    void SetUndefined()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    bool Invoke(const char* apMethod, Value* apArgs, unsigned __int64 auiNumArgs)
    {
        return Scaleform_GFx_Value_ObjectInterface_Invoke(pObjectInterface, mValue.pData, 0, apMethod, apArgs, auiNumArgs, IsDisplayObject());
    }

    void* pObjectInterface;
    unsigned int Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};

}
}

// src: reasoned
class DynamicMemoryManagementPol;

// The engine's heap-backed string, BSStringT<char,-1,DynamicMemoryManagementPol>.
// Q5: not in the shared headers yet.
template <class T, int N, class Pol>
class BSStringT;

template <class T, class Pol>
class BSStringT<T, -1, Pol>
{
public:
    const T* c_str() const throw() { return pString ? pString : reinterpret_cast<const T*>(str_empty); }

    void Set(const T* apSource, unsigned int auiLength) throw() { BSStringT_char_1_DynamicMemoryManagementPol_Set(this, apSource, auiLength); }
    BSStringT& operator+=(const T* apSource) throw()
    {
        BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(this, apSource);
        return *this;
    }

    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

// A request still in flight; the array owns it and the platform holds its handle.
// src: reasoned
class AsyncModRequest
{
public:
    virtual ~AsyncModRequest();

    __int64 uiRequestID;
};

// src: reasoned
struct RequestArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Scaleform::GFx::Value CreationClub_ManagerObj;  // CreationClub::ManagerObj
extern Scaleform::GFx::Value CreationClub_LoginObj;  // CreationClub::LoginObj
extern int CreationClub_ModDataInitState;                    // CreationClub::ModDataInitState
extern unsigned char CreationClub_bDeletingMod;          // CreationClub::bDeletingMod

extern RequestArray CreationClub_QueuedDownloads;           // CreationClub::QueuedDownloads
extern RequestArray CreationClub_AsyncRequestLog;           // CreationClub::AsyncRequestLog
extern RequestArray CreationClub_PendingRequests;           // CreationClub::PendingRequests
extern RequestArray CreationClub_PendingImageLoads;

extern BSReadWriteLock CreationClub_AsyncLogLock;        // CreationClub::AsyncLogLock
extern BSReadWriteLock CreationClub_LoadImageLock;        // CreationClub::LoadImageLock
extern void* BSTSingletonSDMBase_pinstanceS_BSPlatform;                  // BSPlatform::BSBethesdaPlatform::QInstance()

struct ValueIterator
{
    Scaleform::GFx::Value** pCurrent;

    bool operator!=(const ValueIterator& other) const { return pCurrent != other.pCurrent; }
    ValueIterator& operator++() { ++pCurrent; return *this; }
    Scaleform::GFx::Value* operator*() const { return *pCurrent; }
};

namespace CreationClub
{
// src: PC_PDB_2019 0x140b4c8e0
void ReturnToLoginAfterFailure(BSPlatform::BNetResult aResult, ASYNC_REQUEST_TYPE aType)
{
    const char* pBnetResult = BSPlatform_BSBethesdaPlatform_GetBNetResultString(aResult);
    BSStringT<char, -1, DynamicMemoryManagementPol> pBnetResultString;
    pBnetResultString.pString = 0;
    pBnetResultString.sLen = 0;
    pBnetResultString.sMaxLen = 0;
    pBnetResultString.Set(pBnetResult, 0);
    if (aResult == ::BSPlatform::BNET_BEAM_OBJECT_ALREADY_EXISTS && aType == ::CreationClub::ART_LINK_1ST_PARTY_TO_BNET)
        pBnetResultString += str_STEAM;

    char* pString = pBnetResultString.pString;
    BSPlatform_BSBethesdaPlatform_LogClientErrorToBNet(2, aType, aResult, str_CClubMenu_AsyncRequestHandler_Did_not_ha, pString ? pString : str_empty, aType);

    Scaleform::GFx::Value errorString;
    CreationClub_ManagerObj.Invoke(str_BackToLogin, 0, 0);
    errorString.SetString(pString ? pString : str_empty);
    CreationClub_LoginObj.Invoke(str_ShowLoginScreen_AfterFailure, &errorString, 1);

    CreationClub_ModDataInitState = 0;
    CreationClub_bDeletingMod = 0;
    BSReadWriteLock_LockForWrite(&CreationClub_AsyncLogLock);
    BSReadWriteLock_LockForWrite(&CreationClub_LoadImageLock);

    // Cancels the requests still in flight, then deletes them.
    AsyncModRequest** pCancelBuffer = (AsyncModRequest**)CreationClub_AsyncRequestLog.allocator.data;
    unsigned int uiCancelCount = CreationClub_AsyncRequestLog.base.size;
    AsyncModRequest** pCancelBegin = !uiCancelCount ? 0 : pCancelBuffer;
    AsyncModRequest** pCancelEnd = !uiCancelCount ? 0 : pCancelBuffer + uiCancelCount;
    while (pCancelBegin != pCancelEnd)
    {
        BSPlatform_BSBethesdaPlatform_CancelRequest(BSTSingletonSDMBase_pinstanceS_BSPlatform, (*pCancelBegin)->uiRequestID);
        ++pCancelBegin;
    }

    AsyncModRequest** pDeleteBuffer = (AsyncModRequest**)CreationClub_AsyncRequestLog.allocator.data;
    unsigned int uiDeleteCount = CreationClub_AsyncRequestLog.base.size;
    AsyncModRequest** pDeleteBegin = !uiDeleteCount ? 0 : pDeleteBuffer;
    AsyncModRequest** pDeleteEnd = !uiDeleteCount ? 0 : pDeleteBuffer + uiDeleteCount;
    while (pDeleteBegin != pDeleteEnd)
    {
        AsyncModRequest* pRequest = *pDeleteBegin;
        if (pRequest)
            delete pRequest;
        ++pDeleteBegin;
    }
    if (CreationClub_AsyncRequestLog.allocator.data)
    {
        CreationClub_AsyncRequestLog.allocator.Deallocate();
        CreationClub_AsyncRequestLog.base.size = 0;
    }

    AsyncModRequest** pPendingBuffer = (AsyncModRequest**)CreationClub_PendingRequests.allocator.data;
    unsigned int uiPendingCount = CreationClub_PendingRequests.base.size;
    AsyncModRequest** pPendingBegin = !uiPendingCount ? 0 : pPendingBuffer;
    AsyncModRequest** pPendingEnd = !uiPendingCount ? 0 : pPendingBuffer + uiPendingCount;
    while (pPendingBegin != pPendingEnd)
    {
        AsyncModRequest* pRequest = *pPendingBegin;
        if (pRequest)
            delete pRequest;
        ++pPendingBegin;
    }
    if (CreationClub_PendingRequests.allocator.data)
    {
        CreationClub_PendingRequests.allocator.Deallocate();
        CreationClub_PendingRequests.base.size = 0;
    }

    Scaleform::GFx::Value** pValueBuffer = (Scaleform::GFx::Value**)CreationClub_QueuedDownloads.allocator.data;
    unsigned int uiValueCount = CreationClub_QueuedDownloads.base.size;
    ValueIterator itBegin;
    itBegin.pCurrent = !uiValueCount ? 0 : pValueBuffer;
    Scaleform::GFx::Value** pValueEnd = !uiValueCount ? 0 : pValueBuffer + uiValueCount;
    while (itBegin.pCurrent != pValueEnd)
    {
        Scaleform::GFx::Value* pValue = *itBegin;
        if (pValue)
        {
            pValue->SetUndefined();
            MemoryManager::Instance().Deallocate(pValue, false);
        }
        ++itBegin;
    }
    if (CreationClub_QueuedDownloads.allocator.data)
    {
        CreationClub_QueuedDownloads.allocator.Deallocate();
        CreationClub_QueuedDownloads.base.size = 0;
    }

    if (CreationClub_PendingImageLoads.allocator.data)
    {
        CreationClub_PendingImageLoads.allocator.Deallocate();
        CreationClub_PendingImageLoads.base.size = 0;
    }

    BSPlatform_BSBethesdaPlatform_Logout(BSTSingletonSDMBase_pinstanceS_BSPlatform);
    BSReadWriteLock_UnlockWrite(&CreationClub_LoadImageLock);
    BSReadWriteLock_UnlockWrite(&CreationClub_AsyncLogLock);

    errorString.SetUndefined();
    if (pString)
        MemoryManager::Instance().Deallocate(pString, false);
}
}
}   // namespace ns_CreationClub_ReturnToLoginAfterFailure

// @f4 0x140b4cd50  game/interface/menus/CreationClubMenu.cpp:1310
namespace ns_CreationClub_AddDataEntries {
namespace BSPlatform
{
    // src: PC_PDB_2019 class name. The search results use the creation's string key.
    class BSCreation
    {
        // Opaque portions of the record surround the script key.
        std::aligned_storage<0x98, 8>::type leadingData;

    public:
        const char* scriptKey;  // src: reasoned from the member lookup.

    private:
        std::aligned_storage<0x68, 8>::type trailingData;
    };
}

namespace Scaleform
{
    namespace GFx
    {
        // src: PC_PDB_2019 class layout and member names.
        class Value
        {
        public:
            class ObjectInterface
            {
            public:
                bool GetMember(void* object, const char* name, Value* result, bool isDisplayObject) const;
                void ObjectRelease(Value* value, void* object);
                bool PushBack(void* array, const Value& value);
            };

            enum ValueType : unsigned int
            {
                VT_Undefined = 0,
                VT_DisplayObject = 10,
                VT_TypeMask = 0x8F
            };

            union ValueUnion
            {
                void* pObject;
            };

            void ReleaseManagedValue()
            {
                if (static_cast<unsigned char>(Type >> 6) & 1)
                    pObjectInterface->ObjectRelease(this, mValue.pObject);
            }

            bool IsDisplayObject() const { return (Type & VT_TypeMask) == VT_DisplayObject; }

            bool GetMember(const char* name, Value* result) const
            {
                return pObjectInterface->GetMember(mValue.pObject, name, result, IsDisplayObject());
            }

            bool PushBack(const Value& value)
            {
                return pObjectInterface->PushBack(mValue.pObject, value);
            }

            ObjectInterface* pObjectInterface;
            ValueType Type;
            ValueUnion mValue;
            uint64_t DataAux;
        };
    }
}

// The script object that holds creation data keyed by creation name.
extern Scaleform::GFx::Value CreationClub_CreationDataMap;

namespace CreationClub
{
    // src: PC_PDB_2019 0x140b4df00
    void AddCreationInfoToMap(const BSPlatform::BSCreation& creation);

    // src: PC_PDB_2019 0x140b4cd50
    void AddDataEntries(BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator>& arSearchResults,
                        Scaleform::GFx::Value& arEntryArray)
    {
        typedef BSPlatform::BSCreation Creation;
        Scaleform::GFx::Value newObject;
        for (Creation* creation = arSearchResults.size == 0 ? 0 : static_cast<Creation*>(arSearchResults.data);
             creation != (arSearchResults.size == 0 ? 0 : static_cast<Creation*>(arSearchResults.data) + arSearchResults.size);
             ++creation)
        {
            AddCreationInfoToMap(*creation);

            // Q14: Read the lookup receiver before initializing its output value.
            void* object = CreationClub_CreationDataMap.mValue.pObject;
            Scaleform::GFx::Value::ObjectInterface* objectInterface = CreationClub_CreationDataMap.pObjectInterface;
            newObject.pObjectInterface = 0;
            newObject.Type = Scaleform::GFx::Value::VT_Undefined;
            const char* name = creation->scriptKey;
            if (!name)
                name = "";
            objectInterface->GetMember(object, name, &newObject, CreationClub_CreationDataMap.IsDisplayObject());
            if (CreationClub_CreationDataMap.GetMember(creation->scriptKey ? creation->scriptKey : "", &newObject))
                arEntryArray.PushBack(newObject);
            newObject.ReleaseManagedValue();
        }
    }
}
}   // namespace ns_CreationClub_AddDataEntries

// @f4 0x140b4dbc0  game/interface/menus/CreationClubMenu.cpp:1514
namespace ns_CreationClub_RefreshDownloadedCreationsInfo {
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
        // Q14: declared nothrow so the value locals need no unwind state.
        bool GetElement(void* pdata, unsigned int idx, Value* pval) const throw();
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj) throw();
        void ObjectRelease(Value* val, void* pobj) throw();
    };

    enum ValueType
    {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_DisplayObject = 0xA
    };

    union ValueUnion
    {
        bool BValue;
        const char* pString;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    explicit Value(bool abValue) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = abValue; }

    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
    }

    bool IsManagedValue() const { return (Type >> 6) & 1; }
    bool IsDisplayObject() const { return (Type & 0x8F) == VT_DisplayObject; }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    void SetUndefined()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    bool GetElement(unsigned int idx, Value* pval) const
    {
        return pObjectInterface->GetElement(mValue.pData, idx, pval);
    }

    bool SetMember(const char* name, const Value& val)
    {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};

}
}


template <class T, unsigned int N, class Pol>
class BSStringT
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    const T* c_str() const { return pString ? pString : reinterpret_cast<const T*>(str_empty); }

    int SPrintF(const char* apFormat, ...) throw();

    T acBuffer[N];
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

int BSsprintf(char* apBuffer, unsigned __int64 auiSize, const char* apFormat, ...) throw();


class BSSystemFile
{
public:
    enum ErrorCode
    {
        kErrorNone = 0
    };

    static ErrorCode DeleteFileA(const char* apPath) throw();
};

struct _WIN32_FIND_DATAA
{
    unsigned int dwFileAttributes;
    unsigned int ftCreationTime[2];
    unsigned int ftLastAccessTime[2];
    unsigned int ftLastWriteTime[2];
    unsigned int nFileSizeHigh;
    unsigned int nFileSizeLow;
    unsigned int dwReserved0;
    unsigned int dwReserved1;
    char cFileName[260];
    char cAlternateFileName[14];
};

// Q14: nothrow declarations, as the engine's; a caller then needs no unwind state.
struct BSSystemDir
{
    BSSystemDir(const char* apPath) throw();
    ~BSSystemDir() throw();
    BSSystemFile::ErrorCode NextEntry(bool& abIsComplete) throw();

    char DirPath_[260];
    void* Handle_;
    _WIN32_FIND_DATAA FindData_;
    bool bFirstFile;
    BSSystemFile::ErrorCode eLastError;
    unsigned __int64 uiEntryPos;
};

enum BSContainer_ForEachResult
{
    kStop = 0,
    kContinue = 1
};

extern const unsigned char str_empty[];
extern const char str_s_s[];
extern const char str_loaded[];
extern const char str_ckm[];
extern const char str_s_s_7[];
extern unsigned __int64 sCreationsDownloadDirectory_uValue_str;
extern Scaleform::GFx::Value CreationClub_CreationCategoryArray;
extern const char* CreationClub_strCKMDownloadFolder;

// src: reasoned
struct CreationInfoCollector
{
    CreationInfoCollector(char* apstrTemp, bool* apwaitingOnInfo)
        : pstrTemp(apstrTemp), pwaitingOnInfo(apwaitingOnInfo) {}

    BSContainer_ForEachResult CreationClubMenu_lambda_102b55c0_operator_call(const char* apPath) throw();
    BSContainer_ForEachResult operator()(const char* apPath) { return CreationClubMenu_lambda_102b55c0_operator_call(apPath); }

    char* pstrTemp;
    bool* pwaitingOnInfo;
};

// src: reasoned
struct StaleModFileRemover
{
    BSContainer_ForEachResult operator()(const char* apPath)
    {
        const char* pext = strrchr(apPath, '.');
        if (pext && !_stricmp(pext, str_ckm))
            BSSystemFile::DeleteFileA(apPath);
        return kContinue;
    }

    bool bUnused;
};

template <class F>
__forceinline void ForEachFileInDir(const char* apPath, F&& arFunctor)
{
    BSContainer_ForEachResult eresult = kContinue;
    BSSystemDir kdir(apPath);
    if (kdir.eLastError == BSSystemFile::kErrorNone)
    {
        bool bisComplete = false;
        while (eresult == kContinue && !bisComplete && kdir.eLastError == BSSystemFile::kErrorNone)
        {
            if (kdir.NextEntry(bisComplete) == BSSystemFile::kErrorNone && !bisComplete &&
                (kdir.FindData_.dwFileAttributes & 0x2A0))
            {
                char acFullPath[260];
                BSsprintf(acFullPath, 0x104, str_s_s_7, apPath, kdir.FindData_.cFileName);
                eresult = arFunctor(acFullPath);
            }
        }
    }
}

namespace CreationClub
{
// src: PC_PDB_2019 0x140b4dbc0
void RefreshDownloadedCreationsInfo()
{
    bool waitingOnInfo = false;
    // Q14: the scratch buffer is cleared from its second byte, as the code does.
    char strTemp[260];
    strTemp[0] = 0;
    memset(&strTemp[1], 0, sizeof(strTemp) - 1);

    BSStringT<char, 260, FixedLengthMemoryManagementPol> strPath;
    const char* pcreationsFolder = reinterpret_cast<const char*>(sCreationsDownloadDirectory_uValue_str);
    strPath.SPrintF(str_s_s, BSGameDataSystemUtility::QInstance().cModsStagingDirectory, pcreationsFolder);

    ForEachFileInDir(strPath.c_str(), CreationInfoCollector(strTemp, &waitingOnInfo));

    // Q14: the stopper functor is value-initialised through an alias so that it keeps
    // a stack slot of its own, as the code does.
    StaleModFileRemover kRemover;
    StaleModFileRemover* apRemovers[1] = { &kRemover };
    *apRemovers[0] = StaleModFileRemover();
    const char* pckmFolder = CreationClub_strCKMDownloadFolder ? CreationClub_strCKMDownloadFolder : reinterpret_cast<const char*>(str_empty);
    ForEachFileInDir(pckmFolder, StaleModFileRemover());

    if (!waitingOnInfo)
    {
        Scaleform::GFx::Value entryArray;
        Scaleform::GFx::Value categoryObj;
        CreationClub_CreationCategoryArray.GetElement(1, &categoryObj);
        categoryObj.SetMember(str_loaded, Scaleform::GFx::Value(true));
        categoryObj.SetUndefined();
    }
}
}
}   // namespace ns_CreationClub_RefreshDownloadedCreationsInfo

// @f4 0x140b4f020  game/interface/menus/CreationClubMenu.cpp:1657
#pragma push_macro("LocalEulaArray")
#pragma push_macro("LocalObjectInterface")
#pragma push_macro("LocalValue")
namespace ns_CreationClub_EnterEulaScreen {
// addr: 0x140b6be60
// src: RTTI, PC_PDB_2019 0x140b6be60

#define LocalValue Value
#define LocalObjectInterface ObjectInterface
#define LocalEulaArray EulaArray

namespace Scaleform {
namespace GFx {
class LocalValue {
public:
    class LocalObjectInterface {
    public:
        bool Invoke(void* data, LocalValue* result, const char* name, const LocalValue* args, size_t argCount, bool isDisplayObject);
    };

    bool IsDisplayObject() const { return (Type & 0x8f) == 10; }
    bool Invoke(const char* name) { return pObjectInterface->Invoke(pData, 0, name, 0, 0, IsDisplayObject()); }

    LocalObjectInterface* pObjectInterface;
    uint32_t Type;
    void* pData;
};
}
}

// BSTArrayBase::SetAllocSize
bool BSTArrayBase_SetAllocSize(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

extern uint32_t CreationClub_LegalDocsA_iSize;
extern Scaleform::GFx::LocalValue CreationClub_LoginObj;

struct LocalEulaArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    void AddZeros(uint32_t n)
    {
        uint32_t newSize = base.size + n;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        if (BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newSize, 1)) {
            char* text = static_cast<char*>(alloc.data) + base.size;
            for (uint32_t i = 0; i < n; ++i)
                new (&text[i]) char();
            base.size += n;
        }
    }
};
extern LocalEulaArray CreationClub_DocsAcceptedA;

namespace ModManager {
void CreationClub_EnterEulaScreen();
}

void ModManager::CreationClub_EnterEulaScreen()
{
    if (CreationClub_DocsAcceptedA.alloc.data) {
        CreationClub_DocsAcceptedA.alloc.Deallocate();
        CreationClub_DocsAcceptedA.base.size = 0;
    }
    CreationClub_DocsAcceptedA.AddZeros(CreationClub_LegalDocsA_iSize);
    CreationClub_LoginObj.Invoke("onEULAPopulated");
}
}   // namespace ns_CreationClub_EnterEulaScreen
#pragma pop_macro("LocalEulaArray")
#pragma pop_macro("LocalObjectInterface")
#pragma pop_macro("LocalValue")

// @f4 0x140b4f480  game/interface/menus/CreationClubMenu.cpp:1728
namespace ns_CreationClub_AttemptToCloseCreationClub {
void CreationClub_ShowSpinnerText(const char*);
void CreationClub_CloseCreationClub();
extern uint32_t CreationClub_QueuedActions;
extern uint8_t CreationClub_bIsClosing;
extern uint8_t CreationClub_bDeletingMod;
extern uint8_t CreationClub_bChangedPluginOrder;
extern uint8_t Main_bGameDataLoaded;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool CreationClub_AttemptToCloseCreationClub()
{
    uint8_t value1 = Main_bGameDataLoaded;
    CreationClub_bIsClosing = 1;
    if (value1 == 0) {
        uint8_t value2 = CreationClub_bChangedPluginOrder;
        if (value2 == 0) {
            uint8_t value3 = CreationClub_bDeletingMod;
            if (value3 == 0) {
                CreationClub_CloseCreationClub();
                return true;
            }
            CreationClub_ShowSpinnerText("$Waiting for data...");
            CreationClub_QueuedActions |= 0x4;
            return false;
        }
        CreationClub_ShowSpinnerText("$Waiting for data...");
        CreationClub_QueuedActions |= 0x4;
        return false;
    }
    uint8_t value7 = CreationClub_bDeletingMod;
    if (value7 == 0) {
        CreationClub_CloseCreationClub();
        return true;
    }
    CreationClub_ShowSpinnerText("$Waiting for data...");
    CreationClub_QueuedActions |= 0x4;
    return false;
}
}   // namespace ns_CreationClub_AttemptToCloseCreationClub

// @f4 0x140b4f4e0  game/interface/menus/CreationClubMenu.cpp:1771
namespace ns_CreationClub_CloseCreationClub {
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
        VT_StringW = 7,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetMember(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetElement  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetElement(void* data, uint32_t index, Value* value);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsArray() const { return (Type & VTC_TypeMask) == VT_Array; }
    bool IsNull() const { return (Type & VTC_TypeMask) == VT_Null; }
    bool IsObject() const
    {
        uint32_t type = Type & VTC_TypeMask;
        return type == VT_Object || type == VT_Array || type == VT_DisplayObject || type == VT_Closure;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }

    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, count, IsDisplayObject());
    }
    bool GetElement(uint32_t index, Value* value) const { return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_GetElement(mValue.pData, index, value); }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

// The Creation Club menu's movie object.  src: reasoned
extern Scaleform::GFx::Value CreationClub_ManagerObj;
// The login movie object.  src: reasoned
extern Scaleform::GFx::Value CreationClub_LoginObj;
// The state flags of the Creation Club menu.  src: reasoned
extern uint32_t CreationClub_QueuedActions;
// The time until the menu may sign in again.  src: reasoned
extern int32_t CreationClub_NumFramesBeforeImageRelease;
// The wait before signing in again.  src: reasoned
extern const int32_t uNumFramesBeforeImageRelease_uValue_str;

namespace CreationClub {
// CreationClub::CleanupRequests  // src: modding community (Buffout 4 PDB)
void CleanupRequests();
// CreationClub::CleanupGFxValues  // src: modding community (Buffout 4 PDB)
void CleanupGFxValues();
// CreationClub::CloseCreationClub  // src: modding community (Buffout 4 PDB)
void CloseCreationClub();

// Drops the requests, returns the movies to the login screen and frees the values.
void CloseCreationClub()
{
    CleanupRequests();
    CreationClub_LoginObj.Invoke("HideSpinner", 0, 0, 0);
    CreationClub_ManagerObj.Invoke("BackToLogin", 0, 0, 0);
    CleanupGFxValues();
    CreationClub_QueuedActions |= 0x10;
    CreationClub_NumFramesBeforeImageRelease = uNumFramesBeforeImageRelease_uValue_str;
}
}
}   // namespace ns_CreationClub_CloseCreationClub

// @f4 0x140b4f590  game/interface/menus/CreationClubMenu.cpp:1814
namespace ns_CreationClub_FinishClosingCreationClub {
#pragma pack(push,1)
struct Target
{
    char pad000[0x25];
    unsigned short m_a : 8;
    unsigned short m_b : 8;
};
#pragma pack(pop)

extern "C" void* InterfaceStrings_QCreationClubMenu();
extern "C" void UIMessageQueue_AddMessage(void* a1, void* a2, int a3);
extern "C" void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern "C" char CreationClub_bChangedPluginOrder;
extern "C" void* appMain;

void CreationClub_FinishClosingCreationClub()
{
    void* manager = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    void* value = InterfaceStrings_QCreationClubMenu();
    UIMessageQueue_AddMessage(manager, value, UIMT_HIDE);
    if (CreationClub_bChangedPluginOrder != 0)
    {
        Target* p = (Target*)appMain;
        p->m_a = 1;
        p->m_b = 1;
        CreationClub_bChangedPluginOrder = 0;
    }
}
}   // namespace ns_CreationClub_FinishClosingCreationClub

// @f4 0x140b4f630  game/interface/menus/CreationClubMenu.cpp:2896
namespace ns_CreationClub_ProcessPendingImageLoads {

struct ImageDownloadRequest
{
    char pad00[0x3c];
    int state;                      // 0x3c
};

struct ImageReceiver
{
};

namespace CreationClub
{
    class DownloadedTextureData : public ImageReceiver
    {
    public:
        char pad00[0x18];
        int inUse;                  // 0x18
        int useCount;               // 0x1c
    };

    DownloadedTextureData* GetFreeDownloadedTexture();
    void ProcessPendingImageLoads();
}

void LoadDownloadedPngForImageReceiver(ImageDownloadRequest* request, ImageReceiver* receiver);

extern BSReadWriteLock CreationClub_LoadImageLock;
extern BSTArrayHeapAllocator CreationClub_PendingImageLoads;
extern uint32_t CreationClub_PendingImageLoads_iSize;

// src: PC_PDB_2019 0x140b4f630
void CreationClub::ProcessPendingImageLoads()
{
    CreationClub_LoadImageLock.LockForWrite();
    ImageDownloadRequest** data = (ImageDownloadRequest**)CreationClub_PendingImageLoads.data;
    ImageDownloadRequest** begin = CreationClub_PendingImageLoads_iSize == 0 ? 0 : data;
    ImageDownloadRequest** end = CreationClub_PendingImageLoads_iSize == 0 ? 0 : data + CreationClub_PendingImageLoads_iSize;
    for (ImageDownloadRequest** it = begin; it != end; ++it)
    {
        ImageDownloadRequest* request = *it;
        DownloadedTextureData* texture = GetFreeDownloadedTexture();
        if (texture)
        {
            LoadDownloadedPngForImageReceiver(request, texture);
            ++texture->useCount;
            texture->inUse = 1;
            request->state = 2;
        }
        else
        {
            request->state = 3;
        }
    }
    if (CreationClub_PendingImageLoads.data)
    {
        CreationClub_PendingImageLoads.Deallocate();
        CreationClub_PendingImageLoads_iSize = 0;
    }
    CreationClub_LoadImageLock.UnlockWrite();
}
}   // namespace ns_CreationClub_ProcessPendingImageLoads

// @f4 0x140b4f710  game/interface/menus/CreationClubMenu.cpp:2922
namespace ns_CreationClub_GetFreeDownloadedTexture {

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // A texture downloaded for the menu.  src: PC_PDB_2019 (class name and layout)
    class DownloadedTextureData {
    public:
        // How the texture is used.  src: PC_PDB_2019 (enum name); values src: reasoned
        enum USAGE : unsigned int {
            kUnused = 2,
            kFreed = 3,
        };

        // src: PC_PDB_2019 (bound names)
        static DownloadedTextureData* GetBestDataToUse(DownloadedTextureData* first, DownloadedTextureData* second);
        void FreeTexture();

        BSScaleformExternalTexture _SFTexture;  // +00
        USAGE _Usage;                           // +18
        unsigned int _UserCount;                // +1C
        unsigned int _CurrAge;                  // +20
    };

    // The menu's 125 texture slots.  src: reasoned
    extern DownloadedTextureData* CreationClub_DownloadedTexturesA;

    // src: PC_PDB_2019 (bound name)
    DownloadedTextureData* GetFreeDownloadedTexture();
}

// Picks the texture slot to reuse (a freed one, else the best one, else the oldest unused one), frees its texture
// and returns it.  src: PC_PDB_2019 0x140b4f710
CreationClub::DownloadedTextureData* CreationClub::GetFreeDownloadedTexture()
{
    DownloadedTextureData* textures = CreationClub_DownloadedTexturesA;
    DownloadedTextureData* best = 0;
    uint32_t oldest = 0;
    for (uint32_t i = 0; i < 125; ++i) {
        best = DownloadedTextureData::GetBestDataToUse(best, &textures[i]);
        if (best && best->_Usage == DownloadedTextureData::kFreed) {
            break;
        }
        if (textures[oldest]._Usage == DownloadedTextureData::kUnused && textures[oldest]._CurrAge > textures[i]._CurrAge) {
            oldest = i;
        }
    }
    if (!best) {
        best = &textures[oldest];
    }
    if (best) {
        best->FreeTexture();
    }
    return best;
}
}   // namespace ns_CreationClub_GetFreeDownloadedTexture

// @f4 0x140b4fea0  game/interface/menus/CreationClubMenu.cpp:2881
namespace ns_CreationClub_GetDownloadedTexture {
struct DownloadedTextureData {
    uint8_t data[0x28];
};

extern DownloadedTextureData* CreationClub_DownloadedTexturesA;
const char* BSScaleformExternalTexture_GetTextureName(DownloadedTextureData* entry);
extern "C" __declspec(dllimport) int __stdcall _stricmp(const char* str1, const char* str2);

static inline bool IsEmpty(const char* s)
{
    return !s || !*s;
}

DownloadedTextureData* CreationClub_GetDownloadedTexture(const char* astrTextureName)
{
    DownloadedTextureData* result = nullptr;
    for (uint32_t i = 0; !result && i < 0x7d; ++i) {
        DownloadedTextureData* entry = &CreationClub_DownloadedTexturesA[i];
        if ((!IsEmpty(BSScaleformExternalTexture_GetTextureName(entry)) && _stricmp(BSScaleformExternalTexture_GetTextureName(entry), astrTextureName) == 0) ||
            (IsEmpty(BSScaleformExternalTexture_GetTextureName(entry)) && (!astrTextureName || !*astrTextureName)))
        {
            result = &CreationClub_DownloadedTexturesA[i];
        }
    }
    return result;
}
}   // namespace ns_CreationClub_GetDownloadedTexture

// @f4 0x140b4ff60  game/interface/menus/CreationClubMenu.cpp:2956
namespace ns_CreationClub_OnDisplayImage {
struct MovieValue {
    void* objectInterface;
    uint32_t type;
    union {
        bool boolean;
        const char* string;
    } data;
};

struct Value {
    void* movie;
    uint32_t flags;
    uint32_t unk0c;
    void* root;
};

struct DownloadedTextureData {
    uint8_t unk00[0x18];
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t id;
};

extern int CreationClub_DownloadedTextureData_AgeCounter_S;

void Scaleform_GFx_Value_ObjectInterface_GetMember(void* movie, void* root, const char* name, MovieValue* value, bool isDisplayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* objectInterface, MovieValue* value, const char* data);
DownloadedTextureData* CreationClub_GetDownloadedTexture(const char* name);

void CreationClub_OnDisplayImage(Value* arDataObj)
{
    MovieValue imageNameVal;
    imageNameVal.objectInterface = 0;
    imageNameVal.type = 0;
    Scaleform_GFx_Value_ObjectInterface_GetMember(arDataObj->movie, arDataObj->root, "imageTextureName", &imageNameVal, (arDataObj->flags & 0x8F) == 0xA);

    if ((imageNameVal.type & 0x8F) == 6)
    {
        const char* name;
        if ((uint8_t)(imageNameVal.type >> 6) & 1)
            name = *(const char**)imageNameVal.data.string;
        else
            name = imageNameVal.data.string;

        DownloadedTextureData* entry = CreationClub_GetDownloadedTexture(name);
        if (entry != 0)
        {
            entry->unk18 = 0;
            entry->id = CreationClub_DownloadedTextureData_AgeCounter_S;
            ++CreationClub_DownloadedTextureData_AgeCounter_S;
        }
    }

    if ((uint8_t)(imageNameVal.type >> 6) & 1)
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(imageNameVal.objectInterface, &imageNameVal, imageNameVal.data.string);
}
}   // namespace ns_CreationClub_OnDisplayImage

// @f4 0x140b50550  game/interface/menus/CreationClubMenu.cpp:3155
namespace ns_CreationClub_QueueBundleDownload {
struct Movie;
struct Value;
struct ObjectInterface { void* methods; Movie* movie; };
bool Scaleform_GFx_Value_ObjectInterface_GetMember(ObjectInterface*, void*, const char*, Value*, bool);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(ObjectInterface*, void*, const char*, const Value*, bool);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface*, Value*, void*);
uint32_t Scaleform_GFx_Value_ObjectInterface_GetArraySize(ObjectInterface*, void*);
bool Scaleform_GFx_Value_ObjectInterface_GetElement(ObjectInterface*, void*, uint32_t, Value*);
void UIUtils_CreateManagedString(Movie*, Value*, const char*);
void CreationClub_QueueCreationDownload(Value* item);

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
    void* movieState;

    Value() : objectInterface(0), type(Undefined) {}
    explicit Value(bool value) : objectInterface(0), type(Boolean) { data.boolean = value; }
    explicit Value(uint32_t value) : objectInterface(0), type(UInt) { data.integer = value; }
    bool IsManaged() const { return (static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0; }
    ValueType Type() const { return static_cast<ValueType>(type & Mask); }
    const char* String() const { return IsManaged() ? *data.managedString : data.string; }
    bool Get(const char* member, Value& result) const {
        return Scaleform_GFx_Value_ObjectInterface_GetMember(objectInterface, data.object, member, &result, (type & Mask) == DisplayObject);
    }
    void Set(const char* member, Value& value) {
        Scaleform_GFx_Value_ObjectInterface_SetMember(objectInterface, data.object, member, &value, Type() == DisplayObject);
    }
    void Release() {
        if (IsManaged()) Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
    }
    void Clear() {
        if (IsManaged()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
            objectInterface = 0;
        }
        type = Undefined;
    }
    uint32_t Size() const { return Scaleform_GFx_Value_ObjectInterface_GetArraySize(objectInterface, data.object); }
    void At(uint32_t index, Value& value) const { Scaleform_GFx_Value_ObjectInterface_GetElement(objectInterface, data.object, index, &value); }
};
extern Value CreationClub_CreationDataMap;
extern Value CreationClub_ManagerObj;

void CreationClub_QueueBundleDownload(Value* arBundle) {
    Value newString, bundleCreation, numDownloads, version, localVersion, bundleIDs, bundleId;
    {
        Value zero(0u);
        arBundle->Set("bundleDownloadsFinished", zero);
        zero.Release();
    }
    arBundle->Get("bundleIDs", bundleIDs);
    for (uint32_t index = 0; index < bundleIDs.Size(); ++index) {
        bundleIDs.At(index, bundleCreation);
        CreationClub_CreationDataMap.Get(bundleCreation.String(), bundleCreation);
        {
            Value owned(true);
            bundleCreation.Set("owned", owned);
            owned.Release();
        }
        arBundle->Get("contentId", bundleId);
        UIUtils_CreateManagedString(CreationClub_ManagerObj.objectInterface->movie, &newString, bundleId.String());
        bundleCreation.Set("bundleDownloadOwnerID", newString);
        if (bundleCreation.Get("localVersion", localVersion) && localVersion.Type() == Value::Number &&
            bundleCreation.Get("version", version) && version.Type() == Value::Number &&
            static_cast<int32_t>(localVersion.data.number) == static_cast<int32_t>(version.data.number)) {
            arBundle->Get("bundleDownloadsFinished", numDownloads);
            Value count(numDownloads.data.integer + 1);
            arBundle->Set("bundleDownloadsFinished", count);
            count.Release();
        } else {
            CreationClub_QueueCreationDownload(&bundleCreation);
        }
    }
    bundleId.Clear();
    bundleIDs.Clear();
    localVersion.Clear();
    version.Clear();
    numDownloads.Clear();
    bundleCreation.Clear();
    newString.Clear();
}
}   // namespace ns_CreationClub_QueueBundleDownload

// @f4 0x140b514e0  game/interface/menus/CreationClubMenu.cpp:3341
namespace ns_CreationClub_UninstallCreation_NoUpdate {
class BSFixedString {
public:
    BSFixedString() throw();
    ~BSFixedString() throw();
    const char* data;
};

struct GFxValue {
    void* pObjectInterface;
    uint32_t type;
    union {
        uint64_t uVal;
        bool bVal;
    };
    uint64_t unk18;

    GFxValue() : pObjectInterface(0), type(0) {}
    GFxValue(bool b) : pObjectInterface(0), type(2), bVal(b) {}
    ~GFxValue();
    bool IsManagedValue() const { return ((type >> 6) & 1) != 0; }
};

struct BSScrapArrayAllocator {
    ScrapHeap* allocator;
    void* data;
    uint32_t capacity;

    BSScrapArrayAllocator() : allocator(0), data(0), capacity(0) {}
};

struct ScrapArray {
    BSScrapArrayAllocator alloc;
    BSTArrayBase base;

    ScrapArray();
    ~ScrapArray();

    bool empty() const { return base.size == 0; }
    BSFixedString* begin() const { return empty() ? 0 : (BSFixedString*)alloc.data; }
    BSFixedString* end() const { return empty() ? 0 : (BSFixedString*)alloc.data + base.size; }
};

struct SomeObj {
    uint64_t unk[8];
};

struct Value {
    void* p0;
    uint32_t flags;
    uint32_t padc;
    void* p10;

    void CreationClub_UninstallCreation_NoUpdate();
};

extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern uint8_t CreationClub_bDeletingMod;

void BSFixedString_ctor(BSFixedString*) throw();
const char* BSFixedString_QString(BSFixedString*) throw();
void CreationClubPluginUtility_GetManifestFilepath(Value*, BSFixedString*) throw();
void BSSystemFileStorage_ctor(SomeObj*, const char*, int, int) throw();
bool BSSystemFileStorage_IsGood(SomeObj*) throw();
void BSSystemFileStorage_dtor(SomeObj*) throw();
void BSTArrayBase_ctor(BSTArrayBase*) throw();
void BSTArrayBase_dtor(BSTArrayBase*) throw();
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator*) throw();
void CreationClubPluginUtility_GetPluginFilesFromManifest(SomeObj*, ScrapArray*) throw();
void* TESDataHandler_GetListFile(void*, const char*) throw();
void TESFile_SetChecked(void*, int) throw();
void Scaleform_GFx_Value_ObjectInterface_SetMember(void*, void*, const char*, const GFxValue&, bool) throw();
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, GFxValue*, uint64_t) throw();

BSFixedString::BSFixedString() throw() {
    BSFixedString_ctor(this);
}

ScrapArray::ScrapArray() {
    BSTArrayBase_ctor(&base);
}

ScrapArray::~ScrapArray() {
    if (alloc.data) {
        BSFixedString* items = (BSFixedString*)alloc.data;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~BSFixedString();
        }
        BSScrapArrayAllocator_Deallocate(&alloc);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}

GFxValue::~GFxValue() {
    if (IsManagedValue()) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, uVal);
        pObjectInterface = 0;
    }
    type = 0;
}

void Value::CreationClub_UninstallCreation_NoUpdate() {
    BSFixedString strmanifestName;
    CreationClubPluginUtility_GetManifestFilepath(this, &strmanifestName);
    SomeObj manifestFile;
    BSSystemFileStorage_ctor(&manifestFile, BSFixedString_QString(&strmanifestName), BSSystemFile::AM_RDONLY, BSSystemFile::OM_NONE);
    if (BSSystemFileStorage_IsGood(&manifestFile)) {
        ScrapArray pluginFiles;
        CreationClubPluginUtility_GetPluginFilesFromManifest(&manifestFile, &pluginFiles);
        for (BSFixedString* it = pluginFiles.begin(); it != pluginFiles.end(); ++it) {
            void* found = TESDataHandler_GetListFile(BSTSingletonSDMBase_pinstanceS_TESDataHandler, BSFixedString_QString(it));
            if (found) {
                TESFile_SetChecked(found, 0);
            }
        }
        GFxValue undefVal;
        Scaleform_GFx_Value_ObjectInterface_SetMember(p0, p10, "installQueued", undefVal, (flags & 0x8f) == 0xa);
        Scaleform_GFx_Value_ObjectInterface_SetMember(p0, p10, "uninstallQueued", GFxValue(true), (flags & 0x8f) == 0xa);
    }
    CreationClub_bDeletingMod = 0;
    BSSystemFileStorage_dtor(&manifestFile);
}
}   // namespace ns_CreationClub_UninstallCreation_NoUpdate

// @f4 0x140b516f0  game/interface/menus/CreationClubMenu.cpp:3370
namespace ns_CreationClub_SetLoadedPlugins {
extern "C" void CreationClub_PopulateLibraryPluginList();
extern "C" void TESDataHandler_SortAndLoadPluginsFromPluginsFile(void* self, bool flag);
extern "C" void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern "C" uint8_t CreationClub_bChangedPluginOrder;

extern "C" void CreationClub_SetLoadedPlugins(bool abRefreshData)
{
    uint8_t saved = abRefreshData;
    if (abRefreshData) {
        CreationClub_PopulateLibraryPluginList();
    }
    TESDataHandler_SortAndLoadPluginsFromPluginsFile(BSTSingletonSDMBase_pinstanceS_TESDataHandler, true);
    if (!saved) {
        CreationClub_PopulateLibraryPluginList();
    }
    CreationClub_bChangedPluginOrder = 1;
}
}   // namespace ns_CreationClub_SetLoadedPlugins

// @f4 0x140b51730  game/interface/menus/CreationClubMenu.cpp:1854
namespace ns_CreationClub_ShowDetailsPageError {
struct CCManager
{
    uint8_t pad0[0x8];
    void* movie;
};

struct BSString
{
    void* m0;
    uint32_t m8;
};

struct GFxValue
{
    void* m0;
    uint32_t m8;
    uint8_t padc[0x4];
    void* m10;
};

extern CCManager* volatile CreationClub_ManagerObj;
extern int CreationClub_ManagerObj_Type;
extern void* CreationClub_ManagerObj_mValue_IValue;
extern unsigned char str_empty[];
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void BSStringT_char_1_DynamicMemoryManagementPol_Set(void* str, const char* src, int len);
void UIUtils_CreateManagedString(void* movie, void* value, const char* str);
void Scaleform_GFx_Value_ObjectInterface_Invoke(void* self, void* a, void* b, const char* name, void* value, int64_t count, uint8_t flag);
void MemoryManager_Deallocate(void* mgr, void* ptr, int flag);
void MemoryManager_UpdateInitState(void* mgr, void* ptr);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* obj, void* value, void* data);

void CreationClub_ShowDetailsPageError(const char* astrErrorText, int aErrorType, int aErrorResult)
{
    BSString errorText;
    GFxValue errorTextVal;
    errorTextVal.m0 = 0;
    (&errorTextVal.m8)[0] = 0;
    errorText.m0 = 0;
    errorText.m8 = 0;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&errorText, astrErrorText, 0);

    const char* text = (const char*)errorText.m0;
    UIUtils_CreateManagedString(CreationClub_ManagerObj->movie, &errorTextVal,
                  text ? text : (const char*)str_empty);

    uint8_t flag = (uint8_t)((CreationClub_ManagerObj_Type & 0x8f) == 0xa);
    Scaleform_GFx_Value_ObjectInterface_Invoke(CreationClub_ManagerObj, CreationClub_ManagerObj_mValue_IValue, 0, "ShowDetailsPageError", &errorTextVal, 1, flag);

    if (text != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (void*)text, 0);
    }
    if ((uint8_t)(errorTextVal.m8 >> 6) & 1)
    {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(errorTextVal.m0, &errorTextVal, (&errorTextVal.m10)[0]);
    }
}
}   // namespace ns_CreationClub_ShowDetailsPageError

// @f4 0x140b51d80  game/interface/menus/CreationClubMenu.cpp:3506
namespace ns_CreationClub_AddCreationDataToPluginArray {
// Generic value record: object handle, type word with flags, and a data word.
struct Value {
    void* obj;              // +0x00
    unsigned int Type;      // +0x08 (low 5 bits: kind, bit 6: refcounted)
    unsigned int pad;       // +0x0c
    void* data;             // +0x10
    char tail[8];           // +0x18
};

extern Value CreationClub_LibraryPluginArray;

static inline bool IsObjectKind(unsigned int t) { return (t & 0x8f) == 0xa; }
static inline bool IsRefcounted(unsigned int t) { return ((t >> 6) & 1) != 0; }

unsigned int Scaleform_GFx_Value_ObjectInterface_GetArraySize(void* obj, void* data);
void Scaleform_GFx_Value_ObjectInterface_GetElement(void* obj, void* data, unsigned int index, Value* out);
void Scaleform_GFx_Value_ObjectInterface_GetMember(void* obj, void* data, const char* name, Value* out, bool isObject);
void Scaleform_GFx_Value_ObjectInterface_SetMember(void* obj, void* data, const char* name, Value* in, bool isObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* obj, Value* value, void* data);

// Walks a generic array; for each element whose filename matches, stores the source value into its dataObj member.
void CreationClub_AddCreationDataToPluginArray(const char* astrPluginName, Value* arModDataObj)
{
    unsigned int count;
    if ((CreationClub_LibraryPluginArray.Type & 0x8f) == 9)
        count = Scaleform_GFx_Value_ObjectInterface_GetArraySize(CreationClub_LibraryPluginArray.obj, CreationClub_LibraryPluginArray.data);
    else
        count = 0;

    for (unsigned int i = 0; i < count; ++i) {
        Value pluginObj;
        Value currentText;
        Value tempVal;
        pluginObj.obj = nullptr; pluginObj.Type = 0;
        currentText.obj = nullptr; currentText.Type = 0;
        tempVal.obj = nullptr; tempVal.Type = 0;

        Scaleform_GFx_Value_ObjectInterface_GetElement(CreationClub_LibraryPluginArray.obj, CreationClub_LibraryPluginArray.data, i, &pluginObj);
        Scaleform_GFx_Value_ObjectInterface_GetMember(pluginObj.obj, pluginObj.data, "filename", &currentText, IsObjectKind(pluginObj.Type));
        void* fieldData = IsRefcounted(currentText.Type) ? *static_cast<void**>(currentText.data) : currentText.data;
        if (_stricmp(astrPluginName, static_cast<const char*>(fieldData)) == 0) {
            Scaleform_GFx_Value_ObjectInterface_GetMember(arModDataObj->obj, arModDataObj->data, "text", &tempVal, IsObjectKind(arModDataObj->Type));
            Scaleform_GFx_Value_ObjectInterface_SetMember(pluginObj.obj, pluginObj.data, "text", &tempVal, IsObjectKind(pluginObj.Type));
            Scaleform_GFx_Value_ObjectInterface_SetMember(pluginObj.obj, pluginObj.data, "dataObj", arModDataObj, IsObjectKind(pluginObj.Type));
        }
        if (IsRefcounted(tempVal.Type)) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(tempVal.obj, &tempVal, tempVal.data);
            tempVal.obj = nullptr;
        }
        bool fieldRef = IsRefcounted(currentText.Type);
        tempVal.Type = 0;
        if (fieldRef) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(currentText.obj, &currentText, currentText.data);
            currentText.obj = nullptr;
        }
        bool elemRef = IsRefcounted(pluginObj.Type);
        currentText.Type = 0;
        if (elemRef) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pluginObj.obj, &pluginObj, pluginObj.data);
            pluginObj.obj = nullptr;
        }
    }
}
}   // namespace ns_CreationClub_AddCreationDataToPluginArray

// @f4 0x140b54520  game/interface/menus/CreationClubMenu.cpp:793
#pragma push_macro("SF_INLINE")
namespace ns_CreationClub_GetAsyncRequestByID {

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform


// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
};

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct AsyncModRequest {
        virtual ~AsyncModRequest();
        uint64_t handle;
    };

    // The pending requests and the requests not sent yet.  src: reasoned
    extern BSTArray<AsyncModRequest*> CreationClub_AsyncRequestLog;
    extern BSTArray<AsyncModRequest*> CreationClub_PendingRequests;

    // src: PC_PDB_2019 (bound name)
    AsyncModRequest* GetAsyncRequestByID(uint64_t aReqID);
}

// The pending or queued request with the given handle, or null.  src: PC_PDB_2019 0x140b54520
CreationClub::AsyncModRequest* CreationClub::GetAsyncRequestByID(uint64_t aReqID)
{
    AsyncModRequest* request = 0;
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < CreationClub_AsyncRequestLog.size; ++i) {
        if (index != (uint32_t)-1) {
            break;
        }
        if (CreationClub_AsyncRequestLog[i]->handle == aReqID) {
            index = i;
        }
    }
    if (index != (uint32_t)-1) {
        request = CreationClub_AsyncRequestLog[index];
    } else {
        index = (uint32_t)-1;
        for (uint32_t i = 0; i < CreationClub_PendingRequests.size; ++i) {
            if (index != (uint32_t)-1) {
                break;
            }
            if (CreationClub_PendingRequests[i]->handle == aReqID) {
                index = i;
            }
        }
        if (index != (uint32_t)-1) {
            request = CreationClub_PendingRequests[index];
        }
    }
    return request;
}
}   // namespace ns_CreationClub_GetAsyncRequestByID
#pragma pop_macro("SF_INLINE")

// @f4 0x140b545e0  game/interface/menus/CreationClubMenu.cpp:2779
namespace ns_CreationClub_LoadPNGIntoScaleformTexture {
// src: reasoned name from the downloaded image name and encoded payload.
struct ImageDownloadRequest {
    const void* vtable;
    uintptr_t reservedRequestHeader1;
    uintptr_t reservedRequestHeader2;
    uintptr_t reservedRequestHeader3;
    const char* name;
    uintptr_t reservedRequestHeader4;
    unsigned char* data;
    int size;
};

struct ImageReceiver;
struct TextureRenderer;
struct RendererTexture;

// src: reasoned name from the renderer texture stored in this object.
struct NiTexture {
    const void* vtable;
    uintptr_t reservedTextureHeader1;
    uintptr_t reservedTextureHeader2;
    uintptr_t reservedTextureHeader3;
    uintptr_t reservedTextureHeader4;
    uintptr_t reservedTextureHeader5;
    uintptr_t reservedTextureHeader6;
    RendererTexture* pRendererTexture;
};

// src: reasoned names from the decoder's memory stream and PNG work buffers.
struct ImageCallbacks {
    int (*read)(void*, char*, int);
    void (*skip)(void*, int);
    int (*eof)(void*);
};

struct ImageDecodeContext {
    unsigned int width;
    unsigned int height;
    int inputComponents;
    int outputComponents;
    ImageCallbacks callbacks;
    void* callbackUserData;
    int readFromCallbacks;
    int bufferLength;
    unsigned char callbackBuffer[128];
    const unsigned char* next;
    const unsigned char* end;
    const unsigned char* start;
};

struct PngDecodeState {
    ImageDecodeContext* context;
    unsigned char* compressed;
    unsigned char* expanded;
    unsigned char* pixels;
};

// src: reasoned name from the aligned allocation holding the pixel copy.
typedef unsigned char* AlignedPixelBuffer;

// src: reasoned name from the BSFixedString constructor and destructor.
typedef const char* FixedStringStorage;

// src: RTTI.
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern int stbi_vertically_flip_on_load_CreationClubMenu;
extern const char* stbi_g_failure_reason_CreationClubMenu;
extern const char str_empty[];
extern const char str_unknown_image_type[];
extern TextureRenderer BSGraphics_gRenderer;

int stbi_check_png_header_CreationClubMenu(ImageDecodeContext* context);
int stbi_parse_png_file_CreationClubMenu(PngDecodeState* png, int scan, int requestedComponents);
void MemoryManager_AutoScrapBuffer_ctor_uint64(AlignedPixelBuffer* buffer, size_t size, int alignment);
void MemoryManager_AutoScrapBuffer_dtor(AlignedPixelBuffer* buffer);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
FixedStringStorage* BSFixedString_ctor_char(FixedStringStorage* name, const char* text);
void BSFixedString_dtor(FixedStringStorage* name);
NiTexture* NiTexture_CreateEmpty(const FixedStringStorage* name, void* source, bool dynamic);
RendererTexture* BSGraphics_Renderer_CreateTextureFromBuffer(TextureRenderer* renderer, int width, int height, const void* pixels,
                              bool generateMipmaps, bool renderTarget, int mipLevels, int format, bool dynamic);
void BSScaleformExternalTexture_SetTexture(ImageReceiver* receiver, NiTexture* texture);
void BSScaleformExternalTexture_QGamebryoTexture(ImageReceiver* receiver);

// src: reasoned name from the decoder's row count and pixel component count.
struct DecodedImageInfo {
    int height;
    int components;
};

// src: reasoned from PNG decoding and passing the loaded texture to the UI receiver.
void LoadDownloadedPngForImageReceiver(ImageDownloadRequest* request, ImageReceiver* apDestData) {
    if (!request || !apDestData) {
        return;
    }

    int width = 0;
    ImageDecodeContext context;
    const unsigned char* data = request->data;
    context.start = data;
    DecodedImageInfo info;
    info.height = 0;
    info.components = 0;
    context.callbacks.read = nullptr;
    context.readFromCallbacks = 0;
    context.end = data + request->size;
    context.next = data;

    const int isPng = stbi_check_png_header_CreationClubMenu(&context);
    context.next = context.start;
    unsigned char* pixels = nullptr;
    if (isPng) {
        PngDecodeState png;
        png.context = &context;
        unsigned char* decoderOwnedPixels;
        if (stbi_parse_png_file_CreationClubMenu(&png, 0, 0)) {
            pixels = png.pixels;
            decoderOwnedPixels = nullptr;
            width = png.context->width;
            int& components = info.components;
            components = png.context->outputComponents;
            info.height = png.context->height;
        } else {
            decoderOwnedPixels = png.pixels;
        }

        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, decoderOwnedPixels, false);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, png.expanded, false);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, png.compressed, false);
    } else {
        stbi_g_failure_reason_CreationClubMenu = str_unknown_image_type;
    }

    const int height = info.height;
    const int components = info.components;

    if (stbi_vertically_flip_on_load_CreationClubMenu && pixels) {
        const int halfHeight = height >> 1;
        for (int row = 0; row < halfHeight; ++row) {
            for (int column = 0; column < width; ++column) {
                for (int channel = 0; channel < components; ++channel) {
                    const ptrdiff_t bottom =
                        ((static_cast<ptrdiff_t>(height) - row - 1) * width + column) * components + channel;
                    const ptrdiff_t top = (static_cast<ptrdiff_t>(row) * width + column) * components + channel;
                    const unsigned char sample = pixels[top];
                    pixels[top] = pixels[bottom];
                    pixels[bottom] = sample;
                }
            }
        }
    }

    const size_t size = components * height * width;
    AlignedPixelBuffer imageBuffer;
    MemoryManager_AutoScrapBuffer_ctor_uint64(&imageBuffer, size, 8);
    memcpy_s(imageBuffer, size, pixels, size);

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pixels, false);

    NiTexture* texture;
    {
        FixedStringStorage name;
        const char* textureName = request->name ? request->name : str_empty;
        texture = NiTexture_CreateEmpty(BSFixedString_ctor_char(&name, textureName), nullptr, false);
        BSFixedString_dtor(&name);
    }

    const int rgbaComponents = 4;
    const int rgba8UnormFormat = 28;
    if (components == rgbaComponents) {
        texture->pRendererTexture =
            BSGraphics_Renderer_CreateTextureFromBuffer(&BSGraphics_gRenderer, width, height, imageBuffer, false, false, BSGraphics::USAGE_DEFAULT, rgba8UnormFormat, false);
    }

    BSScaleformExternalTexture_SetTexture(apDestData, texture);
    BSScaleformExternalTexture_QGamebryoTexture(apDestData);

    void* encodedData = request->data;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, encodedData, false);
    MemoryManager_AutoScrapBuffer_dtor(&imageBuffer);
}
}   // namespace ns_CreationClub_LoadPNGIntoScaleformTexture

// @f4 0x140b54a80  game/interface/menus/CreationClubMenu.cpp:834
#pragma push_macro("SF_INLINE")
namespace ns_CreationClub_AddAsyncRequest_NoCreate {

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// The engine's reader-writer lock.  src: PC_PDB_2019 (class name)
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 (bound names)
    void LockForWrite();
    void UnlockWrite();
    bool IsWritingThread();
    bool IsLocked() const { return (lockValue & 0x0FFFFFFF) != 0; }
    uint32_t threadID;
    volatile int lockValue;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != (uint32_t)-1) {
            new (&static_cast<T*>(data)[index]) T(item);
        }
        return index;
    }
};

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name)
    struct AsyncModRequest;

    // The pending requests, the requests added while the list is being walked, and their lock.  src: reasoned
    extern BSTArray<AsyncModRequest*> CreationClub_AsyncRequestLog;
    extern BSTArray<AsyncModRequest*> CreationClub_PendingRequests;
    extern BSReadWriteLock CreationClub_AsyncLogLock;

    // src: PC_PDB_2019 (bound name)
    void AddAsyncRequest_NoCreate(AsyncModRequest* apAddRequest);
}

// Adds a request to the pending list; when this thread already holds the list's lock for writing, the request waits
// in the second list.  src: PC_PDB_2019 0x140b54a80
void CreationClub::AddAsyncRequest_NoCreate(AsyncModRequest* apAddRequest)
{
    if (CreationClub_AsyncLogLock.IsLocked() && CreationClub_AsyncLogLock.IsWritingThread()) {
        CreationClub_PendingRequests.Add(apAddRequest);
    } else {
        CreationClub_AsyncLogLock.LockForWrite();
        CreationClub_AsyncRequestLog.Add(apAddRequest);
        CreationClub_AsyncLogLock.UnlockWrite();
    }
}
}   // namespace ns_CreationClub_AddAsyncRequest_NoCreate
#pragma pop_macro("SF_INLINE")

// @f4 0x140b54e20  game/interface/menus/CreationClubMenu.cpp:919
namespace ns_CreationClub_DoLinkedLogin {
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSPlatform;
extern "C" void BSPlatform_BSBethesdaPlatform_Logout(void* self);
extern "C" void CreationClub_ShowSpinnerText(const char* text);
extern "C" void* BSSystemUtility_QInstance();
extern "C" void CreationClub_SteamAuthLoginCallback();
extern "C" void BSSystemUtility_AuthenticateUser(void* self);

extern "C" void CreationClub_DoLinkedLogin()
{
    BSPlatform_BSBethesdaPlatform_Logout(BSTSingletonSDMBase_pinstanceS_BSPlatform);
    CreationClub_ShowSpinnerText("$Logging you in...");
    void* obj = BSSystemUtility_QInstance();
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0xA8) = &CreationClub_SteamAuthLoginCallback;
    void* obj2 = BSSystemUtility_QInstance();
    BSSystemUtility_AuthenticateUser(obj2);
}
}   // namespace ns_CreationClub_DoLinkedLogin

// @f4 0x140b54e70  game/interface/menus/CreationClubMenu.cpp:941
namespace ns_CreationClub_InitCreationStagingFolders {

// src: PDB 1.10.155
struct FixedLengthMemoryManagementPol_260 {
    char pMemberString[260];
};

// src: PDB 1.10.155
struct BSStaticStringT_260 : FixedLengthMemoryManagementPol_260 {
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;

    BSStaticStringT_260() : pString(nullptr), sLen(0), sMaxLen(0) {}
};

extern const char str_empty[];
extern const char str_s_s[];  // "%s%s"
extern const char str_sdata[];  // "%sdata"
extern const char str_s_s_6[];  // "%s%s/"
extern const char* sCreationsDownloadDirectory_uValue_str;
extern unsigned char CreationClub_strCKMDownloadFolder[];

extern BSGameDataSystemUtility* BSGameDataSystemUtility_QInstance();
extern void BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(void* dst, const char* fmt, ...);
extern bool BSSystemDir_MakeDir(const char* path);
extern void BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(void* dst, const char* fmt, ...);

// CreationClub::InitCreationStagingFolders // src: PDB 1.10.155
void CreationClub_InitCreationStagingFolders(void* this_ptr) {
    const char* str = sCreationsDownloadDirectory_uValue_str;
    BSStaticStringT_260 strPath;
    BSGameDataSystemUtility* utility = BSGameDataSystemUtility_QInstance();
    BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(&strPath, str_s_s, utility->cModsStagingDirectory, str);
    const char* fallback = str_empty;
    const char* pString = strPath.pString != nullptr ? strPath.pString : fallback;
    BSSystemDir_MakeDir(pString);
    utility = BSGameDataSystemUtility_QInstance();
    BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(&strPath, str_sdata, utility->cModsStagingDirectory);
    pString = strPath.pString != nullptr ? strPath.pString : fallback;
    BSSystemDir_MakeDir(pString);
    const char* downloadDir = sCreationsDownloadDirectory_uValue_str;
    utility = BSGameDataSystemUtility_QInstance();
    BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(CreationClub_strCKMDownloadFolder, str_s_s_6, utility->cModsStagingDirectory, downloadDir);
}
}   // namespace ns_CreationClub_InitCreationStagingFolders

// @f4 0x140b55140  game/interface/menus/CreationClubMenu.cpp:1554
namespace ns_CreationClubMenu_lambda_056534fd_operator_call {
extern "C" void BSSystemFile_DeleteFileA(const char* path);

extern "C" int CreationClubMenu_lambda_056534fd_operator_call(void* self, const char* apFilePath)
{
    char* dot = const_cast<char*>(strrchr(apFilePath, '.'));
    if (dot != nullptr) {
        if (_stricmp(dot, ".ckm") == 0) {
            BSSystemFile_DeleteFileA(apFilePath);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_CreationClubMenu_lambda_056534fd_operator_call

// @f4 0x140b55190  game/interface/menus/CreationClubMenu.cpp:1561
namespace ns_CreationClubMenu_lambda_056534fd_helper_func_cdecl {
void BSSystemFile_DeleteFileA(const char* path);

int32_t CreationClubMenu_lambda_056534fd_helper_func_cdecl(const char* apFilePath)
{
    const char* extension = strrchr(apFilePath, '.');
    if (extension && _stricmp(extension, ".ckm") == 0)
        BSSystemFile_DeleteFileA(apFilePath);
    return BSContainer::Continue;
}
}   // namespace ns_CreationClubMenu_lambda_056534fd_helper_func_cdecl

// @f4 0x140b55310  game/interface/menus/CreationClubMenu.cpp:1712
#pragma push_macro("SF_INLINE")
namespace ns_CreationClub_ConfirmCloseCC {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// A receiver of a message box's answer.  src: PC_PDB_2019 (class name)
class IMessageBoxCallback {
public:
    virtual ~IMessageBoxCallback();
};

// How a message box warns.  src: PC_PDB_2019 (enum name)
enum WARNING_TYPES {
    kWarning_ModManager = 0x14,
};

// Shows the game's message boxes.  src: PC_PDB_2019 (class name)
class MessageMenuManager {
public:
    // src: PC_PDB_2019 (bound name)
    void CreateYesNoMessage(const char* title, const char* body, IMessageBoxCallback* callback, WARNING_TYPES type,
                            bool flag1, bool flag2);
};

// The message box singleton.  src: reasoned
extern MessageMenuManager* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // Resets the changed creations when the user answers yes.  src: PC_PDB_2019 (class name); layout src: reasoned
    // (0x10 bytes)
    class CreationChanged_ConfirmResetCallback : public IMessageBoxCallback {
    public:
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
        CreationChanged_ConfirmResetCallback() : answer(0) {}
        int answer;
    };

    // The menu's movie root and whether creations were changed.  src: reasoned
    extern Scaleform::GFx::Value CreationClub_ManagerObj;
    extern bool CreationClub_bChangedPluginOrder;

    // src: PC_PDB_2019 (bound name)
    void ConfirmCloseCC();
}

// When creations were changed, asks the user to confirm resetting them; otherwise closes the menu.
// src: PC_PDB_2019 0x140b55310
void CreationClub::ConfirmCloseCC()
{
    if (CreationClub_bChangedPluginOrder) {
        BSTSingletonSDMBase_pinstanceS_MessageMenuManager->CreateYesNoMessage("", "$ChangedCreations_ConfirmReset", new CreationChanged_ConfirmResetCallback(),
                                          kWarning_ModManager, false, false);
    } else {
        CreationClub_ManagerObj.Invoke("onConfirmCloseManager", 0, 0, 0);
    }
}
}   // namespace ns_CreationClub_ConfirmCloseCC
#pragma pop_macro("SF_INLINE")

// @f4 0x140b55610  game/interface/menus/CreationClubMenu.cpp:1763
namespace ns_CreationClub_CleanupGFxValues {
extern unsigned int CreationClub_ManagerObj_Type;
extern unsigned __int64 CreationClub_ManagerObj_mValue_IValue;
extern unsigned __int64 CreationClub_ManagerObj;
extern unsigned int CreationClub_LoginObj_Type;
extern unsigned __int64 CreationClub_LoginObj_mValue_IValue;
extern unsigned __int64 CreationClub_LoginObj;
extern unsigned int CreationClub_CreationCategoryArray_Type;
extern unsigned __int64 CreationClub_CreationCategoryArray_mValue_IValue;
extern unsigned __int64 CreationClub_CreationCategoryArray;
extern unsigned int CreationClub_CreationDataMap_Type;
extern unsigned __int64 CreationClub_CreationDataMap_mValue_IValue;
extern unsigned __int64 CreationClub_CreationDataMap;
extern unsigned int CreationClub_LibraryPluginArray_Type;
extern unsigned __int64 CreationClub_LibraryPluginArray_mValue_IValue;
extern unsigned __int64 CreationClub_LibraryPluginArray;
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(unsigned __int64, void*, unsigned __int64);

void CreationClub_CleanupGFxValues()
{
	if (((unsigned char)(CreationClub_ManagerObj_Type >> 6) & 1))
	{
	Scaleform_GFx_Value_ObjectInterface_ObjectRelease(CreationClub_ManagerObj, &CreationClub_ManagerObj, CreationClub_ManagerObj_mValue_IValue);
	CreationClub_ManagerObj = 0;
	}
	unsigned int v0 = CreationClub_LoginObj_Type;
	CreationClub_ManagerObj_Type = 1;
	if (((unsigned char)(v0 >> 6) & 1))
	{
	Scaleform_GFx_Value_ObjectInterface_ObjectRelease(CreationClub_LoginObj, &CreationClub_LoginObj, CreationClub_LoginObj_mValue_IValue);
	CreationClub_LoginObj = 0;
	}
	unsigned int v1 = CreationClub_CreationCategoryArray_Type;
	CreationClub_LoginObj_Type = 1;
	if (((unsigned char)(v1 >> 6) & 1))
	{
	Scaleform_GFx_Value_ObjectInterface_ObjectRelease(CreationClub_CreationCategoryArray, &CreationClub_CreationCategoryArray, CreationClub_CreationCategoryArray_mValue_IValue);
	CreationClub_CreationCategoryArray = 0;
	}
	unsigned int v2 = CreationClub_CreationDataMap_Type;
	CreationClub_CreationCategoryArray_Type = 1;
	if (((unsigned char)(v2 >> 6) & 1))
	{
	Scaleform_GFx_Value_ObjectInterface_ObjectRelease(CreationClub_CreationDataMap, &CreationClub_CreationDataMap, CreationClub_CreationDataMap_mValue_IValue);
	CreationClub_CreationDataMap = 0;
	}
	unsigned int v3 = CreationClub_LibraryPluginArray_Type;
	CreationClub_CreationDataMap_Type = 1;
	if (((unsigned char)(v3 >> 6) & 1))
	{
	Scaleform_GFx_Value_ObjectInterface_ObjectRelease(CreationClub_LibraryPluginArray, &CreationClub_LibraryPluginArray, CreationClub_LibraryPluginArray_mValue_IValue);
	CreationClub_LibraryPluginArray = 0;
	}
	CreationClub_LibraryPluginArray_Type = 1;
}
}   // namespace ns_CreationClub_CleanupGFxValues

// @f4 0x140b55740  game/interface/menus/CreationClubMenu.cpp:1782
namespace ns_CreationClub_CleanupTextureData {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

struct Slot {
    char state[0x28];
};

extern int CreationClub_DownloadedTextureData_AgeCounter_S;
extern Slot* CreationClub_DownloadedTexturesA;

void CreationClub_DownloadedTextureData_FreeTexture(Slot* slot) throw();
void BSScaleformExternalTexture_dtor(Slot* slot) throw();

void CreationClub_CleanupTextureData()
{
    CreationClub_DownloadedTextureData_AgeCounter_S = 0;
    for (int i = 0; i < 0x7d; ++i)
        CreationClub_DownloadedTextureData_FreeTexture(&CreationClub_DownloadedTexturesA[i]);
    Slot* slots = CreationClub_DownloadedTexturesA;
    if (slots) {
        void* block = (char*)slots - 8;
        int count = *(int*)block;
        Slot* slot = slots + count;
        while (--count >= 0) {
            --slot;
            BSScaleformExternalTexture_dtor(slot);
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer)->Deallocate(block, false);
    }
    CreationClub_DownloadedTexturesA = 0;
}
}   // namespace ns_CreationClub_CleanupTextureData

// @f4 0x140b55800  game/interface/menus/CreationClubMenu.cpp:1792
namespace ns_CreationClub_TryCleanUpTextureData {
// The engine's ref-counted string handle.  src: PC_PDB_2019 (class name)
class BSFixedString;

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name)
enum UI_MESSAGE_TYPE {
    kMessage_Hide = 3,
};

// The queue of messages to the game's menus.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};

// The message queue singleton.  src: reasoned
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QCreationClubMenu();
}

// An object whose two flags at +0x25 are set when changed creations need a reload.  src: reasoned
struct ReloadFlags {
    uint8_t pad00[0x25];
    bool reloadA;   // +25
    bool reloadB;   // +26
};
extern ReloadFlags* appMain;

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // The actions waiting for the menu's next update (bits).  src: reasoned
    enum QUEUED_ACTION {
        kCleanup = 4,
    };

    // The queued actions, the updates left before the cleanup, and whether creations were changed.  src: reasoned
    extern uint32_t CreationClub_QueuedActions;
    extern int CreationClub_NumFramesBeforeImageRelease;
    extern bool CreationClub_bChangedPluginOrder;

    // src: PC_PDB_2019 (bound names)
    void CleanupTextureData();
    void TryCleanUpTextureData();
}

// When a cleanup is queued and its wait is over: frees the menu's textures, hides the menu and, when creations were
// changed, asks for a reload.  src: PC_PDB_2019 0x140b55800
void CreationClub::TryCleanUpTextureData()
{
    if (((CreationClub_QueuedActions >> kCleanup) & 1) ? true : false) {
        if (CreationClub_NumFramesBeforeImageRelease == 0) {
            CleanupTextureData();
            CreationClub_QueuedActions &= ~(1u << kCleanup);
            UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
            queue->AddMessage(InterfaceStrings::QCreationClubMenu(), kMessage_Hide);
            if (CreationClub_bChangedPluginOrder) {
                ReloadFlags* flags = appMain;
                flags->reloadA = true;
                flags->reloadB = true;
                CreationClub_bChangedPluginOrder = false;
            }
        } else {
            --CreationClub_NumFramesBeforeImageRelease;
        }
    }
}
}   // namespace ns_CreationClub_TryCleanUpTextureData

// @f4 0x140b56b50  game/interface/menus/CreationClubMenu.cpp:2136
namespace ns_CreationClub_LinkAccount {
// src: reasoned (a script/console context with a callback at 0xA8)
struct Context
{
    uint8_t unk00[0xA8];
    void (*callback)(); // 0xA8
};

Context* BSSystemUtility_QInstance(); // the context
void               CreationClub_SteamAuthLinkCallback(); // the callback
void               BSSystemUtility_AuthenticateUser(Context* context);

// Installs the callback on the context and starts it.
void CreationClub_LinkAccount()
{
    BSSystemUtility_QInstance()->callback = CreationClub_SteamAuthLinkCallback;
    BSSystemUtility_AuthenticateUser(BSSystemUtility_QInstance());
}
}   // namespace ns_CreationClub_LinkAccount

// @f4 0x140b56cc0  game/interface/menus/CreationClubMenu.cpp:2771
namespace ns_CreationClub_VirtualKeyboardDone {
extern unsigned int CreationClub_QueuedActions;
extern char CreationClub_strEnteredText[];
unsigned __int64 BSStringT_char_1_DynamicMemoryManagementPol_Set(void*, unsigned __int64, unsigned int);

void CreationClub_VirtualKeyboardDone(void*, unsigned __int64 apEnteredText)
{
	unsigned __int64 set = BSStringT_char_1_DynamicMemoryManagementPol_Set(CreationClub_strEnteredText, apEnteredText, 0);
	unsigned __int64 v0 = set;
	CreationClub_QueuedActions = CreationClub_QueuedActions | 8;
}
}   // namespace ns_CreationClub_VirtualKeyboardDone

// @f4 0x140b56ec0  game/interface/menus/CreationClubMenu.cpp:3146
namespace ns_CreationClub_EmergencyCloseCreationClub {
extern void* CreationClub_ManagerObj;
extern uint32_t CreationClub_ManagerObj_Type;
extern void* CreationClub_ManagerObj_mValue_IValue;

void CreationClub_CleanupRequests();
void CreationClub_CleanupGFxValues();
void CreationClub_CleanupTextureData();
void Scaleform_GFx_Value_ObjectInterface_Invoke(void*, void*, int, const char*, int64_t, int64_t, bool);

void CreationClub_EmergencyCloseCreationClub()
{
    Scaleform_GFx_Value_ObjectInterface_Invoke(CreationClub_ManagerObj, CreationClub_ManagerObj_mValue_IValue, 0, "onConfirmCloseManager", 0, 0, (CreationClub_ManagerObj_Type & 143) == 10);
    CreationClub_CleanupRequests();
    CreationClub_CleanupGFxValues();
    CreationClub_CleanupTextureData();
}
}   // namespace ns_CreationClub_EmergencyCloseCreationClub

// @f4 0x140b57500  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CreationClubMenu_lambda_2d5c8dad_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool CreationClubMenu_lambda_2d5c8dad_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_CreationClubMenu_lambda_2d5c8dad_operator_call

// @f4 0x140b57580  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CreationClubMenu_lambda_78608b07_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool CreationClubMenu_lambda_78608b07_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_CreationClubMenu_lambda_78608b07_operator_call

// @f4 0x140b57610  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CreationClubMenu_lambda_c922539a_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CreationClubMenu_lambda_c922539a_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CreationClubMenu_lambda_c922539a_operator_call

// @f4 0x140b57630  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CreationClubMenu_lambda_c922539a_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool CreationClubMenu_lambda_c922539a_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CreationClubMenu_lambda_c922539a_helper_func_cdecl

// @f4 0x140b57680  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CreationClubMenu_lambda_790e136b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CreationClubMenu_lambda_790e136b_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CreationClubMenu_lambda_790e136b_operator_call

// @f4 0x140b576d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CreationClubMenu_lambda_790e136b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CreationClubMenu_lambda_790e136b_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CreationClubMenu_lambda_790e136b_helper_func_cdecl

// @f4 0x140b57c90  bscore/bstarrayalg.h:137
namespace ns_ClearArray_CreationClub_AsyncModRequest_BSTArrayHeapAllocator {
// ClearArray_CreationClub_AsyncModRequest_BSTArrayHeapAllocator: deletes every item an array points to; then, when the array has a buffer, empties it and, when asked,
// also gives the buffer back. The items are a private polymorphic stand-in; the array uses the shared include/ types.

class AsyncModRequest
{
public:
    virtual ~AsyncModRequest();
};

struct ItemArray
{
    AsyncModRequest** begin() { return base.size == 0 ? 0 : static_cast<AsyncModRequest**>(allocator.data); }
    AsyncModRequest** end() { return base.size == 0 ? 0 : static_cast<AsyncModRequest**>(allocator.data) + base.size; }

    void ClearArray_CreationClub_AsyncModRequest_BSTArrayHeapAllocator(bool release);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void ItemArray::ClearArray_CreationClub_AsyncModRequest_BSTArrayHeapAllocator(bool abFreeMemory)
{
    for (AsyncModRequest* item : *this)
        delete item;
    if (allocator.data)
    {
        if (abFreeMemory)
            allocator.Deallocate();
        base.size = 0;
    }
}
}   // namespace ns_ClearArray_CreationClub_AsyncModRequest_BSTArrayHeapAllocator

// @f4 0x140b57d20  bscore/bstarrayalg.h:137
struct ClearArray_CreationClub_DownloadCreationData_BSTArrayHeapAllocator_Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_ForEach_DownloadCreationData(ClearArray_CreationClub_DownloadCreationData_BSTArrayHeapAllocator_Array* array, void* scratch);

// Destroys the elements, then clears the array, freeing its storage when requested.
void ClearArray_CreationClub_DownloadCreationData_BSTArrayHeapAllocator(ClearArray_CreationClub_DownloadCreationData_BSTArrayHeapAllocator_Array* array, bool release)
{
    void* scratch;
    BSTArray_ForEach_DownloadCreationData(array, &scratch);
    if (array->allocator.data) {
        if (release) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}

// @f4 0x140b57dc0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_CreationClubMenu {
template<class Char, int MaxLength> class DynamicMemoryManagementPol {};

template<class Char, int MaxLength, template<class, int> class Policy>
class BSStringT : public Policy<Char, MaxLength> {
    Char* pString;
    unsigned short sLen, sMaxLen;
    void BSStringT_char_1_DynamicMemoryManagementPol_Set(const Char*, unsigned) throw();
public:
    BSStringT(const BSStringT& other) : pString(0), sLen(0), sMaxLen(0) {
        BSStringT_char_1_DynamicMemoryManagementPol_Set(other.pString ? other.pString : "", 0);
    }
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> String;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140b57dc0
void BSTArray<String, BSTArrayHeapAllocator>::ConstructItems<const String&>(
    unsigned aiStartIndex, unsigned aiCount, const String& aP0)
{
    String* next = static_cast<String*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) String(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_CreationClubMenu

// @f4 0x140b57e40  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BNetImage {
template<class Char, int MaxLength> class DynamicMemoryManagementPol {};

template<class Char, int MaxLength, template<class, int> class Policy>
class BSStringT : public Policy<Char, MaxLength> {
    Char* pString;
    unsigned short sLen, sMaxLen;
    void BSStringT_char_1_DynamicMemoryManagementPol_Set(const Char*, unsigned) throw();
public:
    BSStringT(const BSStringT& other) : pString(0), sLen(0), sMaxLen(0) {
        BSStringT_char_1_DynamicMemoryManagementPol_Set(other.pString ? other.pString : "", 0);
    }
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> String;

namespace BSPlatform {
class BNetImage {
    String imageName;
    unsigned __int64 imageData;
};
}

using BSPlatform::BNetImage;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140b57e40
void BSTArray<BNetImage, BSTArrayHeapAllocator>::ConstructItems<const BNetImage&>(
    unsigned aiStartIndex, unsigned aiCount, const BNetImage& aP0)
{
    BNetImage* next = static_cast<BNetImage*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BNetImage(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_BNetImage

// @f4 0x140b57ec0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSCreation {
struct CreationText {
  char *data;
  unsigned short length, capacity;
  void BSStringT_char_1_DynamicMemoryManagementPol_Set(const char *value, unsigned length);
  CreationText(const CreationText &other) throw()
      : data(0), length(0), capacity(0) {
    BSStringT_char_1_DynamicMemoryManagementPol_Set(other.data ? other.data : "", 0);
  }
};

struct CreationFileList {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  void BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_ctor(const CreationFileList &other);
  CreationFileList(const CreationFileList &other) throw() {
    BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_ctor(other);
  }
};
struct CreationCategoryList {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  void BSTArray_ctor_BSStringT_char_1_CreationClubMenu(const CreationCategoryList &other);
  CreationCategoryList(const CreationCategoryList &other) throw() {
    BSTArray_ctor_BSStringT_char_1_CreationClubMenu(other);
  }
};

namespace BSPlatform {
struct BSCreation {
  unsigned char owned, installed, enabled;
  CreationText title, description, author, identifier, thumbnail;
  unsigned __int64 contentID;
  CreationFileList files;
  unsigned revision;
  CreationCategoryList categories;
  CreationText platform;
  unsigned rating, ratingCount;
  CreationText displayPrice;
  unsigned char available, featured;
  CreationText version;
  unsigned size, price, credits;
  unsigned __int64 published;
  unsigned char status;
  unsigned flags;
  unsigned __int64 created, modified;
};
} // namespace BSPlatform

void BSTArray_ConstructItems_BSCreation(BSTArrayHeapAllocator &storage, unsigned aiStartIndex,
                   unsigned aiCount, const BSPlatform::BSCreation &aP0) {
  BSPlatform::BSCreation *element =
      static_cast<BSPlatform::BSCreation *>(storage.data) + aiStartIndex;
  for (unsigned i = 0; i < aiCount; ++i, ++element)
    new (element) BSPlatform::BSCreation(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_BSCreation

// @f4 0x140b58160  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSLegalDocument {
void BSPlatform_BSLegalDocument_ctor_2(void* entry, void* context);

struct Entry64
{
    uint8_t unk00[0x40];
};

struct EntryTable
{
    Entry64* entries;
};

void BSTArray_ConstructItems_BSLegalDocument(EntryTable* table, uint32_t aiStartIndex, uint32_t aiCount, void* aP0)
{
    Entry64* entry = &table->entries[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (entry != 0)
            BSPlatform_BSLegalDocument_ctor_2(entry, aP0);
        ++entry;
    }
}
}   // namespace ns_BSTArray_ConstructItems_BSLegalDocument

// @f4 0x140b581b0  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BSCreation {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The size of an element.
const uint64_t kUnknown_ItemSize = 0x108;

// An element of 0x108 bytes.
struct Unknown_Item {
    void BSPlatform_BSCreation_operator_assign(const Unknown_Item* other);
};

// A position in an Unknown_Array.
struct Unknown_Iterator {
    explicit Unknown_Iterator(Unknown_Item* item) : item(item) {}
    Unknown_Item*& Get() { return item; }
    Unknown_Item& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        Get() = reinterpret_cast<Unknown_Item*>(reinterpret_cast<char*>(item) + kUnknown_ItemSize);
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Unknown_Item* item;
};

// A BSTArray of Unknown_Item on the heap allocator.
struct Unknown_Array {
    Unknown_Item* At(uint32_t index) const
    {
        return reinterpret_cast<Unknown_Item*>(static_cast<char*>(allocator.data) + index * kUnknown_ItemSize);
    }
    Unknown_Iterator begin() const
    {
        Unknown_Item* first = nullptr;
        if (base.size) {
            first = static_cast<Unknown_Item*>(allocator.data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end() const
    {
        Unknown_Item* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = At(base.size);
        }
        return Unknown_Iterator(last);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_SetSize(Unknown_Array* array, uint32_t count);
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);
void BSTArray_ConstructItems_BSCreation(Unknown_Array* array, uint32_t index, uint32_t count, const Unknown_Item* item);

// Copies source into dest: assigns over dest's items when it already holds enough of them, otherwise reserves room,
// assigns over the items dest has and appends the rest. Returns false when the room cannot be had.
bool BSTArray_CopyTo_BSCreation(const Unknown_Array* source, Unknown_Array* arDestArray)
{
    if (arDestArray->base.size >= source->base.size) {
        uint32_t i = 0;
        for (auto& item : *source) {
            arDestArray->At(i++)->BSPlatform_BSCreation_operator_assign(&item);
        }
        BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_SetSize(arDestArray, source->base.size);
        return true;
    }
    if (arDestArray->allocator.capacity < source->base.size) {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &arDestArray->allocator;
        if (!BSTArrayBase_SetAllocSize(&arDestArray->base, functor, arDestArray->allocator.capacity, source->base.size, 0x108)) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t size = arDestArray->base.size;
    for (auto& item : *source) {
        if (i < size) {
            arDestArray->At(i++)->BSPlatform_BSCreation_operator_assign(&item);
        } else {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = &arDestArray->allocator;
            uint32_t index = arDestArray->base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), arDestArray->allocator.capacity, 0x108);
            functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
            if (index != 0xffffffff) {
                BSTArray_ConstructItems_BSCreation(arDestArray, index, 1, &item);
            }
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_BSCreation

// @f4 0x140b58330  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BSLegalDocument {
namespace BSPlatform {
    // A legal document shown by the platform service.
    class BSLegalDocument
    {
    public:
        BSLegalDocument& operator=(const BSLegalDocument& arRHS);
        uint8_t reserved[0x40];
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140b58330
template <>
template <>
bool BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator>::CopyTo<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator>(BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size) {
        uint32_t uiIndex = 0;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray[uiIndex++] = *it;
        arDestArray.SetSize(size);
        bResult = true;
    } else {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size ||
            arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSPlatform::BSLegalDocument))) {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t uiIndex = 0;
            for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = *it;
                else
                    arDestArray.Add(*it);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_CopyTo_BSLegalDocument

// @f4 0x140b58450  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_3c676674 {
struct Entry
{
    uint8_t unknown000[8];
    void* value;
};

struct SearchArray
{
    Entry** entries;
    uint8_t unknown008[8];
    uint32_t count;
};

int Find_lambda_3c676674(SearchArray* arArray, SearchValue* arValue, uint32_t aiStartIndex)
{
    uint32_t count = arArray->count;
    int found = -1;
    for (uint64_t index = aiStartIndex; aiStartIndex < count; ++aiStartIndex, ++index)
    {
        if (found != -1)
            break;
        Entry* entry = arArray->entries[index];
        if (entry->value == arValue->value)
            found = (int)aiStartIndex;
    }
    return found;
}
}   // namespace ns_Find_lambda_3c676674

// @f4 0x140b584a0  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_62458e07 {
struct Entry
{
    uint8_t unknown000[8];
    void* value;
};

struct SearchArray
{
    Entry** entries;
    uint8_t unknown008[8];
    uint32_t count;
};

int Find_lambda_62458e07(SearchArray* arArray, SearchValue* arValue, uint32_t aiStartIndex)
{
    uint32_t count = arArray->count;
    int found = -1;
    for (uint64_t index = aiStartIndex; aiStartIndex < count; ++aiStartIndex, ++index)
    {
        if (found != -1)
            break;
        Entry* entry = arArray->entries[index];
        if (entry->value == arValue->value)
            found = (int)aiStartIndex;
    }
    return found;
}
}   // namespace ns_Find_lambda_62458e07

// @f4 0x140b584f0  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_fec12177 {
// An 8-byte identifier used to look up an entry.
struct SearchKey {
    uint64_t id;
};

// The element type held by the searched array; its identifier is at +0x8.
struct SearchEntry {
    void* link;     // +0x00
    uint64_t id;    // +0x08
};

// The array object: the entry-pointer vector lives at +0x00 and the element
// count at +0x10.
struct SearchArray {
    SearchEntry** entries;  // +0x00
    uint32_t capacity;      // +0x08
    uint32_t reserved;      // +0x0C
    uint32_t count;         // +0x10
};

// Find_lambda_fec12177: linear search for the first entry whose identifier matches
// the key, starting at startIndex.  Returns -1 when nothing matches.
int Find_lambda_fec12177(const SearchArray* arArray, const SearchKey* arValue, uint32_t aiStartIndex) {
    const uint32_t count = arArray->count;
    int found = -1;
    for (uint32_t i = aiStartIndex; i < count && found == -1; ++i) {
        if (arArray->entries[i]->id == arValue->id) {
            found = static_cast<int>(i);
        }
    }
    return found;
}
}   // namespace ns_Find_lambda_fec12177

// @f4 0x140b58540  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_CreationClub_DownloadImageRequest_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x140b58590  bscore/bstarrayalg.h:220
namespace ns_Find_CreationClub_DownloadImageRequest_BSTArray {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_CreationClub_DownloadImageRequest_BSTArray(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_CreationClub_DownloadImageRequest_BSTArray

// @f4 0x140b585e0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_CreationClub_AsyncModRequest {
class AsyncModRequest
{
public:
    virtual void unknown000(int value);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    AsyncModRequest** begin() const { return empty() ? 0 : data; }
    AsyncModRequest** end() const { return empty() ? 0 : data + count; }

    uint32_t BSTArray_ForEach_CreationClub_AsyncModRequest();

    AsyncModRequest** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach_CreationClub_AsyncModRequest()
{
    for (AsyncModRequest* item : *this)
    {
        if (item != 0)
            item->unknown000(1);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_CreationClub_AsyncModRequest

// @f4 0x140b58640  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_DownloadCreationData {
extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* apMemory, bool abAlignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

namespace Scaleform {
    namespace GFx {
        // src: PC_PDB_2019 (class and member names)
        class Value {
        public:
            class ObjectInterface {
            public:
                void ObjectRelease(Value* val, void* pobj);
            };

            ~Value()
            {
                if (IsManagedValue()) {
                    ReleaseManagedValue();
                }
                Type = 0;
            }
            bool IsManagedValue() const { return (Type >> 6) & 1; }
            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue);
                pObjectInterface = nullptr;
            }

            ObjectInterface* pObjectInterface;
            unsigned int Type;
            void* mValue;
        };
    }
}

namespace CreationClub {
    // src: PC_PDB_2019 (struct name).  Reasoned: the leading Scaleform value is the only member with a destructor.
    struct DownloadCreationData {
        static void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }

        Scaleform::GFx::Value kValue;
    };
}

namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };

    // src: PC_PDB_2019 (struct name)
    template <class T>
    struct ArrayElementDeleter {
        ForEachResult operator()(T*& apElement) const
        {
            delete apElement;
            return Continue;
        }
    };
}


// src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? nullptr : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? nullptr : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: PC_PDB_2019 0x140b58640
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    const auto first = begin();
    const auto last = end();
    for (auto item = first; item != last; ++item) {
        if (functor(*item) == BSContainer::Stop) {
            return BSContainer::Stop;
        }
    }
    return BSContainer::Continue;
}

template BSContainer::ForEachResult
BSTArray<CreationClub::DownloadCreationData*, BSTArrayHeapAllocator>::ForEach(
    BSContainer::ArrayElementDeleter<CreationClub::DownloadCreationData>& functor);
}   // namespace ns_BSTArray_ForEach_DownloadCreationData

// @f4 0x140b588b0  bssystem/BSSystemDir.h:94
namespace ns_BSSystemDir_ForEachFile_lambda_102b55c0 {
struct DirEntryIter {
    uint64_t stateStorage[34];
    uint32_t fileAttributes;
    uint32_t metadataFields[10];
    char entryName[0x104];
    uint32_t tailFields[5];
    uint32_t errorCode;
    uint32_t alignTail;
};

struct DirPathBuf {
    char inlineChars[0x108];
    const char* dataPtr;
    uint32_t length;
};

extern void BSSystemDir_ctor(DirEntryIter* self, const char* path);
extern uint32_t BSSystemDir_NextEntry(DirEntryIter* self, bool* outDone);
extern void BSSystemDir_dtor(DirEntryIter* self);
extern void FilePathUtilities_Join(const char* dir, const char* sub, DirPathBuf* outPath);
extern int FormatTextBuffer(char* dst, size_t dstSize, const char* fmt, ...);
extern int CreationClubMenu_lambda_102b55c0_operator_call(void* ctx, const char* path);

static inline bool TestFileAttrBit(uint32_t attrs, uint32_t bit) {
    return ((attrs >> bit) & 1u) != 0;
}

// src: reasoned name (recursive directory entry walker with per-file callback)
int WalkDirectoryEntries(const char* apPath, void* arFunctor, bool abRecurse) {
    int result = 1;
    DirEntryIter systemDir;
    BSSystemDir_ctor(&systemDir, apPath);
    if (systemDir.errorCode == 0) {
        bool bcompleted = false;
        while (result == 1 && !bcompleted && systemDir.errorCode == 0) {
            if (BSSystemDir_NextEntry(&systemDir, &bcompleted) == 0 && !bcompleted) {
                uint32_t attrs = systemDir.fileAttributes;
                if (TestFileAttrBit(attrs, 4) && abRecurse) {
                    if (_stricmp(systemDir.entryName, ".") != 0 && _stricmp(systemDir.entryName, "..") != 0) {
                        DirPathBuf subBuf;
                        subBuf.dataPtr = 0;
                        subBuf.length = 0;
                        FilePathUtilities_Join(apPath, systemDir.entryName, &subBuf);
                        const char* subPath = subBuf.dataPtr ? subBuf.dataPtr : "";
                        result = WalkDirectoryEntries(subPath, arFunctor, true);
                    }
                } else if ((attrs & 0x2a0) != 0) {
                    char fullPath[0x104];
                    FormatTextBuffer(fullPath, 0x104, "%s/%s", apPath, systemDir.entryName);
                    result = CreationClubMenu_lambda_102b55c0_operator_call(arFunctor, fullPath);
                }
            }
        }
    }
    BSSystemDir_dtor(&systemDir);
    return result;
}
}   // namespace ns_BSSystemDir_ForEachFile_lambda_102b55c0

// @f4 0x140b58a60  bssystem/BSSystemDir.h:94
namespace ns_BSSystemDir_ForEachFile_lambda_4cc1b7eb {
struct DirEntryIter {
    uint64_t stateStorage[34];
    uint32_t fileAttributes;
    uint32_t metadataFields[10];
    char entryName[0x104];
    uint32_t tailFields[5];
    uint32_t errorCode;
    uint32_t alignTail;
};

struct DirPathBuf {
    char inlineChars[0x108];
    const char* dataPtr;
    uint32_t length;
};

extern void BSSystemDir_ctor(DirEntryIter* self, const char* path);
extern uint32_t BSSystemDir_NextEntry(DirEntryIter* self, bool* outDone);
extern void BSSystemDir_dtor(DirEntryIter* self);
extern void FilePathUtilities_Join(const char* dir, const char* sub, DirPathBuf* outPath);
extern int FormatTextBuffer(char* dst, size_t dstSize, const char* fmt, ...);
extern int CreationClubMenu_lambda_4cc1b7eb_operator_call(void* ctx, const char* path);

static inline bool TestFileAttrBit(uint32_t attrs, uint32_t bit) {
    return ((attrs >> bit) & 1u) != 0;
}

// src: reasoned name (recursive directory entry walker with per-file callback)
int WalkDirectoryEntries(const char* apPath, void* arFunctor, bool abRecurse) {
    int result = 1;
    DirEntryIter systemDir;
    BSSystemDir_ctor(&systemDir, apPath);
    if (systemDir.errorCode == 0) {
        bool bcompleted = false;
        while (result == 1 && !bcompleted && systemDir.errorCode == 0) {
            if (BSSystemDir_NextEntry(&systemDir, &bcompleted) == 0 && !bcompleted) {
                uint32_t attrs = systemDir.fileAttributes;
                if (TestFileAttrBit(attrs, 4) && abRecurse) {
                    if (_stricmp(systemDir.entryName, ".") != 0 && _stricmp(systemDir.entryName, "..") != 0) {
                        DirPathBuf subBuf;
                        subBuf.dataPtr = 0;
                        subBuf.length = 0;
                        FilePathUtilities_Join(apPath, systemDir.entryName, &subBuf);
                        const char* subPath = subBuf.dataPtr ? subBuf.dataPtr : "";
                        result = WalkDirectoryEntries(subPath, arFunctor, true);
                    }
                } else if ((attrs & 0x2a0) != 0) {
                    char fullPath[0x104];
                    FormatTextBuffer(fullPath, 0x104, "%s/%s", apPath, systemDir.entryName);
                    result = CreationClubMenu_lambda_4cc1b7eb_operator_call(arFunctor, fullPath);
                }
            }
        }
    }
    BSSystemDir_dtor(&systemDir);
    return result;
}
}   // namespace ns_BSSystemDir_ForEachFile_lambda_4cc1b7eb

// @f4 0x140b58c10  bssystem/BSSystemDir.h:94
namespace ns_BSSystemDir_ForEachFile_lambda_b1f9f1be {
struct DirEntryIter {
    uint64_t stateStorage[34];
    uint32_t fileAttributes;
    uint32_t metadataFields[10];
    char entryName[0x104];
    uint32_t tailFields[5];
    uint32_t errorCode;
    uint32_t alignTail;
};

struct DirPathBuf {
    char inlineChars[0x108];
    const char* dataPtr;
    uint32_t length;
};

extern void BSSystemDir_ctor(DirEntryIter* self, const char* path);
extern uint32_t BSSystemDir_NextEntry(DirEntryIter* self, bool* outDone);
extern void BSSystemDir_dtor(DirEntryIter* self);
extern void FilePathUtilities_Join(const char* dir, const char* sub, DirPathBuf* outPath);
extern int FormatTextBuffer(char* dst, size_t dstSize, const char* fmt, ...);
extern int CreationClubMenu_lambda_b1f9f1be_operator_call(void* ctx, const char* path);

static inline bool TestFileAttrBit(uint32_t attrs, uint32_t bit) {
    return ((attrs >> bit) & 1u) != 0;
}

// src: reasoned name (recursive directory entry walker with per-file callback)
int WalkDirectoryEntries(const char* apPath, void* arFunctor, bool abRecurse) {
    int result = 1;
    DirEntryIter systemDir;
    BSSystemDir_ctor(&systemDir, apPath);
    if (systemDir.errorCode == 0) {
        bool bcompleted = false;
        while (result == 1 && !bcompleted && systemDir.errorCode == 0) {
            if (BSSystemDir_NextEntry(&systemDir, &bcompleted) == 0 && !bcompleted) {
                uint32_t attrs = systemDir.fileAttributes;
                if (TestFileAttrBit(attrs, 4) && abRecurse) {
                    if (_stricmp(systemDir.entryName, ".") != 0 && _stricmp(systemDir.entryName, "..") != 0) {
                        DirPathBuf subBuf;
                        subBuf.dataPtr = 0;
                        subBuf.length = 0;
                        FilePathUtilities_Join(apPath, systemDir.entryName, &subBuf);
                        const char* subPath = subBuf.dataPtr ? subBuf.dataPtr : "";
                        result = WalkDirectoryEntries(subPath, arFunctor, true);
                    }
                } else if ((attrs & 0x2a0) != 0) {
                    char fullPath[0x104];
                    FormatTextBuffer(fullPath, 0x104, "%s/%s", apPath, systemDir.entryName);
                    result = CreationClubMenu_lambda_b1f9f1be_operator_call(arFunctor, fullPath);
                }
            }
        }
    }
    BSSystemDir_dtor(&systemDir);
    return result;
}
}   // namespace ns_BSSystemDir_ForEachFile_lambda_b1f9f1be

// @f4 0x140b58dc0  VC/xmemory0:22
namespace ns_std_Allocate_Callable_fun_BNetResult {
// std_Allocate_Callable_fun_BNetResult: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_Callable_fun_BNetResult(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_Callable_fun_BNetResult

// @f4 0x140b58e30  VC/xmemory0:22
namespace ns_std_Allocate_BSStringT_1_DynamicMemoryManagementPol {
// std_Allocate_BSStringT_1_DynamicMemoryManagementPol: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_BSStringT_1_DynamicMemoryManagementPol(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_BSStringT_1_DynamicMemoryManagementPol

// @f4 0x140b58ea0  VC/xmemory0:22
namespace ns_std_Allocate_Callable_fun_BSTArray_BSCreation {
// std_Allocate_Callable_fun_BSTArray_BSCreation: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_Callable_fun_BSTArray_BSCreation(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_Callable_fun_BSTArray_BSCreation

// @f4 0x140b58f10  VC/xmemory0:22
namespace ns_std_Allocate_Callable_fun_BSLegalDocument {
// std_Allocate_Callable_fun_BSLegalDocument: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_Callable_fun_BSLegalDocument(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_Callable_fun_BSLegalDocument

// @f4 0x140b58f80  VC/xmemory0:22
namespace ns_std_Allocate_Callable_fun_BNetResult_BSCreation {
// std_Allocate_Callable_fun_BNetResult_BSCreation: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_Callable_fun_BNetResult_BSCreation(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_Callable_fun_BNetResult_BSCreation

// @f4 0x140b58ff0  VC/xmemory0:22
namespace ns_std_Allocate_Callable_fun_int {
// std_Allocate_Callable_fun_int: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_Callable_fun_int(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_Callable_fun_int

// @f4 0x140b59060  VC/xmemory0:22
namespace ns_std_Allocate_Callable_fun_char {
// std_Allocate_Callable_fun_char: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_Callable_fun_char(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_Callable_fun_char

// @f4 0x140b597b0  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_Value_10 {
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
BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Value_10(Holder* arPointer, void* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    arPointer->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Value_char(memory, arParam1, arParam2) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Value_10

// @f4 0x140b59870  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_Value_16 {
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
BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Value_16(Holder* arPointer, void* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    arPointer->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Value_char(memory, arParam1, arParam2) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Value_16

// @f4 0x140b59930  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_Value_11 {
// BSGFxObject_make_unique_ptr_Value_11: builds a GFx shader target object (0xb0 bytes, game-shared heap with a
// one-time init guard on the MemoryManager_Instance_uiinitFence state dword) for a named movie element, then
// delivers it through the caller's destination pointer: the previously held target is
// destroyed first (vtable slot 0 with flag 1), and the new pointer is stored. If the
// destination aliases the internal staging slot, the freshly built target is destroyed
// instead of stored.

class BSGFxShaderFXTarget // stand-in for the 0xb0-byte GFx target object; slot 0 destroys it
{
public:
    virtual void vt00(unsigned int flags); // flags & 1 frees the object after cleanup
};

extern unsigned char MemoryManager_Instance_cbuffer; // shared memory heap object
extern unsigned int MemoryManager_Instance_uiinitFence;  // heap init state (2 = ready)

void MemoryManager_UpdateInitState(void* heap, unsigned int* state);
BSGFxShaderFXTarget* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int align, unsigned int flags);
BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Value_char(BSGFxShaderFXTarget* raw, void* a2, const char* a3);

void BSGFxObject_make_unique_ptr_Value_11(BSGFxShaderFXTarget** out, void* arParam1, const char* arParam2)
{
    BSGFxShaderFXTarget* src;
    BSGFxShaderFXTarget** staging = &src;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSGFxShaderFXTarget* raw = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, 0);
    src = raw ? BSGFxShaderFXTarget_ctor_Value_char(raw, arParam1, arParam2) : NULL;
    if (out != staging)
    {
        BSGFxShaderFXTarget* old = *out;
        if (src != old)
        {
            if (old)
                old->vt00(1);
            *out = src;
        }
    }
    else if (src)
    {
        src->vt00(1);
    }
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Value_11

// @f4 0x140b599f0  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_Value_13 {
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
BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Value_13(Holder* arPointer, void* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    arPointer->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Value_char(memory, arParam1, arParam2) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Value_13

// @f4 0x140b59b50  bscore/BSTArray.inl:43
namespace ns_BSTArray_CreationClub_AsyncModRequest_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_CreationClub_AsyncModRequest_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_CreationClub_AsyncModRequest_BSTArrayHeapAllocator_ctor

// @f4 0x140b59b70  bscore/BSTArray.inl:43
namespace ns_BSTArray_CreationClub_DownloadCreationData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_CreationClub_DownloadCreationData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_CreationClub_DownloadCreationData_BSTArrayHeapAllocator_ctor

// @f4 0x140b59b90  bscore/BSTArray.inl:43
namespace ns_BSTArray_CreationClub_DownloadImageRequest_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_CreationClub_DownloadImageRequest_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_CreationClub_DownloadImageRequest_BSTArrayHeapAllocator_ctor

// @f4 0x140b59cd0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSStringT_char_1_CreationClubMenu_2 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSStringT_char_1_CreationClubMenu_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSStringT_char_1_CreationClubMenu_2

// @f4 0x140b59cf0  bscore/BSTArray.inl:102
namespace ns_BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_ctor_CreationClubMenu {
namespace BSPlatform
{
    class BNetImage
    {
    public:
        char data[0x18];
    };
}

// Stand-ins for the out-of-line constructors (BSTArrayHeapAllocator_ctor, BSTArrayBase_ctor).
struct Alloc_BSTArrayHeapAllocator_ctor : BSTArrayHeapAllocator
{
    Alloc_BSTArrayHeapAllocator_ctor();
};

struct ArrayBase_BSTArrayBase_ctor : BSTArrayBase
{
    ArrayBase_BSTArrayBase_ctor();
    bool InitialReserve(IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);
};

bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

inline bool ArrayBase_BSTArrayBase_ctor::InitialReserve(IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize)
{
    return BSTArrayBase_InitialReserve(this, allocator, capacity, itemSize);
}

template <class T, class Allocator>
class BSTArray;

template <>
class BSTArray<BSPlatform::BNetImage, BSTArrayHeapAllocator> : public Alloc_BSTArrayHeapAllocator_ctor, public ArrayBase_BSTArrayBase_ctor
{
public:
    BSTArray(const BSTArray& aCopy);
    uint32_t Add(const BSPlatform::BNetImage& aItem);

    const BSPlatform::BNetImage* begin() const { return size == 0 ? 0 : (const BSPlatform::BNetImage*)data; }
    const BSPlatform::BNetImage* end() const { return size == 0 ? 0 : (const BSPlatform::BNetImage*)data + size; }
};

// src: PC_PDB_2019 0x140b59cf0
BSTArray<BSPlatform::BNetImage, BSTArrayHeapAllocator>::BSTArray(const BSTArray& aCopy)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    InitialReserve(functor, aCopy.size, sizeof(BSPlatform::BNetImage));
    const BSPlatform::BNetImage* it = aCopy.begin();
    const BSPlatform::BNetImage* last = aCopy.end();
    for (; it != last; ++it)
        Add(*it);
}
}   // namespace ns_BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_ctor_CreationClubMenu

// @f4 0x140b59d90  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_ctor

// @f4 0x140b59db0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSPlatform_BSLegalDocument_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSPlatform_BSLegalDocument_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSPlatform_BSLegalDocument_BSTArrayHeapAllocator_ctor

// @f4 0x140b59eb0  bsmenu/tmenufactory.h:39
namespace ns_TMenuFactory_CreationClubMenu_g_pCreationClubMenuNameA_ctor {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIPool BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_CreationClubMenu_g_pCreationClubMenuNameA_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the CreationClubMenu creator with the UI, creating the UI on first use.  src: STRING "CreationClubMenu"
Registration* TMenuFactory_CreationClubMenu_g_pCreationClubMenuNameA_ctor(Registration* registration, Argument* apfStaticUpdate)
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "CreationClubMenu", TMenuFactory_CreationClubMenu_g_pCreationClubMenuNameA_CreateMenu, apfStaticUpdate);
    return registration;
}
}   // namespace ns_TMenuFactory_CreationClubMenu_g_pCreationClubMenuNameA_ctor

// @f4 0x140b5a240
namespace ns_BSPlatform_BNetImage_ctor_CreationClubMenu {
extern "C" void BSStringT_char_1_DynamicMemoryManagementPol_Set(void* self, const char* str, uint32_t flags);
extern "C" const char str_empty;

struct BNetImage {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
};

extern "C" BNetImage* BSPlatform_BNetImage_ctor_CreationClubMenu(BNetImage* self, BNetImage* src)
{
    self->unk00 = 0;
    self->unk08 = 0;
    const char* str = reinterpret_cast<const char*>(src->unk00);
    if (str == nullptr) {
        str = &str_empty;
    }
    BSStringT_char_1_DynamicMemoryManagementPol_Set(self, str, 0);
    self->unk10 = src->unk10;
    return self;
}
}   // namespace ns_BSPlatform_BNetImage_ctor_CreationClubMenu

// @f4 0x140b5a290
namespace ns_BSPlatform_BSCreation_ctor_CreationClubMenu {
// src: PC_PDB_2019 0x140b5a290 (function name)
// src: PDB 1.10.155 (members, the string's and the array's members, the enum)
// src: RTTI (BSPlatform::BSCreation, BSPlatform::BNetImage, BSTArray, BSStringT, DynamicMemoryManagementPol)
// Private stand-ins until include/ has these types.

template <class Character, int MaxLength>
class DynamicMemoryManagementPol
{
};

template <class Character, int MaxLength, template <class, int> class MemoryPolicy>
class BSStringT : private MemoryPolicy<Character, MaxLength>
{
public:
    bool Set(const Character* apString, unsigned __int64 auiLength);

    BSStringT(const BSStringT& arString) : pString(0), sLen(0), sMaxLen(0) { Set(arString.QString(), 0); }

    const Character* QString() const { return pString ? pString : ""; }

    BSStringT& operator=(const BSStringT& arString)
    {
        Set(arString.QString(), 0);
        return *this;
    }

    Character* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

template <class Item, class HeapAllocator>
class BSTArray : protected HeapAllocator, public BSTArrayBase
{
public:
    BSTArray(const BSTArray& arArray);

};

namespace BSPlatform
{
    enum BNetPlatform
    {
        BNET_WINDOWS = 0,
        BNET_PS4 = 1,
        BNET_XB1 = 2
    };

    class BNetImage
    {
    public:
        BSStringT<char, -1, DynamicMemoryManagementPol> sImageURL;
        unsigned __int64 uiImageSize;
    };

    class BSCreation
    {
    public:
        BSCreation(const BSCreation& rhs);

        bool bIsBrief;
        bool bIsOwned;
        bool bIsBundle;
        BSStringT<char, -1, DynamicMemoryManagementPol> sTitle;
        BSStringT<char, -1, DynamicMemoryManagementPol> sDescription;
        BSStringT<char, -1, DynamicMemoryManagementPol> sAuthorName;
        BSStringT<char, -1, DynamicMemoryManagementPol> sAuthorEmail;
        BNetImage PreviewImage;
        BSTArray<BNetImage, BSTArrayHeapAllocator> DetailedImages;
        BNetPlatform Platform;
        BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> Categories;
        BSStringT<char, -1, DynamicMemoryManagementPol> sContentId;
        int iContentId;
        int iEntitlementId;
        BSStringT<char, -1, DynamicMemoryManagementPol> sCatalogItemId;
        bool bIsPublished;
        bool bIsPublic;
        BSStringT<char, -1, DynamicMemoryManagementPol> sLastUpdated;
        int iProjectId;
        int iBranchId;
        int iVersion;
        unsigned __int64 uiFileSize;
        bool bOnSale;
        unsigned int uiPriceId;
        unsigned __int64 uiOriginalPrice;
        unsigned __int64 uiCurrentPrice;
    };

    // The copy constructor, compiler-generated in the original (the PDB marks it so), written out member-wise as the
    // compiler builds it, because the checker binds only a definition.
    BSCreation::BSCreation(const BSCreation& rhs)
        : bIsBrief(rhs.bIsBrief), bIsOwned(rhs.bIsOwned), bIsBundle(rhs.bIsBundle), sTitle(rhs.sTitle),
          sDescription(rhs.sDescription), sAuthorName(rhs.sAuthorName), sAuthorEmail(rhs.sAuthorEmail),
          PreviewImage(rhs.PreviewImage), DetailedImages(rhs.DetailedImages), Platform(rhs.Platform),
          Categories(rhs.Categories), sContentId(rhs.sContentId), iContentId(rhs.iContentId),
          iEntitlementId(rhs.iEntitlementId), sCatalogItemId(rhs.sCatalogItemId), bIsPublished(rhs.bIsPublished),
          bIsPublic(rhs.bIsPublic), sLastUpdated(rhs.sLastUpdated), iProjectId(rhs.iProjectId),
          iBranchId(rhs.iBranchId), iVersion(rhs.iVersion), uiFileSize(rhs.uiFileSize), bOnSale(rhs.bOnSale),
          uiPriceId(rhs.uiPriceId), uiOriginalPrice(rhs.uiOriginalPrice), uiCurrentPrice(rhs.uiCurrentPrice)
    {
    }
}
}   // namespace ns_BSPlatform_BSCreation_ctor_CreationClubMenu

// @f4 0x140b5a4d0  bsplatform/BSUserContent.h:413
namespace ns_BSPlatform_BSSearchParams_ctor {
class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

class LocalBSTArray : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
public:
    LocalBSTArray() throw() {}
};

struct Span
{
    void* data;
    uint32_t count;
    Span() throw() : data(0), count(0) {}
};

struct Limits
{
    uint32_t mode;
    uint32_t limit;
    uint32_t reserved;
    Limits() throw() : mode(1), limit(0x1f4), reserved(0) {}
};

class Config
{
public:
    Config() throw();

    Limits limits;                        // 0x00
    Span first;                           // 0x10
    Span second;                          // 0x20
    LocalBSTArray items;                       // 0x30
};

Config::Config() throw()
{
}
}   // namespace ns_BSPlatform_BSSearchParams_ctor

// @f4 0x140b5a520  game/interface/menus/CreationClubMenu.cpp:603
namespace ns_CreationClub_BundleChildrenRequest_ctor {
class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
public:
    LocalBSTArray() throw() {}
};

struct MemberC_BSPlatform_BSCreation_ctor { MemberC_BSPlatform_BSCreation_ctor() throw(); char data[8]; };

namespace CreationClub
{
    class CreationListRequest
    {
    public:
        CreationListRequest(uint32_t type, void* owner, void* extra) throw()
            : owner(owner), type(type), code(0x145), extra(extra) {}
        virtual ~CreationListRequest() throw() {}

        void* owner;
        uint32_t type;
        uint32_t code;
        void* extra;
        LocalBSTArray<void*> items;    // 0x20
    };

    class BundleChildrenRequest : public CreationListRequest
    {
    public:
        BundleChildrenRequest(uint32_t type, void* owner, void* extra) throw();
        virtual ~BundleChildrenRequest() throw() {}

        MemberC_BSPlatform_BSCreation_ctor c;
    };

}

CreationClub::BundleChildrenRequest::BundleChildrenRequest(uint32_t aType, void* aID, void* aAffectedContent) throw()
    : CreationListRequest(aType, aID, aAffectedContent)
{
}
}   // namespace ns_CreationClub_BundleChildrenRequest_ctor

// @f4 0x140b5a650  game/interface/menus/CreationClubMenu.cpp:298
namespace ns_CreationClub_DownloadCreationData_ctor {
extern "C" void __fastcall Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(void* p, void* dst, uint64_t f10);

struct Tail {
    uint64_t f10;
    uint64_t f18;
};

struct Obj {
    void* ptr;
    uint32_t flags;
    uint32_t pad0c;
    Tail tail;

    bool IsOwned() const {
        return (flags >> 6) & 1;
    }

    // src: reasoned name
    Obj(const Obj& o);
};

Obj::Obj(const Obj& creation) {
    ptr = 0;
    flags = creation.flags;
    tail = creation.tail;
    if (creation.IsOwned()) {
        void* p = creation.ptr;
        uint64_t a3 = tail.f10;
        ptr = p;
        Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(p, this, a3);
    }
}
}   // namespace ns_CreationClub_DownloadCreationData_ctor

// @f4 0x140b5a710  game/interface/menus/CreationClubMenu.cpp:382
namespace ns_CreationClub_DownloadedTextureData_ctor {

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // A texture downloaded for the menu.  src: PC_PDB_2019 (class name and layout)
    class DownloadedTextureData {
    public:
        // How the texture is used.  src: PC_PDB_2019 (enum name); values src: reasoned
        enum USAGE {
            kFreed = 3,
        };

        // src: PC_PDB_2019 (bound name)
        DownloadedTextureData();

        BSScaleformExternalTexture _SFTexture;  // +00
        USAGE _Usage;                           // +18
        unsigned int _UserCount;                // +1C
        unsigned int _CurrAge;                  // +20
    };
}

// An empty texture slot, not used by anything.  src: PC_PDB_2019 0x140b5a710
CreationClub::DownloadedTextureData::DownloadedTextureData() : _Usage(kFreed), _UserCount(0), _CurrAge(0)
{
}
}   // namespace ns_CreationClub_DownloadedTextureData_ctor

// @f4 0x140b5a740  game/interface/menus/CreationClubMenu.cpp:623
namespace ns_CreationClub_GetCreationRequest_ctor {
extern void* CreationClub_GetCreationRequest_vftable[]; // ??_7GetCreationRequest@CreationClub@@6B@

void BSPlatform_BSCreation_ctor(void* member); // constructor

// src: RTTI (CreationClub::GetCreationRequest)
struct GetCreationRequest
{
    GetCreationRequest* CreationClub_GetCreationRequest_ctor(uint32_t id, void* a, void* b); // constructor

    void**   vtable; // 0x00
    struct Request
    {
        void Init(uint32_t i, void* x, void* y)
        {
            a = x;
            id = i;
            tag = 0x145;
            b = y;
        }
        void*    a;   // 0x08
        uint32_t id;  // 0x10
        uint32_t tag; // 0x14
        void*    b;   // 0x18
    } request;
    void*    _CreationID_pString;  // 0x20
    uint32_t unk28;  // 0x28
    uint8_t  unk2C[4];
    uint8_t  member[8]; // 0x30
};

GetCreationRequest* GetCreationRequest::CreationClub_GetCreationRequest_ctor(uint32_t aType, void* aID, void* aAffectedContent)
{
    request.Init(aType, aID, aAffectedContent);
    vtable = CreationClub_GetCreationRequest_vftable;
    _CreationID_pString = NULL;
    unk28 = 0;
    BSPlatform_BSCreation_ctor(member);
    return this;
}
}   // namespace ns_CreationClub_GetCreationRequest_ctor

// @f4 0x140b5a880  bscore/BSTArray.inl:155
namespace ns_BSTArray_CreationClub_AsyncModRequest_BSTArrayHeapAllocator_dtor {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTArray_CreationClub_AsyncModRequest_BSTArrayHeapAllocator_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_CreationClub_AsyncModRequest_BSTArrayHeapAllocator_dtor

// @f4 0x140b5a8c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_CreationClub_DownloadCreationData_BSTArrayHeapAllocator_dtor {
struct CreationClub_DownloadCreationData;  // CreationClub::DownloadCreationData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CreationClub::DownloadCreationData*, BSTArrayHeapAllocator>
struct CreationClub_DownloadCreationDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_CreationClub_DownloadCreationData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CreationClub_DownloadCreationDataPtrArray::BSTArray_CreationClub_DownloadCreationData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_CreationClub_DownloadCreationData_BSTArrayHeapAllocator_dtor

// @f4 0x140b5a900  bscore/BSTArray.inl:155
namespace ns_BSTArray_CreationClub_DownloadImageRequest_BSTArrayHeapAllocator_dtor {
struct CreationClub_DownloadImageRequest;  // CreationClub::DownloadImageRequest
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CreationClub::DownloadImageRequest*, BSTArrayHeapAllocator>
struct CreationClub_DownloadImageRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_CreationClub_DownloadImageRequest_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CreationClub_DownloadImageRequestPtrArray::BSTArray_CreationClub_DownloadImageRequest_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_CreationClub_DownloadImageRequest_BSTArrayHeapAllocator_dtor

// @f4 0x140b5a940  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_CreationClubMenu {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_dtor_CreationClubMenu(uint64_t *self)

{
  int64_t value1;
  int64_t *destination2;
  uint64_t value3;

  destination2 = (int64_t *)*self;
  if (destination2 != (int64_t *)0x0) {
    if (*(uint32_t *)(self + 2) != 0) {
      value3 = (uint64_t)*(uint32_t *)(self + 2);
      do {
        value1 = *destination2;
        if (value1 != 0) {
          if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
          }
          MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value1),(uint64_t)(0));
          *destination2 = 0;
        }
        destination2 = destination2 + 2;
        value3 = value3 - 1;
      } while (value3 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(self));
    *(uint32_t *)(self + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(self));
  return;
}
}   // namespace ns_BSTArray_dtor_CreationClubMenu

// @f4 0x140b5a9f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_dtor {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_dtor(uint64_t *self)

{
  int64_t value1;
  int64_t *destination2;
  uint64_t value3;

  destination2 = (int64_t *)*self;
  if (destination2 != (int64_t *)0x0) {
    if (*(uint32_t *)(self + 2) != 0) {
      value3 = (uint64_t)*(uint32_t *)(self + 2);
      do {
        value1 = *destination2;
        if (value1 != 0) {
          if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
          }
          MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value1),(uint64_t)(0));
          *destination2 = 0;
        }
        destination2 = destination2 + 3;
        value3 = value3 - 1;
      } while (value3 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(self));
    *(uint32_t *)(self + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(self));
  return;
}
}   // namespace ns_BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_dtor

// @f4 0x140b5aaa0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_dtor {
extern void BSPlatform_BSCreation_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSPlatform_BSCreation_dtor(data);
                data += 0x108;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_dtor

// @f4 0x140b5ab10  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSPlatform_BSLegalDocument_BSTArrayHeapAllocator_dtor {
extern void BSPlatform_BSLegalDocument_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_BSPlatform_BSLegalDocument_BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSPlatform_BSLegalDocument_dtor(data);
                data += 0x40;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_BSPlatform_BSLegalDocument_BSTArrayHeapAllocator_dtor

// @f4 0x140b5acb0  VC/functional:516
namespace ns_std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSStringT_CreationClubMenu {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSStringT_CreationClubMenu(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSStringT_CreationClubMenu

// @f4 0x140b5ace0  VC/functional:516
namespace ns_std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSCreation_CreationClubMenu {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSCreation_CreationClubMenu(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSCreation_CreationClubMenu

// @f4 0x140b5ad10  VC/functional:516
namespace ns_std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSLegalDocument_CreationClubMenu {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSLegalDocument_CreationClubMenu(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSLegalDocument_CreationClubMenu

// @f4 0x140b5ad40  VC/functional:516
namespace ns_std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSCreation_CreationClubMenu {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSCreation_CreationClubMenu(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSCreation_CreationClubMenu

// @f4 0x140b5ad70  VC/functional:516
namespace ns_std_Func_class_dtor_BSPlatform_BNetResult_uint64_int_CreationClubMenu {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSPlatform_BNetResult_uint64_int_CreationClubMenu(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSPlatform_BNetResult_uint64_int_CreationClubMenu

// @f4 0x140b5ada0  VC/functional:516
namespace ns_std_Func_class_dtor_BSPlatform_BNetResult_uint64_char_CreationClubMenu {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSPlatform_BNetResult_uint64_char_CreationClubMenu(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSPlatform_BNetResult_uint64_char_CreationClubMenu

// @f4 0x140b5add0  VC/functional:516
namespace ns_std_Func_class_dtor_BSPlatform_BNetResult_uint64_CreationClubMenu {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSPlatform_BNetResult_uint64_CreationClubMenu(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != self);
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSPlatform_BNetResult_uint64_CreationClubMenu

// @f4 0x140b5ae70  VC/functional:637
namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_dtor {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_dtor();
};

void ObjectStub::std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_dtor

// @f4 0x140b5aec0  VC/functional:637
namespace ns_std_function_dtor_BSStringT {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_BSStringT();
};

void ObjectStub::std_function_dtor_BSStringT()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_dtor_BSStringT

// @f4 0x140b5af10  VC/functional:637
namespace ns_std_function_dtor_BSTArray_BSCreation {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_BSTArray_BSCreation();
};

void ObjectStub::std_function_dtor_BSTArray_BSCreation()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_dtor_BSTArray_BSCreation

// @f4 0x140b5af60  VC/functional:637
namespace ns_std_function_dtor_BSLegalDocument {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_BSLegalDocument();
};

void ObjectStub::std_function_dtor_BSLegalDocument()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_dtor_BSLegalDocument

// @f4 0x140b5afb0  VC/functional:637
namespace ns_std_function_dtor_BSPlatform_BSCreation {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_BSPlatform_BSCreation();
};

void ObjectStub::std_function_dtor_BSPlatform_BSCreation()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_dtor_BSPlatform_BSCreation

// @f4 0x140b5b000  VC/functional:637
namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_int_dtor {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_int_dtor();
};

void ObjectStub::std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_int_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_int_dtor

// @f4 0x140b5b050  VC/functional:637
namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_char_dtor {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_char_dtor();
};

void ObjectStub::std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_char_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_char_dtor

// @f4 0x140b5b0a0  VC/Memory:1555
namespace ns_std_unique_ptr_char_0_std_default_delete_char_0_dtor {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_unique_ptr_char_0_std_default_delete_char_0_dtor(void* const* storage)
{
    void* block = *storage;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_unique_ptr_char_0_std_default_delete_char_0_dtor

// @f4 0x140b5b0f0
namespace ns_BSPlatform_BNetImage_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSPlatform_BNetImage_dtor(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace ns_BSPlatform_BNetImage_dtor

// @f4 0x140b5b150
namespace ns_BSPlatform_BSBNetAccountInfo_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase destructor (BSTArray.h)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator destructor (BSTArray.h)

struct OwnedBuffer
{
    ~OwnedBuffer() throw()
    {
        void* block = memory;
        if (block)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
            memory = 0;
        }
    }

    void* memory;
};

struct Array
{
    ~Array() throw()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;   // 0x00
    BSTArrayBase base;                 // 0x10
};

class Container
{
public:
    ~Container();

    OwnedBuffer first;       // 0x00
    void* unknown08;                   // 0x08
    OwnedBuffer second;      // 0x10
    char pad18[0x10];
    Array items;             // 0x28
};

Container::~Container()
{
}
}   // namespace ns_BSPlatform_BSBNetAccountInfo_dtor

// @f4 0x140b5b210
namespace ns_BSPlatform_BSCreation_dtor {
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned);

// Members released by their own functions.
struct UnkMemberA
{
    uint64_t unk00;                    // 00
    uint64_t unk08;                    // 08
    uint64_t unk10;                    // 10
    uint64_t unk18;                    // 18
};

struct UnkMemberB
{
    uint64_t unk00;                    // 00
    uint64_t unk08;                    // 08
    uint64_t unk10;                    // 10
};

// A heap block owned by its holder: freed and cleared when released.
struct UnkHeapBlock
{
    void* data;

    void Release()
    {
        void* block = data;
        if (block)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
            data = 0;
        }
    }
};

void BSTArray_dtor_CreationClubMenu(UnkMemberB* member);
void BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_dtor(UnkMemberA* member);

// The object being torn down: its heap blocks and two members with their own release.
struct BSCreation
{
    uint64_t unk00;                    // 00
    UnkHeapBlock block08;    // 08
    uint64_t unk10;                    // 10
    UnkHeapBlock block18;    // 18
    uint64_t unk20;                    // 20
    UnkHeapBlock block28;    // 28
    uint64_t unk30;                    // 30
    UnkHeapBlock block38;    // 38
    uint64_t unk40;                    // 40
    UnkHeapBlock block48;    // 48
    uint64_t unk50;                    // 50
    uint64_t unk58;                    // 58
    UnkMemberA member60;     // 60
    UnkMemberB member80;     // 80
    UnkHeapBlock block98;    // 98
    uint64_t unkA0;                    // A0
    uint64_t unkA8;                    // A8
    UnkHeapBlock blockB0;    // B0
    uint64_t unkB8;                    // B8
    uint64_t unkC0;                    // C0
    UnkHeapBlock blockC8;    // C8
};

void BSPlatform_BSCreation_dtor(BSCreation* owner)
{
    owner->blockC8.Release();
    owner->blockB0.Release();
    owner->block98.Release();
    BSTArray_dtor_CreationClubMenu(&owner->member80);
    BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_dtor(&owner->member60);
    owner->block48.Release();
    owner->block38.Release();
    owner->block28.Release();
    owner->block18.Release();
    owner->block08.Release();
}
}   // namespace ns_BSPlatform_BSCreation_dtor

// @f4 0x140b5b440
namespace ns_BSPlatform_BSLegalDocument_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSPlatform_BSLegalDocument_dtor(char* self)
{
    int value1 = MemoryManager_Instance_uiinitFence;
    char* value2 = *reinterpret_cast<char**>((self + 0x38));
    if (value1 != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Instance_cbuffer.Deallocate(value2, false);
    char* value5 = *reinterpret_cast<char**>((self + 0x28));
    if (value5 != 0) {
        int value6 = MemoryManager_Instance_uiinitFence;
        if (value6 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(value5, false);
        *reinterpret_cast<char**>((self + 0x28)) = 0;
    }
    char* value11 = *reinterpret_cast<char**>((self + 0x18));
    if (value11 != 0) {
        int value12 = MemoryManager_Instance_uiinitFence;
        if (value12 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(value11, false);
        *reinterpret_cast<char**>((self + 0x18)) = 0;
    }
    char* value17 = *reinterpret_cast<char**>((self + 0x8));
    if (value17 != 0) {
        int value18 = MemoryManager_Instance_uiinitFence;
        if (value18 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(value17, false);
        *reinterpret_cast<char**>((self + 0x8)) = 0;
    }
}
}   // namespace ns_BSPlatform_BSLegalDocument_dtor

// @f4 0x140b5b550
// The memory manager state and the allocator singleton used by the free path.
extern "C" {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTArray_dtor_CreationClubMenu(void* obj);
void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* ptr, unsigned char aligned);
}

// Layout of the object released by this destructor.
struct ReleaseTarget {
    uint64_t unk00;
    uint64_t unk08;
    void* ptr10;
    uint64_t unk18;
    void* ptr20;
    uint64_t unk28;
    uint64_t sub30;
    uint64_t sub38;
};

void BSPlatform_BSSearchParams_dtor(ReleaseTarget* self)
{
    BSTArray_dtor_CreationClubMenu(&self->sub30);

    void* second = self->ptr20;
    if (second) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, second, 0);
        self->ptr20 = 0;
    }

    void* first = self->ptr10;
    if (first) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, first, 0);
        self->ptr10 = 0;
    }
}

// @f4 0x140b5b5f0  game/interface/menus/CreationClubMenu.cpp:604
namespace ns_CreationClub_BundleChildrenRequest_dtor {
struct Member20
{
	char data[0x18];
};

struct BSCreation
{
	char data[0x8];
};

struct BundleChildrenRequest
{
	void** pVtable;
	char pad08[0x18];
	Member20 _ReturnedContentList;
	BSCreation _Owner;
};
extern void* CreationClub_BundleChildrenRequest_vftable[];
void BSPlatform_BSCreation_dtor(void* apThis);
extern void* CreationClub_CreationListRequest_vftable[];
void BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_dtor(void* apThis);
extern void* CreationClub_AsyncModRequest_vftable[];

void CreationClub_BundleChildrenRequest_dtor(BundleChildrenRequest* apThis)
{
	apThis->pVtable = CreationClub_BundleChildrenRequest_vftable;
	BSPlatform_BSCreation_dtor(&apThis->_Owner);
	apThis->pVtable = CreationClub_CreationListRequest_vftable;
	BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_dtor(&apThis->_ReturnedContentList);
	apThis->pVtable = CreationClub_AsyncModRequest_vftable;
}
}   // namespace ns_CreationClub_BundleChildrenRequest_dtor

// @f4 0x140b5b630  game/interface/menus/CreationClubMenu.cpp:613
namespace ns_CreationClub_CategorySearchRequest_dtor {
void BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_dtor(void* member);
extern char CreationClub_CreationListRequest_vftable[];
extern char CreationClub_AsyncModRequest_vftable[];

// src: reasoned name (a destructor body written out: stores its own vtable CreationClub_CreationListRequest_vftable, destroys the member at offset 0x20
// with BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_dtor, then restores the base vtable CreationClub_AsyncModRequest_vftable).
void CreationClub_CategorySearchRequest_dtor(void** object)
{
    object[0] = CreationClub_CreationListRequest_vftable;
    BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_dtor(reinterpret_cast<char*>(object) + 0x20);
    object[0] = CreationClub_AsyncModRequest_vftable;
}
}   // namespace ns_CreationClub_CategorySearchRequest_dtor

// @f4 0x140b5b670  game/interface/menus/CreationClubMenu.cpp:595
namespace ns_CreationClub_CreationListRequest_dtor {
void BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_dtor(void* member);
extern char CreationClub_CreationListRequest_vftable[];
extern char CreationClub_AsyncModRequest_vftable[];

// src: reasoned name (a destructor body written out: stores its own vtable CreationClub_CreationListRequest_vftable, destroys the member at offset 0x20
// with BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_dtor, then restores the base vtable CreationClub_AsyncModRequest_vftable).
void CreationClub_CreationListRequest_dtor(void** object)
{
    object[0] = CreationClub_CreationListRequest_vftable;
    BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_dtor(reinterpret_cast<char*>(object) + 0x20);
    object[0] = CreationClub_AsyncModRequest_vftable;
}
}   // namespace ns_CreationClub_CreationListRequest_dtor

// @f4 0x140b5b6a0
namespace ns_CreationClub_DownloadCreationData_dtor {
extern "C" void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* ptr, void* self, void* arg);

struct DownloadCreationData {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
};

extern "C" void CreationClub_DownloadCreationData_dtor(DownloadCreationData* self)
{
    uint32_t bits = self->unk08;
    uint8_t shifted = static_cast<uint8_t>(bits >> 6);
    if ((shifted & 1) != 0) {
        void* ptr = self->unk00;
        void* arg = self->unk10;
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ptr, self, arg);
        self->unk00 = nullptr;
        self->unk08 = 0;
    } else {
        self->unk08 = 0;
    }
}
}   // namespace ns_CreationClub_DownloadCreationData_dtor

// @f4 0x140b5b6e0  game/interface/menus/CreationClubMenu.cpp:698
namespace ns_CreationClub_DownloadCreationRequest_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, PoolState*);
struct Buffer {
    void* p;
    void Free() {
        void* q = p;
        if (q) {
            if (MemoryManager_Instance_uiinitFence.state != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(q, false);
            p = 0;
        }
    }
};
namespace CreationClub {
class AsyncModRequest {
public:
    virtual ~AsyncModRequest() {}
};
class DownloadCreationRequest {
public:
    virtual ~DownloadCreationRequest() {}
    char pad[0x18]; Buffer buffer;
    void CreationClub_DownloadCreationRequest_dtor();
};
}
using namespace CreationClub;
void DownloadCreationRequest::CreationClub_DownloadCreationRequest_dtor() {
    this->DownloadCreationRequest::~DownloadCreationRequest();
    buffer.Free();
    reinterpret_cast<AsyncModRequest*>(this)->AsyncModRequest::~AsyncModRequest();
}
}   // namespace ns_CreationClub_DownloadCreationRequest_dtor

// @f4 0x140b5b760  game/interface/menus/CreationClubMenu.cpp:653
namespace ns_CreationClub_DownloadImageRequest_dtor {
extern uint8_t CreationClub_AsyncModRequest_vftable[];
extern uint8_t CreationClub_DownloadImageRequest_vftable[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

void CreationClub_DownloadImageRequest_dtor(uint64_t *self)

{
  int64_t value1;

  *self = (uint64_t)CreationClub_DownloadImageRequest_vftable;
  value1 = self[4];
  if (value1 != 0) {
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value1),(uint64_t)(0));
    self[4] = 0;
    *self = (uint64_t)CreationClub_AsyncModRequest_vftable;
    return;
  }
  *self = (uint64_t)CreationClub_AsyncModRequest_vftable;
  return;
}
}   // namespace ns_CreationClub_DownloadImageRequest_dtor

// @f4 0x140b5b7f0  game/interface/menus/CreationClubMenu.cpp:624
namespace ns_CreationClub_GetCreationRequest_dtor {
struct GetCreationRequest;

struct BSCreation
{
	char data[0x8];
};

struct GetCreationRequest
{
	void** pVtable;
	char pad08[0x18];
	unsigned __int64 _CreationID_pString;
	char pad28[0x8];
	BSCreation _Creation;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* CreationClub_GetCreationRequest_vftable[];
extern void* CreationClub_AsyncModRequest_vftable[];
void BSPlatform_BSCreation_dtor(void*);
void MemoryManager_UpdateInitState(void*, void*);

void CreationClub_GetCreationRequest_dtor(GetCreationRequest* apThis)
{
	apThis->pVtable = CreationClub_GetCreationRequest_vftable;
	BSPlatform_BSCreation_dtor(&apThis->_Creation);
	unsigned __int64 u202 = apThis->_CreationID_pString;
	if (u202)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)u202, false);
	apThis->_CreationID_pString = 0;
	}
	apThis->pVtable = CreationClub_AsyncModRequest_vftable;
}
}   // namespace ns_CreationClub_GetCreationRequest_dtor

// @f4 0x140b5b8e0  game/interface/menus/CreationClubMenu.cpp:662
namespace ns_CreationClub_StringStringRequest_dtor {
extern uint8_t CreationClub_AsyncModRequest_vftable[];
extern uint8_t CreationClub_StringStringRequest_vftable[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

void CreationClub_StringStringRequest_dtor(uint64_t *self)

{
  int64_t value1;

  *self = (uint64_t)CreationClub_StringStringRequest_vftable;
  value1 = self[6];
  if (value1 != 0) {
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value1),(uint64_t)(0));
    self[6] = 0;
  }
  value1 = self[4];
  if (value1 != 0) {
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value1),(uint64_t)(0));
    self[4] = 0;
  }
  *self = (uint64_t)CreationClub_AsyncModRequest_vftable;
  return;
}
}   // namespace ns_CreationClub_StringStringRequest_dtor

// @f4 0x140b5bbd0  bscore/bstarrayalg.h:114
int BSContainer_ArrayElementDeleter_operator_call_AsyncModRequest(void* owner, Interface* object)
{
    if (object != NULL)
    {
        object->unknown000(1);
    }
    return 1;
}

// @f4 0x140b5bc00  bscore/bstarrayalg.h:114
namespace ns_BSContainer_ArrayElementDeleter_operator_call_DownloadCreationData {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(unsigned __int64, Arg1*, unsigned __int64);
void MemoryManager_UpdateInitState(void*, void*);

unsigned int BSContainer_ArrayElementDeleter_operator_call_DownloadCreationData(void*, Arg1* apThing)
{
	if (apThing)
	{
	if (((unsigned char)(apThing->u8 >> 6) & 1))
	{
	Scaleform_GFx_Value_ObjectInterface_ObjectRelease(apThing->u0, apThing, apThing->u10);
	apThing->u0 = 0;
	}
	apThing->u8 = 0;
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate(apThing, false);
	}
	return BSContainer::Continue;
}
}   // namespace ns_BSContainer_ArrayElementDeleter_operator_call_DownloadCreationData

// @f4 0x140b5bc80  VC/Memory:1169
namespace ns_std_default_delete_char_0_operator_call {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_default_delete_char_0_operator_call(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_default_delete_char_0_operator_call

// @f4 0x140b5bcc0  game/interface/menus/CreationClubMenu.cpp:710
namespace ns_CreationClub_CreationChanged_ConfirmResetCallback_operator_call {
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
        VT_StringW = 7,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetMember(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsObject() const
    {
        uint32_t type = Type & VTC_TypeMask;
        return type == VT_Object || type == VT_Array || type == VT_DisplayObject || type == VT_Closure;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, count, IsDisplayObject());
    }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

// The Creation Club menu's movie object.  src: reasoned
extern Scaleform::GFx::Value CreationClub_ManagerObj;

namespace LooksMenuUtils {
// LooksMenuUtils::ResetLooksMenuUtilsOnModGameReset  // src: modding community (Buffout 4 PDB)
void ResetLooksMenuUtilsOnModGameReset();
}

namespace CreationClub {
// Answers the question asked when the loaded content changed.  src: modding community (Buffout 4 PDB)
struct CreationChanged_ConfirmResetCallback {
    // CreationClub::CreationChanged_ConfirmResetCallback::operator()  // src: modding community (Buffout 4 PDB)
    void CreationClub_CreationChanged_ConfirmResetCallback_operator_call(char choice);
};

// The first button closes the manager and resets the looks menu; the other keeps it open.
void CreationChanged_ConfirmResetCallback::CreationClub_CreationChanged_ConfirmResetCallback_operator_call(char acButtonPressed)
{
    if (acButtonPressed == 0) {
        CreationClub_ManagerObj.Invoke("onConfirmCloseManager", 0, 0, 0);
        LooksMenuUtils::ResetLooksMenuUtilsOnModGameReset();
    } else {
        CreationClub_ManagerObj.Invoke("onDontCloseManager", 0, 0, 0);
    }
}
}
}   // namespace ns_CreationClub_CreationChanged_ConfirmResetCallback_operator_call

// @f4 0x140b5bd50
namespace ns_CreationClub_DownloadedTextureData_vector_deleting_dtor {
// CreationClub_DownloadedTextureData_vector_deleting_dtor: destroys one object or a counted run of objects, then releases the
// storage through the global manager.  // src: reasoned name
void BSScaleformExternalTexture_dtor(void* object);
void MemoryManager_UpdateInitState(void* manager, BSSpinLock* lock);
void MemoryManager_Deallocate(void* manager, void* block, bool aligned);

extern char MemoryManager_Instance_cbuffer[];
extern BSSpinLock MemoryManager_Instance_uiinitFence;

void* CreationClub_DownloadedTextureData_vector_deleting_dtor(void* ptr, uint32_t flags)
{
    char* objects = static_cast<char*>(ptr);
    if (flags & 2) {
        int count = *reinterpret_cast<int*>(objects - 8);
        char* end = objects + static_cast<int64_t>(count) * 40;
        char* base = objects - 8;
        while (--count >= 0) {
            end -= 40;
            BSScaleformExternalTexture_dtor(end);
        }
        if (flags & 1) {
            if (MemoryManager_Instance_uiinitFence.owningThread != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, base, false);
        }
        return base;
    }
    BSScaleformExternalTexture_dtor(objects);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence.owningThread != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, objects, false);
    }
    return objects;
}
}   // namespace ns_CreationClub_DownloadedTextureData_vector_deleting_dtor

// @f4 0x140b5be30
namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSStringT_CreationClubMenu {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSStringT_CreationClubMenu(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSStringT_CreationClubMenu

// @f4 0x140b5be80
namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSCreation_CreationClubMenu {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_4[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSCreation_CreationClubMenu(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_4;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSCreation_CreationClubMenu

// @f4 0x140b5bed0
namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSLegalDocument_CreationClubMenu {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const std_Func_base_vftable_BSPlatform_BNetResult_uint64_6[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink {
    const void* const* vftable;

    EventSink* std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSLegalDocument_CreationClubMenu(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSLegalDocument_CreationClubMenu(uint32_t flags)
{
    vftable = std_Func_base_vftable_BSPlatform_BNetResult_uint64_6;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSLegalDocument_CreationClubMenu

// @f4 0x140b5bf20
namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSCreation_CreationClubMenu {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_5[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSCreation_CreationClubMenu(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_5;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSCreation_CreationClubMenu

// @f4 0x140b5bf70
namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_int_CreationClubMenu {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_2[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_int_CreationClubMenu(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_2;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_int_CreationClubMenu

// @f4 0x140b5bfc0
namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_char_CreationClubMenu {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_7[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_char_CreationClubMenu(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_7;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_char_CreationClubMenu

// @f4 0x140b5c010
namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_CreationClubMenu {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_3[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_CreationClubMenu(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_3;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_CreationClubMenu

// @f4 0x140b5c060
namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_fun_BSPlatform {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const std_Func_base_vftable_BSPlatform_BNetResult_uint64_3[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink {
    const void* const* vftable;

    EventSink* std_Func_impl_scalar_deleting_dtor_Callable_fun_BSPlatform(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_impl_scalar_deleting_dtor_Callable_fun_BSPlatform(uint32_t flags)
{
    vftable = std_Func_base_vftable_BSPlatform_BNetResult_uint64_3;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_fun_BSPlatform

// @f4 0x140b5c0b0
namespace ns_std_Func_impl_scalar_deleting_dtor_BSStringT_char_DynamicMemoryManagementPol {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_BSStringT_char_DynamicMemoryManagementPol(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BSStringT_char_DynamicMemoryManagementPol

// @f4 0x140b5c100
namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_fun_BSTArray_BSCreation {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_4[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_Callable_fun_BSTArray_BSCreation(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_4;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_fun_BSTArray_BSCreation

// @f4 0x140b5c150
namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_fun_BSLegalDocument {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_6[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_Callable_fun_BSLegalDocument(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_6;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_fun_BSLegalDocument

// @f4 0x140b5c1a0
namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_fun_BSPlatform_BSCreation {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned); // frees a block

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

namespace BSPlatform
{
    enum BNetResult
    {
    };

    class BSCreation;
}

typedef std::_Func_base<void, BSPlatform::BNetResult, uint64_t, const BSPlatform::BSCreation&> CallbackBase;

// A stored callback for a creation request result.
struct Callback : CallbackBase
{
    Callback* std_Func_impl_scalar_deleting_dtor_Callable_fun_BSPlatform_BSCreation(uint32_t flags);
};

// Deleting destructor: runs the base destructor and frees the callback when bit 0 is set.
Callback* Callback::std_Func_impl_scalar_deleting_dtor_Callable_fun_BSPlatform_BSCreation(uint32_t flags)
{
    this->CallbackBase::~CallbackBase();
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_fun_BSPlatform_BSCreation

// @f4 0x140b5c1f0
namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_fun_int {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_2[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_Callable_fun_int(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_2;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_fun_int

// @f4 0x140b5c240
namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_fun_char {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_7[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_Callable_fun_char(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_7;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_fun_char

// @f4 0x140b5c290
namespace ns_CreationClub_AsyncModRequest_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AUAsyncModRequest@CreationClub@@)
namespace CreationClub {
    struct AsyncModRequest {
    public:
        virtual ~AsyncModRequest() {}
    };
}

// src: RTTI (slot 0 of CreationClub::AsyncModRequest's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CreationClub::AsyncModRequest* object, unsigned int flags)
{
    object->CreationClub::AsyncModRequest::~AsyncModRequest();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CreationClub_AsyncModRequest_scalar_deleting_dtor

// @f4 0x140b5c2e0
namespace ns_BSPlatform_BNetImage_scalar_deleting_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct BNetImage {
    void* head;
};

extern "C" BNetImage* BSPlatform_BNetImage_scalar_deleting_dtor(BNetImage* self, uint32_t flags)
{
    void* node = self->head;
    if (node != nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
        self->head = nullptr;
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSPlatform_BNetImage_scalar_deleting_dtor

// @f4 0x140b5c380
namespace ns_BSPlatform_BSCreation_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSPlatform_BSCreation_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSPlatform_BSCreation_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSPlatform_BSCreation_dtor(apArg1, apArg2);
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
}   // namespace ns_BSPlatform_BSCreation_scalar_deleting_dtor

// @f4 0x140b5c3e0
namespace ns_BSPlatform_BSLegalDocument_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSPlatform_BSLegalDocument_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSPlatform_BSLegalDocument_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSPlatform_BSLegalDocument_dtor(apArg1, apArg2);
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
}   // namespace ns_BSPlatform_BSLegalDocument_scalar_deleting_dtor

// @f4 0x140b5c440
namespace ns_CreationClub_BundleChildrenRequest_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member20
{
	char data[0x18];
};

struct BSCreation
{
	char data[0x8];
};

struct BundleChildrenRequest
{
	void** pVtable;
	char pad08[0x18];
	Member20 _ReturnedContentList;
	BSCreation _Owner;
};
extern void* CreationClub_BundleChildrenRequest_vftable[];
void BSPlatform_BSCreation_dtor(void* apThis);
extern void* CreationClub_CreationListRequest_vftable[];
void BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_dtor(void* apThis);
extern void* CreationClub_AsyncModRequest_vftable[];

BundleChildrenRequest* CreationClub_BundleChildrenRequest_scalar_deleting_dtor(BundleChildrenRequest* apThis, unsigned int auiFlags)
{
	apThis->pVtable = CreationClub_BundleChildrenRequest_vftable;
	BSPlatform_BSCreation_dtor(&apThis->_Owner);
	apThis->pVtable = CreationClub_CreationListRequest_vftable;
	BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_dtor(&apThis->_ReturnedContentList);
	apThis->pVtable = CreationClub_AsyncModRequest_vftable;
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CreationClub_BundleChildrenRequest_scalar_deleting_dtor

// @f4 0x140b5c4d0
namespace ns_CreationClub_CategorySearchRequest_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member20
{
	char data[0x8];
};

struct CategorySearchRequest
{
	void** pVtable;
	char pad08[0x18];
	Member20 _ReturnedContentList;
};
extern void* CreationClub_CreationListRequest_vftable[];
void BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_dtor(void* apThis);
extern void* CreationClub_AsyncModRequest_vftable[];

CategorySearchRequest* CreationClub_CategorySearchRequest_scalar_deleting_dtor(CategorySearchRequest* apThis, unsigned int auiFlags)
{
	apThis->pVtable = CreationClub_CreationListRequest_vftable;
	BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_dtor(&apThis->_ReturnedContentList);
	apThis->pVtable = CreationClub_AsyncModRequest_vftable;
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CreationClub_CategorySearchRequest_scalar_deleting_dtor

// @f4 0x140b5c540
namespace ns_CreationClub_CreationChanged_ConfirmResetCallback_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AUCreationChanged_ConfirmResetCallback@CreationClub@@)
namespace CreationClub {
    struct CreationChanged_ConfirmResetCallback : public IMessageBoxCallback {
    public:
        virtual ~CreationChanged_ConfirmResetCallback() {}
    };
}

// src: RTTI (slot 0 of CreationClub::CreationChanged_ConfirmResetCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CreationClub::CreationChanged_ConfirmResetCallback* object, unsigned int flags)
{
    object->CreationClub::CreationChanged_ConfirmResetCallback::~CreationChanged_ConfirmResetCallback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CreationClub_CreationChanged_ConfirmResetCallback_scalar_deleting_dtor

// @f4 0x140b5c590
namespace ns_CreationClubMenu_scalar_deleting_dtor {
extern "C" void CreationClubMenu_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct CreationClubMenu
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *CreationClubMenu_scalar_deleting_dtor(unsigned int flag);
};

void *CreationClubMenu::CreationClubMenu_scalar_deleting_dtor(unsigned int flag)
{
    CreationClubMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_CreationClubMenu_scalar_deleting_dtor

// @f4 0x140b5c5d0
namespace ns_CreationClub_CreationListRequest_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member20
{
	char data[0x8];
};

struct CreationListRequest
{
	void** pVtable;
	char pad08[0x18];
	Member20 _ReturnedContentList;
};
extern void* CreationClub_CreationListRequest_vftable[];
void BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_dtor(void* apThis);
extern void* CreationClub_AsyncModRequest_vftable[];

CreationListRequest* CreationClub_CreationListRequest_scalar_deleting_dtor(CreationListRequest* apThis, unsigned int auiFlags)
{
	apThis->pVtable = CreationClub_CreationListRequest_vftable;
	BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_dtor(&apThis->_ReturnedContentList);
	apThis->pVtable = CreationClub_AsyncModRequest_vftable;
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CreationClub_CreationListRequest_scalar_deleting_dtor

// @f4 0x140b5c640
namespace ns_CreationClub_DownloadCreationData_scalar_deleting_dtor {
// src: PC_PDB_2019 0x140b5c640
// Game/Interface/Menus/CreationClubMenu.cpp: CreationClub::DownloadCreationData::`scalar deleting destructor'

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    enum ValueTypeControl
    {
        VTC_ManagedBit = 0x40
    };

    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* val, void* pobj);
    };

    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = 0;
    }

    bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    unsigned int Type;
    void* mValue;
    void* DataAux;
};
}
}

namespace CreationClub
{
struct DownloadCreationData
{
    Scaleform::GFx::Value Creation;
};
}

void* CreationClub_DownloadCreationData_scalar_deleting_dtor(CreationClub::DownloadCreationData* pData, unsigned int uiFlags)
{
    pData->~DownloadCreationData();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pData, false);
    return pData;
}
}   // namespace ns_CreationClub_DownloadCreationData_scalar_deleting_dtor

// @f4 0x140b5c6c0
namespace ns_CreationClub_DownloadCreationRequest_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace CreationClub {
    struct DownloadCreationRequest;
}

void CreationClub_DownloadCreationRequest_dtor(CreationClub::DownloadCreationRequest* object);  // CreationClub::DownloadCreationRequest's destructor

// src: RTTI (slot 0 of CreationClub::DownloadCreationRequest's vtable, .?AUDownloadCreationRequest@CreationClub@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CreationClub::DownloadCreationRequest* object, unsigned int flags)
{
    CreationClub_DownloadCreationRequest_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CreationClub_DownloadCreationRequest_scalar_deleting_dtor

// @f4 0x140b5c720
namespace ns_CreationClub_DownloadImageRequest_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace CreationClub {
    struct DownloadImageRequest;
}

void CreationClub_DownloadImageRequest_dtor(CreationClub::DownloadImageRequest* object);  // CreationClub::DownloadImageRequest's destructor

// src: RTTI (slot 0 of CreationClub::DownloadImageRequest's vtable, .?AUDownloadImageRequest@CreationClub@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CreationClub::DownloadImageRequest* object, unsigned int flags)
{
    CreationClub_DownloadImageRequest_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CreationClub_DownloadImageRequest_scalar_deleting_dtor

// @f4 0x140b5c780
namespace ns_CreationClub_GetCreationRequest_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace CreationClub {
    struct GetCreationRequest;
}

void CreationClub_GetCreationRequest_dtor(CreationClub::GetCreationRequest* object);  // CreationClub::GetCreationRequest's destructor

// src: RTTI (slot 0 of CreationClub::GetCreationRequest's vtable, .?AUGetCreationRequest@CreationClub@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CreationClub::GetCreationRequest* object, unsigned int flags)
{
    CreationClub_GetCreationRequest_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CreationClub_GetCreationRequest_scalar_deleting_dtor

// @f4 0x140b5c7e0
namespace ns_CreationClub_GetIntRequest_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AUAsyncModRequest@CreationClub@@)
namespace CreationClub {
    struct AsyncModRequest {
    public:
        virtual ~AsyncModRequest() {}
    };
}

// src: RTTI (.?AUGetIntRequest@CreationClub@@)
namespace CreationClub {
    struct GetIntRequest : public CreationClub::AsyncModRequest {
    public:
        virtual ~GetIntRequest() {}
    };
}

// src: RTTI (slot 0 of CreationClub::GetIntRequest's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CreationClub::GetIntRequest* object, unsigned int flags)
{
    object->CreationClub::GetIntRequest::~GetIntRequest();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CreationClub_GetIntRequest_scalar_deleting_dtor

// @f4 0x140b5c830
namespace ns_CreationClub_SavedGFxValueRequest_scalar_deleting_dtor {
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
extern const void* const CreationClub_SavedGFxValueRequest_vftable[];
extern const void* const CreationClub_AsyncModRequest_vftable[];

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

namespace CreationClub
{
struct AsyncModRequest
{
    const void* const* requestVtable;
    unsigned char requestState[24];
};

struct SavedGFxValueRequest : AsyncModRequest
{
    Scaleform::GFx::Value _Value;

    void* Destroy(unsigned int flags);
};
}

// src: PC_PDB_2019 0x140b5c830 (SavedGFxValueRequest scalar deleting destructor)
void* CreationClub::SavedGFxValueRequest::Destroy(unsigned int flags)
{
    requestVtable = CreationClub_SavedGFxValueRequest_vftable;
    _Value.Reset();
    requestVtable = CreationClub_AsyncModRequest_vftable;

    if ((flags & 1) != 0)
        MemoryManager::GetInstance()->Deallocate(this, false);

    return this;
}
}   // namespace ns_CreationClub_SavedGFxValueRequest_scalar_deleting_dtor

// @f4 0x140b5c8d0
namespace ns_CreationClub_StringStringRequest_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace CreationClub {
    struct StringStringRequest;
}

void CreationClub_StringStringRequest_dtor(CreationClub::StringStringRequest* object);  // CreationClub::StringStringRequest's destructor

// src: RTTI (slot 0 of CreationClub::StringStringRequest's vtable, .?AUStringStringRequest@CreationClub@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CreationClub::StringStringRequest* object, unsigned int flags)
{
    CreationClub_StringStringRequest_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CreationClub_StringStringRequest_scalar_deleting_dtor

// @f4 0x140b5c930  bscore/BSTArray.inl:584
namespace ns_BSTArray_CreationClub_AsyncModRequest_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_CreationClub_AsyncModRequest_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_CreationClub_AsyncModRequest_BSTArrayHeapAllocator_Add

// @f4 0x140b5c990  bscore/BSTArray.inl:602
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_CreationClub_DownloadCreationData_BSTArrayHeapAllocator_Add(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}

// @f4 0x140b5c9f0  bscore/BSTArray.inl:584
namespace ns_BSTArray_CreationClub_DownloadImageRequest_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_CreationClub_DownloadImageRequest_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_CreationClub_DownloadImageRequest_BSTArrayHeapAllocator_Add

// @f4 0x140b5cae0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_Add_CreationClubMenu {
extern const unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];
extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const unsigned char str_empty[];

extern void BSStringT_char_1_DynamicMemoryManagementPol_Set(void* destination, const char* source, int count);

// A platform network image: URL string plus decoded byte count.
struct BNetImage  // src: PDB 1.10.155
{
    char* sImageURL;           // 0x00
    uint32_t sImageURLLength;  // 0x08
    uint32_t pad0c;
    uint64_t uiImageSize;      // 0x10
};

struct BNetImageArray  // src: PDB 1.10.155
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// Allocation functor for the heap-backed array.
struct HeapAllocatorFunctor  // src: PDB 1.10.155
{
    const unsigned char* vftable;
    BNetImageArray* allocator;

    HeapAllocatorFunctor(BNetImageArray* a)
        : vftable(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable), allocator(a) {}
};

// BSTArray<BSPlatform::BNetImage,BSTArrayHeapAllocator>::Add  // src: PDB 1.10.155
uint32_t BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_Add_CreationClubMenu(BNetImageArray* aArray, const BNetImage* aValue)
{
    HeapAllocatorFunctor functor(aArray);
    uint32_t capacity = aArray->allocator.capacity;
    uint32_t index = aArray->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        capacity, 0x18);
    functor.vftable = BSTArrayBase_IAllocatorFunctor_vftable;

    if (index != 0xFFFFFFFF)
    {
        BNetImage* slot = static_cast<BNetImage*>(aArray->allocator.data) + index;
        if (slot != nullptr)
        {
            slot->sImageURL = nullptr;
            slot->sImageURLLength = 0;
            const char* url = reinterpret_cast<const char*>(str_empty);
            if (aValue->sImageURL != nullptr)
                url = aValue->sImageURL;
            BSStringT_char_1_DynamicMemoryManagementPol_Set(slot, url, 0);
            slot->uiImageSize = aValue->uiImageSize;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_Add_CreationClubMenu

// @f4 0x140b5cb80  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_Add_CreationClubMenu {
// src: modding community (BSTArray of 0x108-byte elements)
class LocalBSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_Add_CreationClubMenu(const void* source);
    void     BSTArray_ConstructItems_BSCreation(uint32_t index, uint32_t count, const void* source); // constructs elements
};

// Adds one element built from the source; returns its index (0xFFFFFFFF on failure).
uint32_t LocalBSTArray::BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_Add_CreationClubMenu(const void* aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, 0x108);
    if (index != 0xFFFFFFFF)
        BSTArray_ConstructItems_BSCreation(index, 1, aValue);
    return index;
}
}   // namespace ns_BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_Add_CreationClubMenu

// @f4 0x140b5cbf0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSPlatform_BSLegalDocument_BSTArrayHeapAllocator_Add_CreationClubMenu {
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern uint32_t BSTArrayBase_AddUninitialized(void* a_base, void* a_functor, uint32_t a_capacity, uint32_t a_elemSize);
extern void BSPlatform_BSLegalDocument_ctor_2(void* a_elem, const void* a_src);

struct Functor {
    void* vftable;
    void* m_allocator;
};

struct Array {
    uint8_t* m_o00;
    uint32_t m_o08;
    uint32_t m_o0c;
    uint8_t m_o10[8];
};

uint32_t BSTArray_BSPlatform_BSLegalDocument_BSTArrayHeapAllocator_Add(Array* a_this, const void* aValue) {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.m_allocator = a_this;
    uint32_t idx = BSTArrayBase_AddUninitialized(a_this->m_o10, &functor, a_this->m_o08, 0x40);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (idx != 0xFFFFFFFF) {
        uint8_t* elem = a_this->m_o00 + (static_cast<uint64_t>(idx) << 6);
        if (elem) {
            BSPlatform_BSLegalDocument_ctor_2(elem, aValue);
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_BSPlatform_BSLegalDocument_BSTArrayHeapAllocator_Add_CreationClubMenu

// @f4 0x140b5cc70  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_CreationClub_AsyncModRequest {
struct CreationClub_AsyncModRequest;  // CreationClub::AsyncModRequest

// BSTArray<CreationClub::AsyncModRequest*, BSTArrayHeapAllocator>
struct CreationClub_AsyncModRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CreationClub_AsyncModRequestPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CreationClub_AsyncModRequest*));
}
}   // namespace ns_BSTArray_AddUninitialized_CreationClub_AsyncModRequest

// @f4 0x140b5ccb0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_DownloadCreationData {
struct CreationClub_DownloadCreationData;  // CreationClub::DownloadCreationData

// BSTArray<CreationClub::DownloadCreationData*, BSTArrayHeapAllocator>
struct CreationClub_DownloadCreationDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CreationClub_DownloadCreationDataPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CreationClub_DownloadCreationData*));
}
}   // namespace ns_BSTArray_AddUninitialized_DownloadCreationData

// @f4 0x140b5ccf0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_CreationClub_DownloadImageRequest {
struct CreationClub_DownloadImageRequest;  // CreationClub::DownloadImageRequest

// BSTArray<CreationClub::DownloadImageRequest*, BSTArrayHeapAllocator>
struct CreationClub_DownloadImageRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CreationClub_DownloadImageRequestPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CreationClub_DownloadImageRequest*));
}
}   // namespace ns_BSTArray_AddUninitialized_CreationClub_DownloadImageRequest

// @f4 0x140b5cd30  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_CreationClubMenu {
struct BSStringTChar1DynamicMemoryManagementPol;  // BSStringT<char,-1,DynamicMemoryManagementPol>

// BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>, BSTArrayHeapAllocator>
struct BSStringTChar1DynamicMemoryManagementPolArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSStringTChar1DynamicMemoryManagementPolArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSStringT<char,-1,DynamicMemoryManagementPol>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_CreationClubMenu

// @f4 0x140b5cd70  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_AddUninitialized {
struct BSPlatform_BNetImage;  // BSPlatform::BNetImage

// BSTArray<BSPlatform::BNetImage, BSTArrayHeapAllocator>
struct BSPlatform_BNetImageArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPlatform_BNetImageArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BSPlatform::BNetImage) */);
}
}   // namespace ns_BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140b5cdb0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_AddUninitialized {
struct BSPlatform_BSCreation;  // BSPlatform::BSCreation

// BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator>
struct BSPlatform_BSCreationArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPlatform_BSCreationArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 264  /* sizeof(BSPlatform::BSCreation) */);
}
}   // namespace ns_BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140b5cdf0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSLegalDocument {
struct BSPlatform_BSLegalDocument;  // BSPlatform::BSLegalDocument

// BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator>
struct BSPlatform_BSLegalDocumentArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPlatform_BSLegalDocumentArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(BSPlatform::BSLegalDocument) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSLegalDocument

// @f4 0x140b5ce30  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CreationClub_AsyncModRequest_BSTArrayHeapAllocator_Clear {
struct CreationClub_AsyncModRequest;  // CreationClub::AsyncModRequest

// BSTArray<CreationClub::AsyncModRequest*, BSTArrayHeapAllocator>
struct CreationClub_AsyncModRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CreationClub_AsyncModRequestPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_CreationClub_AsyncModRequest_BSTArrayHeapAllocator_Clear

// @f4 0x140b5ce60  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CreationClub_DownloadCreationData_BSTArrayHeapAllocator_Clear {
struct CreationClub_DownloadCreationData;  // CreationClub::DownloadCreationData

// BSTArray<CreationClub::DownloadCreationData*, BSTArrayHeapAllocator>
struct CreationClub_DownloadCreationDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CreationClub_DownloadCreationDataPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_CreationClub_DownloadCreationData_BSTArrayHeapAllocator_Clear

// @f4 0x140b5ce90  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CreationClub_DownloadImageRequest_BSTArrayHeapAllocator_Clear {
struct CreationClub_DownloadImageRequest;  // CreationClub::DownloadImageRequest

// BSTArray<CreationClub::DownloadImageRequest*, BSTArrayHeapAllocator>
struct CreationClub_DownloadImageRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CreationClub_DownloadImageRequestPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_CreationClub_DownloadImageRequest_BSTArrayHeapAllocator_Clear

// @f4 0x140b5cec0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_CreationClubMenu {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);

void BSTArray_Clear_CreationClubMenu(uint64_t *self,char abFreeMemory)

{
  int64_t value1;
  int64_t *destination2;
  uint64_t value3;

  destination2 = (int64_t *)*self;
  if (destination2 != (int64_t *)0x0) {
    if (*(uint32_t *)(self + 2) != 0) {
      value3 = (uint64_t)*(uint32_t *)(self + 2);
      do {
        value1 = *destination2;
        if (value1 != 0) {
          if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
          }
          MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value1),(uint64_t)(0));
          *destination2 = 0;
        }
        destination2 = destination2 + 2;
        value3 = value3 - 1;
      } while (value3 != 0);
    }
    if (abFreeMemory != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(self));
    }
    *(uint32_t *)(self + 2) = 0;
  }
  return;
}
}   // namespace ns_BSTArray_Clear_CreationClubMenu

// @f4 0x140b5cf60  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_Clear {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);

void BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_Clear(uint64_t *self,char abFreeMemory)

{
  int64_t value1;
  int64_t *destination2;
  uint64_t value3;

  destination2 = (int64_t *)*self;
  if (destination2 != (int64_t *)0x0) {
    if (*(uint32_t *)(self + 2) != 0) {
      value3 = (uint64_t)*(uint32_t *)(self + 2);
      do {
        value1 = *destination2;
        if (value1 != 0) {
          if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
          }
          MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value1),(uint64_t)(0));
          *destination2 = 0;
        }
        destination2 = destination2 + 3;
        value3 = value3 - 1;
      } while (value3 != 0);
    }
    if (abFreeMemory != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(self));
    }
    *(uint32_t *)(self + 2) = 0;
  }
  return;
}
}   // namespace ns_BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_Clear

// @f4 0x140b5d000  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_Clear {
// BSPlatform::BSCreation (264 bytes)
struct BSPlatform_BSCreation {
    // BSPlatform::BSCreation::~BSCreation  // src: modding community (Buffout 4 PDB)
    void BSPlatform_BSCreation_dtor();

    uint8_t bytes[264];
};

// BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator>
struct BSPlatform_BSCreationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array: destroys every item; frees the block too when freeMemory is set.
void BSPlatform_BSCreationArray::Clear(bool abFreeMemory)
{
    if (data) {
        BSPlatform_BSCreation* items = static_cast<BSPlatform_BSCreation*>(data);
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].BSPlatform_BSCreation_dtor();
        }
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_Clear

// @f4 0x140b5d070  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSPlatform_BSLegalDocument_BSTArrayHeapAllocator_Clear {
extern "C" void BSPlatform_BSLegalDocument_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_BSPlatform_BSLegalDocument_BSTArrayHeapAllocator_Clear(Arr* arr, bool abFreeMemory) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSPlatform_BSLegalDocument_dtor(p);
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
}   // namespace ns_BSTArray_BSPlatform_BSLegalDocument_BSTArrayHeapAllocator_Clear

// @f4 0x140b5d0f0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_BSCreation {
struct Item;

void BSPlatform_BSCreation_ctor(Item* item); // constructor

struct Item
{
    uint64_t unk000[0x21]; // 0x108 bytes; layout not known yet
};

struct Array
{
    void BSTArray_ConstructDefaultItems_BSCreation(uint32_t index, uint32_t count);

    Item* items; // 0x00
};

// Constructs count items in place, starting at index.
void Array::BSTArray_ConstructDefaultItems_BSCreation(uint32_t aiStartIndex, uint32_t aiCount)
{
    Item* item = &items[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i, ++item)
    {
        if (item)
        {
            BSPlatform_BSCreation_ctor(item);
        }
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BSCreation

// @f4 0x140b5d140  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_BSLegalDocument {
// BSPlatform::BSLegalDocument (64 bytes)
struct BSPlatform_BSLegalDocument {
    // BSPlatform::BSLegalDocument::BSLegalDocument  // src: modding community (Buffout 4 PDB)
    void BSPlatform_BSLegalDocument_ctor();

    uint8_t bytes[64];
};

// BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator>
struct BSPlatform_BSLegalDocumentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t start, uint32_t count);  // BSTArray::ConstructDefaultItems  // src: modding community (Buffout 4 PDB)
};

// Default-constructs count items from start, in place (placement new: the address is tested for null first).
void BSPlatform_BSLegalDocumentArray::ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    BSPlatform_BSLegalDocument* item = &static_cast<BSPlatform_BSLegalDocument*>(data)[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; i++) {
        if (item) {
            item->BSPlatform_BSLegalDocument_ctor();
        }
        ++item;
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BSLegalDocument

// @f4 0x140b5d210  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_AsyncModRequest {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_AsyncModRequest()
{
}
}   // namespace ns_BSTArray_DestructItems_AsyncModRequest

// @f4 0x140b5d220  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_DownloadCreationData {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_DownloadCreationData()
{
}
}   // namespace ns_BSTArray_DestructItems_DownloadCreationData

// @f4 0x140b5d230  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_CreationClub_DownloadImageRequest {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_CreationClub_DownloadImageRequest()
{
}
}   // namespace ns_BSTArray_DestructItems_CreationClub_DownloadImageRequest

// @f4 0x140b5d240  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_CreationClubMenu {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

struct Slot
{
    void Release() throw()
    {
        void* p = memory;
        if (p)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
            memory = 0;
        }
    }
    void* memory;
    void* extra;
};

struct SlotArray
{
    Slot* slots;

    void BSTArray_DestructItems_BSStringT(uint32_t first, uint32_t count);
};

void SlotArray::BSTArray_DestructItems_BSStringT(uint32_t aiStartIndex, uint32_t aiCount)
{
    Slot* e = &slots[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
        e[i].Release();
}
}   // namespace ns_BSTArray_DestructItems_CreationClubMenu

// @f4 0x140b5d2c0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_DestructItems {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);

template<class Char, int MaxLength> class DynamicMemoryManagementPol {};
template<class Char, int MaxLength, template<class, int> class Policy>
class BSStringT : public Policy<Char, MaxLength> {
    Char* pString;
    unsigned short sLen, sMaxLen;
public:
    ~BSStringT() {
        Char* buffer = pString;
        if (buffer) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(buffer, false);
            pString = 0;
        }
    }
};

namespace BSPlatform {
class BNetImage {
    BSStringT<char, -1, DynamicMemoryManagementPol> sImageURL;
    unsigned __int64 uiImageSize;
};
}

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140b5d2c0
void BSTArray<BSPlatform::BNetImage, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    BSPlatform::BNetImage* next = static_cast<BSPlatform::BNetImage*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~BNetImage();
}
}   // namespace ns_BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_DestructItems

// @f4 0x140b5d350  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_DestructItems {
namespace BSPlatform { class BSCreation; }
extern void BSPlatform_BSCreation_dtor(BSPlatform::BSCreation* creation);

namespace BSPlatform {
class BSCreation {
    unsigned char creationData[264];
public:
    ~BSCreation() { BSPlatform_BSCreation_dtor(this); }
};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x140b5d350
void BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSPlatform::BSCreation Element;
    Element* first = static_cast<Element*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~Element();
}
}   // namespace ns_BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_DestructItems

// @f4 0x140b5d390  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSPlatform_BSLegalDocument_BSTArrayHeapAllocator_DestructItems {
// BSPlatform::BSLegalDocument (64 bytes)
struct BSPlatform_BSLegalDocument {
    // BSPlatform::BSLegalDocument::~BSLegalDocument  // src: modding community (Buffout 4 PDB)
    void BSPlatform_BSLegalDocument_dtor();

    uint8_t bytes[64];
};

// BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator>
struct BSPlatform_BSLegalDocumentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSPlatform_BSLegalDocumentArray::DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    BSPlatform_BSLegalDocument* item = &static_cast<BSPlatform_BSLegalDocument*>(data)[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; i++) {
        item->BSPlatform_BSLegalDocument_dtor();
        ++item;
    }
}
}   // namespace ns_BSTArray_BSPlatform_BSLegalDocument_BSTArrayHeapAllocator_DestructItems

// @f4 0x140b5d510  game/interface/menus/CreationClubMenu.cpp:439
namespace ns_CreationClub_DownloadedTextureData_GetBestDataToUse {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class ModManager {
public:
    class DownloadedTextureData {
    public:
        enum USAGE : uint32_t {
            USAGE_0,
            USAGE_1,
            USAGE_2,
            USAGE_3,
        };

        static DownloadedTextureData* GetBestDataToUse(DownloadedTextureData* apData1, DownloadedTextureData* apData2);

        void* _SFTexture[3];   // +0x00
        USAGE _Usage;          // +0x18
        uint32_t _UserCount;   // +0x1C
        uint32_t _CurrAge;     // +0x20
    };
};

// Picks which of two downloaded textures to keep using: by usage first, then the one with fewer users, then the
// younger one.
ModManager::DownloadedTextureData* ModManager::DownloadedTextureData::GetBestDataToUse(DownloadedTextureData* apData1,
                                                                                         DownloadedTextureData* apData2)
// src: PC_PDB_2019 0x140b5d510
{
    DownloadedTextureData* result = 0;
    if (apData1) {
        if (apData2) {
            if (apData1->_Usage <= USAGE_1 && apData2->_Usage < USAGE_2) {
                return 0;
            }
            if (apData2->_Usage == USAGE_0 && apData1->_Usage != USAGE_0) {
                result = apData1;
            } else if (apData1->_Usage == USAGE_0 && apData2->_Usage != USAGE_0) {
                result = apData2;
            }
            if (apData2->_Usage == USAGE_1 && apData1->_Usage != USAGE_1) {
                return apData1;
            }
            if (apData1->_Usage == USAGE_1 && apData2->_Usage != USAGE_1) {
                return apData2;
            }
            if (apData1->_Usage == USAGE_3 && apData2->_Usage == USAGE_2) {
                return apData1;
            }
            if (apData1->_Usage == USAGE_2 && apData2->_Usage == USAGE_3) {
                return apData2;
            }
            if (!result) {
                if (apData1->_UserCount < apData2->_UserCount) {
                    return apData1;
                }
                if (apData2->_UserCount < apData1->_UserCount) {
                    return apData2;
                }
                if (apData1->_CurrAge < apData2->_CurrAge) {
                    return apData1;
                }
                result = apData2->_CurrAge < apData1->_CurrAge ? apData2 : apData1;
            }
        } else {
            result = apData1;
        }
    } else if (apData2) {
        return apData2;
    }
    return result;
}
}   // namespace ns_CreationClub_DownloadedTextureData_GetBestDataToUse

// @f4 0x140b5d5c0  game/interface/menus/CreationClubMenu.h:44
// Returns the fixed count three.
int CreationClubMenu_GetColorType()
{
    return 3;
}

// @f4 0x140b5d5d0  bscore/BSTArray.inl:865
int64_t BSTArray_CreationClub_AsyncModRequest_BSTArrayHeapAllocator_GetIndex(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}

// @f4 0x140b5d5e0  game/interface/menus/CreationClubMenu.cpp:420
// Reads the word at offset 0x18 of the object.
// src: reasoned name from the field offset it reads
int CreationClub_DownloadedTextureData_GetUsage(int* object)
{
    return object[6];
}

// @f4 0x140b5d5f0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_CreationClubMenu {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_CreationClubMenu(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_CreationClubMenu(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 16);
}
}   // namespace ns_BSTArray_InitialReserve_CreationClubMenu

// @f4 0x140b5d630  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_InitialReserve {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 24);
}
}   // namespace ns_BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_InitialReserve

// @f4 0x140b5d6c0  game/interface/menus/CreationClubMenu.cpp:477
namespace ns_CreationClub_DownloadedTextureData_IsTextureNameMatch {
extern "C" char* BSScaleformExternalTexture_GetTextureName(void* self);
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* a, const char* b);

extern "C" bool CreationClub_DownloadedTextureData_IsTextureNameMatch(void* self, const char* astrTextureName)
{
    char* a = BSScaleformExternalTexture_GetTextureName(self);
    if (a != nullptr && *a != '\0') {
        char* b = BSScaleformExternalTexture_GetTextureName(self);
        if (_stricmp(b, astrTextureName) == 0) {
            return true;
        }
    }
    char* c = BSScaleformExternalTexture_GetTextureName(self);
    if (c == nullptr || *c == '\0') {
        if (astrTextureName == nullptr || *astrTextureName == '\0') {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CreationClub_DownloadedTextureData_IsTextureNameMatch

// @f4 0x140b5d730  bscore/BSTArray.inl:1478
namespace ns_BSTArray_CreationClub_AsyncModRequest_BSTArrayHeapAllocator_MoveItems {
struct CreationClub_AsyncModRequest;  // CreationClub::AsyncModRequest

// BSTArray<CreationClub::AsyncModRequest*, BSTArrayHeapAllocator>
struct CreationClub_AsyncModRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void CreationClub_AsyncModRequestPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(CreationClub_AsyncModRequest*));
}
}   // namespace ns_BSTArray_CreationClub_AsyncModRequest_BSTArrayHeapAllocator_MoveItems

// @f4 0x140b5d760  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_CreationClub {
struct CreationClub_DownloadCreationData;  // CreationClub::DownloadCreationData

// BSTArray<CreationClub::DownloadCreationData*, BSTArrayHeapAllocator>
struct CreationClub_DownloadCreationDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void CreationClub_DownloadCreationDataPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(CreationClub_DownloadCreationData*));
}
}   // namespace ns_BSTArray_MoveItems_CreationClub

// @f4 0x140b5d9f0  bscore/BSTArray.inl:1040
void BSTArray_CreationClub_AsyncModRequest_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}

// @f4 0x140b5da50  bscore/BSTArray.inl:1040
void BSTArray_CreationClub_DownloadCreationData_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}

// @f4 0x140b5dab0  bscore/BSTArray.inl:1076
namespace ns_BSTArray_CreationClub_AsyncModRequest_BSTArrayHeapAllocator_RemoveAt {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_CreationClub_AsyncModRequest_BSTArrayHeapAllocator_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_CreationClub_AsyncModRequest_BSTArrayHeapAllocator_RemoveAt(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_CreationClub_AsyncModRequest_BSTArrayHeapAllocator_RemoveAt

// @f4 0x140b5db70  bscore/BSTArray.h:588
void BSTArrayBase_MoveItems(char*, char*, uint32_t, uint32_t, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTArray_RemoveFirst_CreationClub(char* self)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((self + 0x10));
    if (value1 == 1) {
        char* value5 = *reinterpret_cast<char**>(self);
        if (value5 != 0) {
            *reinterpret_cast<uint32_t*>((self + 0x10)) = 0;
            return;
        }
        return;
    }
    char* value2 = *reinterpret_cast<char**>(self);
    uint32_t value3 = value1 - 1;
    BSTArrayBase_MoveItems((self + 0x10), value2, 0, 1, value3, 0x8);
    *reinterpret_cast<uint32_t*>((self + 0x10)) -= 1;
}

// @f4 0x140b5dbc0  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 264);
}
}   // namespace ns_BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x140b5dc00  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSPlatform_BSLegalDocument_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BSPlatform_BSLegalDocument_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BSPlatform_BSLegalDocument_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 64);
}
}   // namespace ns_BSTArray_BSPlatform_BSLegalDocument_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x140b5dc90  Scaleform/src/gfx/gfx_player.h:945
namespace ns_Scaleform_GFx_Value_SetNull {
uint64_t Scaleform_GFx_Value_ObjectInterface_ObjectRelease(uint64_t, uint64_t, uint64_t);

void Scaleform_GFx_Value_SetNull(uint64_t self)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x8);
    if (!((static_cast<uint8_t>((value1 >> 6)) & 1) == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x10);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self);
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value3, self, value2);
        *reinterpret_cast<uint64_t*>(self) = 0;
        *reinterpret_cast<uint32_t*>(self + 0x8) = 1;
        return;
    }
    *reinterpret_cast<uint32_t*>(self + 0x8) = 1;
    return;
}
}   // namespace ns_Scaleform_GFx_Value_SetNull

// @f4 0x140b5dcf0  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_SetSize {
// src: PC_PDB_2019 0x140b5dcf0
// BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator>::SetSize

namespace BSPlatform
{
    class BSCreation
    {
    public:
        ~BSCreation();

        uint8_t data[0x108];
    };
}

bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, unsigned int auiCount, unsigned int auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, unsigned int auiNewCount, unsigned int auiCopyCount,
                  unsigned int auiGapIndex, unsigned int auiGapSize, unsigned int auiItemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int aiNewSize);

private:
    void ConstructDefaultItems(unsigned int auiStart, unsigned int auiCount);
    void DestructItems(unsigned int auiStart, unsigned int auiCount);

};

template <>
bool BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator>::SetSize(unsigned int aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0)
    {
        BSPlatform::BSCreation* items = static_cast<BSPlatform::BSCreation*>(data);
        if (items)
        {
            if (size)
            {
                size_t count = size;
                do
                {
                    items->~BSCreation();
                    ++items;
                } while (--count);
            }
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
            bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(BSPlatform::BSCreation));
        else
            bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(BSPlatform::BSCreation));
        if (bResult)
            ConstructDefaultItems(size, aiNewSize - size);
    }
    else if (aiNewSize < size)
    {
        DestructItems(aiNewSize, size - aiNewSize);
    }
    else
    {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (bResult)
        size = aiNewSize;
    return bResult;
}
}   // namespace ns_BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_SetSize

// @f4 0x140b5dde0  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSPlatform_BSLegalDocument_BSTArrayHeapAllocator_SetSize {
namespace BSPlatform
{
	// The element type named by the PDB declaration of SetSize. Its 64-byte size is inferred from the
	// element size this function uses; its fields are not known, so it is left opaque.
	class BSLegalDocument {
	public:
		~BSLegalDocument();

	private:
		unsigned char pData[64];
	};
}

// The heap allocator's grow functions (BSTArrayHeapAllocator::Allocate and ::Reallocate); the shared
// header does not declare them yet, so they are called as free functions taking the allocator.
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiCount, uint32_t auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiMinCount, uint32_t auiFrontCount,
	uint32_t auiShiftCount, uint32_t auiBackCount, uint32_t auiItemSize);

// A growable array: the allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x140b5dde0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	bool SetSize(uint32_t aiNewSize);

private:
	void ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount);
	void DestructItems(uint32_t aiStartIndex, uint32_t aiCount);
};

typedef BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator> BSLegalDocumentArray;

// Resizes the array to aiNewSize elements: growing allocates or reallocates the block and
// default-constructs the new elements, shrinking destroys the extra ones. Returns false
// only when the block could not grow.
// src: PC_PDB_2019 0x140b5dde0
template <>
bool BSLegalDocumentArray::SetSize(uint32_t aiNewSize)
{
	bool bResult = true;
	if (aiNewSize == 0) {
		BSPlatform::BSLegalDocument* pItems = static_cast<BSPlatform::BSLegalDocument*>(data);
		if (pItems) {
			const uint32_t uiCount = size;
			for (uint32_t i = 0; i < uiCount; ++i) {
				pItems[i].~BSLegalDocument();
			}
			size = 0;
		}
	} else if (aiNewSize == size) {
		bResult = true;
	} else if (aiNewSize > capacity) {
		if (capacity == 0) {
			bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(BSPlatform::BSLegalDocument));
		} else {
			bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(BSPlatform::BSLegalDocument));
		}
		if (bResult) {
			ConstructDefaultItems(size, aiNewSize - size);
		}
	} else if (aiNewSize < size) {
		DestructItems(aiNewSize, size - aiNewSize);
	} else {
		ConstructDefaultItems(size, aiNewSize - size);
	}
	if (bResult) {
		size = aiNewSize;
	}
	return bResult;
}
}   // namespace ns_BSTArray_BSPlatform_BSLegalDocument_BSTArrayHeapAllocator_SetSize

// @f4 0x140b5ded0  game/interface/menus/CreationClubMenu.cpp:430
namespace ns_CreationClub_DownloadedTextureData_SetTexture {
void BSScaleformExternalTexture_SetTexture(void*);
void BSScaleformExternalTexture_QGamebryoTexture(void*);

void CreationClub_DownloadedTextureData_SetTexture(void* apArg1)
{
    BSScaleformExternalTexture_SetTexture(apArg1);
    BSScaleformExternalTexture_QGamebryoTexture(apArg1);
}
}   // namespace ns_CreationClub_DownloadedTextureData_SetTexture

// @f4 0x140b5df20  VC/functional:239
namespace ns_std_Func_impl_Copy_Callable_fun_BSPlatform {
// The one-time setup guard and the engine's scrap-heap manager.  src: modding community
extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

// Game allocator: manager pointer, byte count, alignment, aligned flag.
extern "C" void* MemoryManager_Allocate(void* mgr, uint32_t bytes, uint32_t align, uint32_t aligned);
// Local-static initializer: manager pointer and guard word.
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* guard);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

// vtable of this std::_Func_impl specialization (callable void(BNetResult, uint64_t)).  src: RTTI/vtable
extern void* std_Func_impl_vftable_Callable_fun_BSPlatform;

// Clone the stored callable into dest, or into a fresh block when dest is null.
// Virtual slot 0 of std::_Func_impl for the BNetResult/uint64_t callable.  src: RTTI
void* std_Func_impl_Copy_Callable_fun_BSPlatform(void* self, void* _Where)
{
    if (!_Where) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        _Where = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, 0);
        if (!_Where)
            std::_Xbad_alloc();
    }
    void** out = (void**)_Where;
    out[0] = &std_Func_impl_vftable_Callable_fun_BSPlatform;
    out[1] = ((void**)self)[1];
    return _Where;
}
}   // namespace ns_std_Func_impl_Copy_Callable_fun_BSPlatform

// @f4 0x140b5df90  VC/functional:239
namespace ns_std_Func_impl_Copy_BSStringT_char_DynamicMemoryManagementPol {
extern char std_Func_impl_vftable_BSStringT_char_DynamicMemoryManagementPol;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_BSStringT_char_DynamicMemoryManagementPol(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_BSStringT_char_DynamicMemoryManagementPol;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Copy_BSStringT_char_DynamicMemoryManagementPol

// @f4 0x140b5e000  VC/functional:239
namespace ns_std_Func_impl_Copy_Callable_fun_BSTArray_BSCreation {
extern char std_Func_impl_vftable_Callable_fun_BSTArray_BSCreation;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_Callable_fun_BSTArray_BSCreation(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_Callable_fun_BSTArray_BSCreation;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Copy_Callable_fun_BSTArray_BSCreation

// @f4 0x140b5e070  VC/functional:239
namespace ns_std_Func_impl_Copy_Callable_fun_BSLegalDocument {
extern char std_Func_impl_vftable_Callable_fun_BSLegalDocument;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_Callable_fun_BSLegalDocument(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_Callable_fun_BSLegalDocument;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Copy_Callable_fun_BSLegalDocument

// @f4 0x140b5e0e0  VC/functional:239
namespace ns_std_Func_impl_Copy_Callable_fun_BSPlatform_BSCreation {
extern char std_Func_impl_vftable_Callable_fun_BSPlatform_BSCreation;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_Callable_fun_BSPlatform_BSCreation(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_Callable_fun_BSPlatform_BSCreation;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Copy_Callable_fun_BSPlatform_BSCreation

// @f4 0x140b5e150  VC/functional:239
namespace ns_std_Func_impl_Copy_Callable_fun_int {
extern char std_Func_impl_vftable_Callable_fun_int;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_Callable_fun_int(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_Callable_fun_int;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Copy_Callable_fun_int

// @f4 0x140b5e1c0  VC/functional:239
namespace ns_std_Func_impl_Copy_Callable_fun_char {
namespace std {
__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct std_Func_impl_Copy_Callable_fun_char_Callable {
    void** vtable;
    void* function;
};

void* MemoryManager_Allocate(void* pool, size_t size, size_t alignment, int flags);
void MemoryManager_UpdateInitState(void* pool, void* flag);

extern void* std_Func_impl_vftable_Callable_fun_char[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

// Clones the callable into the given storage (allocating it when none is supplied) and returns the copy.
std_Func_impl_Copy_Callable_fun_char_Callable* std_Func_impl_Copy_Callable_fun_char(std_Func_impl_Copy_Callable_fun_char_Callable* source, std_Func_impl_Copy_Callable_fun_char_Callable* _Where)
{
    if (!_Where) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = (std_Func_impl_Copy_Callable_fun_char_Callable*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, 0);
        if (!_Where) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = std_Func_impl_vftable_Callable_fun_char;
    _Where->function = source->function;
    return _Where;
}
}   // namespace ns_std_Func_impl_Copy_Callable_fun_char

// @f4 0x140b5e230  VC/Memory:1614
namespace ns_std_unique_ptr_char_0_std_default_delete_char_0_Delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_unique_ptr_char_0_std_default_delete_char_0_Delete(void* const* storage)
{
    void* block = *storage;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_unique_ptr_char_0_std_default_delete_char_0_Delete

// @f4 0x140b5e270  VC/functional:239
namespace ns_std_Func_impl_Delete_this_Callable_fun_BSPlatform {
// src: RTTI. std::_Func_impl<std::_Callable_fun<void (*)(BSPlatform::BNetResult, unsigned __int64)>, std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct BNetResultCallbackFuncImpl
{
    virtual BNetResultCallbackFuncImpl* _Copy(void* where) = 0;
    virtual BNetResultCallbackFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~BNetResultCallbackFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void BNetResultCallbackFuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_Callable_fun_BSPlatform

// @f4 0x140b5e2d0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_BSStringT_char_DynamicMemoryManagementPol {
// src: RTTI. std::_Func_impl<std::_Callable_fun<void (*)(BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSStringT<char>>&)>, std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSStringT<char>>&)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct BNetStringArrayCallbackFuncImpl
{
    virtual BNetStringArrayCallbackFuncImpl* _Copy(void* where) = 0;
    virtual BNetStringArrayCallbackFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const void* strings) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~BNetStringArrayCallbackFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void BNetStringArrayCallbackFuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BSStringT_char_DynamicMemoryManagementPol

// @f4 0x140b5e330  VC/functional:239
namespace ns_std_Func_impl_Delete_this_Callable_fun_BSTArray_BSCreation {
// src: RTTI. std::_Func_impl<std::_Callable_fun<void (*)(BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSCreation>&)>, std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSCreation>&)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct BNetCreationArrayCallbackFuncImpl
{
    virtual BNetCreationArrayCallbackFuncImpl* _Copy(void* where) = 0;
    virtual BNetCreationArrayCallbackFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const void* creations) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~BNetCreationArrayCallbackFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void BNetCreationArrayCallbackFuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_Callable_fun_BSTArray_BSCreation

// @f4 0x140b5e390  VC/functional:239
namespace ns_std_Func_impl_Delete_this_Callable_fun_BSLegalDocument {
// src: RTTI. std::_Func_impl<std::_Callable_fun<void (*)(BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSLegalDocument>&)>, std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSLegalDocument>&)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct BNetLegalDocumentArrayCallbackFuncImpl
{
    virtual BNetLegalDocumentArrayCallbackFuncImpl* _Copy(void* where) = 0;
    virtual BNetLegalDocumentArrayCallbackFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const void* documents) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~BNetLegalDocumentArrayCallbackFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void BNetLegalDocumentArrayCallbackFuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_Callable_fun_BSLegalDocument

// @f4 0x140b5e3f0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_Callable_fun_BSPlatform_BSCreation {
// src: RTTI. std::_Func_impl<std::_Callable_fun<void (*)(BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSCreation&)>, std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSCreation&)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct BNetCreationCallbackFuncImpl
{
    virtual BNetCreationCallbackFuncImpl* _Copy(void* where) = 0;
    virtual BNetCreationCallbackFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const void* creation) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~BNetCreationCallbackFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void BNetCreationCallbackFuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_Callable_fun_BSPlatform_BSCreation

// @f4 0x140b5e450  VC/functional:239
namespace ns_std_Func_impl_Delete_this_Callable_fun_int {
// src: RTTI. std::_Func_impl<std::_Callable_fun<void (*)(BSPlatform::BNetResult, unsigned __int64, int)>, std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, int)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct BNetIntCallbackFuncImpl
{
    virtual BNetIntCallbackFuncImpl* _Copy(void* where) = 0;
    virtual BNetIntCallbackFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, int value) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~BNetIntCallbackFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void BNetIntCallbackFuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_Callable_fun_int

// @f4 0x140b5e4b0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_Callable_fun_char {
// src: RTTI. std::_Func_impl<std::_Callable_fun<void (*)(BSPlatform::BNetResult, unsigned __int64, const char*)>, std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const char*)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct BNetStringCallbackFuncImpl
{
    virtual BNetStringCallbackFuncImpl* _Copy(void* where) = 0;
    virtual BNetStringCallbackFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const char* text) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~BNetStringCallbackFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void BNetStringCallbackFuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_Callable_fun_char

// @f4 0x140b5e510  VC/functional:239
// Reasoned: a stored callback (function pointer at 0x08); calls it with the dereferenced arguments.
struct std_Func_impl_Do_call_Callable_fun_BSPlatform_Callback
{
    void* unk00;
    void* (*function)(uint32_t id, void* object); // 0x08

    void* std_Func_impl_Do_call_Callable_fun_BSPlatform(const uint32_t* id, void* const* object) const;
};

void* std_Func_impl_Do_call_Callable_fun_BSPlatform_Callback::std_Func_impl_Do_call_Callable_fun_BSPlatform(const uint32_t* id, void* const* object) const
{
    return function(*id, *object);
}

// @f4 0x140b5e520  VC/functional:239
void std_Func_impl_Do_call_BSStringT_char_DynamicMemoryManagementPol(Thunk* apThis, int* apA, void** apB, void* apC)
{
	apThis->pFunc(*apA, *apB, apC);
}

// @f4 0x140b5e540  VC/functional:239
void std_Func_impl_Do_call_Callable_fun_BSTArray_BSCreation(Thunk* apThis, int* apA, void** apB, void* apC)
{
	apThis->pFunc(*apA, *apB, apC);
}

// @f4 0x140b5e560  VC/functional:239
void std_Func_impl_Do_call_Callable_fun_BSLegalDocument(Thunk* apThis, int* apA, void** apB, void* apC)
{
	apThis->pFunc(*apA, *apB, apC);
}

// @f4 0x140b5e580  VC/functional:239
void std_Func_impl_Do_call_Callable_fun_BSPlatform_BSCreation(Thunk* apThis, int* apA, void** apB, void* apC)
{
	apThis->pFunc(*apA, *apB, apC);
}

// @f4 0x140b5e5a0  VC/functional:239
// Reasoned: a stored callback (function pointer at 0x08); calls it with the dereferenced arguments.
struct std_Func_impl_Do_call_Callable_fun_int_Callback
{
    void* unk00;
    void* (*function)(uint32_t id, void* object, uint32_t value); // 0x08

    void* std_Func_impl_Do_call_Callable_fun_int(const uint32_t* id, void* const* object, const uint32_t* value) const;
};

void* std_Func_impl_Do_call_Callable_fun_int_Callback::std_Func_impl_Do_call_Callable_fun_int(const uint32_t* id, void* const* object, const uint32_t* value) const
{
    return function(*id, *object, *value);
}

// @f4 0x140b5e5c0  VC/functional:239
// Reasoned: a stored callback (function pointer at 0x08); calls it with the dereferenced arguments.
struct std_Func_impl_Do_call_Callable_fun_char_Callback
{
    void* unk00;
    void* (*function)(uint32_t id, void* object, void* value); // 0x08

    void* std_Func_impl_Do_call_Callable_fun_char(const uint32_t* id, void* const* object, void* const* value) const;
};

void* std_Func_impl_Do_call_Callable_fun_char_Callback::std_Func_impl_Do_call_Callable_fun_char(const uint32_t* id, void* const* object, void* const* value) const
{
    return function(*id, *object, *value);
}

// @f4 0x140b5e5e0  VC/xrefwrap:321
// Returns the object itself: an accessor that hands back its own address.
// src: reasoned name from what the bytes do
void* std_Callable_base_void_cdecl_BSPlatform_BNetResult_unsigned_int64_0_Get(void* object)
{
    return object;
}

// @f4 0x140b5e5f0  VC/xrefwrap:321
// Returns the object itself: an accessor that hands back its own address.
// src: reasoned name from what the bytes do
void* std_Callable_base_Get_BSStringT(void* object)
{
    return object;
}

// @f4 0x140b5e600  VC/xrefwrap:321
// Returns the object pointer it is given.
void* std_Callable_base_Get_BSTArray_BSCreation(void* object)
{
    return object;
}

// @f4 0x140b5e610  VC/xrefwrap:321
// Returns the object it was handed unchanged.
void* std_Callable_base_Get_BSTArray_BSLegalDocument(void* object)
{
    return object;
}

// @f4 0x140b5e620  VC/xrefwrap:321
namespace ns_std_Callable_base_Get_BSPlatform_BSCreation {
// Returns the object pointer handed to it.
// src: reasoned name from the instruction sequence (returns its first argument)
struct UnkObject;

UnkObject* std_Callable_base_Get_BSPlatform_BSCreation(UnkObject* self)
{
    return self;
}
}   // namespace ns_std_Callable_base_Get_BSPlatform_BSCreation

// @f4 0x140b5e630  VC/xrefwrap:321
namespace ns_std_Callable_base_Get_int {
struct UnkObject;

// Returns the object it was called on.
UnkObject* std_Callable_base_Get_int(UnkObject* self)
{
    return self;
}
}   // namespace ns_std_Callable_base_Get_int

// @f4 0x140b5e640  VC/xrefwrap:321
namespace ns_std_Callable_base_Get_BSPlatform_char {
struct UnkObject;

// Returns the object it was called on.
UnkObject* std_Callable_base_Get_BSPlatform_char(UnkObject* self)
{
    return self;
}
}   // namespace ns_std_Callable_base_Get_BSPlatform_char

// @f4 0x140b5e650  VC/functional:239
namespace ns_std_Func_impl_Get_Callable_fun_BSPlatform {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_Callable_fun_BSPlatform(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_Callable_fun_BSPlatform

// @f4 0x140b5e660  VC/functional:239
namespace ns_std_Func_impl_Get_BSStringT_char_DynamicMemoryManagementPol {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BSStringT_char_DynamicMemoryManagementPol(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BSStringT_char_DynamicMemoryManagementPol

// @f4 0x140b5e670  VC/functional:239
namespace ns_std_Func_impl_Get_Callable_fun_BSTArray_BSCreation {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_Callable_fun_BSTArray_BSCreation(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_Callable_fun_BSTArray_BSCreation

// @f4 0x140b5e680  VC/functional:239
namespace ns_std_Func_impl_Get_Callable_fun_BSLegalDocument {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_Callable_fun_BSLegalDocument(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_Callable_fun_BSLegalDocument

// @f4 0x140b5e690  VC/functional:239
namespace ns_std_Func_impl_Get_Callable_fun_BSPlatform_BSCreation {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_Callable_fun_BSPlatform_BSCreation(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_Callable_fun_BSPlatform_BSCreation

// @f4 0x140b5e6a0  VC/functional:239
namespace ns_std_Func_impl_Get_Callable_fun_int {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_Callable_fun_int(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_Callable_fun_int

// @f4 0x140b5e6b0  VC/functional:239
namespace ns_std_Func_impl_Get_Callable_fun_char {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_Callable_fun_char(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_Callable_fun_char

// @f4 0x140b5e6c0  VC/functional:516
namespace ns_std_Func_class_Local_BSStringT {
class NiPointer {
public:
    bool std_Func_class_Local_BSStringT();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_BSStringT()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_BSStringT

// @f4 0x140b5e6d0  VC/functional:516
namespace ns_std_Func_class_Local_BSTArray_BSCreation {
class NiPointer {
public:
    bool std_Func_class_Local_BSTArray_BSCreation();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_BSTArray_BSCreation()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_BSTArray_BSCreation

// @f4 0x140b5e6e0  VC/functional:516
namespace ns_std_Func_class_Local_BSLegalDocument {
class NiPointer {
public:
    bool std_Func_class_Local_BSLegalDocument();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_BSLegalDocument()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_BSLegalDocument

// @f4 0x140b5e6f0  VC/functional:516
namespace ns_std_Func_class_Local_BSPlatform_BSCreation {
class NiPointer {
public:
    bool std_Func_class_Local_BSPlatform_BSCreation();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_BSPlatform_BSCreation()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_BSPlatform_BSCreation

// @f4 0x140b5e700  VC/functional:516
namespace ns_std_Func_class_Local_BSPlatform_int {
class NiPointer {
public:
    bool std_Func_class_Local_BSPlatform_int();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_BSPlatform_int()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_BSPlatform_int

// @f4 0x140b5e710  VC/functional:516
namespace ns_std_Func_class_Local_CreationClubMenu {
class NiPointer {
public:
    bool std_Func_class_Local_CreationClubMenu();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_CreationClubMenu()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_CreationClubMenu

// @f4 0x140b5e720  VC/functional:516
namespace ns_std_Func_class_Local_BSPlatform_BNetResult {
class NiPointer {
public:
    bool std_Func_class_Local_BSPlatform_BNetResult();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_BSPlatform_BNetResult()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_BSPlatform_BNetResult

// @f4 0x140b5e730  VC/functional:239
namespace ns_std_Func_impl_Move_Callable_fun_BSPlatform {
extern char std_Func_impl_vftable_Callable_fun_BSPlatform;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_Callable_fun_BSPlatform(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_Callable_fun_BSPlatform;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Move_Callable_fun_BSPlatform

// @f4 0x140b5e7a0  VC/functional:239
namespace ns_std_Func_impl_Move_BSStringT_char_DynamicMemoryManagementPol {
extern char std_Func_impl_vftable_BSStringT_char_DynamicMemoryManagementPol;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_BSStringT_char_DynamicMemoryManagementPol(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_BSStringT_char_DynamicMemoryManagementPol;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Move_BSStringT_char_DynamicMemoryManagementPol

// @f4 0x140b5e810  VC/functional:239
namespace ns_std_Func_impl_Move_Callable_fun_BSTArray_BSCreation {
extern char std_Func_impl_vftable_Callable_fun_BSTArray_BSCreation;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_Callable_fun_BSTArray_BSCreation(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_Callable_fun_BSTArray_BSCreation;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Move_Callable_fun_BSTArray_BSCreation

// @f4 0x140b5e880  VC/functional:239
namespace ns_std_Func_impl_Move_Callable_fun_BSLegalDocument {
extern char std_Func_impl_vftable_Callable_fun_BSLegalDocument;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_Callable_fun_BSLegalDocument(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_Callable_fun_BSLegalDocument;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Move_Callable_fun_BSLegalDocument

// @f4 0x140b5e8f0  VC/functional:239
namespace ns_std_Func_impl_Move_Callable_fun_BSPlatform_BSCreation {
extern char std_Func_impl_vftable_Callable_fun_BSPlatform_BSCreation;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_Callable_fun_BSPlatform_BSCreation(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_Callable_fun_BSPlatform_BSCreation;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Move_Callable_fun_BSPlatform_BSCreation

// @f4 0x140b5e960  VC/functional:239
namespace ns_std_Func_impl_Move_Callable_fun_int {
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

extern const unsigned char std_Func_impl_vftable_Callable_fun_int[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* cbuffer, unsigned* initFence);                          // src: PDB 1.10.155
void* MemoryManager_Allocate(void* cbuffer, size_t size, unsigned int align, bool zeroed); // src: PDB 1.10.155

// Callable stored by the std::function wrapper: vftable pointer, then the wrapped
// function pointer at offset eight.  // src: PDB 1.10.155
struct FuncImpl
{
    const void* vftable;        // 0x00
    const void* callableObject; // 0x08
};

// std::_Func_impl<...>::_Move  // src: PDB 1.10.155
// Moves the wrapped callable into a heap storage block, allocating one when needed.
void* std_Func_impl_Move_Callable_fun_int(FuncImpl* self, FuncImpl* _Where)
{
    if (_Where == nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        _Where = (FuncImpl*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x18, 0, false);
        if (_Where == nullptr)
        {
            std::_Xbad_alloc();
            __debugbreak();
        }
    }
    _Where->vftable = std_Func_impl_vftable_Callable_fun_int;
    _Where->callableObject = self->callableObject;
    return _Where;
}
}   // namespace ns_std_Func_impl_Move_Callable_fun_int

// @f4 0x140b5e9d0  VC/functional:239
namespace ns_std_Func_impl_Move_Callable_fun_char {
extern char std_Func_impl_vftable_Callable_fun_char;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_Callable_fun_char(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_Callable_fun_char;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Move_Callable_fun_char

// @f4 0x140b5eab0  VC/functional:239
namespace ns_std_Func_impl_Target_type_Callable_fun_BSPlatform {
extern char void_cdecl_enum_BSPlatform_BNetResult_unsigned_int64_RTTI_Type_Descriptor;

class BGSProcedureRangeExecState
{
public:
    const void* std_Func_impl_Target_type_Callable_fun_BSPlatform() const;
};

const void* BGSProcedureRangeExecState::std_Func_impl_Target_type_Callable_fun_BSPlatform() const
{
    return &void_cdecl_enum_BSPlatform_BNetResult_unsigned_int64_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_Callable_fun_BSPlatform

// @f4 0x140b5eac0  VC/functional:239
namespace ns_std_Func_impl_Target_type_BSStringT_char_DynamicMemoryManagementPol {
extern char void_cdecl_enum_BSPlatform_BNetResult_unsigned_int64_BSTArray_BSStringT;

class BGSProcedureRangeExecState
{
public:
    const void* std_Func_impl_Target_type_BSStringT_char_DynamicMemoryManagementPol() const;
};

const void* BGSProcedureRangeExecState::std_Func_impl_Target_type_BSStringT_char_DynamicMemoryManagementPol() const
{
    return &void_cdecl_enum_BSPlatform_BNetResult_unsigned_int64_BSTArray_BSStringT;
}
}   // namespace ns_std_Func_impl_Target_type_BSStringT_char_DynamicMemoryManagementPol

// @f4 0x140b5ead0  VC/functional:239
namespace ns_std_Func_impl_Target_type_Callable_fun_BSTArray_BSCreation {
extern char void_cdecl_enum_BSPlatform_BNetResult_unsigned_int64_BSTArray_BSCreation;

class BGSProcedureRangeExecState
{
public:
    const void* std_Func_impl_Target_type_Callable_fun_BSTArray_BSCreation() const;
};

const void* BGSProcedureRangeExecState::std_Func_impl_Target_type_Callable_fun_BSTArray_BSCreation() const
{
    return &void_cdecl_enum_BSPlatform_BNetResult_unsigned_int64_BSTArray_BSCreation;
}
}   // namespace ns_std_Func_impl_Target_type_Callable_fun_BSTArray_BSCreation

// @f4 0x140b5eae0  VC/functional:239
namespace ns_std_Func_impl_Target_type_Callable_fun_BSLegalDocument {
extern char void_cdecl_enum_BSPlatform_BNetResult_unsigned_int64_BSTArray_BSLegalDocument;

class BGSProcedureRangeExecState
{
public:
    const void* std_Func_impl_Target_type_Callable_fun_BSLegalDocument() const;
};

const void* BGSProcedureRangeExecState::std_Func_impl_Target_type_Callable_fun_BSLegalDocument() const
{
    return &void_cdecl_enum_BSPlatform_BNetResult_unsigned_int64_BSTArray_BSLegalDocument;
}
}   // namespace ns_std_Func_impl_Target_type_Callable_fun_BSLegalDocument

// @f4 0x140b5eaf0  VC/functional:239
namespace ns_std_Func_impl_Target_type_Callable_fun_BSPlatform_BSCreation {
extern char void_cdecl_enum_BSPlatform_BNetResult_unsigned_int64_BSPlatform_BSCreation_const_ptr64_RTTI_Type_Descriptor;

class BGSProcedureRangeExecState
{
public:
    const void* std_Func_impl_Target_type_Callable_fun_BSPlatform_BSCreation() const;
};

const void* BGSProcedureRangeExecState::std_Func_impl_Target_type_Callable_fun_BSPlatform_BSCreation() const
{
    return &void_cdecl_enum_BSPlatform_BNetResult_unsigned_int64_BSPlatform_BSCreation_const_ptr64_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_Callable_fun_BSPlatform_BSCreation

// @f4 0x140b5eb00  VC/functional:239
namespace ns_std_Func_impl_Target_type_Callable_fun_int {
extern char void_cdecl_enum_BSPlatform_BNetResult_unsigned_int64_int_RTTI_Type_Descriptor;

class BGSProcedureRangeExecState
{
public:
    const void* std_Func_impl_Target_type_Callable_fun_int() const;
};

const void* BGSProcedureRangeExecState::std_Func_impl_Target_type_Callable_fun_int() const
{
    return &void_cdecl_enum_BSPlatform_BNetResult_unsigned_int64_int_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_Callable_fun_int

// @f4 0x140b5eb10  VC/functional:239
namespace ns_std_Func_impl_Target_type_Callable_fun_char {
extern char void_cdecl_enum_BSPlatform_BNetResult_unsigned_int64_char_const_ptr64_RTTI_Type_Descriptor;

class BGSProcedureRangeExecState
{
public:
    const void* std_Func_impl_Target_type_Callable_fun_char() const;
};

const void* BGSProcedureRangeExecState::std_Func_impl_Target_type_Callable_fun_char() const
{
    return &void_cdecl_enum_BSPlatform_BNetResult_unsigned_int64_char_const_ptr64_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_Callable_fun_char

// @f4 0x140b5eb20  VC/functional:516
namespace ns_std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSTArray_BSStringT_CreationClubMenu {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSTArray_BSStringT_CreationClubMenu(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != self);
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSTArray_BSStringT_CreationClubMenu

// @f4 0x140b5eb50  VC/functional:516
namespace ns_std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSTArray_BSCreation_CreationClubMenu {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSTArray_BSCreation_CreationClubMenu(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != self);
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSTArray_BSCreation_CreationClubMenu

// @f4 0x140b5eb80  VC/functional:516
namespace ns_std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSTArray_BSLegalDocument_CreationClubMenu {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSTArray_BSLegalDocument_CreationClubMenu(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != self);
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSTArray_BSLegalDocument_CreationClubMenu

// @f4 0x140b5ebb0  VC/functional:516
namespace ns_std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSCreation_CreationClubMenu {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSCreation_CreationClubMenu(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != self);
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSCreation_CreationClubMenu

// @f4 0x140b5ebe0  VC/functional:516
namespace ns_std_Func_class_Tidy_BSPlatform_BNetResult_uint64_int_CreationClubMenu {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSPlatform_BNetResult_uint64_int_CreationClubMenu(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != self);
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSPlatform_BNetResult_uint64_int_CreationClubMenu

// @f4 0x140b5ec10  VC/functional:516
namespace ns_std_Func_class_Tidy_BSPlatform_BNetResult_uint64_char_CreationClubMenu {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSPlatform_BNetResult_uint64_char_CreationClubMenu(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != self);
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSPlatform_BNetResult_uint64_char_CreationClubMenu

// @f4 0x140b5ec40  VC/functional:516
namespace ns_std_Func_class_Tidy_BSPlatform_BNetResult_uint64_CreationClubMenu {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSPlatform_BNetResult_uint64_CreationClubMenu(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != self);
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSPlatform_BNetResult_uint64_CreationClubMenu

// @f4 0x140b5ec70  VC/xmemory0:590
namespace ns_std_allocator_allocate_Callable_fun_BNetResult {
class MemoryManager;
class GameAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements(GameAllocator*, size_t _Count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (_Count != 0) {
        if (_Count <= SIZE_MAX / elementSize) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, _Count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace ns_std_allocator_allocate_Callable_fun_BNetResult

// @f4 0x140b5ece0  VC/xmemory0:590
namespace ns_std_allocator_allocate_BSStringT_1_DynamicMemoryManagementPol {
class MemoryManager;
class GameAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements(GameAllocator*, size_t _Count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (_Count != 0) {
        if (_Count <= SIZE_MAX / elementSize) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, _Count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace ns_std_allocator_allocate_BSStringT_1_DynamicMemoryManagementPol

// @f4 0x140b5ed50  VC/xmemory0:590
namespace ns_std_allocator_allocate_Callable_fun_BSTArray_BSCreation {
class MemoryManager;
class GameAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements(GameAllocator*, size_t _Count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (_Count != 0) {
        if (_Count <= SIZE_MAX / elementSize) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, _Count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace ns_std_allocator_allocate_Callable_fun_BSTArray_BSCreation

// @f4 0x140b5edc0  VC/xmemory0:590
namespace ns_std_allocator_allocate_Callable_fun_BSLegalDocument {
class MemoryManager;
class GameAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements(GameAllocator*, size_t _Count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (_Count != 0) {
        if (_Count <= SIZE_MAX / elementSize) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, _Count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace ns_std_allocator_allocate_Callable_fun_BSLegalDocument

// @f4 0x140b5ee30  VC/xmemory0:590
namespace ns_std_allocator_allocate_Callable_fun_BNetResult_BSCreation {
class MemoryManager;
class GameAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements(GameAllocator*, size_t _Count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (_Count != 0) {
        if (_Count <= SIZE_MAX / elementSize) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, _Count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace ns_std_allocator_allocate_Callable_fun_BNetResult_BSCreation

// @f4 0x140b5eea0  VC/xmemory0:590
namespace ns_std_allocator_allocate_Callable_fun_int {
class MemoryManager;
class GameAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements(GameAllocator*, size_t _Count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (_Count != 0) {
        if (_Count <= SIZE_MAX / elementSize) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, _Count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace ns_std_allocator_allocate_Callable_fun_int

// @f4 0x140b5ef10  VC/xmemory0:590
namespace ns_std_allocator_allocate_Callable_fun_char {
class MemoryManager;
class GameAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements(GameAllocator*, size_t _Count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (_Count != 0) {
        if (_Count <= SIZE_MAX / elementSize) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, _Count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace ns_std_allocator_allocate_Callable_fun_char

// @f4 0x140b5efe0  bscore/BSTArray.inl:276
namespace ns_BSTArray_begin_CreationClubMenu {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin_CreationClubMenu(Owner* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace ns_BSTArray_begin_CreationClubMenu

// @f4 0x140b5f000  bscore/BSTArray.inl:276
namespace ns_BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_begin {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_begin(Owner* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace ns_BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_begin

// @f4 0x140b5f020  bscore/BSTArray.inl:286
namespace ns_BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_begin_CreationClubMenu {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_begin_CreationClubMenu(Owner* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace ns_BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_begin_CreationClubMenu

// @f4 0x140b5f040  bscore/BSTArray.inl:276
namespace ns_BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_begin_CreationClubMenu_2 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_begin_CreationClubMenu_2(Owner* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace ns_BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_begin_CreationClubMenu_2

// @f4 0x140b5f060  bscore/BSTArray.inl:286
namespace ns_BSTArray_BSPlatform_BSLegalDocument_BSTArrayHeapAllocator_begin_CreationClubMenu {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_BSPlatform_BSLegalDocument_BSTArrayHeapAllocator_begin_CreationClubMenu(Owner* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace ns_BSTArray_BSPlatform_BSLegalDocument_BSTArrayHeapAllocator_begin_CreationClubMenu

// @f4 0x140b5f080  bscore/BSTArray.inl:276
namespace ns_BSTArray_BSPlatform_BSLegalDocument_BSTArrayHeapAllocator_begin_CreationClubMenu_2 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_BSPlatform_BSLegalDocument_BSTArrayHeapAllocator_begin_CreationClubMenu_2(Owner* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace ns_BSTArray_BSPlatform_BSLegalDocument_BSTArrayHeapAllocator_begin_CreationClubMenu_2

// @f4 0x140b5f0a0  VC/xmemory0:585
namespace ns_std_allocator_deallocate_Callable_fun_BNetResult {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_Callable_fun_BNetResult(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_Callable_fun_BNetResult

// @f4 0x140b5f0e0  VC/xmemory0:585
namespace ns_std_allocator_deallocate_BSStringT_char_DynamicMemoryManagementPol {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_BSStringT_char_DynamicMemoryManagementPol(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_BSStringT_char_DynamicMemoryManagementPol

// @f4 0x140b5f120  VC/xmemory0:585
namespace ns_std_allocator_deallocate_Callable_fun_BSTArray_BSCreation {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_Callable_fun_BSTArray_BSCreation(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_Callable_fun_BSTArray_BSCreation

// @f4 0x140b5f160  VC/xmemory0:585
namespace ns_std_allocator_deallocate_Callable_fun_BSLegalDocument {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_Callable_fun_BSLegalDocument(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_Callable_fun_BSLegalDocument

// @f4 0x140b5f1a0  VC/xmemory0:585
namespace ns_std_allocator_deallocate_Callable_fun_BNetResult_BSCreation {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_Callable_fun_BNetResult_BSCreation(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_Callable_fun_BNetResult_BSCreation

// @f4 0x140b5f1e0  VC/xmemory0:585
namespace ns_std_allocator_deallocate_Callable_fun_int {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_Callable_fun_int(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_Callable_fun_int

// @f4 0x140b5f220  VC/xmemory0:585
namespace ns_std_allocator_deallocate_Callable_fun_char {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_Callable_fun_char(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_Callable_fun_char

// @f4 0x140b5f2f0  bscore/BSTArray.inl:297
extern "C" uint64_t* BSTArray_end_CreationClubMenu(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t offset = static_cast<uint64_t>(count) << 4;
        *dest = self->unk_0x00 + offset;
    }

    return dest;
}

// @f4 0x140b5f310  bscore/BSTArray.inl:297
extern "C" uint64_t* BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t offset = (uint64_t)count * 3;
        uint64_t base = self->unk_0x00;
        *dest = base + (offset * 8);
    }

    return dest;
}

// @f4 0x140b5f340  bscore/BSTArray.inl:308
namespace ns_BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_end_CreationClubMenu {
struct SourceContainer
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
};

extern "C" uint64_t* BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_end_CreationClubMenu(SourceContainer* rcx, uint64_t* rdx)
{
    if (rcx->unk10 == 0)
    {
        *rdx = 0;
        return rdx;
    }

    uint64_t val = rcx->unk00 + (static_cast<uint64_t>(rcx->unk10) * 0x108);
    *rdx = val;
    return rdx;
}
}   // namespace ns_BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_end_CreationClubMenu

// @f4 0x140b5f370  bscore/BSTArray.inl:297
namespace ns_BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_end_CreationClubMenu_2 {
struct SourceContainer
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
};

extern "C" uint64_t* BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_end_CreationClubMenu_2(SourceContainer* rcx, uint64_t* rdx)
{
    if (rcx->unk10 == 0)
    {
        *rdx = 0;
        return rdx;
    }

    uint64_t val = rcx->unk00 + (static_cast<uint64_t>(rcx->unk10) * 0x108);
    *rdx = val;
    return rdx;
}
}   // namespace ns_BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_end_CreationClubMenu_2

// @f4 0x140b5f3a0  bscore/BSTArray.inl:308
namespace ns_BSTArray_BSPlatform_BSLegalDocument_BSTArrayHeapAllocator_end_CreationClubMenu {
struct ArrayEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct EntryIterator
{
    ArrayEntry* current;

    EntryIterator(ArrayEntry* entry) : current(entry) {}
};

struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
    EntryIterator BSTArray_BSPlatform_BSLegalDocument_BSTArrayHeapAllocator_end_CreationClubMenu() const;
};

// Returns the iterator one past the last entry (null for an empty array).
EntryIterator EntryArray::BSTArray_BSPlatform_BSLegalDocument_BSTArrayHeapAllocator_end_CreationClubMenu() const
{
    return EntryIterator(size == 0 ? 0 : static_cast<ArrayEntry*>(data) + size);
}
}   // namespace ns_BSTArray_BSPlatform_BSLegalDocument_BSTArrayHeapAllocator_end_CreationClubMenu

// @f4 0x140b5f3c0  bscore/BSTArray.inl:297
extern "C" uint64_t* BSTArray_BSPlatform_BSLegalDocument_BSTArrayHeapAllocator_end_CreationClubMenu_2(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t base = self->unk_0x00;
        uint64_t offset = static_cast<uint64_t>(count) << 6;
        *dest = base + offset;
    }

    return dest;
}

// @f4 0x140b5f3e0  VC/Memory:1565
__int64 std_unique_ptr_char_0_std_default_delete_char_0_get(const __int64* value)
{
    return *value;
}

// @f4 0x140b5f3f0  VC/Memory:1264
namespace ns_std_Unique_ptr_base_char_std_default_delete_char_0_1_get_deleter {
struct UnkObject;

// Returns the object it was called on.
UnkObject* std_Unique_ptr_base_char_std_default_delete_char_0_1_get_deleter(UnkObject* self)
{
    return self;
}
}   // namespace ns_std_Unique_ptr_base_char_std_default_delete_char_0_1_get_deleter

// @f4 0x142a858c0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CreationClubMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CreationClubMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CreationClubMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CreationClubMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CreationClubMenu

// @f4 0x142a858f0  bsmain/bspointerhandlemanager.h:614
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CreationClubMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CreationClubMenu()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CreationClubMenu

// @f4 0x142a85900  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a85950  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CreationClubMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CreationClubMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CreationClubMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CreationClubMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CreationClubMenu

// @f4 0x142a85960  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CreationClubMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CreationClubMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CreationClubMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CreationClubMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CreationClubMenu

// @f4 0x142a85970  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CreationClubMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CreationClubMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CreationClubMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CreationClubMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CreationClubMenu

// @f4 0x142a85980  game/interface/menus/CreationClubMenu.cpp:729
namespace ns_init_CreationClub_AsyncLogLock {
extern unsigned char CreationClub_AsyncLogLock[];
void BSReadWriteLock_ctor(void*);

void init_CreationClub_AsyncLogLock()
{
    BSReadWriteLock_ctor(CreationClub_AsyncLogLock);
}
}   // namespace ns_init_CreationClub_AsyncLogLock

// @f4 0x142a85990  game/interface/menus/CreationClubMenu.cpp:727
namespace ns_init_CreationClub_AsyncRequestLog {
extern unsigned char CreationClub_AsyncRequestLog[];
extern unsigned char CreationClub_AsyncRequestLog_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_CreationClub_AsyncRequestLog();

void init_CreationClub_AsyncRequestLog()
{
    BSTArrayHeapAllocator_ctor(CreationClub_AsyncRequestLog);
    BSTArrayBase_ctor(CreationClub_AsyncRequestLog_iSize);
    atexit_atonexit(atexit_CreationClub_AsyncRequestLog);
}
}   // namespace ns_init_CreationClub_AsyncRequestLog

// @f4 0x142a859c0  game/interface/menus/CreationClubMenu.cpp:258
namespace ns_init_CreationClub_CreationCategoryArray {
void atexit_atonexit(void (*)());
void atexit_CreationClub_CreationCategoryArray();

void init_CreationClub_CreationCategoryArray()
{
    atexit_atonexit(atexit_CreationClub_CreationCategoryArray);
}
}   // namespace ns_init_CreationClub_CreationCategoryArray

// @f4 0x142a859d0  game/interface/menus/CreationClubMenu.cpp:259
namespace ns_init_CreationClub_CreationDataMap {
void atexit_atonexit(void (*)());
void atexit_CreationClub_CreationDataMap();

void init_CreationClub_CreationDataMap()
{
    atexit_atonexit(atexit_CreationClub_CreationDataMap);
}
}   // namespace ns_init_CreationClub_CreationDataMap

// @f4 0x142a859e0  game/interface/menus/CreationClubMenu.cpp:286
namespace ns_init_CreationClub_CurrentCreation {
struct GlobalObject;
extern GlobalObject CreationClub_CurrentCreation;
void BSPlatform_BSCreation_ctor(GlobalObject* object);
void atexit_CreationClub_CurrentCreation();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_CreationClub_CurrentCreation()
{
    BSPlatform_BSCreation_ctor(&CreationClub_CurrentCreation);
    return atexit_atonexit(atexit_CreationClub_CurrentCreation);
}
}   // namespace ns_init_CreationClub_CurrentCreation

// @f4 0x142a85a00  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CreationClubMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CreationClubMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CreationClubMenu, 0);
}

// @f4 0x142a85a10  game/interface/menus/CreationClubMenu.cpp:260
namespace ns_init_CreationClub_LibraryPluginArray {
void atexit_atonexit(void (*)());
void atexit_CreationClub_LibraryPluginArray();

void init_CreationClub_LibraryPluginArray()
{
    atexit_atonexit(atexit_CreationClub_LibraryPluginArray);
}
}   // namespace ns_init_CreationClub_LibraryPluginArray

// @f4 0x142a85a20  game/interface/menus/CreationClubMenu.cpp:731
namespace ns_init_CreationClub_LoadImageLock {
extern unsigned char CreationClub_LoadImageLock[];
void BSReadWriteLock_ctor(void*);

void init_CreationClub_LoadImageLock()
{
    BSReadWriteLock_ctor(CreationClub_LoadImageLock);
}
}   // namespace ns_init_CreationClub_LoadImageLock

// @f4 0x142a85a30  game/interface/menus/CreationClubMenu.cpp:257
namespace ns_init_CreationClub_LoginObj {
void atexit_atonexit(void (*)());
void atexit_CreationClub_LoginObj();

void init_CreationClub_LoginObj()
{
    atexit_atonexit(atexit_CreationClub_LoginObj);
}
}   // namespace ns_init_CreationClub_LoginObj

// @f4 0x142a85a40  game/interface/menus/CreationClubMenu.cpp:256
namespace ns_init_CreationClub_ManagerObj {
void atexit_atonexit(void (*)());
void atexit_CreationClub_ManagerObj();

void init_CreationClub_ManagerObj()
{
    atexit_atonexit(atexit_CreationClub_ManagerObj);
}
}   // namespace ns_init_CreationClub_ManagerObj

// @f4 0x142a85a50  game/interface/menus/CreationClubMenu.cpp:732
namespace ns_init_CreationClub_PendingImageLoads {
extern unsigned char CreationClub_PendingImageLoads[];
extern unsigned char CreationClub_PendingImageLoads_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_CreationClub_PendingImageLoads();

void init_CreationClub_PendingImageLoads()
{
    BSTArrayHeapAllocator_ctor(CreationClub_PendingImageLoads);
    BSTArrayBase_ctor(CreationClub_PendingImageLoads_iSize);
    atexit_atonexit(atexit_CreationClub_PendingImageLoads);
}
}   // namespace ns_init_CreationClub_PendingImageLoads

// @f4 0x142a85a80  game/interface/menus/CreationClubMenu.cpp:728
namespace ns_init_CreationClub_PendingRequests {
extern unsigned char CreationClub_PendingRequests[];
extern unsigned char CreationClub_PendingRequests_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_CreationClub_PendingRequests();

void init_CreationClub_PendingRequests()
{
    BSTArrayHeapAllocator_ctor(CreationClub_PendingRequests);
    BSTArrayBase_ctor(CreationClub_PendingRequests_iSize);
    atexit_atonexit(atexit_CreationClub_PendingRequests);
}
}   // namespace ns_init_CreationClub_PendingRequests

// @f4 0x142a85ab0  game/interface/menus/CreationClubMenu.cpp:300
namespace ns_init_CreationClub_QueuedDownloads {
extern unsigned char CreationClub_QueuedDownloads[];
extern unsigned char CreationClub_QueuedDownloads_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_CreationClub_QueuedDownloads();

void init_CreationClub_QueuedDownloads()
{
    BSTArrayHeapAllocator_ctor(CreationClub_QueuedDownloads);
    BSTArrayBase_ctor(CreationClub_QueuedDownloads_iSize);
    atexit_atonexit(atexit_CreationClub_QueuedDownloads);
}
}   // namespace ns_init_CreationClub_QueuedDownloads

// @f4 0x142a85ae0  game/interface/menus/CreationClubMenu.cpp:263
namespace ns_init_CreationClub_DocsAcceptedA {
extern unsigned char CreationClub_DocsAcceptedA[];
extern unsigned char CreationClub_DocsAcceptedA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_CreationClub_DocsAcceptedA();

void init_CreationClub_DocsAcceptedA()
{
    BSTArrayHeapAllocator_ctor(CreationClub_DocsAcceptedA);
    BSTArrayBase_ctor(CreationClub_DocsAcceptedA_iSize);
    atexit_atonexit(atexit_CreationClub_DocsAcceptedA);
}
}   // namespace ns_init_CreationClub_DocsAcceptedA

// @f4 0x142a85b10  game/interface/menus/CreationClubMenu.cpp:262
namespace ns_init_CreationClub_LegalDocsA {
extern unsigned char CreationClub_LegalDocsA[];
extern unsigned char CreationClub_LegalDocsA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_CreationClub_LegalDocsA();

void init_CreationClub_LegalDocsA()
{
    BSTArrayHeapAllocator_ctor(CreationClub_LegalDocsA);
    BSTArrayBase_ctor(CreationClub_LegalDocsA_iSize);
    atexit_atonexit(atexit_CreationClub_LegalDocsA);
}
}   // namespace ns_init_CreationClub_LegalDocsA

// @f4 0x142a85c20  game/interface/menus/CreationClubMenu.cpp:122
namespace ns_init_g_CreationClubMenuFactory {
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_CreationClubMenu_g_pCreationClubMenuNameA_CreateMenu();

uint64_t init_g_CreationClubMenuFactory()
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
    {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    }

    return UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "CreationClubMenu", (void*)&TMenuFactory_CreationClubMenu_g_pCreationClubMenuNameA_CreateMenu, 0);
}
}   // namespace ns_init_g_CreationClubMenuFactory

// @f4 0x142a85fc0  game/interface/menus/CreationClubMenu.cpp:264
namespace ns_init_CreationClub_strCKMDownloadFolder {
void atexit_atonexit(void (*)());
void atexit_CreationClub_strCKMDownloadFolder();

void init_CreationClub_strCKMDownloadFolder()
{
    atexit_atonexit(atexit_CreationClub_strCKMDownloadFolder);
}
}   // namespace ns_init_CreationClub_strCKMDownloadFolder

// @f4 0x142a85fd0  game/interface/menus/CreationClubMenu.cpp:287
namespace ns_init_CreationClub_strCurrentCreationId {
void atexit_atonexit(void (*)());
void atexit_CreationClub_strCurrentCreationId();

void init_CreationClub_strCurrentCreationId()
{
    atexit_atonexit(atexit_CreationClub_strCurrentCreationId);
}
}   // namespace ns_init_CreationClub_strCurrentCreationId

// @f4 0x142a85fe0  game/interface/menus/CreationClubMenu.cpp:289
namespace ns_init_CreationClub_strDefaultEmail {
void atexit_atonexit(void (*)());
void atexit_CreationClub_strDefaultEmail();

void init_CreationClub_strDefaultEmail()
{
    atexit_atonexit(atexit_CreationClub_strDefaultEmail);
}
}   // namespace ns_init_CreationClub_strDefaultEmail

// @f4 0x142a85ff0  game/interface/menus/CreationClubMenu.cpp:276
namespace ns_init_CreationClub_strEnteredText {
void atexit_atonexit(void (*)());
void atexit_CreationClub_strEnteredText();

void init_CreationClub_strEnteredText()
{
    atexit_atonexit(atexit_CreationClub_strEnteredText);
}
}   // namespace ns_init_CreationClub_strEnteredText

// @f4 0x142a86000  game/interface/menus/CreationClubMenu.cpp:279
namespace ns_init_CreationClub_strLastPassword {
void atexit_atonexit(void (*)());
void atexit_CreationClub_strLastPassword();

void init_CreationClub_strLastPassword()
{
    atexit_atonexit(atexit_CreationClub_strLastPassword);
}
}   // namespace ns_init_CreationClub_strLastPassword

// @f4 0x142a86010  game/interface/menus/CreationClubMenu.cpp:278
namespace ns_init_CreationClub_strLastUsername {
void atexit_atonexit(void (*)());
void atexit_CreationClub_strLastUsername();

void init_CreationClub_strLastUsername()
{
    atexit_atonexit(atexit_CreationClub_strLastUsername);
}
}   // namespace ns_init_CreationClub_strLastUsername

// @f4 0x142bcd0d0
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

// @f4 0x142bcd130
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CreationClubMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CreationClubMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CreationClubMenu

// @f4 0x142bcd140
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CreationClubMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CreationClubMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CreationClubMenu

// @f4 0x142bcd150
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CreationClubMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CreationClubMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CreationClubMenu

// @f4 0x142bcd160
namespace ns_atexit_CreationClub_AsyncRequestLog {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray CreationClub_AsyncRequestLog;
void BSTArray_DestructItems_AsyncModRequest(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_CreationClub_AsyncRequestLog()
{
    if (CreationClub_AsyncRequestLog.heap.data) {
        BSTArray_DestructItems_AsyncModRequest(&CreationClub_AsyncRequestLog, 0, CreationClub_AsyncRequestLog.base.size);
        CreationClub_AsyncRequestLog.heap.Deallocate();
        CreationClub_AsyncRequestLog.base.size = 0;
    }
    BSTArrayBase_dtor(&CreationClub_AsyncRequestLog.base);
    BSTArrayHeapAllocator_dtor(&CreationClub_AsyncRequestLog.heap);
}
}   // namespace ns_atexit_CreationClub_AsyncRequestLog

// @f4 0x142bcd1c0
namespace ns_atexit_CreationClub_CreationCategoryArray {
extern void* CreationClub_CreationCategoryArray;
extern uint32_t CreationClub_CreationCategoryArray_Type;
extern void* CreationClub_CreationCategoryArray_mValue_IValue;

void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, void*, void*);

void atexit_CreationClub_CreationCategoryArray()
{
    const bool isSet = (CreationClub_CreationCategoryArray_Type >> 6 & 1) != 0;
    if (isSet) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(CreationClub_CreationCategoryArray, &CreationClub_CreationCategoryArray, CreationClub_CreationCategoryArray_mValue_IValue);
        CreationClub_CreationCategoryArray = 0;
    }
    CreationClub_CreationCategoryArray_Type = 0;
}
}   // namespace ns_atexit_CreationClub_CreationCategoryArray

// @f4 0x142bcd210
namespace ns_atexit_CreationClub_CreationDataMap {
extern void* CreationClub_CreationDataMap;
extern uint32_t CreationClub_CreationDataMap_Type;
extern void* CreationClub_CreationDataMap_mValue_IValue;

void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, void*, void*);

void atexit_CreationClub_CreationDataMap()
{
    const bool isSet = (CreationClub_CreationDataMap_Type >> 6 & 1) != 0;
    if (isSet) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(CreationClub_CreationDataMap, &CreationClub_CreationDataMap, CreationClub_CreationDataMap_mValue_IValue);
        CreationClub_CreationDataMap = 0;
    }
    CreationClub_CreationDataMap_Type = 0;
}
}   // namespace ns_atexit_CreationClub_CreationDataMap

// @f4 0x142bcd260
namespace ns_atexit_CreationClub_CurrentCreation {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CreationClub_CurrentCreation;
void BSPlatform_BSCreation_dtor(void *object);

void atexit_CreationClub_CurrentCreation() { BSPlatform_BSCreation_dtor(&CreationClub_CurrentCreation); }
}   // namespace ns_atexit_CreationClub_CurrentCreation

// @f4 0x142bcd270
namespace ns_atexit_CreationClub_LibraryPluginArray {
extern void* CreationClub_LibraryPluginArray;
extern uint32_t CreationClub_LibraryPluginArray_Type;
extern void* CreationClub_LibraryPluginArray_mValue_IValue;

void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, void*, void*);

void atexit_CreationClub_LibraryPluginArray()
{
    const bool isSet = (CreationClub_LibraryPluginArray_Type >> 6 & 1) != 0;
    if (isSet) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(CreationClub_LibraryPluginArray, &CreationClub_LibraryPluginArray, CreationClub_LibraryPluginArray_mValue_IValue);
        CreationClub_LibraryPluginArray = 0;
    }
    CreationClub_LibraryPluginArray_Type = 0;
}
}   // namespace ns_atexit_CreationClub_LibraryPluginArray

// @f4 0x142bcd2c0
namespace ns_atexit_CreationClub_LoginObj {
extern void* CreationClub_LoginObj;
extern uint32_t CreationClub_LoginObj_Type;
extern void* CreationClub_LoginObj_mValue_IValue;

void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, void*, void*);

void atexit_CreationClub_LoginObj()
{
    const bool isSet = (CreationClub_LoginObj_Type >> 6 & 1) != 0;
    if (isSet) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(CreationClub_LoginObj, &CreationClub_LoginObj, CreationClub_LoginObj_mValue_IValue);
        CreationClub_LoginObj = 0;
    }
    CreationClub_LoginObj_Type = 0;
}
}   // namespace ns_atexit_CreationClub_LoginObj

// @f4 0x142bcd310
namespace ns_atexit_CreationClub_ManagerObj {
extern void* CreationClub_ManagerObj;
extern uint32_t CreationClub_ManagerObj_Type;
extern void* CreationClub_ManagerObj_mValue_IValue;

void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, void*, void*);

void atexit_CreationClub_ManagerObj()
{
    const bool isSet = (CreationClub_ManagerObj_Type >> 6 & 1) != 0;
    if (isSet) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(CreationClub_ManagerObj, &CreationClub_ManagerObj, CreationClub_ManagerObj_mValue_IValue);
        CreationClub_ManagerObj = 0;
    }
    CreationClub_ManagerObj_Type = 0;
}
}   // namespace ns_atexit_CreationClub_ManagerObj

// @f4 0x142bcd360
namespace ns_atexit_CreationClub_PendingImageLoads {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray CreationClub_PendingImageLoads;
void BSTArray_DestructItems_CreationClub_DownloadImageRequest(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_CreationClub_PendingImageLoads()
{
    if (CreationClub_PendingImageLoads.heap.data) {
        BSTArray_DestructItems_CreationClub_DownloadImageRequest(&CreationClub_PendingImageLoads, 0, CreationClub_PendingImageLoads.base.size);
        CreationClub_PendingImageLoads.heap.Deallocate();
        CreationClub_PendingImageLoads.base.size = 0;
    }
    BSTArrayBase_dtor(&CreationClub_PendingImageLoads.base);
    BSTArrayHeapAllocator_dtor(&CreationClub_PendingImageLoads.heap);
}
}   // namespace ns_atexit_CreationClub_PendingImageLoads

// @f4 0x142bcd3c0
namespace ns_atexit_CreationClub_PendingRequests {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray CreationClub_PendingRequests;
void BSTArray_DestructItems_AsyncModRequest(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_CreationClub_PendingRequests()
{
    if (CreationClub_PendingRequests.heap.data) {
        BSTArray_DestructItems_AsyncModRequest(&CreationClub_PendingRequests, 0, CreationClub_PendingRequests.base.size);
        CreationClub_PendingRequests.heap.Deallocate();
        CreationClub_PendingRequests.base.size = 0;
    }
    BSTArrayBase_dtor(&CreationClub_PendingRequests.base);
    BSTArrayHeapAllocator_dtor(&CreationClub_PendingRequests.heap);
}
}   // namespace ns_atexit_CreationClub_PendingRequests

// @f4 0x142bcd420
namespace ns_atexit_CreationClub_QueuedDownloads {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray CreationClub_QueuedDownloads;
void BSTArray_DestructItems_DownloadCreationData(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_CreationClub_QueuedDownloads()
{
    if (CreationClub_QueuedDownloads.heap.data) {
        BSTArray_DestructItems_DownloadCreationData(&CreationClub_QueuedDownloads, 0, CreationClub_QueuedDownloads.base.size);
        CreationClub_QueuedDownloads.heap.Deallocate();
        CreationClub_QueuedDownloads.base.size = 0;
    }
    BSTArrayBase_dtor(&CreationClub_QueuedDownloads.base);
    BSTArrayHeapAllocator_dtor(&CreationClub_QueuedDownloads.heap);
}
}   // namespace ns_atexit_CreationClub_QueuedDownloads

// @f4 0x142bcd480
namespace ns_atexit_CreationClub_DocsAcceptedA {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray CreationClub_DocsAcceptedA;
void BSTArray_bool_BSTArrayHeapAllocator_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_CreationClub_DocsAcceptedA()
{
    if (CreationClub_DocsAcceptedA.heap.data) {
        BSTArray_bool_BSTArrayHeapAllocator_DestructItems(&CreationClub_DocsAcceptedA, 0, CreationClub_DocsAcceptedA.base.size);
        CreationClub_DocsAcceptedA.heap.Deallocate();
        CreationClub_DocsAcceptedA.base.size = 0;
    }
    BSTArrayBase_dtor(&CreationClub_DocsAcceptedA.base);
    BSTArrayHeapAllocator_dtor(&CreationClub_DocsAcceptedA.heap);
}
}   // namespace ns_atexit_CreationClub_DocsAcceptedA

// @f4 0x142bcd4e0
namespace ns_atexit_CreationClub_LegalDocsA {
extern BSTArrayHeapAllocator CreationClub_LegalDocsA;
extern BSTArrayBase CreationClub_LegalDocsA_iSize;
void BSPlatform_BSLegalDocument_dtor(void* item);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x145a676a0: its items (BSPlatform_BSLegalDocument_dtor), its block, then the base and allocator.
void atexit_CreationClub_LegalDocsA()
{
    char* item = static_cast<char*>(CreationClub_LegalDocsA.data);
    if (item) {
        uint32_t count = CreationClub_LegalDocsA_iSize.size;
        if (count) {
            size_t n = count;
            do {
                BSPlatform_BSLegalDocument_dtor(item);
                item += 0x40;
            } while (--n);
        }
        CreationClub_LegalDocsA.Deallocate();
        CreationClub_LegalDocsA_iSize.size = 0;
    }
    BSTArrayBase_dtor(&CreationClub_LegalDocsA_iSize);
    BSTArrayHeapAllocator_dtor(&CreationClub_LegalDocsA);
}
}   // namespace ns_atexit_CreationClub_LegalDocsA

// @f4 0x142bcd810
namespace ns_atexit_CreationClub_strCKMDownloadFolder {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* CreationClub_strCKMDownloadFolder;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void atexit_CreationClub_strCKMDownloadFolder()
{
    void* rbx = CreationClub_strCKMDownloadFolder;
    if (rbx != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, rbx, 0);
        CreationClub_strCKMDownloadFolder = 0;
    }
}
}   // namespace ns_atexit_CreationClub_strCKMDownloadFolder

// @f4 0x142bcd870
namespace ns_atexit_CreationClub_strCurrentCreationId {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* CreationClub_strCurrentCreationId;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void atexit_CreationClub_strCurrentCreationId()
{
    void* rbx = CreationClub_strCurrentCreationId;
    if (rbx != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, rbx, 0);
        CreationClub_strCurrentCreationId = 0;
    }
}
}   // namespace ns_atexit_CreationClub_strCurrentCreationId

// @f4 0x142bcd8d0
namespace ns_atexit_CreationClub_strDefaultEmail {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* CreationClub_strDefaultEmail;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void atexit_CreationClub_strDefaultEmail()
{
    void* rbx = CreationClub_strDefaultEmail;
    if (rbx != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, rbx, 0);
        CreationClub_strDefaultEmail = 0;
    }
}
}   // namespace ns_atexit_CreationClub_strDefaultEmail

// @f4 0x142bcd930
namespace ns_atexit_CreationClub_strEnteredText {
// Exit-time teardown: frees the global block at CreationClub_strEnteredText to the game heap and clears the pointer.

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	void MemoryManager_Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern void* CreationClub_strEnteredText;

void atexit_CreationClub_strEnteredText()
{
	void* block = CreationClub_strEnteredText;
	if (block) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(block, false);
		CreationClub_strEnteredText = 0;
	}
}
}   // namespace ns_atexit_CreationClub_strEnteredText

// @f4 0x142bcd990
namespace ns_atexit_CreationClub_strLastPassword {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* CreationClub_strLastPassword;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void atexit_CreationClub_strLastPassword()
{
    void* rbx = CreationClub_strLastPassword;
    if (rbx != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, rbx, 0);
        CreationClub_strLastPassword = 0;
    }
}
}   // namespace ns_atexit_CreationClub_strLastPassword

// @f4 0x142bcd9f0
namespace ns_atexit_CreationClub_strLastUsername {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* CreationClub_strLastUsername;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void atexit_CreationClub_strLastUsername()
{
    void* rbx = CreationClub_strLastUsername;
    if (rbx != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, rbx, 0);
        CreationClub_strLastUsername = 0;
    }
}
}   // namespace ns_atexit_CreationClub_strLastUsername
