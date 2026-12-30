// Functions of game/interface/menus/GenericMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/AllocatorStub.h"
#include "shared/ManagedObject.h"
#include "BSFixedString.h"
#include "shared/MemoryHeap.h"
#include "types/UIMessageQueue.h"
#include "types/UIMessage.h"
#include "enums/UI_MESSAGE_TYPE.h"

// @f4 0x140b34030  bsmain/BSQueuedResourceCollection.h:251
namespace ns_GenericMenu_lambda_f831fef2_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool GenericMenu_lambda_f831fef2_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_GenericMenu_lambda_f831fef2_operator_call

// @f4 0x140b34050  bsmain/BSQueuedResourceCollection.h:251
namespace ns_GenericMenu_lambda_f831fef2_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool GenericMenu_lambda_f831fef2_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_GenericMenu_lambda_f831fef2_helper_func_cdecl

// @f4 0x140b34080  bsmain/BSQueuedResourceCollection.h:251
namespace ns_GenericMenu_lambda_afc4d249_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool GenericMenu_lambda_afc4d249_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_GenericMenu_lambda_afc4d249_operator_call

// @f4 0x140b340a0  bsmain/BSQueuedResourceCollection.h:251
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool GenericMenu_lambda_afc4d249_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, sink);
    return true;
}

// @f4 0x140b340f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_GenericMenu_lambda_ab8470f8_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool GenericMenu_lambda_ab8470f8_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_GenericMenu_lambda_ab8470f8_operator_call

// @f4 0x140b34140  bsmain/BSQueuedResourceCollection.h:251
namespace ns_GenericMenu_lambda_ab8470f8_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool GenericMenu_lambda_ab8470f8_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_GenericMenu_lambda_ab8470f8_helper_func_cdecl

// @f4 0x140b341c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_GenericMenu_lambda_1f5b64dd_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool GenericMenu_lambda_1f5b64dd_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_GenericMenu_lambda_1f5b64dd_operator_call

// @f4 0x140b341e0  bsmain/BSQueuedResourceCollection.h:251
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool GenericMenu_lambda_1f5b64dd_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, sink);
    return true;
}

// @f4 0x140b34210  bsmenu/tmenufactory.h:39
namespace ns_TMenuFactory_GenericMenu_g_pGenericMenuNameA_ctor {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIPool BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_GenericMenu_g_pGenericMenuNameA_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the GenericMenu creator with the UI, creating the UI on first use.  src: STRING "GenericMenu"
Registration* TMenuFactory_GenericMenu_g_pGenericMenuNameA_ctor(Registration* registration, Argument* apfStaticUpdate)
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "GenericMenu", TMenuFactory_GenericMenu_g_pGenericMenuNameA_CreateMenu, apfStaticUpdate);
    return registration;
}
}   // namespace ns_TMenuFactory_GenericMenu_g_pGenericMenuNameA_ctor

// @f4 0x140b34270  bsmenu/tmenufactory.h:39
namespace ns_TMenuFactory_ctor {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIPool BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_CreateMenu_PipboyOpeningSequenceMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the PipboyOpeningSequenceMenu creator with the UI, creating the UI on first use.  src: STRING "PipboyOpeningSequenceMenu"
Registration* TMenuFactory_ctor(Registration* registration, Argument* apfStaticUpdate)
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "PipboyOpeningSequenceMenu", TMenuFactory_CreateMenu_PipboyOpeningSequenceMenu, apfStaticUpdate);
    return registration;
}
}   // namespace ns_TMenuFactory_ctor

// @f4 0x140b342d0  game/interface/menus/GenericMenu.h:75
namespace ns_PipboyOpeningSequenceMenu_ctor {
struct PipboyOpeningSequenceMenu
{
    const void* menuDispatch;
    void* referenceState;
    const void* eventDispatch;
};

extern const char PipboyOpeningSequenceMenu_vftable_SWFToCodeFunctionHandler;
extern const char PipboyOpeningSequenceMenu_vftable_BSInputEventUser;
PipboyOpeningSequenceMenu* GenericMenu_ctor(PipboyOpeningSequenceMenu* menu);

PipboyOpeningSequenceMenu* PipboyOpeningSequenceMenu_ctor(PipboyOpeningSequenceMenu* menu)
{
    GenericMenu_ctor(menu);
    menu->menuDispatch = &PipboyOpeningSequenceMenu_vftable_SWFToCodeFunctionHandler;
    menu->eventDispatch = &PipboyOpeningSequenceMenu_vftable_BSInputEventUser;
    return menu;
}
}   // namespace ns_PipboyOpeningSequenceMenu_ctor

