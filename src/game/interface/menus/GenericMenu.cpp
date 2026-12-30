// Functions of game/interface/menus/GenericMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <stdint.h>
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "enums/COMPILER_NAME.h"
#include "enums/UI_MESSAGE_TYPE.h"

// @f4 0x140b331e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_GenericMenu_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool GenericMenu_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_GenericMenu_lambda_3917b636_operator_call

// @f4 0x140b33230  bsmain/BSQueuedResourceCollection.h:251
namespace ns_GenericMenu_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool GenericMenu_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_GenericMenu_lambda_4b841932_operator_call

// @f4 0x140b33420  game/interface/menus/GenericMenu.cpp:92
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

char* HUDMode_QPipboy();
void SendHUDMessage_PopHudMode(char*);
void ScriptCompiler_dtor(char*);
void GameMenuBase_dtor(char*);
extern char GenericMenu_vftable_SWFToCodeFunctionHandler[];
extern char GenericMenu_vftable_BSInputEventUser[];
extern uint8_t GenericMenu_bSkipPipboyDefaultClose_S;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GenericMenu_dtor(char* self)
{
    *reinterpret_cast<char**>(self) = GenericMenu_vftable_SWFToCodeFunctionHandler;
    *reinterpret_cast<char**>((self + 0x10)) = GenericMenu_vftable_BSInputEventUser;
    uint8_t value1 = GenericMenu_bSkipPipboyDefaultClose_S;
    if (value1 == 0) {
        char* result2 = HUDMode_QPipboy();
        SendHUDMessage_PopHudMode(result2);
    }
    char* value5 = *reinterpret_cast<char**>((self + 0xE0));
    if (value5 != 0) {
        ScriptCompiler_dtor(value5);
        int value7 = MemoryManager_Instance_uiinitFence;
        if (value7 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(value5, false);
    }
    GameMenuBase_dtor(self);
}

// @f4 0x140b335f0  game/interface/menus/GenericMenu.cpp:143
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void GenericMenu_MapCodeObjectFunctions(void* apArg1)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "HideMenu", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "ExecuteCommand", 1);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "PlaySound", 3);
}

// @f4 0x140b33710  game/interface/menus/GenericMenu.cpp:175
extern uint8_t GenericMenu_bRendersOnGeometry;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GenericMenu_PreDisplay(char* self)
{
    uint8_t value1 = GenericMenu_bRendersOnGeometry;
    if (value1 != 0) {
        uint8_t value2 = *((self + 0xE8));
        if (value2 == 0) {
            *((self + 0xE8)) = 1;
        }
    }
}

// @f4 0x140b33740  game/interface/menus/GenericMenu.cpp:199
namespace ns_GenericMenu_HideGenericMenu {
extern __declspec(thread) uint32_t etMemContextS;

struct Scope
{
    explicit Scope(uint32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
    void Leave() { etMemContextS = saved; }
    uint32_t saved;
};

class UIMessageQueue;

extern "C" BSFixedString* InterfaceStrings_QGenericMenu();
extern "C" void UIMessageQueue_AddMessage(UIMessageQueue* queue, const BSFixedString& message, int type);
extern "C" void BSFixedString_ctor_char(void* str, const char* text);
extern "C" int atexit(void (*func)());

class UIMessageQueue
{
public:
    virtual void Unk00();
    virtual void Push(const BSFixedString& message);
};

class IAnimationGraphManagerHolder
{
public:
    virtual void Unk00();
    virtual void Push(const BSFixedString& message);
};

class FullObject
{
public:
    uint8_t pad0[0x48];
    IAnimationGraphManagerHolder base; // +0x48
};

extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern BSFixedString GenericMenu_strAnimClose;
extern FullObject* pPlayer_2;
extern char str_empty[];
void atexit_BSFixedString_QEmptyString_empty();

void GenericMenu_HideGenericMenu()
{
    Scope scope(0x42);

    UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    UIMessageQueue_AddMessage(queue, *InterfaceStrings_QGenericMenu(), UIMT_HIDE);

    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }

    if (GenericMenu_strAnimClose.pData != BSFixedString_QEmptyString_empty.pData)
        pPlayer_2->base.Push(GenericMenu_strAnimClose);

    scope.Leave();
}
}   // namespace ns_GenericMenu_HideGenericMenu

// @f4 0x140b33a90  game/interface/menus/GenericMenu.cpp:214
namespace ns_GenericMenu_ShowGenericMenu {
uint64_t GenericMenu_ShowGenericMenu_uint(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, uint64_t, uint64_t, uint8_t, uint8_t);

extern unsigned char str_empty[];

uint64_t GenericMenu_ShowGenericMenu(uint64_t apFileName, uint64_t apAnimName)
{
    const uint64_t callResult1 = GenericMenu_ShowGenericMenu_uint(apFileName, apAnimName, reinterpret_cast<uintptr_t>(str_empty), static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x1), 0, static_cast<uint64_t>(0), static_cast<uint64_t>(0), 0, 0);
    return callResult1;
}
}   // namespace ns_GenericMenu_ShowGenericMenu

// @f4 0x140b33ad0  game/interface/menus/GenericMenu.cpp:256
extern uint32_t GenericMenu_uiOverrideFlags;