// @f4 0x140b34330
namespace ns_GenericMenu_scalar_deleting_dtor {
extern "C" void GenericMenu_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct GenericMenu
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *GenericMenu_scalar_deleting_dtor(unsigned int flag);
};

void *GenericMenu::GenericMenu_scalar_deleting_dtor(unsigned int flag)
{
    GenericMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_GenericMenu_scalar_deleting_dtor

// @f4 0x140b34370
namespace ns_PipboyOpeningSequenceMenu_scalar_deleting_dtor {

const BSFixedString& InterfaceStrings_QPipboyMenu();  // static "PipboyMenu" name



extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern bool TES_bLoadingMenuOpen;
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern const void* PipboyOpeningSequenceMenu_vftable_SWFToCodeFunctionHandler[];
extern const void* PipboyOpeningSequenceMenu_vftable_BSInputEventUser[];

struct PipboyOpeningSequenceMenu;

void GenericMenu_dtor(PipboyOpeningSequenceMenu* menu);  // ~GenericMenu

struct PipboyOpeningSequenceMenu
{
    const void* const* vtable;           // 00
    uint64_t unk08;                      // 08
    const void* const* inputUserVtable;  // 10

    PipboyOpeningSequenceMenu* PipboyOpeningSequenceMenu_scalar_deleting_dtor(uint32_t flags);
};

// Scalar deleting destructor: queues a message for the Pipboy menu unless the flag is set, runs the GenericMenu
// destructor and frees the menu through the heap when asked to.
PipboyOpeningSequenceMenu* PipboyOpeningSequenceMenu::PipboyOpeningSequenceMenu_scalar_deleting_dtor(uint32_t flags)
{
    vtable = PipboyOpeningSequenceMenu_vftable_SWFToCodeFunctionHandler;
    inputUserVtable = PipboyOpeningSequenceMenu_vftable_BSInputEventUser;
    if (!TES_bLoadingMenuOpen) {
        UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        queue->AddMessage(InterfaceStrings_QPipboyMenu(), UIMT_SHOW);
    }
    GenericMenu_dtor(this);
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);
    return this;
}
}   // namespace ns_PipboyOpeningSequenceMenu_scalar_deleting_dtor

// @f4 0x140b34400
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void ScriptCompiler_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ScriptCompiler_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ScriptCompiler_dtor(apArg1, apArg2);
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

// @f4 0x140b34500  bsmenu/tmenufactory.h:49
namespace ns_TMenuFactory_CreateMenu_PipboyOpeningSequenceMenu {
extern __declspec(thread) uint32_t etMemContextS; // per-thread memory context id

// The global UI memory heap.
class MemoryHeap {
public:
    virtual void Slot00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Slot09();
    virtual void* Alloc(size_t size, size_t align);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Sets the thread's current memory context for the lifetime of the scope.
struct ScopedMemoryContext {
    ScopedMemoryContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = saved; }
    uint32_t saved;
};

struct PipboyOpeningSequenceMenu {
    const void* vtable;
    uint64_t unk08;
    const void* inputVtable;
};

extern const void* const PipboyOpeningSequenceMenu_vftable_SWFToCodeFunctionHandler; // PipboyOpeningSequenceMenu vtable
extern const void* const PipboyOpeningSequenceMenu_vftable_BSInputEventUser; // its input-handler subobject vtable
void GenericMenu_ctor(PipboyOpeningSequenceMenu* menu, UIMessage* message);

// src: RTTI PipboyOpeningSequenceMenu (menu factory)
PipboyOpeningSequenceMenu* PipboyOpeningSequenceMenu_Create(UIMessage* arMessage) throw()
{
    ScopedMemoryContext context(0x42);
    PipboyOpeningSequenceMenu* menu = (PipboyOpeningSequenceMenu*)Scaleform_Memory_pGlobalHeap->Alloc(0xf0, 0);
    if (menu) {
        GenericMenu_ctor(menu, arMessage);
        menu->vtable = &PipboyOpeningSequenceMenu_vftable_SWFToCodeFunctionHandler;
        menu->inputVtable = &PipboyOpeningSequenceMenu_vftable_BSInputEventUser;
    }
    return menu;
}
}   // namespace ns_TMenuFactory_CreateMenu_PipboyOpeningSequenceMenu

// @f4 0x142a83f80  game/interface/menus/GenericMenu.cpp:40
void atexit_atonexit(void (*)());
void atexit_GenericMenu_spPickRef();

void init_GenericMenu_spPickRef()
{
    atexit_atonexit(atexit_GenericMenu_spPickRef);
}

// @f4 0x142a83f90  game/interface/menus/GenericMenu.cpp:43
namespace ns_init_GenericMenu_strAnim {
struct GlobalObject;
extern GlobalObject GenericMenu_strAnim;
void BSFixedString_ctor(GlobalObject* object);
void atexit_GenericMenu_strAnim();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_GenericMenu_strAnim()
{
    BSFixedString_ctor(&GenericMenu_strAnim);
    return atexit_atonexit(atexit_GenericMenu_strAnim);
}
}   // namespace ns_init_GenericMenu_strAnim

// @f4 0x142a83fb0  game/interface/menus/GenericMenu.cpp:44
namespace ns_init_GenericMenu_strAnimClose {
struct GlobalObject;
extern GlobalObject GenericMenu_strAnimClose;
void BSFixedString_ctor(GlobalObject* object);
void atexit_GenericMenu_strAnimClose();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_GenericMenu_strAnimClose()
{
    BSFixedString_ctor(&GenericMenu_strAnimClose);
    return atexit_atonexit(atexit_GenericMenu_strAnimClose);
}
}   // namespace ns_init_GenericMenu_strAnimClose

// @f4 0x142a83fd0  game/interface/menus/GenericMenu.cpp:42
namespace ns_init_GenericMenu_strPath {
struct GlobalObject;
extern GlobalObject GenericMenu_strPath;
void BSFixedString_ctor(GlobalObject* object);
void atexit_GenericMenu_strPath();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_GenericMenu_strPath()
{
    BSFixedString_ctor(&GenericMenu_strPath);
    return atexit_atonexit(atexit_GenericMenu_strPath);
}
}   // namespace ns_init_GenericMenu_strPath

// @f4 0x142a83ff0  bscore/bscoremath.h:47
extern float DEG_1_GenericMenu;
extern float DEG_15_GenericMenu;

// Derives one global setting from another at startup.
void init_DEG_15_GenericMenu()
{
    DEG_15_GenericMenu = DEG_1_GenericMenu * 15.0f;
}

// @f4 0x142a84010  bscore/bscoremath.h:44
namespace ns_init_DEG_1_GenericMenu {
extern float DEG_TO_RAD_GenericMenu;
extern float DEG_1_GenericMenu;

void init_DEG_1_GenericMenu()
{
    DEG_1_GenericMenu = DEG_TO_RAD_GenericMenu;
}
}   // namespace ns_init_DEG_1_GenericMenu

// @f4 0x142a84030  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_GenericMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_GenericMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_GenericMenu, 0);
}