void GenericMenu_ShowGenericMenu_uint(const char*, int, int, uint32_t, int, int64_t, int64_t, bool, uint8_t);

void GenericMenu_ShowPipboyPlugin()
{
    GenericMenu_ShowGenericMenu_uint("remoteaccess", 0, 0, 1, 0, 0, 0, true, 0);
    GenericMenu_uiOverrideFlags = 0x1300;
}

// @f4 0x140b33b20  game/interface/menus/GenericMenu.cpp:262
namespace ns_GenericMenu_ShowPipboyBootSequence {
extern const char str_empty[];

void GenericMenu_ShowGenericMenu_uint(const char*, void*, const char*, uint32_t, int, int64_t, const char*, bool, bool);
void* BSFixedString_QString();

void GenericMenu_ShowPipboyBootSequence()
{
    GenericMenu_ShowGenericMenu_uint("pipboybootsequence", BSFixedString_QString(), str_empty, 1, 0, 0, "PipboyOpeningSequenceMenu", true, true);
}
}   // namespace ns_GenericMenu_ShowPipboyBootSequence

// @f4 0x140b33b70  game/interface/menus/GenericMenu.cpp:270
extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

void* InterfaceStrings_QGenericMenu();
void UIMessageQueue_AddMessage(void*, void*, int);

void GenericMenu_ProcessConsoleLog()
{
    void* value = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    UIMessageQueue_AddMessage(value, InterfaceStrings_QGenericMenu(), UIMT_UPDATE);
}

// @f4 0x140b33ba0  game/interface/menus/GenericMenu.cpp:186
extern "C" void Script_ctor(void* self);
extern "C" void TESForm_SetTemporary(void* self);
extern "C" void Script_SetText(void* self, void* arg);
extern "C" void Script_CompileAndRun(void* self, void* a, uint32_t b, void* c);
extern "C" void Script_dtor(void* self);
extern "C" void* GenericMenu_pScopeQuest;
extern "C" void* GenericMenu_spPickRef;

struct Cls {
    uint8_t unk00[0xe0];
    void* unk_e0;
};

extern "C" void GenericMenu_ExecuteCommand(Cls* self, void* arg)
{
    uint8_t buf[0x78];
    Script_ctor(buf);
    TESForm_SetTemporary(buf);
    Script_SetText(buf, arg);
    void* rax = GenericMenu_pScopeQuest;
    void* r9 = GenericMenu_spPickRef;
    void* rdx = self->unk_e0;
    *reinterpret_cast<void**>(buf + 0x58) = rax;
    Script_CompileAndRun(buf, rdx, SYSTEM_WINDOW_COMPILER, r9);
    Script_dtor(buf);
}

// @f4 0x140b33c20  game/interface/menus/GenericMenu.cpp:281
namespace ns_PipboyOpeningSequenceMenu_dtor {
extern "C" void* PipboyOpeningSequenceMenu_vftable_SWFToCodeFunctionHandler;
extern "C" void* PipboyOpeningSequenceMenu_vftable_BSInputEventUser;
extern "C" char TES_bLoadingMenuOpen;
extern "C" void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern "C" void* InterfaceStrings_QPipboyMenu();
extern "C" void UIMessageQueue_AddMessage(void* a, void* b, int c);
extern "C" void GenericMenu_dtor(void* self);

struct PipboyOpeningSequenceMenu {
    void* vtable;
    uint64_t unk08;
    void* vtable10;
};

extern "C" void PipboyOpeningSequenceMenu_dtor(PipboyOpeningSequenceMenu* self)
{
    self->vtable = &PipboyOpeningSequenceMenu_vftable_SWFToCodeFunctionHandler;
    self->vtable10 = &PipboyOpeningSequenceMenu_vftable_BSInputEventUser;
    if (TES_bLoadingMenuOpen == 0) {
        void* rbx = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        void* rax = InterfaceStrings_QPipboyMenu();
        UIMessageQueue_AddMessage(rbx, rax, 1);
    }
    GenericMenu_dtor(self);
}
}   // namespace ns_PipboyOpeningSequenceMenu_dtor

// @f4 0x140b33d10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_GenericMenu_lambda_57425a1d_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool GenericMenu_lambda_57425a1d_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_GenericMenu_lambda_57425a1d_operator_call

// @f4 0x140b33d90  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool GenericMenu_lambda_2dbc8b53_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiTexture(&BSTSingletonSDMBase_pinstanceS_BSTextureDB->field_0200, *value, *key);
    }
    return false;
}

// @f4 0x140b33e10  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool GenericMenu_lambda_30b4cc80_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSShaderData(&BSTSingletonSDMBase_pinstanceS_BSMaterialDB->field_0200, *value, *key);
    }
    return false;
}

// @f4 0x140b33e90  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool GenericMenu_lambda_7485ae99_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}

// @f4 0x140b33f10  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool GenericMenu_lambda_0ed49d34_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *value, *key);
    }
    return false;
}

// @f4 0x140b33f80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_GenericMenu_lambda_656d89e1_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool GenericMenu_lambda_656d89e1_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_GenericMenu_lambda_656d89e1_operator_call

// @f4 0x140b33fd0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool GenericMenu_lambda_656d89e1_helper_func_cdecl(ManagedObject* const& object)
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