// @f4 0x142a84040  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_GenericMenu {
extern float fHk2BSScaleSC_GenericMenu;
extern float fBS2HkScaleSC_GenericMenu;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_GenericMenu()
{
    fBS2HkScaleSC_GenericMenu = 1.0f / fHk2BSScaleSC_GenericMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_GenericMenu

// @f4 0x142a84060  bspathfinding/MovementDefines.h:247
extern float DEG_15_GenericMenu;
extern float fMaxAngleToConsiderForwardC_GenericMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_GenericMenu()
{
    fMaxAngleToConsiderForwardC_GenericMenu = DEG_15_GenericMenu;
}

// @f4 0x142a84080  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_GenericMenu {
extern float DEG_1_GenericMenu;
extern float fSmallAngleS_GenericMenu;

void init_Movement_Constants_fSmallAngleS_GenericMenu()
{
    fSmallAngleS_GenericMenu = DEG_1_GenericMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_GenericMenu

// @f4 0x142a840a0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_GenericMenu {
extern float DEG_1_GenericMenu;
extern float fSmallAngleSpeedS_GenericMenu;

void init_Movement_Constants_fSmallAngleSpeedS_GenericMenu()
{
    fSmallAngleSpeedS_GenericMenu = DEG_1_GenericMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_GenericMenu

// @f4 0x142a840c0  game/interface/menus/GenericMenu.cpp:37
namespace ns_init_g_GenericMenuFactory {
extern "C" void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern "C" char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
extern "C" void* UI_ctor(void* p);
extern "C" void UI_RegisterMenu(void* p, const char* name, void (*fn)(), int flags);
extern "C" void TMenuFactory_GenericMenu_g_pGenericMenuNameA_CreateMenu();

void init_g_GenericMenuFactory()
{
    void* p = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (!p) {
        p = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = p;
    }
    UI_RegisterMenu(p, "GenericMenu", TMenuFactory_GenericMenu_g_pGenericMenuNameA_CreateMenu, 0);
}
}   // namespace ns_init_g_GenericMenuFactory

// @f4 0x142a84100  game/interface/menus/GenericMenu.cpp:38
extern "C" void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern "C" char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
extern "C" void* UI_ctor(void* p);
extern "C" void UI_RegisterMenu(void* p, const char* name, void (*fn)(), int flags);
extern "C" void TMenuFactory_CreateMenu_PipboyOpeningSequenceMenu();

void init_g_PipboyOpeningSequenceMenuFactory()
{
    void* p = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (!p) {
        p = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = p;
    }
    UI_RegisterMenu(p, "PipboyOpeningSequenceMenu", TMenuFactory_CreateMenu_PipboyOpeningSequenceMenu, 0);
}

// @f4 0x142a84140  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_GenericMenu {
extern float fBS2HkScaleSC_GenericMenu;
extern float vBS2HkScaleSC_GenericMenu;
extern float vBS2HkScaleSC_m128_f32_1_GenericMenu;
extern float vBS2HkScaleSC_m128_f32_2_GenericMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_GenericMenu()
{
    vBS2HkScaleSC_GenericMenu = fBS2HkScaleSC_GenericMenu;
    vBS2HkScaleSC_m128_f32_1_GenericMenu = fBS2HkScaleSC_GenericMenu;
    vBS2HkScaleSC_m128_f32_2_GenericMenu = fBS2HkScaleSC_GenericMenu;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_GenericMenu

// @f4 0x142a84170  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_GenericMenu {
extern float fHk2BSScaleSC_GenericMenu;
extern float vHk2BSScaleSC_GenericMenu;
extern float vHk2BSScaleSC_m128_f32_1_GenericMenu;
extern float vHk2BSScaleSC_m128_f32_2_GenericMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_GenericMenu()
{
    vHk2BSScaleSC_GenericMenu = fHk2BSScaleSC_GenericMenu;
    vHk2BSScaleSC_m128_f32_1_GenericMenu = fHk2BSScaleSC_GenericMenu;
    vHk2BSScaleSC_m128_f32_2_GenericMenu = fHk2BSScaleSC_GenericMenu;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_GenericMenu

// @f4 0x142bcc380
struct HandleObject
{
    virtual void Destroy(uint32_t flags);
    virtual void ReleaseHandle();
    long referenceState;
};

struct HandleEntry
{
    HandleObject* object;
    uint64_t handleState;
};

static const int32_t handleCount = 0x200000;
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[handleCount];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GenericMenu()
{
    int32_t remaining = handleCount - 1;
    HandleEntry* cursor = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + handleCount;
    do
    {
        HandleObject* object = (--cursor)->object;
        if (object && ((_InterlockedExchangeAdd(&object->referenceState, -1) - 1) & 0x3ff) == 0)
            object->ReleaseHandle();
    }
    while (--remaining >= 0);
}

// @f4 0x142bcc430
namespace ns_atexit_GenericMenu_spPickRef {
// The form part of a game object, in front of its reference count.
class FormPart
{
public:
    virtual ~FormPart();

    uint64_t unk08, unk10, unk18;
};

class ReferenceObject : public FormPart, public BSHandleRefObject
{
};
extern NiPointer<ReferenceObject> GenericMenu_spPickRef;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void atexit_GenericMenu_spPickRef()
{
    GenericMenu_spPickRef.~NiPointer<ReferenceObject>();
}
}   // namespace ns_atexit_GenericMenu_spPickRef

// @f4 0x142bcc460
namespace ns_atexit_GenericMenu_strAnim {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char GenericMenu_strAnim;
void BSFixedString_dtor(void *object);

void atexit_GenericMenu_strAnim() { BSFixedString_dtor(&GenericMenu_strAnim); }
}   // namespace ns_atexit_GenericMenu_strAnim

// @f4 0x142bcc470
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char GenericMenu_strAnimClose;
void BSFixedString_dtor(void *object);

void atexit_GenericMenu_strAnimClose() { BSFixedString_dtor(&GenericMenu_strAnimClose); }

// @f4 0x142bcc480
namespace ns_atexit_GenericMenu_strPath {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char GenericMenu_strPath;
void BSFixedString_dtor(void *object);

void atexit_GenericMenu_strPath() { BSFixedString_dtor(&GenericMenu_strPath); }
}   // namespace ns_atexit_GenericMenu_strPath
