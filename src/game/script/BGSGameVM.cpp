// Functions of game/script/BGSGameVM in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <emmintrin.h>
#include <stdint.h>
#include "TESObjectREFR.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <functional>
#include <new>
#include "BSIntrusiveRefCounted.h"
#include <memory>
#include <ctype.h>
#include "BSTArray.h"
#include "TESForm.h"
#include <string.h>
#include <cstdint>
#include <windows.h>
#include <cstdlib>
#include "shared/BSFixedString_dtor_.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BucketNode.h"
#include "shared/ChainTarget.h"
#include "shared/DispatchObject.h"
#include "shared/ForEachReferenceFunc.h"
#include "shared/HandleOwner.h"
#include "shared/HashMapCtl.h"
#include "shared/ManagedObject.h"
#include "shared/MessageObject.h"
#include "shared/Page.h"
#include "shared/PapyrusVariable.h"
#include "shared/Position.h"
#include "shared/RefCounted.h"
#include "shared/RefObject.h"
#include "shared/ScatterTable.h"
#include "shared/ScriptArrayCallbackFunction.h"
#include "shared/StringHandle.h"
#include "shared/TableEntry.h"
#include "shared/ThreadScrapAllocatorCopy.h"
#include "shared/BSTMessageQueue.h"
#include "shared/FixedLengthMemoryManagementPol.h"
#include "shared/BSStringT.h"
#include "BSTEventSink.h"
#include "shared/TargetStruct.h"
#include "shared/FixedString.h"
#include "types/BSMemStorageHeapAllocator.h"
#include "types/BGSRefAlias.h"
#include "types/ScrapHeap.h"
#include "types/TESObjectCELL.h"
#include "types/NiNode.h"
#include "types/NiFogProperty.h"
#include "types/TESFullName.h"
#include "types/PositionPlayerEvent.h"
#include "shared/StreamBuffer.h"
#include "types/GridCellArray.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x141370c60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameVM_lambda_3917b636_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BGSGameVM_lambda_3917b636_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BGSGameVM_lambda_3917b636_operator_call

// @f4 0x141370cb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameVM_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameVM_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSGameVM_lambda_4b841932_operator_call

// @f4 0x141370d00  shared/tesforms/character/BGSBaseAlias.h:166
namespace ns_BGSGameVM_lambda_f2f156f7_operator_call {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct BGSBaseAlias {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int BGSGameVM_lambda_f2f156f7_operator_call(void* self, BGSBaseAlias* apAlias)
{
    if (apAlias != NULL) {
        apAlias->close();
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSGameVM_lambda_f2f156f7_operator_call

// @f4 0x141370d30  shared/tesforms/character/BGSBaseAlias.h:166
namespace ns_BGSGameVM_lambda_f2f156f7_helper_func_cdecl {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct BGSBaseAlias {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSGameVM_lambda_f2f156f7_helper_func_cdecl(BGSBaseAlias* apAlias)
{
    if (apAlias != NULL) {
        apAlias->close();
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSGameVM_lambda_f2f156f7_helper_func_cdecl

// @f4 0x141371810  game/script/BGSGameVM.cpp:922
namespace ns_GameVM_dtor {
struct Service {
    virtual void Destroy(unsigned flags);
};
struct Runtime;
struct RuntimeMethods {
    void* commands[59];
    void (*UnregisterSink)(Runtime*, void*);
};
struct Runtime {
    RuntimeMethods* methods;
    volatile long references;
    void Release() {
        if (_InterlockedDecrement(&references)==0)
            reinterpret_cast<Service*>(this)->Destroy(1);
    }
};
struct OwnedComponent { void* methods; };
struct GameVM {
    void* methods;
    void* callback;
    void* stats;
    void* input;
    void* position;
    void* formDelete;
    void* formRemap;
    void* initScript;
    void* resolveNPC;
    void* uniqueID;
    void* singletonState;
    template<class T> T& Field(size_t offset) {
        return *reinterpret_cast<T*>(reinterpret_cast<char*>(this) + offset);
    }
    OwnedComponent& EventSources() { return Field<OwnedComponent>(0x58); }
    Runtime*& ScriptRuntime() { return Field<Runtime*>(0xb0); }
    void*& RuntimeOwner() { return Field<void*>(0xb8); }
    OwnedComponent& Loader() { return Field<OwnedComponent>(0xc8); }
    OwnedComponent& SaveState() { return Field<OwnedComponent>(0xf8); }
    OwnedComponent& Bindings() { return Field<OwnedComponent>(0x130); }
    OwnedComponent& Policy() { return Field<OwnedComponent>(0x1e0); }
    OwnedComponent& HandleMap() { return Field<OwnedComponent>(0x1f8); }
    OwnedComponent& HandleList() { return Field<OwnedComponent>(0x228); }
    OwnedComponent& HandleLock() { return Field<OwnedComponent>(0x260); }
    OwnedComponent& ObjectStore() { return Field<OwnedComponent>(0x288); }
    Runtime*& ScriptStore() { return Field<Runtime*>(0x360); }
    OwnedComponent& Scripts() { return Field<OwnedComponent>(0x368); }
    OwnedComponent& Dispatch() { return Field<OwnedComponent>(0x4f0); }
    OwnedComponent& Deferred() { return Field<OwnedComponent>(0x5f0); }
    OwnedComponent& FreeListsA() { return Field<OwnedComponent>(0x620); }
    OwnedComponent& QueueA() { return Field<OwnedComponent>(0x2638); }
    OwnedComponent& FreeListsB() { return Field<OwnedComponent>(0x2660); }
    OwnedComponent& QueueB() { return Field<OwnedComponent>(0x4678); }
    OwnedComponent& FreeListsC() { return Field<OwnedComponent>(0x46a0); }
    OwnedComponent& QueueC() { return Field<OwnedComponent>(0x66b8); }
    OwnedComponent& FreeListsD() { return Field<OwnedComponent>(0x66e0); }
    OwnedComponent& QueueD() { return Field<OwnedComponent>(0x86f8); }
    OwnedComponent& Pending() { return Field<OwnedComponent>(0x8760); }
};
extern __declspec(thread) int etMemContextS;
extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;
extern void* GameVM_vftable_IClientVM[];
extern void* GameVM_vftable_StatsEvent[];
extern void* GameVM_vftable_IStackCallbackSaveInterface[];
extern void* GameVM_vftable_InputEnableLayerDestroyedEvent[];
extern void* GameVM_vftable_PositionPlayerEvent[];
extern void* GameVM_vftable_TESFormDeleteEvent[];
extern void* GameVM_vftable_TESFormIDRemapEvent[];
extern void* GameVM_vftable_TESInitScriptEvent[];
extern void* GameVM_vftable_TESResolveNPCTemplatesEvent[];
extern void* GameVM_vftable_TESUniqueIDChangeEvent[];
extern void* BSTFreeList_vftable_BSTSmartPointer[];
extern void* GameScript_HandlePolicy_vftable[];
extern void* BSScript_IObjectHandlePolicy_vftable[];
extern void* BSTEventSink_TESUniqueIDChangeEvent_vftable[];
extern void* BSTEventSink_TESResolveNPCTemplatesEvent_vftable[];
extern void* BSTEventSink_TESInitScriptEvent_vftable[];
extern void* BSTEventSink_TESFormIDRemapEvent_vftable[];
extern void* BSTEventSink_TESFormDeleteEvent_vftable[];
extern void* BSTEventSink_PositionPlayerEvent_vftable[];
extern void* BSTEventSink_InputEnableLayerDestroyedEvent_vftable[];
extern void* BSTEventSink_BSScript_StatsEvent_vftable[];
extern Service* BSTSingletonSDMBase_pinstanceS_WaitEventHandler;
extern Service* BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler;
extern Service* BSTSingletonSDMBase_pinstanceS_TimerEventHandler;
extern Service* BSTSingletonSDMBase_pinstanceS_TeleportEventHandler;
extern Service* BSTSingletonSDMBase_pinstanceS_SleepEventHandler;
extern Service* BSTSingletonSDMBase_pinstanceS_MenuEventHandler;
extern Service* BSTSingletonSDMBase_pinstanceS_LOSEventHandler;
extern Service* BSTSingletonSDMBase_pinstanceS_InventoryEventHandler;
extern Service* BSTSingletonSDMBase_pinstanceS_FragmentEventHandler;
extern Service* BSTSingletonSDMBase_pinstanceS_DistanceEventHandler;
extern Service* BSTSingletonSDMBase_pinstanceS_CustomEventHandler;
extern Service* BSTSingletonSDMBase_pinstanceS_CombatEventHandler;
extern Service* BSTSingletonSDMBase_pinstanceS_BasicEventHandler;
void GameVM_DropAllRunningData(void*);
void GameVM_UnregisterForAllGameEvents(void*);
void TESObjectREFR_Events_UnregisterForInitScript(void*);
void TESObjectREFR_Events_UnregisterForFormIDRemap(void*);
void GameScript_CleanupAllBindings(void*);
void BSTScatterTableBase_dtor_BSScript_ErrorLogger(void*);
void BSTCommonLLMessageQueue_dtor(void*);
void GameScript_SavePatcher_dtor(void*);
void GameScript_Profiler_dtor(void*);
void GameScript_FragmentSystem_dtor(void*);
void GameScript_ObjectBindPolicy_dtor(void*);
void BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(void*);
void BSTScatterTableBase_dtor_uint64_bool(void*);
void BSTScatterTableBase_dtor_uint64_uint(void*);
void GameScript_Logger_dtor(void*);
void BSScript_CompiledScriptLoader_dtor(void*);
void BSScript_SimpleAllocMemoryPagePolicy_dtor(void*);
void BSTEventSource_GameScript_StatsEvent_dtor(void*);
void BSScript_IStackCallbackSaveInterface_dtor(void*);
void BSScript_IClientVM_dtor(void*);

struct AllocationContext {
    int previous;
    void Enter() { previous=etMemContextS; etMemContextS=18; }
    void Leave() { etMemContextS=previous; }
};
static inline void DestroyService(Service*& service) {
    if (service) {
        service->Destroy(0);
        service=0;
    }
}
void GameVM_dtor(GameVM* vm) {
    vm->methods=GameVM_vftable_IClientVM;
    vm->callback=GameVM_vftable_IStackCallbackSaveInterface;
    vm->stats=GameVM_vftable_StatsEvent;
    vm->input=GameVM_vftable_InputEnableLayerDestroyedEvent;
    vm->position=GameVM_vftable_PositionPlayerEvent;
    vm->formDelete=GameVM_vftable_TESFormDeleteEvent;
    vm->formRemap=GameVM_vftable_TESFormIDRemapEvent;
    vm->initScript=GameVM_vftable_TESInitScriptEvent;
    vm->resolveNPC=GameVM_vftable_TESResolveNPCTemplatesEvent;
    vm->uniqueID=GameVM_vftable_TESUniqueIDChangeEvent;

    AllocationContext context;
    context.Enter();
    GameVM_DropAllRunningData(vm);
    GameVM_UnregisterForAllGameEvents(vm);
    vm->ScriptRuntime()->methods->UnregisterSink(vm->ScriptRuntime(),&vm->stats);
    TESObjectREFR_Events_UnregisterForInitScript(&vm->initScript);
    TESObjectREFR_Events_UnregisterForFormIDRemap(&vm->formRemap);
    DestroyService(BSTSingletonSDMBase_pinstanceS_WaitEventHandler);
    DestroyService(BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler);
    DestroyService(BSTSingletonSDMBase_pinstanceS_TimerEventHandler);
    DestroyService(BSTSingletonSDMBase_pinstanceS_TeleportEventHandler);
    DestroyService(BSTSingletonSDMBase_pinstanceS_SleepEventHandler);
    DestroyService(BSTSingletonSDMBase_pinstanceS_MenuEventHandler);
    DestroyService(BSTSingletonSDMBase_pinstanceS_LOSEventHandler);
    DestroyService(BSTSingletonSDMBase_pinstanceS_InventoryEventHandler);
    DestroyService(BSTSingletonSDMBase_pinstanceS_FragmentEventHandler);
    DestroyService(BSTSingletonSDMBase_pinstanceS_DistanceEventHandler);
    DestroyService(BSTSingletonSDMBase_pinstanceS_CustomEventHandler);
    DestroyService(BSTSingletonSDMBase_pinstanceS_CombatEventHandler);
    DestroyService(BSTSingletonSDMBase_pinstanceS_BasicEventHandler);

    GameScript_CleanupAllBindings(&vm->ScriptRuntime());
    Runtime*& slot = vm->ScriptRuntime();
    vm->RuntimeOwner() = 0;
    if (Runtime* released = slot) { slot = 0; released->Release(); }
    context.Leave();
    BSTScatterTableBase_dtor_BSScript_ErrorLogger(&vm->Pending());
    BSTCommonLLMessageQueue_dtor(&vm->QueueD());
    vm->FreeListsD().methods=BSTFreeList_vftable_BSTSmartPointer;
    BSTCommonLLMessageQueue_dtor(&vm->QueueC());
    vm->FreeListsC().methods=BSTFreeList_vftable_BSTSmartPointer;
    BSTCommonLLMessageQueue_dtor(&vm->QueueB());
    vm->FreeListsB().methods=BSTFreeList_vftable_BSTSmartPointer;
    BSTCommonLLMessageQueue_dtor(&vm->QueueA());
    vm->FreeListsA().methods=BSTFreeList_vftable_BSTSmartPointer;

    GameScript_SavePatcher_dtor(&vm->Deferred());
    GameScript_Profiler_dtor(&vm->Dispatch());
    GameScript_FragmentSystem_dtor(&vm->Scripts());
    if(vm->ScriptStore()) vm->ScriptStore()->Release();
    GameScript_ObjectBindPolicy_dtor(&vm->ObjectStore());
    vm->Policy().methods=GameScript_HandlePolicy_vftable;
    BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(&vm->HandleLock());
    BSTScatterTableBase_dtor_uint64_bool(&vm->HandleList());
    BSTScatterTableBase_dtor_uint64_uint(&vm->HandleMap());
    vm->Policy().methods=BSScript_IObjectHandlePolicy_vftable;
    GameScript_Logger_dtor(&vm->Bindings());
    BSScript_CompiledScriptLoader_dtor(&vm->SaveState());
    BSScript_SimpleAllocMemoryPagePolicy_dtor(&vm->Loader());
    if(vm->ScriptRuntime()) vm->ScriptRuntime()->Release();
    BSTEventSource_GameScript_StatsEvent_dtor(&vm->EventSources());
    vm->uniqueID=BSTEventSink_TESUniqueIDChangeEvent_vftable;
    vm->resolveNPC=BSTEventSink_TESResolveNPCTemplatesEvent_vftable;
    vm->initScript=BSTEventSink_TESInitScriptEvent_vftable;
    vm->formRemap=BSTEventSink_TESFormIDRemapEvent_vftable;
    vm->formDelete=BSTEventSink_TESFormDeleteEvent_vftable;
    vm->position=BSTEventSink_PositionPlayerEvent_vftable;
    vm->input=BSTEventSink_InputEnableLayerDestroyedEvent_vftable;
    vm->stats=BSTEventSink_BSScript_StatsEvent_vftable;
    BSScript_IStackCallbackSaveInterface_dtor(&vm->callback);
    BSScript_IClientVM_dtor(vm);
    BSTSingletonSDMBase_pinstanceS_GameVM=0;
}
}   // namespace ns_GameVM_dtor

// @f4 0x141371c50  game/script/BGSGameVM.cpp:962
namespace ns_GameVM_BeginShutdown {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct StrRef_1371c50 {
    void* vtbl;
    const char* lit;
    uint64_t bsStr;
};

struct IVirtualMachine {
    virtual void v0();
    virtual void v8();
    virtual void v10();
    virtual void v18(float f);
    virtual void v20();
    virtual void v28();
    virtual uint8_t v30();
};

struct Obj_1371c50 {
    uint8_t unk00[0xb0];
    IVirtualMachine* vobj;
    uint8_t unkB8[0x130 - 0xb8];
    uint8_t sub130[0x5f8 - 0x130];
    BSSpinLock lock;
    uint8_t flag600;
};

extern float BSPrecisionTimer_fFrequencyMS;
extern float real_46ea6000;
extern float fVMUpdateBudgetMS_uValue_str;
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable;
extern const char str_Warning_Aborting_shutdown_freeze_timer_e[];

extern "C" int64_t __fastcall BSPrecisionTimer_GetTimer();
extern "C" void __fastcall BSScript_ICachedErrorMessage_ctor(StrRef_1371c50* s);
extern "C" void __fastcall BSFixedString_ctor(uint64_t* bsStr);
extern "C" void __fastcall BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* sub, StrRef_1371c50* s, uint32_t a3);
extern "C" void __fastcall BSFixedString_dtor(uint64_t* bsStr);
extern "C" void __fastcall BSScript_ICachedErrorMessage_dtor(StrRef_1371c50* s);

void __fastcall LocalTarget(Obj_1371c50* self) {
    {
        LockGuard guard(&self->lock);
        self->flag600 = 1;
    }
    int64_t t0 = BSPrecisionTimer_GetTimer();
    int64_t timeout = static_cast<int64_t>(real_46ea6000 * BSPrecisionTimer_fFrequencyMS);
    uint8_t logged = 0;
    while (!self->vobj->v30()) {
        if (logged) {
            break;
        }
        self->vobj->v18(fVMUpdateBudgetMS_uValue_str);
        if (BSPrecisionTimer_GetTimer() - t0 > timeout) {
            StrRef_1371c50 s;
            BSScript_ICachedErrorMessage_ctor(&s);
            s.vtbl = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
            s.lit = str_Warning_Aborting_shutdown_freeze_timer_e;
            BSFixedString_ctor(&s.bsStr);
            BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self->sub130, &s, 1);
            BSFixedString_dtor(&s.bsStr);
            BSScript_ICachedErrorMessage_dtor(&s);
            logged = 1;
        }
    }
}
}   // namespace ns_GameVM_BeginShutdown

// @f4 0x141371d90  game/script/BGSGameVM.cpp:981
namespace ns_GameVM_PostThreadInit {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_PathingCallbackMgr;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_PathingCallbackMgr;
Singleton* GameScript_PathingCallbackMgr_ctor(SingletonSource* source);

// Creates the global object on first use.
void GameVM_PostThreadInit()
{
    if (!BSTSingletonSDMBase_pinstanceS_PathingCallbackMgr)
        BSTSingletonSDMBase_pinstanceS_PathingCallbackMgr = GameScript_PathingCallbackMgr_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_PathingCallbackMgr);
}
}   // namespace ns_GameVM_PostThreadInit

// @f4 0x141371dc0  game/script/BGSGameVM.cpp:988
namespace ns_GameVM_IsVMFrozen {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock) { BSSpinLock_Lock(this->lock, 0); }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

struct GameVM
{
    uint8_t unknown000[0x5f8];
    BSSpinLock lock;
    bool bFrozen;
};

bool GameVM_IsVMFrozen(GameVM* object)
{
    AutoLock guard(object->lock);
    return object->bFrozen;
}
}   // namespace ns_GameVM_IsVMFrozen

// @f4 0x141371e30  game/script/BGSGameVM.cpp:995
namespace ns_GameVM_PreSave {
void GameScript_CustomEventHandler_PreSave(char*, char*);
void GameScript_LOSEventHandler_PreSave(char*, char*);
extern char* BSTSingletonSDMBase_pinstanceS_LOSEventHandler;
extern char* BSTSingletonSDMBase_pinstanceS_CustomEventHandler;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void GameVM_PreSave(char* self)
{
    char* v1 = *reinterpret_cast<char**>((self + 0xB8));
    char* v2 = BSTSingletonSDMBase_pinstanceS_CustomEventHandler;
    GameScript_CustomEventHandler_PreSave(v2, v1);
    char* v4 = *reinterpret_cast<char**>((self + 0xB8));
    char* v5 = BSTSingletonSDMBase_pinstanceS_LOSEventHandler;
    GameScript_LOSEventHandler_PreSave(v5, v4);
}
}   // namespace ns_GameVM_PreSave

// @f4 0x141371f90  game/script/BGSGameVM.cpp:1035
namespace ns_GameVM_LoadStackCallback {
class GameVM;
void BaseCallbackAdapter_LoadAndCreate(void*, void*, void*, void*);

void GameVM_LoadStackCallback(const GameVM* apArg1, void* aBuffer, void* apArg3, void* arCallback)
{
    BaseCallbackAdapter_LoadAndCreate(aBuffer, arCallback, apArg3, arCallback);
}
}   // namespace ns_GameVM_LoadStackCallback

// @f4 0x141371fb0  game/script/BGSGameVM.cpp:1042
namespace ns_GameVM_FinalizeScriptLoad {
struct GameVM;

struct GameVM
{
    uint8_t pad0[0x288];
    unsigned char m288; // +0x288
    void FinalizeScriptLoad();
};

void GameScript_ObjectBindPolicy_ResolveScriptProperties(void*);

void GameVM::FinalizeScriptLoad()
{
    GameScript_ObjectBindPolicy_ResolveScriptProperties(&m288);
}
}   // namespace ns_GameVM_FinalizeScriptLoad

// @f4 0x1413720d0  game/script/BGSGameVM.cpp:1074
namespace ns_GameVM_UpdateGameTime {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct GameVM {
    uint8_t unk00[0x604];
    BSSpinLock lock;
    uint8_t unk60c[8];
    int32_t uiCurrentGameTime;
    void UpdateGameTime();
};

extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_Calendar;
float Calendar_GetDaysPassedExact(void* p);
}

void GameVM::UpdateGameTime() {
    LockGuard guard(&lock);
    float f = Calendar_GetDaysPassedExact(BSTSingletonSDMBase_pinstanceS_Calendar) * 1000.0f;
    uiCurrentGameTime = static_cast<int32_t>(static_cast<int64_t>(f));
}
}   // namespace ns_GameVM_UpdateGameTime

// @f4 0x1413723b0  game/script/BGSGameVM.cpp:1146
namespace ns_GameVM_UpdateTasklets {
extern float fVMExtraTaskletBudgetMS_uValue_str;
struct IVirtualMachine { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void Start(float); };
struct GameVM {
    char pad[0xb0]; IVirtualMachine* fader;
    void GameVM_UpdateTasklets(float duration);
};
void GameVM::GameVM_UpdateTasklets(float afTimeOverrideMS) {
    if (fader) fader->Start(afTimeOverrideMS > 0.0f ? afTimeOverrideMS : fVMExtraTaskletBudgetMS_uValue_str);
}
}   // namespace ns_GameVM_UpdateTasklets

// @f4 0x1413723e0  game/script/BGSGameVM.cpp:1155
namespace ns_GameVM_DispatchRenderSafeCalls {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spin);
extern "C" void GameVM_DispatchFunctors(void* self, void* a, void* b, BSSpinLock* lock, float f);
extern float fVMUpdateBudgetMS_uValue_str;
extern float real_3d4ccccd;

struct SpinGuard {
    BSSpinLock* l;
    SpinGuard(BSSpinLock* p) : l(p) { BSSpinLock_Lock(p, 0); }
    ~SpinGuard()
    {
        if (l) {
            l->Unlock();
        }
    }
};

struct GameVM {
    char pad0[0x5F8];
    BSSpinLock lockB;
    uint8_t bFrozen;
    char pad1[0x8720 - 0x601];
    BSSpinLock lockA;
    void* pRenderSafeQueueToReadFrom;
    void* pRenderSafeQueueToWriteTo;
    void DispatchRenderSafeCalls(float f);
};

static inline void Swap(void*& x, void*& y)
{
    void* t = x;
    x = y;
    y = t;
}

void GameVM::DispatchRenderSafeCalls(float afDispatchBudgetMS)
{
    BSSpinLock* a = &lockA;
    {
        SpinGuard g(a);
        Swap(pRenderSafeQueueToWriteTo, pRenderSafeQueueToReadFrom);
    }
    uint8_t flag;
    {
        SpinGuard g(&lockB);
        flag = bFrozen;
    }
    if (!flag) {
        if (!(afDispatchBudgetMS > 0.0f))
            afDispatchBudgetMS = real_3d4ccccd * fVMUpdateBudgetMS_uValue_str;
        GameVM_DispatchFunctors(this, &pRenderSafeQueueToReadFrom, &pRenderSafeQueueToWriteTo, a, afDispatchBudgetMS);
    }
}
}   // namespace ns_GameVM_DispatchRenderSafeCalls

// @f4 0x1413724f0  game/script/BGSGameVM.cpp:1175
namespace ns_GameVM_DispatchPostRenderCalls {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spin);
extern "C" void GameVM_DispatchFunctors(void* self, void* a, void* b, BSSpinLock* lock, float f);
extern float fVMUpdateBudgetMS_uValue_str;
extern float real_3d4ccccd;

struct SpinGuard {
    BSSpinLock* l;
    SpinGuard(BSSpinLock* p) : l(p) { BSSpinLock_Lock(p, 0); }
    ~SpinGuard()
    {
        if (l) {
            l->Unlock();
        }
    }
};

struct GameVM {
    char pad0[0x5F8];
    BSSpinLock lockB;
    uint8_t bFrozen;
    char pad1[0x8738 - 0x601];
    BSSpinLock lockA;
    void* pPostRenderQueueToReadFrom;
    void* pPostRenderQueueToWriteTo;
    void DispatchPostRenderCalls(float f);
};

static inline void Swap(void*& x, void*& y)
{
    void* t = x;
    x = y;
    y = t;
}

void GameVM::DispatchPostRenderCalls(float afDispatchBudgetMS)
{
    BSSpinLock* a = &lockA;
    {
        SpinGuard g(a);
        Swap(pPostRenderQueueToWriteTo, pPostRenderQueueToReadFrom);
    }
    uint8_t flag;
    {
        SpinGuard g(&lockB);
        flag = bFrozen;
    }
    if (!flag) {
        if (!(afDispatchBudgetMS > 0.0f))
            afDispatchBudgetMS = real_3d4ccccd * fVMUpdateBudgetMS_uValue_str;
        GameVM_DispatchFunctors(this, &pPostRenderQueueToReadFrom, &pPostRenderQueueToWriteTo, a, afDispatchBudgetMS);
    }
}
}   // namespace ns_GameVM_DispatchPostRenderCalls

// @f4 0x141372600  game/script/BGSGameVM.cpp:1195
namespace ns_GameVM_ForceFullUpdate {
class BSPrecisionTimer
{
	public:
		static __int64 GetTimer();
};

extern float BSPrecisionTimer_fFrequencyMS;   // timer ticks per millisecond
extern float BSPrecisionTimer_fFrequencyMSRecip;   // milliseconds per timer tick
static const float kfUpdateShare = 0.9f;
static const float kfDispatchShare = 0.05f;

namespace BSScript
{
	class IVirtualMachine
	{
		public:
			virtual ~IVirtualMachine();
			virtual void unk08();
			virtual void unk10();
			virtual void unk18();
			virtual void Update( float afUpdateBudget );   // 20
	};
}

class GameVM
{
	public:
		void ForceFullUpdate( float aTimeInMS );
		void UpdateGameTime();
		void Update( float afBudget );
		void DispatchRenderSafeCalls( float afBudget );
		void DispatchPostRenderCalls( float afBudget );

		uint8_t unk000[0xb0];                  // 000
		BSScript::IVirtualMachine* pImpl;      // 0b0 (BSTSmartPointer<IVirtualMachine>)
};

// src: PC_PDB_2019 0x141372600
void GameVM::ForceFullUpdate( float aTimeInMS )
{
	UpdateGameTime();
	__int64 iStart = BSPrecisionTimer::GetTimer();
	__int64 iDuration = (__int64)( BSPrecisionTimer_fFrequencyMS * aTimeInMS );
	while ( BSPrecisionTimer::GetTimer() - iStart <= iDuration )
	{
		float fRemaining = (float)( iStart + iDuration - BSPrecisionTimer::GetTimer() ) * BSPrecisionTimer_fFrequencyMSRecip;
		float fUpdate = fRemaining * kfUpdateShare;
		float fDispatch = fRemaining * kfDispatchShare;
		Update( fUpdate );
		DispatchRenderSafeCalls( fDispatch );
		DispatchPostRenderCalls( fDispatch );
		pImpl->Update( 0.0f );
	}
}
}   // namespace ns_GameVM_ForceFullUpdate

// @f4 0x141372f30  game/script/BGSGameVM.cpp:1308
namespace ns_GameVM_UnregisterForAllEvents_BSTSmartPointer {
void GameScript_AnimCallbackMgr_RemoveAllEvents(char*);
void GameScript_CombatEventHandler_UnregisterForAllHitEvents(char*, char*, char*);
void GameScript_CombatEventHandler_UnregisterForAllMagicEffectApplyEvents(char*, char*, char*);
void GameScript_CombatEventHandler_UnregisterForAllRadiationDamageEvents(char*, char*);
void GameScript_CustomEventHandler_UnregisterForAllCustomEvents(char*, char*);
void GameScript_DistanceEventHandler_UnregisterForAllDistanceEvents(char*, char*);
void GameScript_InventoryEventHandler_RemoveAllInventoryEventFilters(char*, char*);
void GameScript_LOSEventHandler_UnregisterForAllLOSEvents(char*, char*);
void GameScript_MenuEventHandler_UnregisterForAllMenuOpenCloseEvents(char*, char*);
void GameScript_MenuEventHandler_UnregisterForLooksMenuEvent(char*, char*);
void GameScript_MenuEventHandler_UnregisterForAllTutorialEvents(char*, char*);
void GameScript_SleepEventHandler_UnregisterObjForEvents(char*, char*);
void GameScript_TeleportEventHandler_UnregisterObjForEvents(char*, char*);
void GameScript_TimerEventHandler_CancelAllTimers(char*, char*);
void GameScript_TimerEventHandler_CancelAllGameTimeTimers(char*, char*);
void GameScript_TrackedStatsEventHandler_UnregisterForAllStatEvents(char*, char*);
void GameScript_WaitEventHandler_UnregisterObjForEvents(char*, char*);
extern char* BSTSingletonSDMBase_pinstanceS_DistanceEventHandler;
extern char* BSTSingletonSDMBase_pinstanceS_LOSEventHandler;
extern char* BSTSingletonSDMBase_pinstanceS_TimerEventHandler;
extern char* BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr;
extern char* BSTSingletonSDMBase_pinstanceS_CombatEventHandler;
extern char* BSTSingletonSDMBase_pinstanceS_CustomEventHandler;
extern char* BSTSingletonSDMBase_pinstanceS_InventoryEventHandler;
extern char* BSTSingletonSDMBase_pinstanceS_MenuEventHandler;
extern char* BSTSingletonSDMBase_pinstanceS_SleepEventHandler;
extern char* BSTSingletonSDMBase_pinstanceS_TeleportEventHandler;
extern char* BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler;
extern char* BSTSingletonSDMBase_pinstanceS_WaitEventHandler;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameVM_UnregisterForAllEvents_BSTSmartPointer(char* self, char* apObject)
{
    char* value1 = BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr;
    GameScript_AnimCallbackMgr_RemoveAllEvents(value1);
    char* value3 = *reinterpret_cast<char**>((self + 0x1E0));
    char* value4 = BSTSingletonSDMBase_pinstanceS_CombatEventHandler;
    char* result5 = (*reinterpret_cast<char* (***)(char*)>((self + 0x1E0)))[6]((self + 0x1E0));
    GameScript_CombatEventHandler_UnregisterForAllHitEvents(value4, apObject, result5);
    char* value7 = *reinterpret_cast<char**>((self + 0x1E0));
    char* value8 = BSTSingletonSDMBase_pinstanceS_CombatEventHandler;
    char* result9 = (*reinterpret_cast<char* (***)(char*)>((self + 0x1E0)))[6]((self + 0x1E0));
    GameScript_CombatEventHandler_UnregisterForAllMagicEffectApplyEvents(value8, apObject, result9);
    char* value11 = BSTSingletonSDMBase_pinstanceS_CombatEventHandler;
    GameScript_CombatEventHandler_UnregisterForAllRadiationDamageEvents(value11, apObject);
    char* value13 = BSTSingletonSDMBase_pinstanceS_CustomEventHandler;
    GameScript_CustomEventHandler_UnregisterForAllCustomEvents(value13, apObject);
    char* value15 = BSTSingletonSDMBase_pinstanceS_DistanceEventHandler;
    GameScript_DistanceEventHandler_UnregisterForAllDistanceEvents(value15, apObject);
    char* value17 = BSTSingletonSDMBase_pinstanceS_InventoryEventHandler;
    GameScript_InventoryEventHandler_RemoveAllInventoryEventFilters(value17, apObject);
    char* value19 = BSTSingletonSDMBase_pinstanceS_LOSEventHandler;
    GameScript_LOSEventHandler_UnregisterForAllLOSEvents(value19, apObject);
    char* value21 = BSTSingletonSDMBase_pinstanceS_MenuEventHandler;
    GameScript_MenuEventHandler_UnregisterForAllMenuOpenCloseEvents(value21, apObject);
    char* value23 = BSTSingletonSDMBase_pinstanceS_MenuEventHandler;
    GameScript_MenuEventHandler_UnregisterForLooksMenuEvent(value23, apObject);
    char* value25 = BSTSingletonSDMBase_pinstanceS_MenuEventHandler;
    GameScript_MenuEventHandler_UnregisterForAllTutorialEvents(value25, apObject);
    char* value27 = BSTSingletonSDMBase_pinstanceS_SleepEventHandler;
    GameScript_SleepEventHandler_UnregisterObjForEvents(value27, apObject);
    char* value29 = BSTSingletonSDMBase_pinstanceS_TeleportEventHandler;
    GameScript_TeleportEventHandler_UnregisterObjForEvents(value29, apObject);
    char* value31 = BSTSingletonSDMBase_pinstanceS_TimerEventHandler;
    GameScript_TimerEventHandler_CancelAllTimers(value31, apObject);
    char* value33 = BSTSingletonSDMBase_pinstanceS_TimerEventHandler;
    GameScript_TimerEventHandler_CancelAllGameTimeTimers(value33, apObject);
    char* value35 = BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler;
    GameScript_TrackedStatsEventHandler_UnregisterForAllStatEvents(value35, apObject);
    char* value37 = BSTSingletonSDMBase_pinstanceS_WaitEventHandler;
    GameScript_WaitEventHandler_UnregisterObjForEvents(value37, apObject);
    char* value39 = *reinterpret_cast<char**>((self + 0xB0));
    char* value40 = *reinterpret_cast<char**>(value39);
    (*reinterpret_cast<void (***)(char*, char*)>(value39))[42](value39, apObject);
}
}   // namespace ns_GameVM_UnregisterForAllEvents_BSTSmartPointer

// @f4 0x141373230  game/script/BGSGameVM.cpp:1355
namespace ns_GameVM_Freeze {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, bool initial);

struct Guard {
    BSSpinLock* lock;
    Guard(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, false); }
    ~Guard() {
        if (!lock) return;
        uint32_t count = lock->lockCount;
        uint32_t next = count - 1;
        if (next == 0) {
            lock->owningThread = next;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, (long)next, (long)count);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
};

struct GameVM {
    uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018; uint64_t unk020; uint64_t unk028;
    uint64_t unk030; uint64_t unk038; uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058;
    uint64_t pSinksA_pBuffer; uint64_t unk068; uint64_t unk070; uint64_t unk078; uint64_t unk080; uint64_t unk088;
    uint64_t pPendingUnregistersA_pBuffer; uint64_t unk098; uint64_t unk0A0; uint64_t unk0A8; uint64_t unk0B0; uint64_t unk0B8;
    uint64_t pDebugInterface; uint64_t unk0C8; uint64_t unk0D0; uint64_t unk0D8; uint64_t unk0E0; uint64_t unk0E8;
    uint64_t unk0F0; uint64_t unk0F8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118;
    uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148;
    uint64_t unk150; uint64_t unk158; uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178;
    uint64_t unk180; uint64_t unk188; uint64_t unk190; uint64_t unk198; uint64_t unk1A0; uint64_t unk1A8;
    uint64_t unk1B0; uint64_t unk1B8; uint64_t unk1C0; uint64_t unk1C8; uint64_t unk1D0; uint64_t unk1D8;
    uint64_t unk1E0; uint64_t unk1E8; uint64_t unk1F0; uint64_t unk1F8; uint64_t unk200; uint64_t unk208;
    uint64_t unk210; uint64_t unk218; uint64_t unk220; uint64_t unk228; uint64_t unk230; uint64_t unk238;
    uint64_t unk240; uint64_t unk248; uint64_t unk250; uint64_t unk258; uint64_t unk260; uint64_t unk268;
    uint64_t kHandlePolicy_ChangedFormIDs_pTerminator; uint64_t unk278; uint64_t unk280; uint64_t unk288; uint64_t unk290; uint64_t unk298;
    uint64_t kObjectBindPolicy_kAttachedScriptsLock; uint64_t unk2A8; uint64_t unk2B0; uint64_t unk2B8; uint64_t unk2C0; uint64_t unk2C8;
    uint64_t kObjectBindPolicy_kAttachedScripts_pTable; uint64_t unk2D8; uint64_t unk2E0; uint64_t unk2E8; uint64_t unk2F0; uint64_t unk2F8;
    uint64_t kObjectBindPolicy_kQueuedObjects_pTerminator; uint64_t unk308; uint64_t unk310; uint64_t unk318; uint64_t unk320; uint64_t unk328;
    uint64_t unk330; uint64_t unk338; uint64_t unk340; uint64_t unk348; uint64_t unk350; uint64_t unk358;
    uint64_t pScriptStore; uint64_t unk368; uint64_t unk370; uint64_t unk378; uint64_t unk380; uint64_t unk388;
    uint64_t kFragmentSystem_kQuestFragments_pTable; uint64_t unk398; uint64_t unk3A0; uint64_t unk3A8; uint64_t unk3B0; uint64_t unk3B8;
    uint64_t unk3C0; uint64_t unk3C8; uint64_t unk3D0; uint64_t unk3D8; uint64_t unk3E0; uint64_t unk3E8;
    uint64_t kFragmentSystem_kSceneFragments_pTerminator; uint64_t unk3F8; uint64_t unk400; uint64_t unk408; uint64_t unk410; uint64_t unk418;
    uint64_t unk420; uint64_t unk428; uint64_t unk430; uint64_t unk438; uint64_t unk440; uint64_t unk448;
    uint64_t unk450; uint64_t unk458; uint64_t unk460; uint64_t unk468; uint64_t unk470; uint64_t unk478;
    uint64_t unk480; uint64_t unk488; uint64_t unk490; uint64_t unk498; uint64_t unk4A0; uint64_t unk4A8;
    uint64_t kFragmentSystem_kTerminalFragmentSpinLock; uint64_t unk4B8; uint64_t unk4C0; uint64_t unk4C8; uint64_t unk4D0; uint64_t unk4D8;
    uint64_t kFragmentSystem_kBoundScripts_pTable; uint64_t unk4E8; uint64_t unk4F0; uint64_t unk4F8; uint64_t unk500; uint64_t unk508;
    uint64_t unk510; uint64_t unk518; uint64_t unk520; uint64_t unk528; uint64_t unk530; uint64_t unk538;
    uint64_t unk540; uint64_t unk548; uint64_t unk550; uint64_t unk558; uint64_t unk560; uint64_t unk568;
    uint64_t unk570; uint64_t unk578; uint64_t unk580; uint64_t unk588; uint64_t unk590; uint64_t unk598;
    uint64_t unk5A0; uint64_t unk5A8; uint64_t unk5B0; uint64_t unk5B8; uint64_t unk5C0; uint64_t unk5C8;
    uint64_t kProfiler_ktimer_uiFirstTime; uint64_t unk5D8; uint64_t unk5E0; uint64_t unk5E8; uint64_t unk5F0;
    BSSpinLock lock;
    bool bFrozen;
    void Freeze(bool value);
};

void GameVM::Freeze(bool abFreeze)
{
    Guard g(&lock);
    bFrozen = abFreeze;
}
}   // namespace ns_GameVM_Freeze

// @f4 0x1413732a0  game/script/BGSGameVM.cpp:1362
namespace ns_GameVM_FreezeAndWait {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

class BSPrecisionTimer {
public:
    static __int64 GetTimer() throw();
};
extern float BSPrecisionTimer_fFrequencyMS;

struct BSFixedString {
    const char *entry;
    BSFixedString() throw();
    ~BSFixedString() throw();
};

namespace BSScript {
class ICachedErrorMessage {
public:
    ICachedErrorMessage() throw();
    virtual ~ICachedErrorMessage() throw();
    virtual void GetErrorMsg(BSFixedString &) const = 0;
};
namespace Internal {
template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage {
    T message;
    BSFixedString cache;
public:
    explicit CachedErrorMessageImpl(T text) throw() : message(text) {}
    virtual void GetErrorMsg(BSFixedString &) const;
};
}
class ErrorLogger {
public:
    enum Severity { kInfo, kWarning, kError, kFatal };
    template <class T> void PostError(T aMessage, Severity aeSeverity) throw() {
        Internal::CachedErrorMessageImpl<T> error(aMessage);
        PostCachedError(error, aeSeverity);
    }
private:
    void PostCachedError(const ICachedErrorMessage &aErrorFunctor, Severity aeSeverity) throw();
};
class IVirtualMachine {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void Update(float afUpdateBudget);
    virtual void vf05();
    virtual bool IsCompletelyFrozen() const;
};
}

class GameVM {
public:
    char pad000[0xb0];
    BSScript::IVirtualMachine *pImpl;
    char pad0b8[0x130 - 0xb8];
    BSScript::ErrorLogger kLogger;
    char pad131[0x5f8 - 0x131];
    BSSpinLock kFreezeLock;
    bool bFrozen;

    void Update(float afUpdateBudgetMS) throw();
    void FreezeAndWait();
};

// src: PC_PDB_2019 0x1413732a0
void GameVM::FreezeAndWait() {
    BSSpinLock &lock = kFreezeLock;
    {
        BSAutoLock<BSSpinLock> autoLock(kFreezeLock);
        bFrozen = true;
    }
    __int64 start = BSPrecisionTimer::GetTimer();
    __int64 timeout = static_cast<__int64>(BSPrecisionTimer_fFrequencyMS * 30000.0f);
    bool bTimedOut = false;
    for (;;) {
        bool bVMFrozen = false;
        unsigned thread = GetCurrentThreadId();
        long *count = reinterpret_cast<long *>(const_cast<uint32_t *>(&lock.lockCount));
        if (lock.owningThread == thread) {
            _InterlockedIncrement(count);
        } else {
            unsigned spins = 0;
            while (_InterlockedCompareExchange(count, 1, 0)) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
            }
            lock.owningThread = thread;
            _mm_mfence();
        }
        if (bFrozen)
            bVMFrozen = pImpl->IsCompletelyFrozen();
        lock.Unlock();
        if (bVMFrozen || bTimedOut)
            break;
        Update(0.0f);
        pImpl->Update(0.0f);
        if (BSPrecisionTimer::GetTimer() - start > timeout) {
            kLogger.PostError("error: VM timed out while waiting to freeze!", BSScript::ErrorLogger::kError);
            bTimedOut = true;
        }
    }
}
}   // namespace ns_GameVM_FreezeAndWait

// @f4 0x141373470  game/script/BGSGameVM.cpp:1385
namespace ns_GameVM_IsFrozen {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock) { BSSpinLock_Lock(this->lock, 0); }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

struct GameVM
{
    uint8_t unknown000[0x5f8];
    BSSpinLock lock;
    bool bFrozen;
    bool IsFrozen();
};

bool GameVM::IsFrozen()
{
    AutoLock guard(lock);
    return bFrozen;
}
}   // namespace ns_GameVM_IsFrozen

// @f4 0x1413734e0  game/script/BGSGameVM.cpp:1393
namespace ns_GameVM_IsCompletelyFrozen {
struct IVirtualMachine
{
    virtual bool unk00();
    virtual bool unk08();
    virtual bool unk10();
    virtual bool unk18();
    virtual bool unk20();
    virtual bool unk28();
    virtual bool unk30();
};

struct GameVM
{
    uint8_t unk000[0xb0];
    IVirtualMachine* pImpl;
    uint8_t unk0b8[0x5f8 - 0xb8];
    BSSpinLock lock;
    uint8_t bFrozen;
    bool IsCompletelyFrozen();
};

bool GameVM::IsCompletelyFrozen()
{
    BSSpinLock* lock = &this->lock;
    bool result = false;

    lock->Lock(0);

    if (bFrozen != 0)
    {
        result = pImpl->unk30();
    }

    if (lock != 0)
    {
        uint32_t count = lock->lockCount;
        uint32_t next = count - 1;
        if (next == 0)
        {
            lock->owningThread = next;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }

    return result;
}
}   // namespace ns_GameVM_IsCompletelyFrozen

// @f4 0x141373570  game/script/BGSGameVM.cpp:1406
namespace ns_GameVM_ProcessEvent_BSScript {
struct LockGuard
{
    BSSpinLock* m_lock;
    LockGuard(BSSpinLock* a_lock) : m_lock(a_lock)
    {
        m_lock->Lock(0);
    }
    ~LockGuard()
    {
        if (m_lock)
            m_lock->Unlock();
    }
};

struct StatsEvent
{
    unsigned int uiRunningStacksCount;
    unsigned int uiSuspendedStacksCount;
};

int GameVM_ProcessEvent_BSScript(void* a_this, const StatsEvent* arEvt)
{
    bool b1 = arEvt->uiSuspendedStacksCount > 100;
    bool b2 = arEvt->uiRunningStacksCount > 200;
    LockGuard guard(reinterpret_cast<BSSpinLock*>(reinterpret_cast<char*>(a_this) + 0x8778));
    unsigned int* flags = reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(a_this) + 0x8790);
    if (b1)
        *flags |= 2u;
    else
        *flags &= ~2u;
    if (b2)
        *flags |= 4u;
    else
        *flags &= ~4u;
    return Continue;
}
}   // namespace ns_GameVM_ProcessEvent_BSScript

// @f4 0x141373610  game/script/BGSGameVM.cpp:1443
namespace ns_GameVM_ProcessEvent_PositionPlayerEvent {
extern bool bVMEnableProfiling_uValue_str;
extern float fVMPostLoadUpdateTimeMS_uValue_str;
struct InputManager;
extern InputManager* BSTSingletonSDMBase_pinstanceS_TeleportEventHandler;
void GameScript_TeleportEventHandler_PlayerTeleported(InputManager* manager);

struct MenuCursor {
    void GameScript_Profiler_VMPaused(bool show);
};


struct MenuRoot;
void GameVM_ForceFullUpdate(MenuRoot* root, float delay);

struct GameVM {
    __forceinline MenuCursor* GetCursor() {
        return reinterpret_cast<MenuCursor*>(reinterpret_cast<uint8_t*>(this) + 0x4d0);
    }
    __forceinline MenuRoot* GetRoot() {
        return reinterpret_cast<MenuRoot*>(reinterpret_cast<uint8_t*>(this) - 0x20);
    }

    uint32_t GameVM_ProcessEvent_PositionPlayerEvent(PositionPlayerEvent* event);
};

// Shows or hides the cursor for open/close events.
uint32_t GameVM::GameVM_ProcessEvent_PositionPlayerEvent(PositionPlayerEvent* aEvt) {
    if (aEvt->eType == PositionPlayerEvent::PRE_POSITION_PLAYER) {
        if (bVMEnableProfiling_uValue_str) {
            MenuCursor* cursor = GetCursor();
            if (cursor) {
                cursor->GameScript_Profiler_VMPaused(true);
            }
        }
    } else if (aEvt->eType == PositionPlayerEvent::FINISH_POSITION_PLAYER) {
        if (bVMEnableProfiling_uValue_str) {
            MenuCursor* cursor = GetCursor();
            if (cursor) {
                cursor->GameScript_Profiler_VMPaused(false);
            }
        }
        GameScript_TeleportEventHandler_PlayerTeleported(BSTSingletonSDMBase_pinstanceS_TeleportEventHandler);
        if (!aEvt->bNoLoadScreen) {
            GameVM_ForceFullUpdate(GetRoot(), fVMPostLoadUpdateTimeMS_uValue_str);
        }
    }
    return Continue;
}
}   // namespace ns_GameVM_ProcessEvent_PositionPlayerEvent

// @f4 0x1413736a0  game/script/BGSGameVM.cpp:1429
namespace ns_GameVM_ProcessEvent_InputEnableLayerDestroyedEvent {
char* GameScript_HandlePolicy_GetHandleForInputEnableLayerID(uint32_t);
void GameVM_ForceReleaseObject(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t GameVM_ProcessEvent_InputEnableLayerDestroyedEvent(char* self, char* arEvt)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arEvt);
    if (value1 != 0xFFFFFFFF) {
        char* result2 = GameScript_HandlePolicy_GetHandleForInputEnableLayerID(value1);
        GameVM_ForceReleaseObject((self - 0x18), result2);
    }
    return Continue;
}
}   // namespace ns_GameVM_ProcessEvent_InputEnableLayerDestroyedEvent

// @f4 0x1413736d0  game/script/BGSGameVM.cpp:1485
uint64_t GameScript_HandlePolicy_GetHandleForFormID(uint32_t);
uint64_t GameVM_ForceReleaseObject(uint64_t, uint64_t);

uint32_t GameVM_ProcessEvent_TESFormDeleteEvent(uint64_t self, uint64_t arEvt)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arEvt);
    if (value1 == 0) {
        return 0;
    }
    const uint64_t callResult1 = GameScript_HandlePolicy_GetHandleForFormID(value1);
    GameVM_ForceReleaseObject(self - 0x28, callResult1);
    return 0;
}

// @f4 0x141373700  game/script/BGSGameVM.cpp:1501
namespace ns_GameVM_ProcessEvent_TESFormIDRemapEvent {
struct Pair
{
    uint32_t first;  // 0x00
    uint32_t second; // 0x04
};

// The primary base: the first 0x30 bytes.
struct Primary
{
    virtual void unk00();

    uint8_t unk08[0x28];
};

// The secondary base whose interface the handler implements.
struct Handler
{
    virtual uint32_t Handle(const Pair& pair);
};

struct Target
{
    void GameScript_HandlePolicy_HandleSaveLoadRemap(uint32_t first, uint32_t second);
};

struct Owner : Primary, Handler
{
    virtual uint32_t Handle(const Pair& pair);
    void GameVM_HandleIDRemap(uint32_t first, uint32_t second);

    uint8_t          unk038[0x1A8];
    Target target;   // 0x1E0
    uint8_t          unk1E1[0x438];
    bool             redirect; // 0x619
};

// Passes the pair on, to the target when redirected and to the owner otherwise.
uint32_t Owner::Handle(const Pair& arEvt)
{
    if (!redirect)
    {
        GameVM_HandleIDRemap(arEvt.first, arEvt.second);
        return Continue;
    }
    target.GameScript_HandlePolicy_HandleSaveLoadRemap(arEvt.first, arEvt.second);
    return Continue;
}
}   // namespace ns_GameVM_ProcessEvent_TESFormIDRemapEvent

// @f4 0x141373740  game/script/BGSGameVM.cpp:1515
namespace ns_GameVM_ProcessEvent_TESInitScriptEvent {
// src: PC_PDB_2019 0x141373740
// GameVM::ProcessEvent: the reference that just received its scripts is turned into a script handle and handed to
// the object bind policy.

enum BSEventNotifyControl
{
    kContinue = 0
};

struct TESInitScriptEvent
{
    TESObjectREFR* hObjectInitialized;   // 0x00
};

template <class T>
class BSTEventSource;

// The virtual machine and the entry at +0x198 that returns its object handle policy.  src: reasoned name
struct IVirtualMachineVtbl
{
    char pad000[0x198];
    void* (*GetObjectHandlePolicy)(void* aThis);
};

struct IVirtualMachine
{
    IVirtualMachineVtbl* vtbl;
};

// The object handle policy and the entry at +0x38 that maps a form type and a reference to a handle.  src: reasoned name
struct IObjectHandlePolicyVtbl
{
    char pad000[0x38];
    unsigned __int64 (*GetHandleForObject)(void* aThis, unsigned int aFormType, TESObjectREFR* aObject);
};

struct IObjectHandlePolicy
{
    IObjectHandlePolicyVtbl* vtbl;
};

namespace GameScript
{
    // The object bind policy; only InitScripts is needed here.  src: reasoned name
    class ObjectBindPolicy
    {
    public:
        void InitScripts(unsigned __int64 aHandle);
    };
}

class GameVM
{
public:
    virtual BSEventNotifyControl ProcessEvent(TESInitScriptEvent const& arEvt, BSTEventSource<TESInitScriptEvent>* apSource);

    char pad008[0x70];                                // 0x08
    IVirtualMachine* pImpl;                           // 0x78
    char pad080[0x1d0];                               // 0x80
    GameScript::ObjectBindPolicy kObjectBindPolicy;   // 0x250
};

BSEventNotifyControl GameVM::ProcessEvent(TESInitScriptEvent const& arEvt, BSTEventSource<TESInitScriptEvent>*)
{
    IVirtualMachine* vm = pImpl;
    IObjectHandlePolicy* handlePolicy = (IObjectHandlePolicy*)vm->vtbl->GetObjectHandlePolicy(vm);
    unsigned __int64 handle = handlePolicy->vtbl->GetHandleForObject(handlePolicy,
        arEvt.hObjectInitialized->cFormType, arEvt.hObjectInitialized);
    kObjectBindPolicy.InitScripts(handle);
    return kContinue;
}
}   // namespace ns_GameVM_ProcessEvent_TESInitScriptEvent

// @f4 0x1413737a0  game/script/BGSGameVM.cpp:1530
namespace ns_GameVM_ProcessEvent_TESResolveNPCTemplatesEvent {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint64_t);
void GameScript_ObjectBindPolicy_ResolveNPCTemplate(uint64_t, uint64_t);

uint64_t GameVM_ProcessEvent_TESResolveNPCTemplatesEvent(int64_t self,uint32_t *arEvt)

{

  int64_t formByNumericID;

  uint64_t value2;

  formByNumericID = TESForm_GetFormByNumericID((uint64_t)(*arEvt));

  if ((formByNumericID != 0) && (*(char *)(formByNumericID + 0x1a) == '-')) {

    value2 = (*reinterpret_cast<const StoredCallback1*>((*(int64_t *)(self + 0x1a0) + 0x38)))((uint64_t)((int64_t *)(self + 0x1a0)), (uint64_t)(0x2d), (uint64_t)(formByNumericID));

    GameScript_ObjectBindPolicy_ResolveNPCTemplate((uint64_t)(self + 0x248),(uint64_t)(value2));

  }

  return Continue;

}
}   // namespace ns_GameVM_ProcessEvent_TESResolveNPCTemplatesEvent

// @f4 0x141373930  game/script/BGSGameVM.cpp:1600
namespace ns_GameVM_ForceReleaseObject {
void GameVM_UnregisterForAllEvents_uint64(char*, char*);
void GameScript_ObjectBindPolicy_HandleObjectDeletion(char*, char*);
void GameScript_CombatEventHandler_ForceReleaseObject(char*, char*);
void GameScript_DistanceEventHandler_ForceReleaseObject(char*, char*);
void GameScript_LOSEventHandler_ForceReleaseObject(char*, char*);
void GameScript_Profiler_UnregisterObjectForProfile(char*, char*);
extern char* BSTSingletonSDMBase_pinstanceS_DistanceEventHandler;
extern char* BSTSingletonSDMBase_pinstanceS_LOSEventHandler;
extern char* BSTSingletonSDMBase_pinstanceS_CombatEventHandler;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameVM_ForceReleaseObject(char* self, char* aObject)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x1E0));
    char* result2 = (*reinterpret_cast<char* (***)(char*)>((self + 0x1E0)))[6]((self + 0x1E0));
    if (aObject != result2) {
        GameVM_UnregisterForAllEvents_uint64(self, aObject);
        GameScript_ObjectBindPolicy_HandleObjectDeletion((self + 0x288), aObject);
        char* value5 = BSTSingletonSDMBase_pinstanceS_CombatEventHandler;
        GameScript_CombatEventHandler_ForceReleaseObject(value5, aObject);
        char* value7 = BSTSingletonSDMBase_pinstanceS_DistanceEventHandler;
        GameScript_DistanceEventHandler_ForceReleaseObject(value7, aObject);
        char* value9 = BSTSingletonSDMBase_pinstanceS_LOSEventHandler;
        GameScript_LOSEventHandler_ForceReleaseObject(value9, aObject);
        GameScript_Profiler_UnregisterObjectForProfile((self + 0x4F0), aObject);
    }
}
}   // namespace ns_GameVM_ForceReleaseObject

// @f4 0x1413739c0  game/script/BGSGameVM.cpp:1625
namespace ns_GameVM_StartSaveLoad {
struct ObjectBindPolicy
{
	char data[0x391];
};

struct GameVM
{
	char pad00[0x288];
	ObjectBindPolicy kObjectBindPolicy;
	unsigned char bSaveLoad;
    void StartSaveLoad();
};
void GameVM_FreezeAndWait(GameVM* apThis);
void GameScript_ObjectBindPolicy_StartSaveLoad(void* apThis);
void GameVM_UnregisterForAllGameEvents(GameVM* apThis);

void GameVM::StartSaveLoad()
{
	GameVM_FreezeAndWait(this);
	GameScript_ObjectBindPolicy_StartSaveLoad(&kObjectBindPolicy);
	bSaveLoad = 1;
	GameVM_UnregisterForAllGameEvents(this);
}
}   // namespace ns_GameVM_StartSaveLoad

// @f4 0x141373a00  game/script/BGSGameVM.cpp:1637
namespace ns_GameVM_EndSaveLoad {
struct IVMSaveLoadInterface
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
};

struct GameVM
{
    uint8_t unk000[0xb8];
    IVMSaveLoadInterface* pSaveLoadInterface;
    uint8_t unkC0[0x120];
    uint8_t unk1e0[0xa8];
    uint8_t unk288[0x370];
    BSSpinLock lock;
    uint8_t bFrozen;
    uint8_t unk601[0x18];
    uint8_t bSaveLoad;
    void EndSaveLoad();
};

void GameVM_RegisterForAllGameEvents(GameVM* object);
void GameScript_HandlePolicy_DropSaveLoadRemapData(void* sub);
void GameScript_ObjectBindPolicy_EndSaveLoad(void* sub);
void GameScript_HandlePolicy_UpdatePersistence(void* sub);

void GameVM::EndSaveLoad()
{
    IVMSaveLoadInterface* sub = pSaveLoadInterface;
    if (sub) {
        sub->unk30();
        sub = pSaveLoadInterface;
        sub->unk28();
    }

    GameVM_RegisterForAllGameEvents(this);
    bSaveLoad = 0;
    GameScript_HandlePolicy_DropSaveLoadRemapData(&unk1e0);
    GameScript_ObjectBindPolicy_EndSaveLoad(&unk288);
    GameScript_HandlePolicy_UpdatePersistence(&unk1e0);

    BSSpinLock* lock = &this->lock;
    lock->Lock(0);
    bFrozen = 0;
    if (lock)
        lock->Unlock();
}
}   // namespace ns_GameVM_EndSaveLoad

// @f4 0x141374150  game/script/BGSGameVM.cpp:1884
namespace ns_GameVM_DumpStackFrameToLog {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameVM_DumpStackFrameToLog(char* self, char* auiStackID, char* auiFrame)
{
    char* value1 = *reinterpret_cast<char**>((self + 0xC0));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        (*reinterpret_cast<void (***)(char*, char*, char*, uint32_t)>(value1))[2](value1, auiStackID, auiFrame, 0);
    }
}
}   // namespace ns_GameVM_DumpStackFrameToLog

// @f4 0x141374170  game/script/BGSGameVM.cpp:1899
namespace ns_GameVM_GetStackFrame {
// Interned-string helpers from BSSmallBlockAllocator/BSFixedString.
// src: BSFixedString
extern "C" void BSFixedString_ctor_char(void** self, const char* text);
extern "C" void BSFixedString_operator_assign(void** self, const void* other);

// An interned string: one pointer to a reference-counted block.  src: BSFixedString
struct BSFixedString {
    void* data;  // +0x00

    BSFixedString(const char* text)
    {
        BSFixedString_ctor_char(reinterpret_cast<void**>(this), text);
    }

    BSFixedString& operator=(const BSFixedString& other)
    {
        BSFixedString_operator_assign(reinterpret_cast<void**>(this), &other);
        return *this;
    }

    // Constructs an interned string in place.  src: BSFixedString ctor
    static void Construct(void** self, const char* text)
    {
        BSFixedString_ctor_char(self, text);
    }
};

// The handler stored on the owner; the dispatch is its fourth virtual.
// src: reasoned name
struct IVMDebugInterface {
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void GetStackFrame(int first, int second, int zero, BSFixedString* name);
};

// The owner of the handler.  src: reasoned name
struct GameVM {
    char pad00[0xC0];
    IVMDebugInterface* pDebugInterface;  // +0xC0
    void GetStackFrame(unsigned int first, unsigned int second, BSFixedString* name);
};

// Registers the static's destructor.  src: atexit
extern "C" char atexit_atonexit(void (*destroy)());

// The destructor thunk and the "." literal the static is built from.
// src: reasoned name
extern "C" void atexit_BSFixedString_QEmptyString_empty();
extern "C" char str_empty[];

// The lazily built static string and its guard.  src: reasoned name
extern "C" void* BSFixedString_QEmptyString_empty;
extern "C" uint32_t BSFixedString_QEmptyString_local_static_guard;

// Fills the caller's name from the static "." and forwards the request to the
// owner's handler.  src: reasoned name
void GameVM::GetStackFrame(unsigned int auiStackID, unsigned int auiFrame, BSFixedString* arsFrame)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString::Construct(&BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
    }

    *arsFrame = *reinterpret_cast<BSFixedString*>(&BSFixedString_QEmptyString_empty);

    IVMDebugInterface* handler = pDebugInterface;
    if (handler != NULL)
        handler->GetStackFrame(auiStackID, auiFrame, 0, arsFrame);
}
}   // namespace ns_GameVM_GetStackFrame

// @f4 0x141374210  game/script/BGSGameVM.cpp:1908
namespace ns_GameVM_DumpPersistenceInformationToLog {
struct BSFixedString
{
    uint64_t pData;
    uint64_t unk08;
};

extern void BSFixedString_ctor(BSFixedString* str);
extern void BSFixedString_dtor(BSFixedString* str);

struct LambdaCapture
{
    uint64_t arg;
    void* self;
};

struct CachedMessage
{
    const void* vtable;
    const void* data;
};

union ErrorOrCapture
{
    CachedMessage message;
    LambdaCapture capture;
};

union MessageOrString
{
    struct { uint64_t padding[1]; CachedMessage message; } first;
    uint64_t words[4];
};

extern void BSScript_ICachedErrorMessage_ctor(void* message);
extern void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, const void* message, int severity);
extern void BSScript_ICachedErrorMessage_dtor(void* message);

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_381c7b3e_vftable[];

struct IVirtualMachine
{
    virtual void unk00() = 0;
    virtual void SetLoader() = 0;
    virtual void SetLinkedCallback() = 0;
    virtual void Update() = 0;
    virtual void UpdateTasklets(float dt) = 0;
};

struct IVMDebugInterface
{
    virtual void unk00() = 0;
    virtual void DumpRunningStacksToLog() = 0;
    virtual void DumpStackFrameToLog() = 0;
    virtual void GetStackFrame() = 0;
    virtual void DumpPersistenceInformationToLog(const char* name, uint64_t arg) = 0;
};

struct HandlePolicy
{
    virtual void unk00() {}
    virtual void unk08() {}
    virtual void unk10() {}
    virtual void unk18() {}
    virtual void unk20() {}
    virtual void unk28() {}
    virtual uint64_t unk30() { return 0; }
};

struct ErrorLogger
{
    uint8_t unk00[0x10];
};

struct GameVM
{
    uint8_t unk00[0xb0];
    IVirtualMachine* tickObject;
    uint8_t unkB8[8];
    IVMDebugInterface* dumpObject;
    uint8_t unkC8[0x68];
    ErrorLogger logger;
    uint8_t unk140[0xa0];
    HandlePolicy stateObject;
    void DumpPersistenceInformationToLog(uint64_t arg);
};

extern float BSPrecisionTimer_fFrequencyMS;
extern float real_46ea6000;
extern const char str_error_VM_timed_out_while_waiting_to_free_2[];
extern const char str_empty_25[];

extern void GameVM_Freeze(GameVM* vm, bool freeze);
extern int64_t BSPrecisionTimer_GetTimer();
extern bool GameVM_IsCompletelyFrozen(const GameVM* vm);
extern void GameVM_Update(GameVM* vm, float dt);
extern const BSFixedString& BSFixedString_QEmptyString();

extern void GameScript_AnimCallbackMgr_DumpEventInformationToLog(void* obj, const char* name, uint64_t arg, const BSFixedString& str, const ErrorLogger& logger);
extern void GameScript_CombatEventHandler_DumpEventInformationToLog(void* obj, const char* name, uint64_t arg, const BSFixedString& str, void* extra);
extern void GameScript_CustomEventHandler_DumpPersistenceInformationToLog(void* obj, const char* name, uint64_t arg, const ErrorLogger& logger);
extern void GameScript_DistanceEventHandler_DumpEventInformationToLog(void* obj, const char* name, uint64_t arg, const BSFixedString& str, const ErrorLogger& logger);
extern void GameScript_InventoryEventHandler_DumpEventInformationToLog(void* obj, const char* name, uint64_t arg, const BSFixedString& str, const ErrorLogger& logger);
extern void GameScript_LOSEventHandler_DumpEventInformationToLog(void* obj, const char* name, uint64_t arg, const BSFixedString& str, const ErrorLogger& logger);
extern void GameScript_MenuEventHandler_DumpEventInformationToLog(void* obj, const char* name, uint64_t arg, const BSFixedString& str, const ErrorLogger& logger);
extern void GameScript_SleepEventHandler_DumpEventInformationToLog(void* obj, const char* name, uint64_t arg, const BSFixedString& str, const ErrorLogger& logger);
extern void GameScript_TeleportEventHandler_DumpEventInformationToLog(void* obj, const char* name, uint64_t arg, const BSFixedString& str, const ErrorLogger& logger);
extern void GameScript_TimerEventHandler_DumpEventInformationToLog(void* obj, const char* name, uint64_t arg, const BSFixedString& str, const ErrorLogger& logger);
extern void GameScript_TrackedStatsEventHandler_DumpEventInformationToLog(void* obj, const char* name, uint64_t arg, const BSFixedString& str, const ErrorLogger& logger);
extern void GameScript_WaitEventHandler_DumpEventInformationToLog(void* obj, const char* name, uint64_t arg, const BSFixedString& str, const ErrorLogger& logger);

extern void* BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr;
extern void* BSTSingletonSDMBase_pinstanceS_CombatEventHandler;
extern void* BSTSingletonSDMBase_pinstanceS_CustomEventHandler;
extern void* BSTSingletonSDMBase_pinstanceS_DistanceEventHandler;
extern void* BSTSingletonSDMBase_pinstanceS_InventoryEventHandler;
extern void* BSTSingletonSDMBase_pinstanceS_LOSEventHandler;
extern void* BSTSingletonSDMBase_pinstanceS_MenuEventHandler;
extern void* BSTSingletonSDMBase_pinstanceS_SleepEventHandler;
extern void* BSTSingletonSDMBase_pinstanceS_TeleportEventHandler;
extern void* BSTSingletonSDMBase_pinstanceS_TimerEventHandler;
extern void* BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler;
extern void* BSTSingletonSDMBase_pinstanceS_WaitEventHandler;

void GameVM::DumpPersistenceInformationToLog(uint64_t aObject)
{
    if (aObject == stateObject.unk30())
        return;
    if (!dumpObject)
        return;

    ErrorOrCapture errorOrCapture;
    GameVM_Freeze(this, true);
    int64_t startTime = BSPrecisionTimer_GetTimer();
    int64_t timeout = (int64_t)(real_46ea6000 * BSPrecisionTimer_fFrequencyMS);
    bool timedOut = false;

    if (!GameVM_IsCompletelyFrozen(this))
    {
        do
        {
            if (timedOut)
                break;
            GameVM_Update(this, 0.0f);
            tickObject->UpdateTasklets(0.0f);
            if (BSPrecisionTimer_GetTimer() - startTime > timeout)
            {
                BSFixedString str;
                BSScript_ICachedErrorMessage_ctor(&errorOrCapture.message);
                errorOrCapture.message.vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
                errorOrCapture.message.data = str_error_VM_timed_out_while_waiting_to_free_2;
                BSFixedString_ctor(&str);
                BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&logger, &errorOrCapture.message, 2);
                BSFixedString_dtor(&str);
                BSScript_ICachedErrorMessage_dtor(&errorOrCapture.message);
                timedOut = true;
            }
        } while (!GameVM_IsCompletelyFrozen(this));
        if (timedOut)
            goto skipDumps;
    }

    {
        MessageOrString mos;
        errorOrCapture.capture.arg = aObject;
        errorOrCapture.capture.self = this;
        BSScript_ICachedErrorMessage_ctor(&mos.first.message);
        mos.first.message.vtable = BSScript_Internal_CachedErrorMessageImpl_lambda_381c7b3e_vftable;
        mos.first.message.data = &errorOrCapture.capture;
        BSFixedString_ctor((BSFixedString*)&mos.words[3]);
        BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&logger, &mos.first.message, 0);
        BSFixedString_dtor((BSFixedString*)&mos.words[3]);
        BSScript_ICachedErrorMessage_dtor(&mos.first.message);
    }

    dumpObject->DumpPersistenceInformationToLog(str_empty_25, aObject);
    void* animMgr = BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr;
    GameScript_AnimCallbackMgr_DumpEventInformationToLog(animMgr, str_empty_25, aObject, BSFixedString_QEmptyString(), logger);
    void* tick = tickObject;
    void* mgr1 = BSTSingletonSDMBase_pinstanceS_CombatEventHandler;
    GameScript_CombatEventHandler_DumpEventInformationToLog(mgr1, str_empty_25, aObject, BSFixedString_QEmptyString(), tick);
    GameScript_CustomEventHandler_DumpPersistenceInformationToLog(BSTSingletonSDMBase_pinstanceS_CustomEventHandler, str_empty_25, aObject, logger);
    void* mgr3 = BSTSingletonSDMBase_pinstanceS_DistanceEventHandler;
    GameScript_DistanceEventHandler_DumpEventInformationToLog(mgr3, str_empty_25, aObject, BSFixedString_QEmptyString(), logger);
    void* mgr4 = BSTSingletonSDMBase_pinstanceS_InventoryEventHandler;
    GameScript_InventoryEventHandler_DumpEventInformationToLog(mgr4, str_empty_25, aObject, BSFixedString_QEmptyString(), logger);
    void* mgr5 = BSTSingletonSDMBase_pinstanceS_LOSEventHandler;
    GameScript_LOSEventHandler_DumpEventInformationToLog(mgr5, str_empty_25, aObject, BSFixedString_QEmptyString(), logger);
    void* mgr6 = BSTSingletonSDMBase_pinstanceS_MenuEventHandler;
    GameScript_MenuEventHandler_DumpEventInformationToLog(mgr6, str_empty_25, aObject, BSFixedString_QEmptyString(), logger);
    void* mgr7 = BSTSingletonSDMBase_pinstanceS_SleepEventHandler;
    GameScript_SleepEventHandler_DumpEventInformationToLog(mgr7, str_empty_25, aObject, BSFixedString_QEmptyString(), logger);
    void* mgr8 = BSTSingletonSDMBase_pinstanceS_TeleportEventHandler;
    GameScript_TeleportEventHandler_DumpEventInformationToLog(mgr8, str_empty_25, aObject, BSFixedString_QEmptyString(), logger);
    void* mgr9 = BSTSingletonSDMBase_pinstanceS_TimerEventHandler;
    GameScript_TimerEventHandler_DumpEventInformationToLog(mgr9, str_empty_25, aObject, BSFixedString_QEmptyString(), logger);
    void* mgr10 = BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler;
    GameScript_TrackedStatsEventHandler_DumpEventInformationToLog(mgr10, str_empty_25, aObject, BSFixedString_QEmptyString(), logger);
    void* mgr11 = BSTSingletonSDMBase_pinstanceS_WaitEventHandler;
    GameScript_WaitEventHandler_DumpEventInformationToLog(mgr11, str_empty_25, aObject, BSFixedString_QEmptyString(), logger);

skipDumps:
    GameVM_Freeze(this, false);
}
}   // namespace ns_GameVM_DumpPersistenceInformationToLog

// @f4 0x141374820  game/script/BGSGameVM.cpp:2019
namespace ns_GameVM_GetProfiler {
extern uint8_t bVMEnableProfiling_uValue_str;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* GameVM_GetProfiler(char* self)
{
    uint8_t value1 = bVMEnableProfiling_uValue_str;
    if (value1 != 0) {
        return (self + 0x4F0);
    }
    return 0;
}
}   // namespace ns_GameVM_GetProfiler

// @f4 0x141374da0  game/script/BGSGameVM.cpp:2142
namespace ns_GameVM_ReloadAllFoundScripts {
struct Request;
void BSTScatterTableBase_dtor_BSFixedString_BSTSetKeyValuePolicy(void* member) throw();
void* BSTSingletonImplicit_ScriptFoundCallback_QInstance() throw();
void ScriptFoundCallback_SwapScriptSet(void* source, Request* request) throw();

extern const int BSTScatterTableKernel_deadbeef_BSFixedString_BSTSetKeyValuePolicy;
extern __declspec(thread) int etMemContextS;

// The part of a request that owns something and is released with it.
struct RequestDetails {
    RequestDetails() throw() : count(0), limit(0), extra(0), source(&BSTScatterTableKernel_deadbeef_BSFixedString_BSTSetKeyValuePolicy), tail(0) {}
    ~RequestDetails() throw() { BSTScatterTableBase_dtor_BSFixedString_BSTSetKeyValuePolicy(this); }

    uint32_t GetCount() const throw() { return count; }
    uint32_t GetLimit() const throw() { return limit; }

    uint32_t unk00;
    uint32_t count;
    uint32_t limit;
    uint32_t extra;
    const void* source;
    uint64_t unk18;
    uint64_t tail;
};

static bool Same(const uint32_t& a, const uint32_t& b) throw() { return a == b; }
static bool Differ(const uint32_t& a, const uint32_t& b) throw() { return a != b; }

struct Request {
    void* unk00;
    RequestDetails details;
};

// Switches the thread's mode for as long as it lives.
struct ModeScope {
    ModeScope(int mode) throw() : saved(etMemContextS) { etMemContextS = mode; }
    ~ModeScope() throw() { etMemContextS = saved; }

    int saved;
};

struct GameVM {
    void GameVM_ReloadAllFoundScripts() throw();
};

void GameVM_ReloadScripts(GameVM* worker, Request* request, void* a, void* b, void* c) throw();

// Fills a request from the shared source, with the thread's mode set to 0x12 meanwhile, and runs it when it asks for anything.
void GameVM::GameVM_ReloadAllFoundScripts() throw()
{
    ModeScope scope(0x12);
    Request kscriptList;
    ScriptFoundCallback_SwapScriptSet(BSTSingletonImplicit_ScriptFoundCallback_QInstance(), &kscriptList);
    if (kscriptList.details.count - kscriptList.details.limit != 0) {
        GameVM_ReloadScripts(this, &kscriptList, 0, 0, 0);
    }
}
}   // namespace ns_GameVM_ReloadAllFoundScripts

// @f4 0x141374e60  game/script/BGSGameVM.cpp:2156
namespace ns_GameVM_GetCurrentVMTime {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct GameVM {
    uint8_t unk00[0x604];
    BSSpinLock lock;
    uint32_t uiCurrentTime;
    uint32_t GetCurrentVMTime();
};

uint32_t GameVM::GetCurrentVMTime() {
    LockGuard guard(&lock);
    return uiCurrentTime;
}
}   // namespace ns_GameVM_GetCurrentVMTime

// @f4 0x141374ed0  game/script/BGSGameVM.cpp:2164
namespace ns_GameVM_GetCurrentVMMenuModeTime {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct GameVM {
    uint8_t unk00[0x604];
    BSSpinLock lock;
    uint32_t uiCurrentTime;
    uint32_t uiCurrentMenuModeTime;
    uint32_t GetCurrentVMMenuModeTime();
};

uint32_t GameVM::GetCurrentVMMenuModeTime() {
    LockGuard guard(&lock);
    return uiCurrentMenuModeTime;
}
}   // namespace ns_GameVM_GetCurrentVMMenuModeTime

// @f4 0x141374f40  game/script/BGSGameVM.cpp:2172
namespace ns_GameVM_GetCurrentVMGameTime {

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);

struct LockScope
{
    BSSpinLock* lock;

    void Enter(BSSpinLock* acquired)
    {
        lock = acquired;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
            lock->Unlock();
    }
};

struct GameVM
{
    uint8_t stateHeader[0x604];
    BSSpinLock kVMTimeLock;
    uint32_t uiCurrentTime;
    uint32_t uiCurrentMenuModeTime;
    uint32_t uiCurrentGameTime;
    uint32_t GetCurrentVMGameTime();
};

uint32_t GameVM::GetCurrentVMGameTime()
{
    LockScope scope;
    scope.Enter(&kVMTimeLock);
    const uint32_t state = uiCurrentGameTime;
    scope.Leave();
    return state;
}
}   // namespace ns_GameVM_GetCurrentVMGameTime

// @f4 0x141374fb0  game/script/BGSGameVM.cpp:2222
namespace ns_GameVM_SendEventToObjectAndRelated {
struct GameVM;
struct Arg5;
class IStackCallbackFunctor;
class IVirtualMachine;

struct GameVM
{
	char pad00[0xb0];
	IVirtualMachine* pImpl;
    unsigned __int64 SendEventToObjectAndRelated(unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, Arg5* apArg5);
};

struct Arg5
{
	IStackCallbackFunctor* p0;
};

class IStackCallbackFunctor
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual unsigned __int64 V4();
};

class IVirtualMachine
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, Arg5*);
};

unsigned __int64 GameVM_SendEventToRelated(GameVM*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, Arg5*);

unsigned __int64 GameVM::SendEventToObjectAndRelated(unsigned __int64 ahObject, unsigned __int64 asEventName, unsigned __int64 aArgs, unsigned __int64 aFilter, Arg5* apCallback)
{
	IStackCallbackFunctor* v0 = apCallback->p0;
	if (v0)
	{
	v0->V3();
	}
	pImpl->V43(ahObject, asEventName, aArgs, aFilter, apCallback);
	unsigned __int64 sendEventToRelated = GameVM_SendEventToRelated(this, ahObject, asEventName, aArgs, aFilter, apCallback);
	IStackCallbackFunctor* v1 = apCallback->p0;
	unsigned __int64 v2;
	v2 = sendEventToRelated;
	if (v1)
	{
	unsigned __int64 r3 = v1->V4();
	v2 = r3;
	}
	return v2;
}
}   // namespace ns_GameVM_SendEventToObjectAndRelated

// @f4 0x141375060  game/script/BGSGameVM.cpp:2245
namespace ns_GameVM_SendEventToRelated {
namespace BSScript {
class Object;
class Variable;
class IStackCallbackFunctor {
public:
  virtual ~IStackCallbackFunctor() throw();
  virtual void operator()(BSScript::Variable);
  virtual bool CanSave() const;
  virtual void BeginMultiDispatch();
  virtual void EndMultiDispatch();
  long refCount;
};
} // namespace BSScript
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T> class BSScrapArray;
template <class F> class BSTThreadScrapFunction;
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>
    ScriptObject;
typedef BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable> &)>
    EventArgs;
typedef BSTThreadScrapFunction<bool(const ScriptObject &)> EventFilter;
template <>
class BSTSmartPointer<BSScript::IStackCallbackFunctor,
                      BSTSmartPointerIntrusiveRefCount> {
public:
  BSScript::IStackCallbackFunctor *pPtr;
  BSTSmartPointer(const BSTSmartPointer &rhs) : pPtr(rhs.pPtr) {
    if (pPtr)
      _InterlockedIncrement(&pPtr->refCount);
  }
  ~BSTSmartPointer() {
    BSScript::IStackCallbackFunctor *callback = pPtr;
    if (callback && !_InterlockedDecrement(&callback->refCount))
      delete callback;
  }
};
typedef BSTSmartPointer<BSScript::IStackCallbackFunctor,
                        BSTSmartPointerIntrusiveRefCount>
    CallbackPtr;
class HandlePolicy {
public:
  struct Methods {
    void *handleQueries[12];
    TESObjectREFR *(*GetObjectForHandle)(HandlePolicy *, unsigned, uint64_t);
  } *methods;
  TESObjectREFR *resolve(uint64_t handle) {
    return methods->GetObjectForHandle(this, 64, handle);
  }
};
namespace BSScript {
class IVirtualMachine {
public:
  struct Methods {
    void *scriptOperations[51];
    HandlePolicy *(*GetObjectHandlePolicy)(IVirtualMachine *);
  } *methods;
  HandlePolicy *policy() { return methods->GetObjectHandlePolicy(this); }
};
} // namespace BSScript
extern bool TESObjectREFR_HasAlias(const TESObjectREFR *) throw();
extern void BSFixedString_ctor_2(BSFixedString *, const BSFixedString &) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS) { etMemContextS = 18; }
  ~MemoryContext() { etMemContextS = previous; }
};
struct EventName : BSFixedString {
  EventName(const BSFixedString &name) { BSFixedString_ctor_2(this, name); }
  ~EventName() { BSFixedString_dtor(this); }
};
class IAliasFunctor {
public:
  virtual int operator()(const BGSRefAlias &) = 0;
};
extern void TESObjectREFR_ForEachAlias(TESObjectREFR *, IAliasFunctor *) throw();
namespace {
class EventRelayFunctor : public IAliasFunctor {
public:
  virtual int operator()(const BGSRefAlias &);
  EventName name;
  const EventArgs &args;
  TESObjectREFR *source;
  BSScript::IVirtualMachine *vm;
  const EventFilter &filter;
  CallbackPtr callback;
  EventRelayFunctor(const BSFixedString &n, const EventArgs &a,
                    TESObjectREFR *s, BSScript::IVirtualMachine *v,
                    const EventFilter &f, const CallbackPtr &c)
      : name(n), args(a), source(s), vm(v), filter(f), callback(c) {}
};
class EffectEventRelayFunctor {
public:
  EventName name;
  const EventArgs &args;
  BSScript::IVirtualMachine *vm;
  const EventFilter &filter;
  CallbackPtr callback;
  EffectEventRelayFunctor(const BSFixedString &n, const EventArgs &a,
                          BSScript::IVirtualMachine *v, const EventFilter &f,
                          const CallbackPtr &c)
      : name(n), args(a), vm(v), filter(f), callback(c) {}
};
} // namespace
struct ActiveEffectList {
  BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>,
           BSTArrayHeapAllocator>
      entries;
  unsigned char iterating;
};
// The magic target returns its active effect list through this interface.
struct EffectAccess {
  struct Methods {
    void *targetOperations[7];
    ActiveEffectList *(*GetActiveEffectList)(EffectAccess *);
  } *methods;
  ActiveEffectList *effects() { return methods->GetActiveEffectList(this); }
};
extern int BSTArray_ForEach_EffectEventRelayFunctor(ActiveEffectList *, EffectEventRelayFunctor &) throw();
class GameVM {
public:
  char eventSources[176];
  BSScript::IVirtualMachine *pImpl;
  void SendEventToRelated(uint64_t, const BSFixedString &, const EventArgs &,
                          const EventFilter &, const CallbackPtr &) const
      throw();
};
// src: PC_PDB_2019 0x141375060
void GameVM::SendEventToRelated(uint64_t ahObject,
                                const BSFixedString &asEventName,
                                const EventArgs &aArgs,
                                const EventFilter &aFilter,
                                const CallbackPtr &apCallback) const throw() {
  if (apCallback.pPtr)
    apCallback.pPtr->BeginMultiDispatch();
  TESObjectREFR *ref = pImpl->policy()->resolve(ahObject);
  if (ref) {
    if (TESObjectREFR_HasAlias(ref)) {
      MemoryContext context;
      EventRelayFunctor functor(asEventName, aArgs, ref, pImpl, aFilter,
                                apCallback);
      TESObjectREFR_ForEachAlias(ref, &functor);
    }
    Actor *actor = ref->cFormType == 65 ? static_cast<Actor *>(ref) : 0;
    if (actor) {
      EffectEventRelayFunctor functor(asEventName, aArgs, pImpl, aFilter,
                                      apCallback);
      EffectAccess *target =
          reinterpret_cast<EffectAccess *>(static_cast<MagicTarget *>(actor));
      ActiveEffectList *effects = target->effects();
      if (effects) {
        ++effects->iterating;
        BSTArray_ForEach_EffectEventRelayFunctor(effects, functor);
        --effects->iterating;
      }
    }
  }
  if (apCallback.pPtr)
    apCallback.pPtr->EndMultiDispatch();
}
}   // namespace ns_GameVM_SendEventToRelated

// @f4 0x141375610  game/script/BGSGameVM.cpp:2348
#pragma push_macro("BS_NOVTABLE")
namespace ns_GameVM_SetQuestStage {
// the engine's interfaces have no vftable of their own
#define BS_NOVTABLE __declspec(novtable)


template <class T>
class BSTThreadScrapSTLAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };

    BSTThreadScrapSTLAllocator() {}
    template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
    ~BSTThreadScrapSTLAllocator() {}

    pointer allocate(size_type n) { return (pointer)MemoryManager::Instance().GetThreadScrapHeap()->Allocate(n * sizeof(T), 8); }
    void deallocate(pointer p, size_type n);
    template <class U> void destroy(U* p) { p->~U(); }
    size_type max_size() const { return (size_t)-1 / sizeof(T); }
};

template <>
class BSTThreadScrapSTLAllocator<void>
{
public:
    typedef void value_type;
    typedef void* pointer;
    typedef const void* const_pointer;
    template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };

    BSTThreadScrapSTLAllocator() {}
    template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
};

template <class F>
class BSTThreadScrapFunction : public std::function<F>
{
public:
    BSTThreadScrapFunction() {}
    template <class T>
    BSTThreadScrapFunction(T&& aFunctor) : std::function<F>(std::forward<T>(aFunctor), BSTThreadScrapSTLAllocator<void>())
    {
    }
};

template <class T>
class BSScrapArray;

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { apObject->IncRef(); }
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    T* operator->() const { return pObject; }

    BSTSmartPointer& operator=(T* apObject)
    {
        BSTSmartPointer kTemp(apObject);
        if (pObject != kTemp.pObject)
        {
            T* pTemp = pObject;
            pObject = kTemp.pObject;
            kTemp.pObject = pTemp;
        }
        return *this;
    }

    BSTSmartPointer(const BSTSmartPointer& arRhs) : pObject(arRhs.pObject)
    {
        if (arRhs.pObject)
            RefManager::Acquire(arRhs.pObject);
    }
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            RefManager::Acquire(pObject);
    }
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p)
            RefManager::Release(p);
    }

    T* pObject;
};

// an intrusive reference count
class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    uint32_t IncRef() { return _InterlockedIncrement(&uiRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&uiRefCount); }

    uint32_t uiRefCount;    // +0x00
};

namespace BSScript
{
    class Variable;

    // the callback of a stack: interface
    class BS_NOVTABLE IStackCallbackFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IStackCallbackFunctor();

        static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    };

    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone = 0
        };

        TypeInfo() : uiData(0) { SetRawType(kNone); }
        void SetRawType(RawType aeType) { *reinterpret_cast<uint32_t*>(&uiData) = aeType; }

        uint64_t uiData;
    };

    class Variable
    {
    public:
        Variable() : uiValue(0) {}

        TypeInfo kType;     // +0x00
        uint64_t uiValue;   // +0x08
    };

    namespace ErrorLogger
    {
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };
    }

    // an error message built only when it is shown
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
    };

    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual void Unk09();
        virtual void Unk0A();
        virtual void Unk0B();
        virtual void Unk0C();
        virtual void Unk0D();
        virtual void Unk0E();
        virtual void Unk0F();
        virtual void Unk10();
        virtual void Unk11();
        virtual void Unk12();
        virtual void Unk13();
        virtual void Unk14();
        virtual void Unk15();
        virtual void Unk16();
        virtual void Unk17();
        virtual void Unk18();
        virtual void Unk19();
        virtual void Unk1A();
        virtual void Unk1B();
        virtual void Unk1C();
        virtual void Unk1D();
        virtual void Unk1E();
        virtual void Unk1F();
        virtual void Unk20();
        virtual void Unk21();
        virtual void Unk22();
        virtual void Unk23();
        virtual void Unk24();
        virtual void Unk25();
        virtual void Unk26();
        virtual void Unk27();
        virtual void Unk28();
        virtual void Unk29();
        virtual void Unk2A();
        virtual void Unk2B();
        virtual bool DispatchStaticCall(const BSFixedString& arClassName, const BSFixedString& arFunctionName, const BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)>& arArgs, const BSTSmartPointer<IStackCallbackFunctor>& arCallback);    // 0x2c
        virtual void Unk2D();
        virtual void Unk2E();
        virtual void Unk2F();
        virtual void Unk30();
        virtual void Unk31();
        virtual void Unk32();
        virtual void Unk33();
        virtual void Unk34();
        virtual void Unk35();
        virtual void Unk36();
        virtual void Unk37();
        virtual void Unk38();
        virtual void Unk39();
        virtual void Unk3A();
        virtual void Unk3B();
        virtual void PostError(const ICachedErrorMessage& arMessage, uint32_t auiStackID, ErrorLogger::Severity aeSeverity);    // 0x3c
    };
}

// a spin lock as the callback adapters build it
struct CallbackLock
{
    CallbackLock() : uiOwningThread(0), uiLockCount(0) {}

    uint32_t uiOwningThread;
    volatile uint32_t uiLockCount;
};


namespace REFREventCallbacks
{
    // a reference's event callback
    class IEventCallback : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IEventCallback();
    };
}

class TESQuest;

// the per-thread memory context id
extern __declspec(thread) uint32_t etMemContextS;

// sets the thread's memory context for a scope
struct MemoryContextScope
{
    explicit MemoryContextScope(uint32_t auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiSaved; }

    uint32_t uiSaved;
};

namespace
{
    // BaseCallbackAdapter: keeps the call's result
    class BaseCallbackAdapter : public BSScript::IStackCallbackFunctor
    {
    public:
        BaseCallbackAdapter() : uiState(0) {}
        virtual ~BaseCallbackAdapter();

        CallbackLock kLock;                 // +0x10
        uint32_t uiState;                   // +0x18
        BSScript::Variable kResult;         // +0x20
    };

    // EventCallbackAdapter: hands the result to a reference's event callback
    class EventCallbackAdapter : public BaseCallbackAdapter
    {
    public:
        explicit EventCallbackAdapter(const BSTSmartPointer<REFREventCallbacks::IEventCallback>& arspCallback) : spCallback(arspCallback) {}
        virtual ~EventCallbackAdapter();

        BSTSmartPointer<REFREventCallbacks::IEventCallback> spCallback;    // +0x30
    };
}

class GameVM
{
public:
    void SetQuestStage(const TESQuest* apQuest, uint16_t aStageToSet, const BSTSmartPointer<REFREventCallbacks::IEventCallback>& aspCallback, const BSTThreadScrapFunction<void(BSFixedString&)>& aLogFunctor);

private:
    void SetQuestStageImpl(const TESQuest* apQuest, uint16_t aStageToSet, BSTSmartPointer<BSScript::IStackCallbackFunctor>& aspCallback, const BSTThreadScrapFunction<void(BSFixedString&)>& aLogFunctor);
};

// src: PC_PDB_2019 0x141375610
void GameVM::SetQuestStage(const TESQuest* apQuest, uint16_t aStageToSet, const BSTSmartPointer<REFREventCallbacks::IEventCallback>& aspCallback, const BSTThreadScrapFunction<void(BSFixedString&)>& aQuestSetterName) throw()
{
    MemoryContextScope kContext(0x12);
    BSTSmartPointer<BSScript::IStackCallbackFunctor> spcallbackAdapter;
    if (aspCallback.pObject)
        spcallbackAdapter = new EventCallbackAdapter(aspCallback);
    SetQuestStageImpl(apQuest, aStageToSet, spcallbackAdapter, aQuestSetterName);
}
}   // namespace ns_GameVM_SetQuestStage
#pragma pop_macro("BS_NOVTABLE")

// @f4 0x141375790  game/script/BGSGameVM.cpp:2366
#pragma push_macro("BS_NOVTABLE")
namespace ns_GameVM_CallGlobalFunctionLatent {
// the engine's interfaces have no vftable of their own
#define BS_NOVTABLE __declspec(novtable)


class BSFixedString;

template <class T>
class BSTThreadScrapSTLAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };

    BSTThreadScrapSTLAllocator() {}
    template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
    ~BSTThreadScrapSTLAllocator() {}

    pointer allocate(size_type n) { return (pointer)MemoryManager::Instance().GetThreadScrapHeap()->Allocate(n * sizeof(T), 8); }
    void deallocate(pointer p, size_type n);
    template <class U> void destroy(U* p) { p->~U(); }
    size_type max_size() const { return (size_t)-1 / sizeof(T); }
};

template <>
class BSTThreadScrapSTLAllocator<void>
{
public:
    typedef void value_type;
    typedef void* pointer;
    typedef const void* const_pointer;
    template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };

    BSTThreadScrapSTLAllocator() {}
    template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
};

template <class F>
class BSTThreadScrapFunction : public std::function<F>
{
public:
    BSTThreadScrapFunction() {}
    template <class T>
    BSTThreadScrapFunction(T&& aFunctor) : std::function<F>(std::forward<T>(aFunctor), BSTThreadScrapSTLAllocator<void>())
    {
    }
};

template <class T>
class BSScrapArray;

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { apObject->IncRef(); }
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    T* operator->() const { return pObject; }

    BSTSmartPointer(const BSTSmartPointer& arRhs) : pObject(arRhs.pObject)
    {
        if (arRhs.pObject)
            RefManager::Acquire(arRhs.pObject);
    }
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            RefManager::Acquire(pObject);
    }
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p)
            RefManager::Release(p);
    }

    T* pObject;
};

// an intrusive reference count
class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    uint32_t IncRef() { return _InterlockedIncrement(&uiRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&uiRefCount); }

    uint32_t uiRefCount;    // +0x00
};

namespace BSScript
{
    class Variable;

    // the callback of a stack: interface
    class BS_NOVTABLE IStackCallbackFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IStackCallbackFunctor();

        static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    };

    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone = 0
        };

        TypeInfo() : uiData(0) { SetRawType(kNone); }
        void SetRawType(RawType aeType) { *reinterpret_cast<uint32_t*>(&uiData) = aeType; }

        uint64_t uiData;
    };

    class Variable
    {
    public:
        Variable() : uiValue(0) {}

        TypeInfo kType;     // +0x00
        uint64_t uiValue;   // +0x08
    };

    namespace ErrorLogger
    {
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };
    }

    // an error message built only when it is shown
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
    };

    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual void Unk09();
        virtual void Unk0A();
        virtual void Unk0B();
        virtual void Unk0C();
        virtual void Unk0D();
        virtual void Unk0E();
        virtual void Unk0F();
        virtual void Unk10();
        virtual void Unk11();
        virtual void Unk12();
        virtual void Unk13();
        virtual void Unk14();
        virtual void Unk15();
        virtual void Unk16();
        virtual void Unk17();
        virtual void Unk18();
        virtual void Unk19();
        virtual void Unk1A();
        virtual void Unk1B();
        virtual void Unk1C();
        virtual void Unk1D();
        virtual void Unk1E();
        virtual void Unk1F();
        virtual void Unk20();
        virtual void Unk21();
        virtual void Unk22();
        virtual void Unk23();
        virtual void Unk24();
        virtual void Unk25();
        virtual void Unk26();
        virtual void Unk27();
        virtual void Unk28();
        virtual void Unk29();
        virtual void Unk2A();
        virtual void Unk2B();
        virtual bool DispatchStaticCall(const BSFixedString& arClassName, const BSFixedString& arFunctionName, const BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)>& arArgs, const BSTSmartPointer<IStackCallbackFunctor>& arCallback);    // 0x2c
        virtual void Unk2D();
        virtual void Unk2E();
        virtual void Unk2F();
        virtual void Unk30();
        virtual void Unk31();
        virtual void Unk32();
        virtual void Unk33();
        virtual void Unk34();
        virtual void Unk35();
        virtual void Unk36();
        virtual void Unk37();
        virtual void Unk38();
        virtual void Unk39();
        virtual void Unk3A();
        virtual void Unk3B();
        virtual void PostError(const ICachedErrorMessage& arMessage, uint32_t auiStackID, ErrorLogger::Severity aeSeverity);    // 0x3c
    };
}

// a spin lock as the callback adapters build it
struct CallbackLock
{
    CallbackLock() : uiOwningThread(0), uiLockCount(0) {}

    uint32_t uiOwningThread;
    volatile uint32_t uiLockCount;
};

// vftable of the CachedErrorMessageImpl holding the error lambda
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_4483c9eb_vftable[];

namespace
{
    // BaseCallbackAdapter: keeps the call's result
    class BaseCallbackAdapter : public BSScript::IStackCallbackFunctor
    {
    public:
        BaseCallbackAdapter() : uiState(0) {}
        virtual ~BaseCallbackAdapter();

        CallbackLock kLock;                 // +0x10
        uint32_t uiState;                   // +0x18
        BSScript::Variable kResult;         // +0x20
    };

    // LatentCallback: returns the result to the latent stack
    class LatentCallback : public BaseCallbackAdapter
    {
    public:
        LatentCallback(const BSTSmartPointer<BSScript::IVirtualMachine>& arpVM, uint32_t auiStackID) : pVM(arpVM), uiStackID(auiStackID), bLatent(true) {}
        virtual ~LatentCallback();

        BSTSmartPointer<BSScript::IVirtualMachine> pVM;    // +0x30
        uint32_t uiStackID;                                 // +0x38
        bool bLatent;                                       // +0x3c
    };
}

// the error message lambda: captures the script and function names
struct CallGlobalErrorLambda
{
    CallGlobalErrorLambda(const BSFixedString& arScriptName, const BSFixedString& arFuncName) : rScriptName(arScriptName), rFuncName(arFuncName) {}

    const BSFixedString& rScriptName;
    const BSFixedString& rFuncName;
};

namespace BSScript
{
    namespace Internal
    {
        // the ICachedErrorMessage whose vftable is set by hand
        class __declspec(novtable) CachedErrorMessageBase : public ICachedErrorMessage
        {
        protected:
            explicit CachedErrorMessageBase(const void* const* apVftable) { *(const void* const**)this = apVftable; }
        };

        // CachedErrorMessageImpl<lambda>: builds the message with the lambda
        class __declspec(novtable) CallGlobalErrorMessage : public CachedErrorMessageBase
        {
        public:
            explicit CallGlobalErrorMessage(const CallGlobalErrorLambda& arFunctor) : CachedErrorMessageBase(BSScript_Internal_CachedErrorMessageImpl_lambda_4483c9eb_vftable), rFunctor(arFunctor) {}

            virtual void GetErrorMsg(BSFixedString& arMessage) const;

            const CallGlobalErrorLambda& rFunctor;    // +0x08
            BSFixedString sMessage;                   // +0x10
        };
    }
}

class GameVM
{
public:
    void CallGlobalFunctionLatent(const BSFixedString& aScriptName, const BSFixedString& aFuncName, const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& aArgs, uint32_t auiStackID);

    uint64_t uiUnk00;    // +0x00
    uint64_t uiUnk08;    // +0x08
    uint64_t uiUnk10;    // +0x10
    uint64_t uiUnk18;    // +0x18
    uint64_t uiUnk20;    // +0x20
    uint64_t uiUnk28;    // +0x28
    uint64_t uiUnk30;    // +0x30
    uint64_t uiUnk38;    // +0x38
    uint64_t uiUnk40;    // +0x40
    uint64_t uiUnk48;    // +0x48
    uint64_t uiUnk50;    // +0x50
    uint64_t uiUnk58;    // +0x58
    uint64_t uiUnk60;    // +0x60
    uint64_t uiUnk68;    // +0x68
    uint64_t uiUnk70;    // +0x70
    uint64_t uiUnk78;    // +0x78
    uint64_t uiUnk80;    // +0x80
    uint64_t uiUnk88;    // +0x88
    uint64_t uiUnk90;    // +0x90
    uint64_t uiUnk98;    // +0x98
    uint64_t uiUnkA0;    // +0xa0
    uint64_t uiUnkA8;    // +0xa8
    BSTSmartPointer<BSScript::IVirtualMachine> pImpl;    // +0xb0
};

// src: PC_PDB_2019 0x141375790
void GameVM::CallGlobalFunctionLatent(const BSFixedString& aScriptName, const BSFixedString& aFuncName, const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& aArgs, uint32_t auiStackID) throw()
{
    if (!pImpl->DispatchStaticCall(aScriptName, aFuncName, aArgs, BSTSmartPointer<BSScript::IStackCallbackFunctor>(new LatentCallback(pImpl, auiStackID))))
        pImpl->PostError(BSScript::Internal::CallGlobalErrorMessage(CallGlobalErrorLambda(aScriptName, aFuncName)), auiStackID, BSScript::ErrorLogger::kError);
}
}   // namespace ns_GameVM_CallGlobalFunctionLatent
#pragma pop_macro("BS_NOVTABLE")

// @f4 0x141375930  game/script/BGSGameVM.cpp:2387
#pragma push_macro("BS_NOVTABLE")
namespace ns_GameVM_CallMemberFunctionLatent {
// the engine's interfaces have no vftable of their own
#define BS_NOVTABLE __declspec(novtable)


class BSFixedString;

template <class T>
class BSTThreadScrapSTLAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };

    BSTThreadScrapSTLAllocator() {}
    template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
    ~BSTThreadScrapSTLAllocator() {}

    pointer allocate(size_type n) { return (pointer)MemoryManager::Instance().GetThreadScrapHeap()->Allocate(n * sizeof(T), 8); }
    void deallocate(pointer p, size_type n);
    template <class U> void destroy(U* p) { p->~U(); }
    size_type max_size() const { return (size_t)-1 / sizeof(T); }
};

template <>
class BSTThreadScrapSTLAllocator<void>
{
public:
    typedef void value_type;
    typedef void* pointer;
    typedef const void* const_pointer;
    template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };

    BSTThreadScrapSTLAllocator() {}
    template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
};

template <class F>
class BSTThreadScrapFunction : public std::function<F>
{
public:
    BSTThreadScrapFunction() {}
    template <class T>
    BSTThreadScrapFunction(T&& aFunctor) : std::function<F>(std::forward<T>(aFunctor), BSTThreadScrapSTLAllocator<void>())
    {
    }
};

template <class T>
class BSScrapArray;

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { apObject->IncRef(); }
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    T* operator->() const { return pObject; }

    BSTSmartPointer(const BSTSmartPointer& arRhs) : pObject(arRhs.pObject)
    {
        if (arRhs.pObject)
            RefManager::Acquire(arRhs.pObject);
    }
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            RefManager::Acquire(pObject);
    }
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p)
            RefManager::Release(p);
    }

    T* pObject;
};

// an intrusive reference count
class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    uint32_t IncRef() { return _InterlockedIncrement(&uiRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&uiRefCount); }

    uint32_t uiRefCount;    // +0x00
};

namespace BSScript
{
    class Object;
    class Variable;

    // the callback of a stack: interface
    class BS_NOVTABLE IStackCallbackFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IStackCallbackFunctor();

        static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    };

    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone = 0
        };

        TypeInfo() : uiData(0) { SetRawType(kNone); }
        void SetRawType(RawType aeType) { *reinterpret_cast<uint32_t*>(&uiData) = aeType; }

        uint64_t uiData;
    };

    class Variable
    {
    public:
        Variable() : uiValue(0) {}

        TypeInfo kType;     // +0x00
        uint64_t uiValue;   // +0x08
    };

    namespace ErrorLogger
    {
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };
    }

    // an error message built only when it is shown
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
    };

    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual void Unk09();
        virtual void Unk0A();
        virtual void Unk0B();
        virtual void Unk0C();
        virtual void Unk0D();
        virtual void Unk0E();
        virtual void Unk0F();
        virtual void Unk10();
        virtual void Unk11();
        virtual void Unk12();
        virtual void Unk13();
        virtual void Unk14();
        virtual void Unk15();
        virtual void Unk16();
        virtual void Unk17();
        virtual void Unk18();
        virtual void Unk19();
        virtual void Unk1A();
        virtual void Unk1B();
        virtual void Unk1C();
        virtual void Unk1D();
        virtual void Unk1E();
        virtual void Unk1F();
        virtual void Unk20();
        virtual void Unk21();
        virtual void Unk22();
        virtual void Unk23();
        virtual void Unk24();
        virtual void Unk25();
        virtual void Unk26();
        virtual void Unk27();
        virtual void Unk28();
        virtual void Unk29();
        virtual void Unk2A();
        virtual void Unk2B();
        virtual bool DispatchStaticCall(const BSFixedString& arClassName, const BSFixedString& arFunctionName, const BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)>& arArgs, const BSTSmartPointer<IStackCallbackFunctor>& arCallback);    // 0x2c
        virtual bool DispatchMethodCall(const BSTSmartPointer<Object>& arSelf, const BSFixedString& arFunctionName, const BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)>& arArgs, const BSTSmartPointer<IStackCallbackFunctor>& arCallback);    // 0x2d
        virtual void Unk2E();
        virtual void Unk2F();
        virtual void Unk30();
        virtual void Unk31();
        virtual void Unk32();
        virtual void Unk33();
        virtual void Unk34();
        virtual void Unk35();
        virtual void Unk36();
        virtual void Unk37();
        virtual void Unk38();
        virtual void Unk39();
        virtual void Unk3A();
        virtual void Unk3B();
        virtual void PostError(const ICachedErrorMessage& arMessage, uint32_t auiStackID, ErrorLogger::Severity aeSeverity);    // 0x3c
    };
}

// a spin lock as the callback adapters build it
struct CallbackLock
{
    CallbackLock() : uiOwningThread(0), uiLockCount(0) {}

    uint32_t uiOwningThread;
    volatile uint32_t uiLockCount;
};

// vftable of the CachedErrorMessageImpl holding the error lambda
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_70e12aa8_vftable[];

namespace
{
    // BaseCallbackAdapter: keeps the call's result
    class BaseCallbackAdapter : public BSScript::IStackCallbackFunctor
    {
    public:
        BaseCallbackAdapter() : uiState(0) {}
        virtual ~BaseCallbackAdapter();

        CallbackLock kLock;                 // +0x10
        uint32_t uiState;                   // +0x18
        BSScript::Variable kResult;         // +0x20
    };

    // LatentCallback: returns the result to the latent stack
    class LatentCallback : public BaseCallbackAdapter
    {
    public:
        LatentCallback(const BSTSmartPointer<BSScript::IVirtualMachine>& arpVM, uint32_t auiStackID) : pVM(arpVM), uiStackID(auiStackID), bLatent(true) {}
        virtual ~LatentCallback();

        BSTSmartPointer<BSScript::IVirtualMachine> pVM;    // +0x30
        uint32_t uiStackID;                                 // +0x38
        bool bLatent;                                       // +0x3c
    };
}

// the error message lambda: captures the object and the function name
struct CallMemberErrorLambda
{
    CallMemberErrorLambda(const BSTSmartPointer<BSScript::Object>& arspObject, const BSFixedString& arFuncName) : rspObject(arspObject), rFuncName(arFuncName) {}

    const BSTSmartPointer<BSScript::Object>& rspObject;
    const BSFixedString& rFuncName;
};

namespace BSScript
{
    namespace Internal
    {
        // the ICachedErrorMessage whose vftable is set by hand
        class __declspec(novtable) CachedErrorMessageBase : public ICachedErrorMessage
        {
        protected:
            explicit CachedErrorMessageBase(const void* const* apVftable) { *(const void* const**)this = apVftable; }
        };

        // CachedErrorMessageImpl<lambda>: builds the message with the lambda
        class __declspec(novtable) CallMemberErrorMessage : public CachedErrorMessageBase
        {
        public:
            explicit CallMemberErrorMessage(const CallMemberErrorLambda& arFunctor) : CachedErrorMessageBase(BSScript_Internal_CachedErrorMessageImpl_lambda_70e12aa8_vftable), rFunctor(arFunctor) {}

            virtual void GetErrorMsg(BSFixedString& arMessage) const;

            const CallMemberErrorLambda& rFunctor;    // +0x08
            BSFixedString sMessage;                   // +0x10
        };
    }
}

class GameVM
{
public:
    void CallMemberFunctionLatent(const BSTSmartPointer<BSScript::Object>& aspObject, const BSFixedString& aFuncName, const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& aArgs, uint32_t auiStackID);

    uint64_t uiUnk00;    // +0x00
    uint64_t uiUnk08;    // +0x08
    uint64_t uiUnk10;    // +0x10
    uint64_t uiUnk18;    // +0x18
    uint64_t uiUnk20;    // +0x20
    uint64_t uiUnk28;    // +0x28
    uint64_t uiUnk30;    // +0x30
    uint64_t uiUnk38;    // +0x38
    uint64_t uiUnk40;    // +0x40
    uint64_t uiUnk48;    // +0x48
    uint64_t uiUnk50;    // +0x50
    uint64_t uiUnk58;    // +0x58
    uint64_t uiUnk60;    // +0x60
    uint64_t uiUnk68;    // +0x68
    uint64_t uiUnk70;    // +0x70
    uint64_t uiUnk78;    // +0x78
    uint64_t uiUnk80;    // +0x80
    uint64_t uiUnk88;    // +0x88
    uint64_t uiUnk90;    // +0x90
    uint64_t uiUnk98;    // +0x98
    uint64_t uiUnkA0;    // +0xa0
    uint64_t uiUnkA8;    // +0xa8
    BSTSmartPointer<BSScript::IVirtualMachine> pImpl;    // +0xb0
};

// src: PC_PDB_2019 0x141375930
void GameVM::CallMemberFunctionLatent(const BSTSmartPointer<BSScript::Object>& aspObject, const BSFixedString& aFuncName, const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& aArgs, uint32_t auiStackID) throw()
{
    if (!pImpl->DispatchMethodCall(aspObject, aFuncName, aArgs, BSTSmartPointer<BSScript::IStackCallbackFunctor>(new LatentCallback(pImpl, auiStackID))))
        pImpl->PostError(BSScript::Internal::CallMemberErrorMessage(CallMemberErrorLambda(aspObject, aFuncName)), auiStackID, BSScript::ErrorLogger::kError);
}
}   // namespace ns_GameVM_CallMemberFunctionLatent
#pragma pop_macro("BS_NOVTABLE")

// @f4 0x141375c80  game/script/BGSGameVM.cpp:2434
namespace ns_GameVM_GetPropertyValueLatent {

namespace BSScript
{
    class Object;
    class IComplexType;
    class IVirtualMachine;
    class IStackCallbackFunctor;
    class ICachedErrorMessage;
}

class GameVM;

// Script string helpers the shared headers do not declare yet.  src: PDB 1.10.155
extern "C" void BSFixedString_ctor(BSFixedString* apThis);                 // BSFixedString::BSFixedString
extern "C" void BSFixedString_dtor(BSFixedString* apThis);                 // BSFixedString::~BSFixedString
extern "C" const char* BSFixedString_QString(const BSFixedString* apThis);    // BSFixedString::QString

// The script VM's cached error message.  src: PDB 1.10.155
extern "C" void BSScript_ICachedErrorMessage_ctor(BSScript::ICachedErrorMessage* apThis);   // ICachedErrorMessage ctor
extern "C" void BSScript_ICachedErrorMessage_dtor(BSScript::ICachedErrorMessage* apThis);   // ICachedErrorMessage dtor

// The message this call logs when the property cannot be read.  src: PDB 1.10.155
extern const unsigned char BSScript_Internal_CachedErrorMessageImpl_lambda_4b1b5559_vftable[];

// BSTSmartPointer: one owning pointer.  src: PDB 1.10.155
template<class T0> class BSTSmartPointer
{
public:
    T0* pPtr;   // 0x00
};

// The engine's intrusive reference count; the owning class keeps its table first.
// src: PDB 1.10.155
class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    long uiRefCount;   // 0x00
};

namespace BSScript
{
    // One script value's type tag: a built-in type or a complex type pointer.  src: PDB 1.10.155
    class TypeInfo
    {
    public:
        enum RawType : unsigned int
        {
            kNone = 0
        };

        union UData
        {
            RawType eRawType;
            IComplexType* pComplexTypeInfo;
        };

        TypeInfo() { uData.pComplexTypeInfo = 0; uData.eRawType = kNone; }

        UData uData;   // 0x00
    };

    // One script value: its type tag and a 64-bit payload.  src: PDB 1.10.155
    class Variable
    {
    public:
        Variable() : uiValue(0) {}

        TypeInfo VarType;           // 0x00
        unsigned __int64 uiValue;   // 0x08
    };

    // The severity a message is logged with.  src: PDB 1.10.155
    class ErrorLogger
    {
    public:
        enum Severity : unsigned int
        {
            ERR_INFO = 0,
            ERR_WARNING = 1,
            ERR_ERROR = 2,
            ERR_FATAL = 3,
            ERR_COUNT = 4
        };
    };

    // A callback a stack waits on once the VM has handed it its value.  src: PDB 1.10.155
    class IStackCallbackFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IStackCallbackFunctor();                     // 0x00
        virtual void CallQueued();                            // 0x08
        virtual void CallCanceled();                          // 0x10
        virtual void StartMultiDispatch();                    // 0x18
        virtual void EndMultiDispatch();                      // 0x20
        virtual void operator()(Variable aValue);             // 0x28
        virtual bool CanSave();                               // 0x30
        virtual unsigned int GetCallbackType();               // 0x38
        virtual bool HasCallback();                           // 0x40
        virtual bool SaveImpl(void* apStorage);               // 0x48
        virtual bool LoadImpl(const void* apStorage);         // 0x50
        virtual void CallImpl(const Variable* apResult);      // 0x58
    };

    // Refcounting of a callback, as the engine's smart pointer does it.
    inline void ReleaseFunctor(IStackCallbackFunctor* apFunctor)
    {
        if (apFunctor != 0 && _InterlockedDecrement(&apFunctor->uiRefCount) == 0)
            delete apFunctor;
    }

    // A message the VM's error logger renders only when it logs it.  src: PDB 1.10.155
    class ICachedErrorMessage
    {
    public:
        const void* vftable;   // 0x00
    };

    // A message whose text a callable builds on demand.  src: PDB 1.10.155
    class CachedErrorMessageImpl : public ICachedErrorMessage
    {
    public:
        const void* apCallable;      // 0x08
        BSFixedString sCachedValue;  // 0x10
    };

    // The Papyrus virtual machine.  src: PDB 1.10.155
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();                                                  // 0x000
        virtual void SetLoader(void* apLoader);                                      // 0x008
        virtual void SetLinkedCallback(void* apCallback);                            // 0x010
        virtual void Update(float afInterval);                                       // 0x018
        virtual void UpdateTasklets(float afInterval);                               // 0x020
        virtual void SetOverstressed(bool abOverstressed);                           // 0x028
        virtual bool IsCompletelyFrozen();                                           // 0x030
        virtual bool RegisterObjectType(unsigned int auiType, const char* apName);   // 0x038
        virtual void Unk08();                                                        // 0x040
        virtual void Unk09();                                                        // 0x048
        virtual void Unk0A();                                                        // 0x050
        virtual void Unk0B();                                                        // 0x058
        virtual void Unk0C();                                                        // 0x060
        virtual void Unk0D();                                                        // 0x068
        virtual void Unk0E();                                                        // 0x070
        virtual void Unk0F();                                                        // 0x078
        virtual void Unk10();                                                        // 0x080
        virtual void Unk11();                                                        // 0x088
        virtual void Unk12();                                                        // 0x090
        virtual void Unk13();                                                        // 0x098
        virtual void Unk14();                                                        // 0x0A0
        virtual void Unk15();                                                        // 0x0A8
        virtual void Unk16();                                                        // 0x0B0
        virtual void Unk17();                                                        // 0x0B8
        virtual void Unk18();                                                        // 0x0C0
        virtual void Unk19();                                                        // 0x0C8
        virtual void Unk1A();                                                        // 0x0D0
        virtual void Unk1B();                                                        // 0x0D8
        virtual void Unk1C();                                                        // 0x0E0
        virtual void Unk1D();                                                        // 0x0E8
        virtual void Unk1E();                                                        // 0x0F0
        virtual void Unk1F();                                                        // 0x0F8
        virtual void Unk20();                                                        // 0x100
        virtual void Unk21();                                                        // 0x108
        virtual void Unk22();                                                        // 0x110
        virtual void Unk23();                                                        // 0x118
        virtual bool GetPropertyValue(const BSTSmartPointer<Object>& arObject,
                                      const char* apName,
                                      const BSTSmartPointer<IStackCallbackFunctor>& arCallback);  // 0x120
        virtual void Unk25();                                                        // 0x128
        virtual void Unk26();                                                        // 0x130
        virtual void Unk27();                                                        // 0x138
        virtual void Unk28();                                                        // 0x140
        virtual void Unk29();                                                        // 0x148
        virtual void Unk2A();                                                        // 0x150
        virtual void Unk2B();                                                        // 0x158
        virtual void Unk2C();                                                        // 0x160
        virtual void Unk2D();                                                        // 0x168
        virtual void Unk2E();                                                        // 0x170
        virtual void Unk2F();                                                        // 0x178
        virtual void Unk30();                                                        // 0x180
        virtual void Unk31();                                                        // 0x188
        virtual void Unk32();                                                        // 0x190
        virtual void Unk33();                                                        // 0x198
        virtual void Unk34();                                                        // 0x1A0
        virtual void Unk35();                                                        // 0x1A8
        virtual void Unk36();                                                        // 0x1B0
        virtual void Unk37();                                                        // 0x1B8
        virtual void Unk38();                                                        // 0x1C0
        virtual void Unk39();                                                        // 0x1C8
        virtual void Unk3A();                                                        // 0x1D0
        virtual void Unk3B();                                                        // 0x1D8
        virtual void PostCachedErrorToLogger(const ICachedErrorMessage* apError,
                                             unsigned int auiStackID,
                                             ErrorLogger::Severity aeSeverity);   // 0x1E0
    };
}

namespace
{
    // The base of every callback a stack waits on: a lock, its pending calls and the value the
    // stack gets back.  src: PDB 1.10.155
    class BaseCallbackAdapter : public BSScript::IStackCallbackFunctor
    {
    public:
        BaseCallbackAdapter() : WaitingCalls(0) {}

        // The adapter's lock: built unlocked, then read back whole.
        struct AdapterLock
        {
            AdapterLock()
            {
                kLock.owningThread = 0;
                kLock.lockCount = 0;
                (void)uiPair;
            }

            union
            {
                BSSpinLock kLock;
                volatile unsigned __int64 uiPair;
            };
        } DataLock;                                   // 0x10
        unsigned int WaitingCalls;           // 0x18
        BSScript::Variable ValueToReturn;    // 0x20
    };
}

// The game side of the script VM.  src: PDB 1.10.155
class GameVM
{
public:
    void GetPropertyValueLatent(const BSTSmartPointer<BSScript::Object>& aspObject,
                                const BSFixedString& aPropName,
                                unsigned int auiStackID);

    char reserved000[0xB0];                                // 0x00
    BSTSmartPointer<BSScript::IVirtualMachine> pImpl;      // 0xB0
};

namespace
{
    // The callback of a latent property get: it holds the VM and the stack that waits, so the
    // property's value can be handed to that stack when it arrives.  src: PDB 1.10.155
    class LatentCallback : public BaseCallbackAdapter
    {
    public:
        LatentCallback(GameVM* apVM, unsigned int auiStackID)
        {
            spVM.pPtr = apVM->pImpl.pPtr;
            if (apVM->pImpl.pPtr != 0)
                _InterlockedIncrement(&apVM->pImpl.pPtr->uiRefCount);
            StackID = auiStackID;
            ReturnAValue = true;
        }

        BSTSmartPointer<BSScript::IVirtualMachine> spVM;   // 0x30
        unsigned int StackID;                             // 0x38
        bool ReturnAValue;                                // 0x3C
    };
}

// GameVM::GetPropertyValueLatent: asks the property system for a property and, when the value
// arrives later, resumes the waiting stack through the callback built here.
// src: PC_PDB_2019 0x141375c80
void GameVM::GetPropertyValueLatent(const BSTSmartPointer<BSScript::Object>& aspObject,
                                    const BSFixedString& aPropName,
                                    unsigned int auiStackID)
{
    LatentCallback* pCallback = new (MemoryManager::Instance().Allocate(sizeof(LatentCallback), 0, false))
        LatentCallback(this, auiStackID);

    BSScript::IVirtualMachine* pVM = pImpl.pPtr;
    BSTSmartPointer<BSScript::IStackCallbackFunctor> spCallback;
    spCallback.pPtr = pCallback;
    if (pCallback != 0)
        _InterlockedIncrement(&pCallback->uiRefCount);

    const char* pPropName = BSFixedString_QString(&aPropName);
    bool bFailed = !pVM->GetPropertyValue(aspObject, pPropName, spCallback);

    BSScript::ReleaseFunctor(spCallback.pPtr);

    if (bFailed)
    {
        BSScript::IVirtualMachine* pLoggerVM = pImpl.pPtr;

        // The message reads the property and its object back when the logger renders it.
        struct PropertyErrorArgs
        {
            const BSTSmartPointer<BSScript::Object>* pObject;   // 0x00
            const BSFixedString* pName;                        // 0x08
        };

        PropertyErrorArgs args;
        args.pObject = &aspObject;
        args.pName = &aPropName;

        BSScript::CachedErrorMessageImpl errorMessage;
        BSScript_ICachedErrorMessage_ctor(&errorMessage);
        errorMessage.vftable = BSScript_Internal_CachedErrorMessageImpl_lambda_4b1b5559_vftable;
        errorMessage.apCallable = &args;
        BSFixedString_ctor(&errorMessage.sCachedValue);

        pLoggerVM->PostCachedErrorToLogger(&errorMessage, auiStackID, BSScript::ErrorLogger::ERR_ERROR);

        BSFixedString_dtor(&errorMessage.sCachedValue);
        BSScript_ICachedErrorMessage_dtor(&errorMessage);
    }
}
}   // namespace ns_GameVM_GetPropertyValueLatent

// @f4 0x141376150  game/script/BGSGameVM.cpp:2179
namespace ns_GameVM_RegisterForAllGameEvents {
// Event sink bases of the menu, in layout order.
class MenuBase
{
public:
    virtual ~MenuBase();
    void* unk08;
    void* unk10;
};

class SinkA
{
public:
    virtual void HandleA();
    void* unk08;
};

class SinkB
{
public:
    virtual void HandleB();
    void* unk08;
    void* unk10;
};

class SinkC
{
public:
    virtual void HandleC();
};

class SinkD
{
public:
    virtual void HandleD();
};

// Menu listening to several event sources (sinks at 0x18, 0x28, 0x40 and 0x48).
class GameVM : public MenuBase, public SinkA, public SinkB, public SinkC, public SinkD
{
public:
    void RegisterForAllGameEvents();
};

extern void* BSTSingletonSDMBase_pinstanceS_BasicEventHandler;
extern void* BSTSingletonSDMBase_pinstanceS_CombatEventHandler;
extern void* BSTSingletonSDMBase_pinstanceS_FragmentEventHandler;
extern void* BSTSingletonSDMBase_pinstanceS_InventoryEventHandler;
extern void* BSTSingletonSDMBase_pinstanceS_MenuEventHandler;
extern void* BSTSingletonSDMBase_pinstanceS_SleepEventHandler;
extern void* BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler;
extern void* BSTSingletonSDMBase_pinstanceS_WaitEventHandler;
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

void GameScript_BasicEventHandler_RegisterForAllGameEvents(void* source);
void GameScript_CombatEventHandler_RegisterForAllGameEvents(void* source);
void GameScript_FragmentEventHandler_RegisterForAllGameEvents(void* source);
void GameScript_InventoryEventHandler_RegisterForAllGameEvents(void* source);
void GameScript_MenuEventHandler_RegisterForAllGameEvents(void* source);
void GameScript_SleepEventHandler_RegisterForAllGameEvents(void* source);
void GameScript_TrackedStatsEventHandler_RegisterForAllGameEvents(void* source);
void GameScript_WaitEventHandler_RegisterForAllGameEvents(void* source);
void TESObjectREFR_Events_RegisterForFormDeleteEvent(SinkB* sink);
void TESObjectREFR_Events_RegisterForResolveNPCTemplatesEvent(SinkC* sink);
void TESObjectREFR_Events_RegisterForUniqueIDChange(SinkD* sink);
void BSInputEnableManager_RegisterForLayerDestroyed(void* source, SinkA* sink);

// Calls the eight data sources, then registers the menu's event sinks.
void GameVM::RegisterForAllGameEvents()
{
    GameScript_BasicEventHandler_RegisterForAllGameEvents(BSTSingletonSDMBase_pinstanceS_BasicEventHandler);
    GameScript_CombatEventHandler_RegisterForAllGameEvents(BSTSingletonSDMBase_pinstanceS_CombatEventHandler);
    GameScript_FragmentEventHandler_RegisterForAllGameEvents(BSTSingletonSDMBase_pinstanceS_FragmentEventHandler);
    GameScript_InventoryEventHandler_RegisterForAllGameEvents(BSTSingletonSDMBase_pinstanceS_InventoryEventHandler);
    GameScript_MenuEventHandler_RegisterForAllGameEvents(BSTSingletonSDMBase_pinstanceS_MenuEventHandler);
    GameScript_SleepEventHandler_RegisterForAllGameEvents(BSTSingletonSDMBase_pinstanceS_SleepEventHandler);
    GameScript_TrackedStatsEventHandler_RegisterForAllGameEvents(BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler);
    GameScript_WaitEventHandler_RegisterForAllGameEvents(BSTSingletonSDMBase_pinstanceS_WaitEventHandler);
    TESObjectREFR_Events_RegisterForFormDeleteEvent(this);
    TESObjectREFR_Events_RegisterForResolveNPCTemplatesEvent(this);
    TESObjectREFR_Events_RegisterForUniqueIDChange(this);
    BSInputEnableManager_RegisterForLayerDestroyed(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, this);
}
}   // namespace ns_GameVM_RegisterForAllGameEvents

// @f4 0x141376220  game/script/BGSGameVM.cpp:2197
namespace ns_GameVM_UnregisterForAllGameEvents {
struct Registry;
struct Part28;
struct Part40;
struct Part48;
struct Part18;

// The object being torn down; its parts sit at fixed offsets.
struct GameVM {
    uint8_t unk00[0x18];
    uint8_t part18[0x10];       // 0x18
    uint8_t part28[0x18];       // 0x28
    uint8_t part40[0x8];        // 0x40
    uint8_t part48[0x8];        // 0x48
    void UnregisterForAllGameEvents();
};

extern void* BSTSingletonSDMBase_pinstanceS_BasicEventHandler;
extern void* BSTSingletonSDMBase_pinstanceS_CombatEventHandler;
extern void* BSTSingletonSDMBase_pinstanceS_FragmentEventHandler;
extern void* BSTSingletonSDMBase_pinstanceS_InventoryEventHandler;
extern void* BSTSingletonSDMBase_pinstanceS_MenuEventHandler;
extern void* BSTSingletonSDMBase_pinstanceS_SleepEventHandler;
extern void* BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler;
extern void* BSTSingletonSDMBase_pinstanceS_WaitEventHandler;
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

void GameScript_BasicEventHandler_UnregisterForAllGameEvents(void* target);
void GameScript_CombatEventHandler_UnregisterForAllGameEvents(void* target);
void GameScript_FragmentEventHandler_UnregisterForAllGameEvents(void* target);
void GameScript_InventoryEventHandler_UnregisterForAllGameEvents(void* target);
void GameScript_MenuEventHandler_UnregisterForAllGameEvents(void* target);
void GameScript_SleepEventHandler_UnregisterForAllGameEvents(void* target);
void GameScript_TrackedStatsEventHandler_UnregisterForAllGameEvents(void* target);
void GameScript_WaitEventHandler_UnregisterForAllGameEvents(void* target);
void TESObjectREFR_Events_UnregisterForFormDeleteEvent(void* part);
void TESObjectREFR_Events_UnregisterForResolveNPCTemplatesEvent(void* part);
void TESObjectREFR_Events_UnregisterForUniqueIDChange(void* part);
void BSInputEnableManager_UnregisterForLayerDestroyed(void* registry, void* part);

void GameVM::UnregisterForAllGameEvents()
{
    GameScript_BasicEventHandler_UnregisterForAllGameEvents(BSTSingletonSDMBase_pinstanceS_BasicEventHandler);
    GameScript_CombatEventHandler_UnregisterForAllGameEvents(BSTSingletonSDMBase_pinstanceS_CombatEventHandler);
    GameScript_FragmentEventHandler_UnregisterForAllGameEvents(BSTSingletonSDMBase_pinstanceS_FragmentEventHandler);
    GameScript_InventoryEventHandler_UnregisterForAllGameEvents(BSTSingletonSDMBase_pinstanceS_InventoryEventHandler);
    GameScript_MenuEventHandler_UnregisterForAllGameEvents(BSTSingletonSDMBase_pinstanceS_MenuEventHandler);
    GameScript_SleepEventHandler_UnregisterForAllGameEvents(BSTSingletonSDMBase_pinstanceS_SleepEventHandler);
    GameScript_TrackedStatsEventHandler_UnregisterForAllGameEvents(BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler);
    GameScript_WaitEventHandler_UnregisterForAllGameEvents(BSTSingletonSDMBase_pinstanceS_WaitEventHandler);
    TESObjectREFR_Events_UnregisterForFormDeleteEvent(this ? part28 : 0);
    TESObjectREFR_Events_UnregisterForResolveNPCTemplatesEvent(this ? part40 : 0);
    TESObjectREFR_Events_UnregisterForUniqueIDChange(this ? part48 : 0);
    BSInputEnableManager_UnregisterForLayerDestroyed(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, this ? part18 : 0);
}
}   // namespace ns_GameVM_UnregisterForAllGameEvents

// @f4 0x1413762f0  game/script/BGSGameVM.cpp:2515
namespace ns_GameVM_DropAllRunningData {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
  unsigned previous;
  MemoryContextScope(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
  ~MemoryContextScope() { etMemContextS = previous; }
};
namespace GameScript {
class DelayFunctor {
public:
  virtual ~DelayFunctor();
  volatile long refCount;
};
class CombatEventHandler {
public:
  void DropAllRunningData();
};
class CustomEventHandler {
public:
  void DropAllRunningData();
};
class DistanceEventHandler {
public:
  void DropAllRunningData();
};
class InventoryEventHandler {
public:
  void DropAllRunningData();
};
class LOSEventHandler {
public:
  void DropAllRunningData();
};
class MenuEventHandler {
public:
  void DropAllRunningData();
};
class SleepEventHandler {
public:
  void DropAllRunningData();
};
class TeleportEventHandler {
public:
  void DropAllRunningData();
};
class TimerEventHandler {
public:
  void DropAllRunningData();
};
class TrackedStatsEventHandler {
public:
  void DropAllRunningData();
};
class WaitEventHandler {
public:
  void DropAllRunningData();
};
class AnimCallbackMgr {
public:
  void DropAllRunningData();
};
class PathingCallbackMgr {
public:
  void DropAllRunningData();
};
class QuestCallbackMgr {
public:
  void DropAllRunningData();
};
class SoundCallbackMgr {
public:
  void DropAllRunningData();
};
class ObjectBindPolicy {
public:
  void DropAllRunningData();
};
class Profiler {
public:
  void DropAllRunningData();
};
class HandlePolicy {
public:
  void DropAllPersistenceData();
};
} // namespace GameScript
struct FunctorPointer {
  GameScript::DelayFunctor *ptr;
  FunctorPointer() : ptr(0) {}
  ~FunctorPointer() {
    GameScript::DelayFunctor *functor = ptr;
    if (functor && !_InterlockedDecrement(&functor->refCount))
      delete functor;
  }
};
struct FunctorQueue {
  virtual ~FunctorQueue();
  virtual bool Push(const FunctorPointer &);
  virtual bool TryPush(const FunctorPointer &);
  virtual bool TryPop(FunctorPointer &);
};
namespace BSScript {
class ErrorLogger {
public:
  virtual ~ErrorLogger();
};
class IVMSaveLoadInterface {
public:
  void DropAllRunningData() {
    struct Methods {
      void *saveLoad[7];
      void (*DropAllRunningData)(IVMSaveLoadInterface *);
    };
    (*reinterpret_cast<Methods **>(this))->DropAllRunningData(this);
  }
};
} // namespace BSScript
extern void BSFixedString_dtor(BSFixedString *);
struct UserLogMap {
  struct Entry {
    BSFixedString key;
    BSScript::ErrorLogger *logger;
    Entry *next;
  };
  char policy[12];
  unsigned capacity, freeCount, freeOffset;
  char allocator[16];
  Entry *entries;
  __forceinline void Clear() {
    Entry *entry = entries;
    if (entry) {
      for (unsigned remaining = capacity; remaining; ++entry) {
        --remaining;
        if (entry->next) {
          delete entry->logger;
          entry->next = 0;
          BSFixedString_dtor(&entry->key);
        }
      }
    } else
      capacity = 0;
    freeCount = capacity;
    freeOffset = capacity;
  }
};
class GameVM {
  char interfaces[0xb8];
  BSScript::IVMSaveLoadInterface *pSaveLoadInterface;
  char scriptServices[0x120];
  GameScript::HandlePolicy kHandlePolicy;
  char handles[0xa7];
  GameScript::ObjectBindPolicy kObjectBindPolicy;
  char bindingsAndFragments[0x267];
  GameScript::Profiler kProfiler;
  char vmStateAndFunctorPools[0x822f];
  BSSpinLock kRenderSafeQueueLock;
  FunctorQueue *pRenderSafeQueueToReadFrom, *pRenderSafeQueueToWriteTo;
  BSSpinLock kPostRenderQueueLock;
  FunctorQueue *pPostRenderQueueToReadFrom, *pPostRenderQueueToWriteTo;
  BSSpinLock kUserLogLock;
  UserLogMap kUserLogs;
  void DropAllRunningData() throw();
};
extern GameScript::CombatEventHandler *BSTSingletonSDMBase_pinstanceS_CombatEventHandler;
extern GameScript::CustomEventHandler *BSTSingletonSDMBase_pinstanceS_CustomEventHandler;
extern GameScript::DistanceEventHandler *BSTSingletonSDMBase_pinstanceS_DistanceEventHandler;
extern GameScript::InventoryEventHandler *BSTSingletonSDMBase_pinstanceS_InventoryEventHandler;
extern GameScript::LOSEventHandler *BSTSingletonSDMBase_pinstanceS_LOSEventHandler;
extern GameScript::MenuEventHandler *BSTSingletonSDMBase_pinstanceS_MenuEventHandler;
extern GameScript::SleepEventHandler *BSTSingletonSDMBase_pinstanceS_SleepEventHandler;
extern GameScript::TeleportEventHandler *BSTSingletonSDMBase_pinstanceS_TeleportEventHandler;
extern GameScript::TimerEventHandler *BSTSingletonSDMBase_pinstanceS_TimerEventHandler;
extern GameScript::TrackedStatsEventHandler *BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler;
extern GameScript::WaitEventHandler *BSTSingletonSDMBase_pinstanceS_WaitEventHandler;
extern GameScript::AnimCallbackMgr *BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr;
extern GameScript::PathingCallbackMgr *BSTSingletonSDMBase_pinstanceS_PathingCallbackMgr;
extern GameScript::QuestCallbackMgr *BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr;
extern GameScript::SoundCallbackMgr *BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr;
extern void GameScript_SleepEventHandler_DropAllRunningData(GameScript::SleepEventHandler *);
extern void GameScript_TeleportEventHandler_DropAllRunningData(GameScript::TeleportEventHandler *);
extern void GameScript_WaitEventHandler_DropAllRunningData(GameScript::WaitEventHandler *);
extern void GameScript_ClearAllBindingData();

// src: PC_PDB_2019 0x1413762f0
void GameVM::DropAllRunningData() throw() {
  MemoryContextScope context(0x12);
  FunctorPointer ptemp;
  {
    BSAutoLock<BSSpinLock> guard(kRenderSafeQueueLock);
    while (pRenderSafeQueueToReadFrom->TryPop(ptemp)) {
    }
    while (pRenderSafeQueueToWriteTo->TryPop(ptemp)) {
    }
  }
  {
    BSAutoLock<BSSpinLock> guard(kPostRenderQueueLock);
    while (pPostRenderQueueToReadFrom->TryPop(ptemp)) {
    }
    while (pPostRenderQueueToWriteTo->TryPop(ptemp)) {
    }
  }
  {
    BSAutoLock<BSSpinLock> guard(kUserLogLock);
    kUserLogs.Clear();
  }
  BSTSingletonSDMBase_pinstanceS_CombatEventHandler->DropAllRunningData();
  BSTSingletonSDMBase_pinstanceS_CustomEventHandler->DropAllRunningData();
  BSTSingletonSDMBase_pinstanceS_DistanceEventHandler->DropAllRunningData();
  BSTSingletonSDMBase_pinstanceS_InventoryEventHandler->DropAllRunningData();
  BSTSingletonSDMBase_pinstanceS_LOSEventHandler->DropAllRunningData();
  BSTSingletonSDMBase_pinstanceS_MenuEventHandler->DropAllRunningData();
  GameScript_SleepEventHandler_DropAllRunningData(BSTSingletonSDMBase_pinstanceS_SleepEventHandler);
  GameScript_TeleportEventHandler_DropAllRunningData(BSTSingletonSDMBase_pinstanceS_TeleportEventHandler);
  BSTSingletonSDMBase_pinstanceS_TimerEventHandler->DropAllRunningData();
  BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler->DropAllRunningData();
  GameScript_WaitEventHandler_DropAllRunningData(BSTSingletonSDMBase_pinstanceS_WaitEventHandler);
  BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr->DropAllRunningData();
  BSTSingletonSDMBase_pinstanceS_PathingCallbackMgr->DropAllRunningData();
  BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr->DropAllRunningData();
  BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr->DropAllRunningData();
  kObjectBindPolicy.DropAllRunningData();
  kProfiler.DropAllRunningData();
  GameScript_ClearAllBindingData();
  pSaveLoadInterface->DropAllRunningData();
  kHandlePolicy.DropAllPersistenceData();
}
}   // namespace ns_GameVM_DropAllRunningData

// @f4 0x141376ab0  game/script/BGSGameVM.cpp:2659
namespace ns_GameVM_SaveDelayedFunctors {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct GameVM {
    uint8_t unk00[0x8720];
    BSSpinLock lock1;
    void* pRenderSafeQueueToReadFrom;
    void* pRenderSafeQueueToWriteTo;
    BSSpinLock lock2;
    void* pPostRenderQueueToReadFrom;
    void* pPostRenderQueueToWriteTo;
};

extern "C" uint8_t __fastcall GameVM_SaveDelayFunctorQueue(GameVM* self, void* arg2, void* p);

uint8_t __fastcall LocalTarget(GameVM* self, void* arkStorage) {
    bool ok1;
    {
        LockGuard guard1(&self->lock1);
        ok1 = GameVM_SaveDelayFunctorQueue(self, arkStorage, self->pRenderSafeQueueToReadFrom) && GameVM_SaveDelayFunctorQueue(self, arkStorage, self->pRenderSafeQueueToWriteTo);
    }
    {
        LockGuard guard2(&self->lock2);
        return ok1 && GameVM_SaveDelayFunctorQueue(self, arkStorage, self->pPostRenderQueueToReadFrom) && GameVM_SaveDelayFunctorQueue(self, arkStorage, self->pPostRenderQueueToWriteTo);
    }
}
}   // namespace ns_GameVM_SaveDelayedFunctors

// @f4 0x1413773f0  game/script/BGSGameVM.cpp:2809
namespace ns_GameVM_LoadDelayedFunctors {
struct BSStorage;
struct Queue;
template <typename T> struct BSScrapArray;

struct GameVM {
    unsigned char unk0[0x8720];
    BSSpinLock kRenderSafeQueueLock;
    Queue* pRenderSafeQueueToReadFrom;
    Queue* pRenderSafeQueueToWriteTo;
    BSSpinLock kPostRenderQueueLock;
    Queue* pPostRenderQueueToReadFrom;
    Queue* pPostRenderQueueToWriteTo;

    bool LoadDelayedFunctors(const BSStorage& aStorage, unsigned short aLoadedVersion, BSScrapArray<unsigned int>& arFailedLatents, bool& arDataValid);
};

extern bool GameVM_LoadDelayFunctorQueue(GameVM* vm, const BSStorage& aStorage, unsigned short aLoadedVersion, Queue* q, BSScrapArray<unsigned int>& arFailedLatents, bool& arDataValid);

// src: PC_PDB_2019 0x1413773f0
bool GameVM::LoadDelayedFunctors(const BSStorage& aStorage, unsigned short aLoadedVersion, BSScrapArray<unsigned int>& arFailedLatents, bool& arDataValid) {
    bool ok = false;
    kRenderSafeQueueLock.Lock();
    ok = GameVM_LoadDelayFunctorQueue(this, aStorage, aLoadedVersion, pRenderSafeQueueToReadFrom, arFailedLatents, arDataValid) &&
         GameVM_LoadDelayFunctorQueue(this, aStorage, aLoadedVersion, pRenderSafeQueueToWriteTo, arFailedLatents, arDataValid);
    if (&kRenderSafeQueueLock) {
        kRenderSafeQueueLock.Unlock();
    }
    kPostRenderQueueLock.Lock();
    ok = ok &&
         GameVM_LoadDelayFunctorQueue(this, aStorage, aLoadedVersion, pPostRenderQueueToReadFrom, arFailedLatents, arDataValid) &&
         GameVM_LoadDelayFunctorQueue(this, aStorage, aLoadedVersion, pPostRenderQueueToWriteTo, arFailedLatents, arDataValid);
    if (&kPostRenderQueueLock) {
        kPostRenderQueueLock.Unlock();
    }
    return ok;
}
}   // namespace ns_GameVM_LoadDelayedFunctors

// @f4 0x1413775f0  game/script/BGSGameVM.cpp:2953
namespace ns_GameVM_HandleChanged {
struct HandlePolicy {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual uint64_t GetCurrent();      // slot 6 (0x30)
};

struct IVirtualMachine {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unkA0();
    virtual void unkA8();
    virtual void unkB0();
    virtual void unkB8();
    virtual void unkC0();
    virtual void unkC8();
    virtual void unkD0();
    virtual void unkD8();
    virtual void unkE0();
    virtual void unkE8();
    virtual void unkF0();
    virtual void unkF8();
    virtual void Changed(uint64_t first, uint64_t second);  // slot 0x20 (0x100)
};

struct GameVM {
    uint8_t unk000[0xb0];
    IVirtualMachine* pImpl;       // 0xB0
    uint8_t unkB8[0x128];
    HandlePolicy kHandlePolicy;          // 0x1E0
    uint8_t unk1E8[0x308];
    uint8_t tracker[0x10];              // 0x4F0
    void HandleChanged(uint64_t first, uint64_t second);
};

extern void* BSTSingletonSDMBase_pinstanceS_CombatEventHandler;
extern void* BSTSingletonSDMBase_pinstanceS_DistanceEventHandler;
extern void* BSTSingletonSDMBase_pinstanceS_LOSEventHandler;

void GameScript_Profiler_HandleObjectMove(void* tracker, uint64_t first, uint64_t second);
void GameScript_CombatEventHandler_HandleChanged(void* target, uint64_t first, uint64_t second);
void GameScript_DistanceEventHandler_HandleChanged(void* target, uint64_t first, uint64_t second);
void GameScript_LOSEventHandler_HandleChanged(void* target, uint64_t first, uint64_t second);

void GameVM::HandleChanged(uint64_t aOldHandle, uint64_t aNewHandle)
{
    if (aOldHandle == kHandlePolicy.GetCurrent())
        return;
    if (aNewHandle == kHandlePolicy.GetCurrent())
        return;
    GameScript_Profiler_HandleObjectMove(tracker, aOldHandle, aNewHandle);
    pImpl->Changed(aOldHandle, aNewHandle);
    GameScript_CombatEventHandler_HandleChanged(BSTSingletonSDMBase_pinstanceS_CombatEventHandler, aOldHandle, aNewHandle);
    GameScript_DistanceEventHandler_HandleChanged(BSTSingletonSDMBase_pinstanceS_DistanceEventHandler, aOldHandle, aNewHandle);
    GameScript_LOSEventHandler_HandleChanged(BSTSingletonSDMBase_pinstanceS_LOSEventHandler, aOldHandle, aNewHandle);
}
}   // namespace ns_GameVM_HandleChanged

// @f4 0x141377980  game/script/BGSGameVM.cpp:3083
namespace ns_GameVM_UpdateGameTimeImpl {
// Returns the current game-time value in seconds.  src: traced callee
extern "C" float Calendar_GetDaysPassedExact(void* pObject);

// The global timing object.  src: data in the executable
extern "C" void* BSTSingletonSDMBase_pinstanceS_Calendar;

// Milliseconds per second.  src: data in the executable (1000.0f)
extern "C" const float real_447a0000;

// The object holding the converted time.  src: reasoned name
struct GameVM {
    uint8_t m_pad000[0x614];
    int32_t uiCurrentGameTime;   // +0x614
    void UpdateGameTimeImpl();
};

// Stores the current game time in milliseconds.  src: reasoned name
//
// The conversion goes through int64_t so cl keeps the game's 64-bit
// `cvttss2si rax, xmm0` and then stores the low dword.  Keeping the
// multiplication inside the assignment lets cl fold the constant into the
// `mulss xmm0, [real_447a0000]` memory operand.
void GameVM::UpdateGameTimeImpl()
{
    uiCurrentGameTime =
        (int32_t)(int64_t)(Calendar_GetDaysPassedExact(BSTSingletonSDMBase_pinstanceS_Calendar) * real_447a0000);
}
}   // namespace ns_GameVM_UpdateGameTimeImpl

// @f4 0x1413779c0  game/script/BGSGameVM.cpp:2834
namespace ns_GameVM_SaveDelayFunctorQueue {
// GameVM::SaveDelayFunctorQueue (0x1413779c0): counts and serializes a queue of delayed script functors.

// src: PC_PDB_2019 (BSStorageDefs::ErrorCode, BSStorageDefs::StreamBuffer)
namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0
    };

    class StreamBuffer
    {
    public:
        unsigned char* pBuffer;
        unsigned __int64 uiSize;
        unsigned char* pCurrent;
    };
}

// src: PC_PDB_2019 (BSStorage)
class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const = 0;
    virtual unsigned __int64 GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(unsigned __int64 auiOffset, int aeSeekMode) const = 0;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiBytes, unsigned char* apBuffer) const = 0;
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiBytes, const unsigned char* apBuffer) = 0;

    // Writes a POD value through the stream buffer when active, falling back to virtual Write.
    template <class T>
    BSStorageDefs::ErrorCode Write(T aValue)
    {
        BSStorageDefs::ErrorCode eResult;
        if (UseStreamBuffer && upStreamBuffer)
        {
            eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult == BSStorageDefs::kSuccess)
            {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer.get();
                *reinterpret_cast<T*>(pBuffer->pCurrent) = aValue;
                pBuffer->pCurrent += sizeof(T);
            }
        }
        else
        {
            eResult = Write(sizeof(T), reinterpret_cast<const unsigned char*>(&aValue));
        }
        return eResult;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiBytes);

    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
    bool UseStreamBuffer;
};

namespace GameScript
{
    // src: PC_PDB_2019 (GameScript::DelayFunctor)
    class DelayFunctor
    {
    public:
        bool Save(BSStorage& arkStorage) const;
    };
}

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount, BSTSmartPointer)
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        kAbort = 0,
        kContinue = 1
    };
}

template <class T>
class BSTFreeList;

// src: PC_PDB_2019 (BSTFreeListElem)
template <class T>
struct BSTFreeListElem
{
    T RawElem;
    BSTFreeListElem<T>* pNext;
};


template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T>
{
public:
    bool TryLockQueue() const
    {
        bool bLocked = (_InterlockedCompareExchange(&uiLock, 1, 0) == 0);
        if (bLocked)
            _mm_mfence();
        return bLocked;
    }

    void UnlockQueue() const
    {
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);
    }

    mutable volatile long uiLock;
};

template <class T>
class BSTCommonLLMessageQueue : public BSTCommonMessageQueue<T>
{
public:
    // Walks all queued elements under the queue lock until the functor returns kAbort.
    template <class Functor>
    void ForEach(Functor& arFunctor) const
    {
        while (!this->TryLockQueue())
        {
        }
        for (const BSTFreeListElem<T>* pElem = pHead; pElem; pElem = pElem->pNext)
        {
            if (arFunctor(pElem->RawElem) == BSContainer::kAbort)
                break;
        }
        this->UnlockQueue();
    }

    BSTFreeList<T>* pFreeList;
    BSTFreeListElem<T>* pHead;
    BSTFreeListElem<T>** ppTail;
};

namespace
{
    // src: PC_PDB_2019 (SaveDelayedFunctorsFunctor)
    class SaveDelayedFunctorsFunctor
    {
    public:
        explicit SaveDelayedFunctorsFunctor(BSStorage& arkStorage)
            : bSuccess(true), rkStorage(arkStorage)
        {
        }

        BSContainer::ForEachResult operator()(const BSTSmartPointer<GameScript::DelayFunctor>& arFunctor)
        {
            bSuccess = bSuccess && arFunctor->Save(rkStorage);
            return bSuccess ? BSContainer::kContinue : BSContainer::kAbort;
        }

        bool bSuccess;
        BSStorage& rkStorage;
    };

    class CountFunctor
    {
    public:
        CountFunctor() : uiCount(0) {}

        BSContainer::ForEachResult operator()(const BSTSmartPointer<GameScript::DelayFunctor>&)
        {
            ++uiCount;
            return BSContainer::kContinue;
        }

        unsigned int uiCount;
    };
}

// src: PC_PDB_2019 (GameVM)
class GameVM
{
private:
    // src: PC_PDB_2019 0x1413779c0
    bool SaveDelayFunctorQueue(
        BSStorage& arkStorage,
        const BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> >* apQueue) const;
};

// src: PC_PDB_2019 0x1413779c0
bool GameVM::SaveDelayFunctorQueue(
    BSStorage& arkStorage,
    const BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> >* apQueue) const
{
    CountFunctor kCounter;
    apQueue->ForEach(kCounter);

    bool bSuccess = (arkStorage.Write(kCounter.uiCount) == BSStorageDefs::kSuccess);
    if (bSuccess)
    {
        SaveDelayedFunctorsFunctor kSaver(arkStorage);
        apQueue->ForEach(kSaver);
        bSuccess = kSaver.bSuccess;
    }

    return bSuccess;
}
}   // namespace ns_GameVM_SaveDelayFunctorQueue

// @f4 0x141377f20  game/script/BGSGameVM.cpp:414
namespace ns_BaseCallbackAdapter_Save {
namespace BSStorageDefs {
enum ErrorCode { OK = 0 };
struct StreamBuffer {
    uint64_t Capacity;
    void* Buffer;
    uint8_t* pHead;
};
}
class BSStorage {
public:
    virtual void Method0();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual int WriteBytes(uint64_t count, const void* data);
protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t count);
public:
    uint32_t refCount;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
    template <class T> int Write(T code) {
        int error;
        if (UseStreamBuffer && upStreamBuffer) {
            error = PrepareStreamBuffer(sizeof(T));
            if (error == 0) {
                BSStorageDefs::StreamBuffer* stream = upStreamBuffer;
                memcpy(stream->pHead, &code, sizeof(T));
                stream->pHead += sizeof(T);
            }
        } else {
            error = WriteBytes(sizeof(T), &code);
        }
        return error;
    }
};
int BSStorage_Write_unsigned_int(BSStorage* storage, unsigned int value);
namespace {
class BaseCallbackAdapter {
public:
    virtual void Method0();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual void Method5();
    virtual void Method6();
    virtual int GetType() const;
    virtual bool HasCallback() const;
    virtual bool SaveCallback(BSStorage& storage) const;
    uint64_t field08;
    uint64_t field10;
    uint32_t data;
    bool Save(BSStorage& storage) const;
};
// src: PC_PDB_2019 0x141377f20
bool BaseCallbackAdapter::Save(BSStorage& arStorage) const
{
    int type = HasCallback() ? GetType() : 0;
    uint8_t code = (uint8_t)type;
    bool result = arStorage.Write(code) == 0;
    if (result && type) {
        result = SaveCallback(arStorage) && BSStorage_Write_unsigned_int(&arStorage, data) == 0;
    }
    return result;
}
}
}   // namespace ns_BaseCallbackAdapter_Save

// @f4 0x1413781c0  game/script/BGSGameVM.cpp:473
namespace ns_BaseCallbackAdapter_IncrementWaiting {
struct BSSpinLock
{
    long OwningThread;
    long uiLockCount;

    void Release()
    {
        const long previous = uiLockCount;
        const long remaining = previous - 1;
        if (remaining == 0)
        {
            OwningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&uiLockCount, remaining, previous);
        }
        else
        {
            _InterlockedDecrement(&uiLockCount);
        }
    }
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);

struct ScopedLock
{
    BSSpinLock* lock;

    void Acquire(BSSpinLock* target)
    {
        lock = target;
        BSSpinLock_Lock(lock, 0);
    }

    void Release()
    {
        if (lock)
            lock->Release();
    }
};

struct BaseCallbackAdapter
{
    void* dispatch;
    void* context;
    BSSpinLock lock;
    uint32_t count;

    void BaseCallbackAdapter_IncrementWaiting();
};

void BaseCallbackAdapter::BaseCallbackAdapter_IncrementWaiting()
{
    ScopedLock guard;
    guard.Acquire(&lock);
    ++count;
    guard.Release();
}
}   // namespace ns_BaseCallbackAdapter_IncrementWaiting

// @f4 0x141378220  game/script/BGSGameVM.cpp:480
namespace ns_BaseCallbackAdapter_DecrementWaitingAndCall {
// The interlocked intrinsics take a pointer to a volatile long.
typedef volatile long InterlockedLong;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount) throw();

struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            if (count - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((InterlockedLong*)&lock->lockCount, 0, count);
            } else {
                _InterlockedDecrement((InterlockedLong*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other) throw();
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

// An object waiting on several pending results: when the last one arrives, it is notified with the stored value.  src: reasoned (layout from use)
class BaseCallbackAdapter {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void OnAllResultsReady(PapyrusVariable* value);

    void ReleasePendingResult();

    void* unk08;
    BSSpinLock lock;
    uint32_t pending;
    PapyrusVariable result;
};

// src: reasoned name (under the lock, counts one pending result down; when none remain, notifies with a copy of the stored value)
void BaseCallbackAdapter::ReleasePendingResult()
{
    PapyrusVariable retVal;
    uint32_t remaining;
    {
        BSAutoLock guard(&lock);
        if (pending)
            --pending;
        remaining = pending;
        if (!remaining)
            BSScript_Variable_Assign(&retVal, &result);
    }
    if (!remaining)
        OnAllResultsReady(&retVal);
    BSScript_Variable_Cleanup(&retVal);
}
}   // namespace ns_BaseCallbackAdapter_DecrementWaitingAndCall

// @f4 0x1413782d0  game/script/BGSGameVM.cpp:506
namespace ns_EventCallbackAdapter_SaveImpl {
// The part of the target's vtable this function uses.  src: reasoned name
struct IEventCallback;

struct QueryTargetVtable
{
    void* m_pUnused[0x10 / 8];
    bool (*m_pQuery)(IEventCallback* aSelf);
};

// The object whose virtual function answers the query.  src: reasoned name
struct IEventCallback
{
    QueryTargetVtable* m_pVtable;  // +0x00
};

// The holder of the target.  src: reasoned name
struct EventCallbackAdapter
{
    char pad0[0x30];
    IEventCallback* m_pTarget;  // +0x30
    bool SaveImpl();
};

// Asks the held target, or answers false when there is none.
// src: reasoned name
bool EventCallbackAdapter::SaveImpl()
{
    IEventCallback* target = m_pTarget;
    if (target != NULL)
        return (target->m_pVtable)->m_pQuery(target);
    return false;
}
}   // namespace ns_EventCallbackAdapter_SaveImpl

// @f4 0x1413782f0  game/script/BGSGameVM.cpp:519
namespace ns_EventCallbackAdapter_LoadImpl {
struct EventCallbackAdapter {
    char m_pad_0[0x30];
    char m_arr[1];
    void LoadImpl(unsigned __int64 a);
};

extern "C" void REFREventCallbacks_IEventCallback_LoadAndCreate(unsigned __int64, void*);
void EventCallbackAdapter::LoadImpl(unsigned __int64 aStorage) { REFREventCallbacks_IEventCallback_LoadAndCreate(aStorage, m_arr); }
}   // namespace ns_EventCallbackAdapter_LoadImpl

// @f4 0x141378310  game/script/BGSGameVM.cpp:526
namespace ns_EventCallbackAdapter_CallImpl {
// EventCallbackAdapter_CallImpl: calls virtual function 1 of the object held at +0x30.
// src: reasoned (name unknown)
class IEventCallback {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct EventCallbackAdapter {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    IEventCallback* inner;  // 30

    void EventCallbackAdapter_CallImpl();
};

void EventCallbackAdapter::EventCallbackAdapter_CallImpl()
{
    inner->Unk01();
}
}   // namespace ns_EventCallbackAdapter_CallImpl

// @f4 0x141378330  game/script/BGSGameVM.cpp:534
namespace ns_LatentCallback_SaveImpl {

class BSStorage {
public:
    virtual ~BSStorage();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual int Write(size_t size, const void* data);

    int BSStorage_PrepareStreamBuffer(size_t size);

    // Writes one value, through the buffer when buffering is on.
    template <class T>
    int WriteValue(T value) {
        if (UseStreamBuffer && buffer) {
            if (BSStorage_PrepareStreamBuffer(sizeof(T)) != 0) return 1;
            StreamBuffer* target = buffer;
            *reinterpret_cast<T*>(target->cursor) = value;
            target->cursor += sizeof(T);
            return 0;
        }
        return Write(sizeof(T), &value);
    }

    uint64_t unk08;
    StreamBuffer* buffer;
    bool UseStreamBuffer;
};

class LatentCallback {
public:
    virtual ~LatentCallback();

    bool SaveImpl(BSStorage& storage);

    uint8_t unk08[0x30];
    uint32_t unk38;
    uint8_t unk3C;
};

// Saves the callback's id and its flag.
bool LatentCallback::SaveImpl(BSStorage& arStorage) {
    if (arStorage.WriteValue(unk38) != 0 || arStorage.WriteValue(unk3C != 0) != 0) return false;
    return true;
}
}   // namespace ns_LatentCallback_SaveImpl

// @f4 0x141378420  game/script/BGSGameVM.cpp:544
namespace ns_LatentCallback_LoadImpl {
struct Tag {};

struct IVirtualMachine
{
    virtual void Release(uint32_t flags) = 0;
    long refCount;
};

struct Global
{
    void* unk00;
    void* m_toAddress;
    void* m_toClass;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    IVirtualMachine* replacement;
};

struct LatentCallback
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    IVirtualMachine* ref;
    uint32_t value;
    uint8_t flag;
};

struct BSStorage
{
    virtual void unk00() = 0;
    virtual void GetSize() = 0;
    virtual void GetPosition() = 0;
    virtual void Seek() = 0;
    virtual uint32_t getValue(uint32_t kind, void* out) = 0;
};

extern Global* BSTSingletonSDMBase_pinstanceS_GameVM;

bool LatentCallback_LoadImpl(LatentCallback* object, BSStorage* accessor, Tag)
{
    Global* global = BSTSingletonSDMBase_pinstanceS_GameVM;
    IVirtualMachine* previous = object->ref;
    IVirtualMachine* incoming = global->replacement;

    if (incoming != previous)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);
        object->ref = incoming;
        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->Release(1);
    }

    uint32_t firstValue;
    uint32_t firstStatus = accessor->getValue(4, &firstValue);
    if (firstStatus == 0)
        object->value = firstValue;

    uint8_t flag = 0;
    uint8_t secondValue;
    bool result;
    if (firstStatus == 0 && accessor->getValue(1, &secondValue) == 0)
    {
        flag = secondValue;
        result = true;
    }
    else
        result = false;

    object->flag = flag != 0;
    return result;
}
}   // namespace ns_LatentCallback_LoadImpl

// @f4 0x1413784e0  game/script/BGSGameVM.cpp:558
namespace ns_LatentCallback_CallImpl {
// src: PC_PDB_2019 0x1413784e0
// `anonymous namespace'::LatentCallback::CallImpl (Game/Script/BGSGameVM.cpp): hands a latent native call's result back to the VM.

namespace BSScript
{
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone = 0,
            kVar = 6
        };

        TypeInfo() : uiData(0) { eRawType = kNone; }
        TypeInfo(RawType aeType) : uiData(0) { eRawType = aeType; }

        RawType GetRawType() const;

        union {
            uint64_t uiData;
            RawType eRawType;
        };
    };

    class Variable
    {
    public:
        Variable() : uiValue(0) {}
        Variable(const TypeInfo& arType) : VarType(arType), uiValue(0) {}
        ~Variable() { Cleanup(); }

        void FromVar(const Variable& arVar) throw();

        TypeInfo VarType;        // 00
        uint64_t uiValue;        // 08

    private:
        void Cleanup() throw();
    };

    class IVirtualMachine
    {
    public:
        virtual void VirtualSlot00();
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
        virtual void ReturnFromLatent(uint32_t auiStackID, const Variable& arVal);   // 49
    };
}

extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;              // guard of noneVar
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;        // noneVar
void atexit_BSScript_Variable_QNoneValue_noneVar();                           // atexit destructor of noneVar
extern "C" int atexit(void (*apFunc)());

namespace
{
    // the shared "none" value returned by latent functions without a result
    inline const BSScript::Variable& GetNoneVar() throw()
    {
        if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
            BSScript_Variable_QNoneValue_local_static_guard |= 1;
            new (&BSScript_Variable_QNoneValue_noneVar) BSScript::Variable();
            atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
        }
        return BSScript_Variable_QNoneValue_noneVar;
    }

    class LatentCallback
    {
    public:
        virtual void VirtualSlot00();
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
        virtual void CallImpl(const BSScript::Variable& aRetVal) throw();   // 11

        char cBase[0x30 - 0x08];                 // 08 callback base data
        BSScript::IVirtualMachine* pVM;          // 30
        uint32_t uiStackID;                      // 38
        bool bReturnValue;                       // 3C
    };

    void LatentCallback::CallImpl(const BSScript::Variable& aRetVal) throw()
    {
        if (bReturnValue) {
            if (aRetVal.VarType.GetRawType() == BSScript::TypeInfo::kVar) {
                pVM->ReturnFromLatent(uiStackID, aRetVal);
            } else {
                BSScript::Variable wrappedVar((BSScript::TypeInfo(BSScript::TypeInfo::kVar)));
                wrappedVar.FromVar(aRetVal);
                pVM->ReturnFromLatent(uiStackID, wrappedVar);
            }
        } else {
            BSScript::IVirtualMachine* pMachine = pVM;
            pMachine->ReturnFromLatent(uiStackID, GetNoneVar());
        }
    }
}
}   // namespace ns_LatentCallback_CallImpl

// @f4 0x1413785d0  game/script/BGSGameVM.cpp:605
namespace ns_ValidateUserLogName {
const char* BSFixedString_QString(void* self);

bool ValidateUserLogName(void* asLogName)
{
    bool valid = true;
    const char* s = BSFixedString_QString(asLogName);
    while (*s && valid) {
        char c = *s;
        if (isalnum(c) || c == ' ' || c == '_')
            valid = true;
        else
            valid = false;
        ++s;
    }
    return valid;
}
}   // namespace ns_ValidateUserLogName

// @f4 0x1413787f0  game/script/BGSGameVM.cpp:1292
namespace ns_BGSGameVM_lambda_f3f42e8e_operator_call {
char* BSTObjectArena_Reserve_Object(char*);
void BSScript_Object_IncRef(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BGSGameVM_lambda_f3f42e8e_operator_call(char* self, char* apObj)
{
    char* value1 = *reinterpret_cast<char**>(self);
    char* result2 = BSTObjectArena_Reserve_Object(value1);
    if (result2 != 0) {
        *reinterpret_cast<char**>(result2) = apObj;
        if (apObj != 0) {
            BSScript_Object_IncRef(apObj);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSGameVM_lambda_f3f42e8e_operator_call

// @f4 0x141378840  game/script/BGSGameVM.cpp:1801
namespace ns_BGSGameVM_lambda_d9281a0a_operator_call {
extern "C" void GameScript_ObjectBindPolicy_InitScripts(void* self, void* ptr);

struct BGSGameVM_lambda_d9281a0a_operator_call_Inner {
    uint8_t unk00[0x1e0];
    void* vtable;
};

struct BGSGameVM_lambda_d9281a0a_operator_call_Outer {
    BGSGameVM_lambda_d9281a0a_operator_call_Inner* inner;
};

extern "C" int BGSGameVM_lambda_d9281a0a_operator_call(BGSGameVM_lambda_d9281a0a_operator_call_Outer* self, void* apRef)
{
    if (apRef != nullptr) {
        BGSGameVM_lambda_d9281a0a_operator_call_Inner* inner = self->inner;
        void* vtable = inner->vtable;
        void* result = (*reinterpret_cast<void*(**)(void*, int, void*)>(reinterpret_cast<uint8_t*>(vtable) + 0x38))(reinterpret_cast<uint8_t*>(inner) + 0x1e0, 0x40, apRef);
        GameScript_ObjectBindPolicy_InitScripts(reinterpret_cast<uint8_t*>(self->inner) + 0x288, result);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSGameVM_lambda_d9281a0a_operator_call

// @f4 0x1413788b0  game/script/BGSGameVM.cpp:1938
namespace ns_BGSGameVM_lambda_381c7b3e_operator_call {
void BSFixedString_ctor(uint64_t*);
char* BSFixedString_QString(uint64_t*);
void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(void*, const char*, char*);
void BSFixedString_operator_shl(char*, char*);
void BSFixedString_dtor(uint64_t*);
extern char str_empty[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSGameVM_lambda_381c7b3e_operator_call(char* self, char* aMessage)
{
    struct Local20 {
        uint64_t f0;
        uint64_t unused8;
        uint64_t unused10;
        uint64_t unused18;
        uint64_t unused20;
        uint64_t unused28;
        uint64_t unused30;
        uint64_t unused38;
        uint64_t unused40;
        uint64_t unused48;
        uint64_t unused50;
        uint64_t unused58;
        uint64_t unused60;
        uint64_t unused68;
        uint64_t unused70;
        uint64_t unused78;
        uint64_t unused80;
        uint64_t unused88;
        uint64_t unused90;
        uint64_t unused98;
        uint64_t unusedA0;
        uint64_t unusedA8;
        uint64_t unusedB0;
        uint64_t unusedB8;
        uint64_t unusedC0;
        uint64_t unusedC8;
        uint64_t unusedD0;
        uint64_t unusedD8;
        uint64_t unusedE0;
        uint64_t unusedE8;
        uint64_t unusedF0;
        uint64_t unusedF8;
        uint64_t unused100;
        uint64_t unused108;
        uint64_t unused110;
        uint64_t unused118;
        uint64_t unused120;
        uint64_t unused128;
        uint64_t unused130;
        uint64_t unused138;
        uint64_t unused140;
        uint64_t unused148;
        uint64_t unused150;
        uint64_t unused158;
        uint64_t unused160;
        uint64_t unused168;
        uint64_t unused170;
        uint64_t unused178;
        uint64_t unused180;
        uint64_t unused188;
        uint64_t unused190;
        uint64_t unused198;
        uint64_t unused1A0;
        uint64_t unused1A8;
        uint64_t unused1B0;
        uint64_t unused1B8;
        uint64_t unused1C0;
        uint64_t unused1C8;
        uint64_t unused1D0;
        uint64_t unused1D8;
        uint64_t unused1E0;
        uint64_t unused1E8;
        uint64_t unused1F0;
        uint64_t unused1F8;
        uint64_t unused200;
        uint64_t unused208;
        uint64_t unused210;
        uint64_t unused218;
        uint64_t unused220;
        uint64_t unused228;
        uint64_t unused230;
        uint64_t unused238;
        uint64_t unused240;
        uint64_t unused248;
        uint64_t unused250;
        uint64_t unused258;
        uint64_t unused260;
        uint64_t unused268;
        uint64_t unused270;
        uint64_t unused278;
        uint64_t unused280;
        uint64_t unused288;
        uint64_t unused290;
        uint64_t unused298;
        uint64_t unused2A0;
        uint64_t unused2A8;
        uint64_t unused2B0;
        uint64_t unused2B8;
        uint64_t unused2C0;
        uint64_t unused2C8;
        uint64_t unused2D0;
        uint64_t unused2D8;
        uint64_t unused2E0;
        uint64_t unused2E8;
        uint64_t unused2F0;
        uint64_t unused2F8;
        uint64_t unused300;
        uint64_t unused308;
        uint64_t unused310;
        uint64_t unused318;
        uint64_t unused320;
        uint64_t unused328;
        uint64_t unused330;
        uint64_t unused338;
        uint64_t unused340;
        uint64_t unused348;
        uint64_t unused350;
        uint64_t unused358;
        uint64_t unused360;
        uint64_t unused368;
        uint64_t unused370;
        uint64_t unused378;
        uint64_t unused380;
        uint64_t unused388;
        uint64_t unused390;
        uint64_t unused398;
        uint64_t unused3A0;
        uint64_t unused3A8;
        uint64_t unused3B0;
        uint64_t unused3B8;
        uint64_t unused3C0;
        uint64_t unused3C8;
        uint64_t unused3D0;
        uint64_t unused3D8;
        uint64_t unused3E0;
        uint64_t unused3E8;
        uint64_t unused3F0;
        uint64_t unused3F8;
        char* f400;
        uint32_t f408;
    };
    Local20 buffer;
    uint64_t out2;
    BSFixedString_ctor(&out2);
    char* value2 = *reinterpret_cast<char**>((self + 0x8));
    char* value3 = *reinterpret_cast<char**>(self);
    char* value4 = *reinterpret_cast<char**>((value2 + 0x1E0));
    (*reinterpret_cast<void (***)(char*, char*, uint64_t*)>((value2 + 0x1E0)))[15]((value2 + 0x1E0), value3, &out2);
    buffer.f400 = 0;
    buffer.f408 = 0;
    char* result6 = BSFixedString_QString(&out2);
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, "Persistence information for %s:", result6);
    char* f4002 = buffer.f400;
    char* value9 = f4002 != 0 ? f4002 : str_empty;
    BSFixedString_operator_shl(aMessage, value9);
    buffer.f400 = 0;
    BSFixedString_dtor(&out2);
}
}   // namespace ns_BGSGameVM_lambda_381c7b3e_operator_call

// @f4 0x141378970  game/script/BGSGameVM.cpp:1997
namespace ns_BGSGameVM_lambda_452e3826_ctor {
void BSFixedString_ctor_2(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BGSGameVM_lambda_452e3826_ctor(char* self, char* _AObject, void* _AScriptName, char* _This)
{
    char* v1 = *reinterpret_cast<char**>(_AObject);
    *reinterpret_cast<char**>(((self + 0x8) - 0x8)) = v1;
    BSFixedString_ctor_2((self + 0x8), _AScriptName);
    *reinterpret_cast<char**>((self + 0x10)) = _This;
    return self;
}
}   // namespace ns_BGSGameVM_lambda_452e3826_ctor

// @f4 0x141378ad0  game/script/BGSGameVM.cpp:2371
namespace ns_BGSGameVM_lambda_4483c9eb_operator_call {

// Stand-in for the owner: two object pointers, each resolved through the same lookup.
struct Owner
{
    void* first;
    void* second;
};

// Text buffer the formatting helper writes into; its result pointer follows the text.
struct FormatBuffer
{
    char text[0x400];
    const char* result;
    uint32_t length;
    FormatBuffer() : result(0), length(0) {}
};

extern char str_Failed_to_call_global_function_s_s_scrip;
extern char str_empty;

void* BSFixedString_QString(void* object);

void BSFixedString_operator_shl(BSFixedString* target, const char* text);
void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(FormatBuffer* buffer, const char* format, void* second, void* first);

// Generic: format a name from two looked-up objects, falling back to a fixed text when the result is empty.
void BGSGameVM_lambda_4483c9eb_operator_call(Owner* owner, BSFixedString* arError, void* unusedContext)
{
    FormatBuffer buffer;
    void* first = BSFixedString_QString(owner->second);
    void* second = BSFixedString_QString(owner->first);
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, &str_Failed_to_call_global_function_s_s_scrip, second, first);
    const char* text = buffer.result ? buffer.result : &str_empty;
    BSFixedString_operator_shl(arError, text);
}
}   // namespace ns_BGSGameVM_lambda_4483c9eb_operator_call

// @f4 0x141378b80  game/script/BGSGameVM.cpp:2392
namespace ns_BGSGameVM_lambda_70e12aa8_operator_call {

// Text builder: a character buffer followed by the resulting string pointer and its length.
struct TextBuilder {
    char buffer[0x400];
    const char* value;
    uint32_t length;
};

struct NodeInner {
    void* field_00;
};

struct NodeMiddle {
    NodeInner* inner;
};

struct NodeOuter {
    NodeMiddle* middle;
    void* node;
};

void BSFixedString_operator_shl(BSFixedString* name, const char* text);
void BSScript_Object_CastToString(NodeInner* inner, char* buffer, uint32_t size, uint32_t mode);
void* BSFixedString_QString(void* node);
void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(TextBuilder* builder, const char* format, void* value, char* text);

extern char str_Failed_to_call_member_function_s_on_s_fu;
extern char str_empty;

void BGSGameVM_lambda_70e12aa8_operator_call(NodeOuter* self, BSFixedString* arError) {
    char objectName[0x400];
    BSScript_Object_CastToString(self->middle->inner, objectName, 0x400, 0);
    TextBuilder buffer;
    buffer.value = 0;
    buffer.length = 0;
    void* node = BSFixedString_QString(self->node);
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, &str_Failed_to_call_member_function_s_on_s_fu, node, objectName);
    const char* value = buffer.value;
    BSFixedString_operator_shl(arError, value != 0 ? value : &str_empty);
}
}   // namespace ns_BGSGameVM_lambda_70e12aa8_operator_call

// @f4 0x141378c40  game/script/BGSGameVM.cpp:2416
namespace ns_BGSGameVM_lambda_ad1e7e20_operator_call {

// Text builder: a character buffer followed by the resulting string pointer and its length.
struct TextBuilder {
    char buffer[0x400];
    const char* value;
    uint32_t length;
};

struct NodeInner {
    void* field_00;
};

struct NodeMiddle {
    NodeInner* inner;
};

struct NodeOuter {
    NodeMiddle* middle;
    void* node;
};

void BSFixedString_operator_shl(BSFixedString* name, const char* text);
void BSScript_Object_CastToString(NodeInner* inner, char* buffer, uint32_t size, uint32_t mode);
void* BSFixedString_QString(void* node);
void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(TextBuilder* builder, const char* format, void* value, char* text);

extern char str_Failed_to_set_property_s_on_s_the_name_m;
extern char str_empty;

void BGSGameVM_lambda_ad1e7e20_operator_call(NodeOuter* self, BSFixedString* arError) {
    char objectName[0x400];
    BSScript_Object_CastToString(self->middle->inner, objectName, 0x400, 0);
    TextBuilder buffer;
    buffer.value = 0;
    buffer.length = 0;
    void* node = BSFixedString_QString(self->node);
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, &str_Failed_to_set_property_s_on_s_the_name_m, node, objectName);
    const char* value = buffer.value;
    BSFixedString_operator_shl(arError, value != 0 ? value : &str_empty);
}
}   // namespace ns_BGSGameVM_lambda_ad1e7e20_operator_call

// @f4 0x141378d00  game/script/BGSGameVM.cpp:2439
namespace ns_BGSGameVM_lambda_4b1b5559_operator_call {

// Text builder: a character buffer followed by the resulting string pointer and its length.
struct TextBuilder {
    char buffer[0x400];
    const char* value;
    uint32_t length;
};

struct NodeInner {
    void* field_00;
};

struct NodeMiddle {
    NodeInner* inner;
};

struct NodeOuter {
    NodeMiddle* middle;
    void* node;
};

void BSFixedString_operator_shl(BSFixedString* name, const char* text);
void BSScript_Object_CastToString(NodeInner* inner, char* buffer, uint32_t size, uint32_t mode);
void* BSFixedString_QString(void* node);
void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(TextBuilder* builder, const char* format, void* value, char* text);

extern char str_Failed_to_get_property_s_on_s_the_name_m;
extern char str_empty;

void BGSGameVM_lambda_4b1b5559_operator_call(NodeOuter* self, BSFixedString* arError) {
    char objectName[0x400];
    BSScript_Object_CastToString(self->middle->inner, objectName, 0x400, 0);
    TextBuilder buffer;
    buffer.value = 0;
    buffer.length = 0;
    void* node = BSFixedString_QString(self->node);
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, &str_Failed_to_get_property_s_on_s_the_name_m, node, objectName);
    const char* value = buffer.value;
    BSFixedString_operator_shl(arError, value != 0 ? value : &str_empty);
}
}   // namespace ns_BGSGameVM_lambda_4b1b5559_operator_call

// @f4 0x141378dc0  game/script/BGSGameVM.cpp:2475
namespace ns_BGSGameVM_lambda_f4e053b2_operator_call {
// src: PC_PDB_2019 0x141378dc0

class BSFixedString {
public:
    const char* pData;
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const char*);
    const char* QString() const;
};

template <class T, int N, class Policy>
class BSStringT;


template <class T, int N, class Policy>
class BSStringT {
public:
    char m_buffer[N];
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT() { pString = 0; }
    int SPrintF(const char*, ...);
};

typedef BSStringT<char, 1024, FixedLengthMemoryManagementPol> Buffer;

struct Quest {
    void** vtable;
    char pad08[0x0c];
    unsigned int formID;
    const char* GetFormEditorID() const {
        return ((const char* (*)(const Quest*))vtable[0x3a])(this);
    }
};

struct Lambda {
    Quest* quest;
    unsigned short stage;
    const std::function<void(BSFixedString&)>& getSourceName;
};

extern const char str_empty;

void BGSGameVM_lambda_f4e053b2_operator_call(const Lambda* self, BSFixedString& arError) throw()
{
    BSFixedString sourceName;
    if (self->getSourceName) {
        self->getSourceName(sourceName);
    } else {
        sourceName = "<unknown>";
    }

    Buffer buffer;
    const char* sourceNameText = sourceName.QString();
    Quest* quest = self->quest;
    unsigned int formID = quest->formID;
    unsigned short stage = self->stage;
    const char* questName = quest->GetFormEditorID();
    buffer.SPrintF("%s (%08X): Quest stage %u set by %s",
                   questName, formID, stage, sourceNameText);
    arError = buffer.pString ? buffer.pString : &str_empty;
}
}   // namespace ns_BGSGameVM_lambda_f4e053b2_operator_call

// @f4 0x141378f00  game/script/BGSGameVM.cpp:2716
namespace ns_BGSGameVM_lambda_06310060_operator_call {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* apString);
    const char* pData;
};


struct VersionErrorFunctor
{
    const uint16_t* pVersion;

    void operator()(BSFixedString& arsError) const;
};

// src: PC_PDB_2019 0x141378f00
void VersionErrorFunctor::operator()(BSFixedString& arsError) const
{
    BSStringT<char, 1024, FixedLengthMemoryManagementPol> kMessage;
    kMessage.SPrintF("GameVM save file version number is too new. Expected %u or lower, found %u", 0x11, *pVersion);
    arsError = kMessage.c_str();
}
}   // namespace ns_BGSGameVM_lambda_06310060_operator_call

// @f4 0x141379020  game/script/BGSGameVM.cpp:3031
extern "C" {
    extern const char str_Count_of_s_stacks_is_over_our_warning_th[];
    extern const char str_empty[];
    void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(void* buf, const char* fmt, void* arg);
    void BSFixedString_operator_shl(void* dst, const char* s);
}

struct FmtBuf {
    char buf[0x400];
    const char* ptr;
    uint32_t f408;
    FmtBuf() : ptr(0), f408(0) {}
    const char* CStr() const { return ptr ? ptr : str_empty; }
};

// Formats the object tag string into a stack buffer and assigns the destination string.
// src: reasoned name
void FormatLabel(void*** a, void* dst) {
    FmtBuf b;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&b, str_Count_of_s_stacks_is_over_our_warning_th, **a);
    BSFixedString_operator_shl(dst, b.CStr());
}

// @f4 0x141379090  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSGameVM_lambda_be5b9ff7_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x141379110  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameVM_lambda_aef38fe0_operator_call {
extern char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
extern void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void*, void*, uint32_t);

// Param1: dword at +0x00.
struct P1_187 {
    uint32_t f00;           // +0x00
};

bool BGSGameVM_lambda_aef38fe0_operator_call(P1_187* self, void** aHandle)
{
    void* v = *aHandle;
    if (v) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, v, self->f00);
    }
    return false;
}
}   // namespace ns_BGSGameVM_lambda_aef38fe0_operator_call

// @f4 0x141379180  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameVM {

// Returns the handle's text.
const char* BSFixedString_QString(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* BSScript_TypeInfo_ctor_ObjectTypeInfo(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* BSScript_TypeInfo_GetObjectTypeInfo(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t BSScript_Object_DecRef(Object* object);
// Destroys the object's contents.
void BSScript_Object_dtor(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(ObjectPool* pool, int32_t* initState);
void MemoryManager_Deallocate(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && BSScript_Object_DecRef(object) == 0)
        {
            BSScript_Object_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void BSScript_Variable_Cleanup(Variable* variable);
// Stores an object in the variable.
void BSScript_Variable_FromObject_BSScriptVariable(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void BSScript_Internal_BindCObject_TESObjectREFR_BGSGameVM(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x40: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameVM(const void* form, IVirtualMachine* arVM)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (arVM->GetScriptObjectType(0x40, typeInfo))
                source = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        ObjectPointer pnewObj;
        pnewObj.pointer = NULL;
        uint64_t handle = arVM->GetObjectHandlePolicy()->GetHandleForObject(0x40, form);
        const char* className = BSFixedString_QString(&typeInfo->name);
        if (!arVM->FindBoundObject(handle, className, false, pnewObj, false)
            && arVM->CreateObject(typeInfo->name, pnewObj) && pnewObj.pointer)
        {
            BSScript_Internal_BindCObject_TESObjectREFR_BGSGameVM(&pnewObj, form, arVM->GetObjectHandlePolicy(), arVM);
        }

        if (pnewObj.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = BSScript_TypeInfo_ctor_ObjectTypeInfo(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            BSScript_Variable_Cleanup(&previous);
            BSScript_Variable_FromObject_BSScriptVariable(&result, &pnewObj);
        }
        pnewObj.Release();
    }
    return result;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameVM

// @f4 0x1413793d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameVM_lambda_54d1b435_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSGameVM_lambda_54d1b435_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSGameVM_lambda_54d1b435_operator_call

// @f4 0x1413793f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameVM_lambda_54d1b435_helper_func_cdecl {
struct EventSource;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, void* sink);

// Registers the sink with the global event source; always succeeds.
bool BGSGameVM_lambda_54d1b435_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSGameVM_lambda_54d1b435_helper_func_cdecl

// @f4 0x141379480  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameVM_lambda_e81fdcc5_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameVM_lambda_e81fdcc5_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSGameVM_lambda_e81fdcc5_operator_call

// @f4 0x1413794d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameVM_lambda_e81fdcc5_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameVM_lambda_e81fdcc5_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSGameVM_lambda_e81fdcc5_helper_func_cdecl

// @f4 0x141379530  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSGameVM {
struct ObjectTypeInfo
{
    virtual void* destroy(uint32_t flags);
    uint32_t uiRefCount;
    uint32_t field_0c;
    uint8_t field_10;
};

struct Object
{
    void* field_00;
    ObjectTypeInfo* pType;
};

struct Wrapper
{
    Object* node;
};

struct IObjectHandlePolicy
{
    virtual void slot_00();
    virtual bool slot_08(uint32_t value, void* item);
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void* slot_30();
    virtual void* slot_38(uint32_t size, void* owner);
};

struct Registry;
extern void BSScript_ObjectBindPolicy_BindObject(Registry* registry, void* owner, void* item);

struct IVirtualMachine
{
    virtual void slot_00();
    virtual void slot_08();
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void slot_30();
    virtual void slot_38();
    virtual void slot_40();
    virtual void slot_48();
    virtual void slot_50();
    virtual void slot_58();
    virtual bool slot_60(void* key, uint32_t* result);
    virtual void slot_68();
    virtual void slot_70();
    virtual void slot_78();
    virtual void slot_80();
    virtual void slot_88();
    virtual void slot_90();
    virtual void slot_98();
    virtual void slot_a0();
    virtual void slot_a8();
    virtual void slot_b0();
    virtual void slot_b8();
    virtual void slot_c0();
    virtual void slot_c8();
    virtual void slot_d0();
    virtual void slot_d8();
    virtual void slot_e0();
    virtual void slot_e8();
    virtual void slot_f0();
    virtual void slot_f8();
    virtual void slot_100();
    virtual void slot_108();
    virtual void slot_110();
    virtual void slot_118();
    virtual void slot_120();
    virtual void slot_128();
    virtual void slot_130();
    virtual void slot_138();
    virtual void slot_140();
    virtual void slot_148();
    virtual void slot_150();
    virtual void slot_158();
    virtual void slot_160();
    virtual void slot_168();
    virtual void slot_170();
    virtual void slot_178();
    virtual void slot_180();
    virtual void slot_188();
    virtual void slot_190();
    virtual void slot_198();
    virtual void slot_1a0();
    virtual Registry* slot_1a8();
};

// Looks up a value through a shared object and, if it is accepted, forwards it to a registry.
void BSScript_Internal_BindCObject_TESObjectREFR_BGSGameVM(Wrapper* wrapper, void* akCObj, IObjectHandlePolicy* akHandlePolicy, IVirtualMachine* arVM)
{
    ObjectTypeInfo* shared = 0;
    uint32_t value = 0;
    if (wrapper->node->pType) {
        shared = wrapper->node->pType;
        _InterlockedIncrement(&shared->uiRefCount);
    }
    if (arVM->slot_60(&shared->field_10, &value)) {
        void* item = akHandlePolicy->slot_38(0x40, akCObj);
        if (akHandlePolicy->slot_08(value, item) || item == akHandlePolicy->slot_30()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->slot_1a8(), wrapper, item);
        }
    }
    if (shared) {
        if (_InterlockedDecrement(&shared->uiRefCount) == 0) {
            shared->destroy(1);
        }
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSGameVM

// @f4 0x1413796c0  bscore/bstscrapfunction.h:74
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameVM {
// src: RTTI vtable std::_Func_impl<_Callable_obj<SingleSimpleArgument<...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_SingleSimpleArgument_uint[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// GameScript SingleSimpleArgument<...>: the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct SingleSimpleArgumentCallable {
    uint32_t field00;
    uint8_t unknown04[0x4];
    uint64_t field08;
    SingleSimpleArgumentCallable(const SingleSimpleArgumentCallable& other)
        : field00(other.field00), field08(other.field08) {}
};

// The stored function object for this callable.
struct SingleSimpleArgumentFunctionImpl {
    const void* vtable;
    SingleSimpleArgumentCallable callable;
    ThreadScrapAllocatorCopy allocator;
    explicit SingleSimpleArgumentFunctionImpl(const SingleSimpleArgumentCallable& source) : vtable(std_Func_impl_vftable_SingleSimpleArgument_uint), callable(source) {}
};

// src: RTTI (std::function constructor from the callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* ThreadScrapFunction_SingleSimpleArgument_Construct(ScriptArrayCallbackFunction* function, const SingleSimpleArgumentCallable& aFunc)
{
    ThreadScrapSTLAllocator allocator;
    SingleSimpleArgumentCallable callable(aFunc);
    void* block = allocator.allocate(sizeof(SingleSimpleArgumentFunctionImpl));
    function->impl = block ? new (block) SingleSimpleArgumentFunctionImpl(callable) : 0;
    return function;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameVM

// @f4 0x141379960  bscore/BSTObjectArena.h:195
namespace ns_BSTObjectArena_Add_BSScript_Object {
extern void** BSTObjectArena_Reserve_Object(void* array);
extern void BSScript_Object_IncRef(void* object);
// src: reasoned name; appends and retains an object, returning its final index.
unsigned int AppendRetainedObject(void* array, void* aP0)
{
    void** slot = BSTObjectArena_Reserve_Object(array);
    if (slot) {
        *slot = aP0;
        if (aP0)
            BSScript_Object_IncRef(aP0);
    }
    return *reinterpret_cast<unsigned int*>(static_cast<char*>(array) + 0x38) - 1;
}
}   // namespace ns_BSTObjectArena_Add_BSScript_Object

// @f4 0x1413799a0  bscore/bstfreelist.h:156
namespace ns_BSTFreeList_Allocate_BSTSmartPointer {
// A ref-counted object: the count is the first member of this base (a derived class with a
// vtable has it at +8). DecRef returns the count after the decrement.
struct BSIntrusiveRefCounted
{
    void IncRef() throw() { _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() throw() { return _InterlockedExchangeAdd(&uiRefCount, -1) - 1; }

    unsigned int uiRefCount;  // 0x00
};

namespace GameScript
{
    class DelayFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~DelayFunctor() throw();

        unsigned int uiStackID;  // 0x10
    };
}

template <class T0>
struct BSTSmartPointerIntrusiveRefCount
{
    static T0* Acquire(T0* apPtr) throw()
    {
        if (apPtr)
            _InterlockedIncrement((&static_cast<BSIntrusiveRefCounted*>(apPtr)->uiRefCount));
        return apPtr;
    }

    static void Release(T0* apPtr) throw()
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

template <class T0, template <class> class T1>
class BSTSmartPointer
{
public:
    BSTSmartPointer() throw() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer<T0, T1>& aRhs) throw() : pPtr(aRhs.pPtr) { T1<T0>::Acquire(pPtr); }
    BSTSmartPointer(T0* apPtr) throw() : pPtr(apPtr) { T1<T0>::Acquire(apPtr); }
    ~BSTSmartPointer() throw() { T1<T0>::Release(pPtr); }

    const BSTSmartPointer<T0, T1>& operator=(T0* apRhs) throw()
    {
        T0* pOldPtr = pPtr;
        if (apRhs != pOldPtr)
        {
            T1<T0>::Acquire(apRhs);
            pPtr = apRhs;
            T1<T0>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer<T0, T1>& operator=(const BSTSmartPointer<T0, T1>& aRhs) throw()
    {
        T0* pOldPtr = pPtr;
        if (aRhs.pPtr != pOldPtr)
        {
            T1<T0>::Acquire(aRhs.pPtr);
            pPtr = aRhs.pPtr;
            T1<T0>::Release(pOldPtr);
        }
        return *this;
    }

    T0* pPtr;  // 0x00
};

// One slot of a free list: the constructed element and the next free slot.
template <class T0>
struct BSTFreeListElem
{
    T0& Elem() { return *reinterpret_cast<T0*>(RawElem); }

    // Copies aP0 into the slot (the by-value parameter is the caller's copy of the argument).
    template <class T2>
    void ConstructElem(T2 aP0) throw()
    {
        if (this)
            new (&Elem()) T0(aP0);
    }

    unsigned char RawElem[sizeof(T0)];  // 0x00: the element
    BSTFreeListElem<T0>* pNext;         // 0x08
};

template <class T0>
class BSTFreeList
{
public:
    virtual ~BSTFreeList();

    // src: PC_PDB_2019 0x1413799a0
    template <class T2>
    bool Allocate(BSTFreeListElem<T0>*& apResult, T2 aP0)
    {
        // Take the lock (0 = free), pop the head of the free list, release the lock (1 = held).
        bool bResult;
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0)
        {
        }
        _mm_mfence();
        if (pFree)
        {
            apResult = pFree;
            pFree = apResult->pNext;
            apResult->pNext = 0;
            bResult = true;
        }
        else
        {
            bResult = false;
            apResult = 0;
        }
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);

        // Q14: the functor pointer is read once, right after the unlock, so that this one load serves
        // the copy into the slot and the release of the parameter on both ways out (the game's code
        // loads it before the bResult test). The test of pPtr keeps that load ahead of the branch;
        // it changes nothing on this path, where bResult is already false.
        GameScript::DelayFunctor* pPtr = aP0.pPtr;
        if (bResult)
        {
            apResult->ConstructElem(aP0);
            return true;
        }
        if (pPtr == 0)
            return false;
        return bResult;
    }

    unsigned int uiLock;              // 0x08
    BSTFreeListElem<T0>* pFree;       // 0x10
};

typedef BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> DelayFunctorPtr;

// The instantiation the game keeps (BGSGameVM.cpp).
template bool BSTFreeList<DelayFunctorPtr>::Allocate<DelayFunctorPtr>(BSTFreeListElem<DelayFunctorPtr>*& apResult, DelayFunctorPtr aP0);
}   // namespace ns_BSTFreeList_Allocate_BSTSmartPointer

// @f4 0x141379ae0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_ErrorLogger {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/dtor names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ScatterTableEntry
{
    BSFixedString key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove keyed by BSFixedString: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const BSFixedString* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        entry->key.~BSFixedString();
                    } else {
                        entry->next = 0;
                        entry->key.~BSFixedString();
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_ErrorLogger

// @f4 0x141379cc0  bscore/bstscrapfunction.h:51
namespace ns_BSCore_CreateThreadScrapFunction_BGSGameVM {
// src: RTTI vtable std::_Func_impl<_Callable_obj<SingleSimpleArgument<...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_SingleSimpleArgument_uint[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// GameScript SingleSimpleArgument<...>: the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct SingleSimpleArgumentCallable {
    uint32_t field00;
    uint8_t unknown04[0x4];
    uint64_t field08;
    SingleSimpleArgumentCallable(const SingleSimpleArgumentCallable& other)
        : field00(other.field00), field08(other.field08) {}
};

// The stored function object for this callable.
struct SingleSimpleArgumentFunctionImpl {
    const void* vtable;
    SingleSimpleArgumentCallable callable;
    ThreadScrapAllocatorCopy allocator;
    explicit SingleSimpleArgumentFunctionImpl(const SingleSimpleArgumentCallable& source) : vtable(std_Func_impl_vftable_SingleSimpleArgument_uint), callable(source) {}
};

// src: RTTI (std::function constructor from the callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* ThreadScrapFunction_SingleSimpleArgument_Construct(ScriptArrayCallbackFunction* function, const SingleSimpleArgumentCallable& arFunctor)
{
    ThreadScrapSTLAllocator allocator;
    SingleSimpleArgumentCallable callable(arFunctor);
    void* block = allocator.allocate(sizeof(SingleSimpleArgumentFunctionImpl));
    function->impl = block ? new (block) SingleSimpleArgumentFunctionImpl(callable) : 0;
    return function;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_BGSGameVM

// @f4 0x141379da0  bscore/bstarrayalg.h:197
namespace ns_Find_GameScript_StatsEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_GameScript_StatsEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_GameScript_StatsEvent_ArrayEqualFunctor

// @f4 0x141379df0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_GameScript_StatsEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_GameScript_StatsEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_GameScript_StatsEvent

// @f4 0x141379e90  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_EffectEventRelayFunctor {
struct Target { virtual void v0(); };

struct IObjectHandlePolicy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual IObjectHandlePolicy* Add(uint32_t id, void* item);
};

struct IVirtualMachine {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42();
    virtual void Apply(IObjectHandlePolicy* s, void* ctx, void* a, void* b, void* c);
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual IObjectHandlePolicy* GetSub();
};

struct Item {
    char pad[0x8c];
    uint16_t count;
};

struct EffectEventRelayFunctor {
    void* sEventName;
    void* ArgsGenerator;
    IVirtualMachine* rVM;
    void* EventFilter;
    char p20[8];
};

struct List {
    Item** data;
    uint64_t pad08;
    uint32_t size;

    Item** begin() { return size == 0 ? 0 : data; }
    Item** end() { return size == 0 ? 0 : data + size; }
};

int BSTArray_ForEach_EffectEventRelayFunctor(List* list, EffectEventRelayFunctor* functor)
{
    Item** it = list->begin();
    Item** last = list->end();
    for (; it != last; ++it) {
        Item* item = *it;
        if (item && item->count) {
            IObjectHandlePolicy* s = functor->rVM->GetSub();
            IObjectHandlePolicy* r = s->Add(0xa3, *it);
            functor->rVM->Apply(r, functor, functor->ArgsGenerator, functor->EventFilter, functor->p20);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_EffectEventRelayFunctor

// @f4 0x141379f40  game/magic/MagicTarget.h:62
namespace ns_ActiveEffectList_ForEach_EffectEventRelayFunctor {
class TESObjectREFR;

void BSTArray_ForEach_EffectEventRelayFunctor(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ProcessUnk18();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ProcessUnk18()
{
    unk18++;
    BSTArray_ForEach_EffectEventRelayFunctor(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_EffectEventRelayFunctor

// @f4 0x141379f60  bssystem/BSTMessageQueue.h:467
namespace ns_BSTCommonLLMessageQueue_ForEach_BSTSmartPointer {
struct Node
{
    void* data;                 // 0x00
    Node* next;       // 0x08
};

struct SaveDelayedFunctorsFunctor
{
    bool bSuccess;                    // 0x00
    void* rkStorage;                  // 0x08
};

bool GameScript_DelayFunctor_Save(void* data, void* arg) throw();

struct Registry
{
    char pad00[8];
    volatile long lock;         // 0x08
    char pad0c[0x0c];
    Node* head;       // 0x18

    void BSTCommonLLMessageQueue_ForEach_BSTSmartPointer(SaveDelayedFunctorsFunctor* q);
};

void Registry::BSTCommonLLMessageQueue_ForEach_BSTSmartPointer(SaveDelayedFunctorsFunctor* akFunctor)
{
    bool acquired;
    do {
        acquired = _InterlockedCompareExchange(&lock, 1, 0) == 0;
    } while (!acquired);
    _mm_mfence();
    for (Node* node = head; node; node = node->next)
    {
        akFunctor->bSuccess = akFunctor->bSuccess && GameScript_DelayFunctor_Save(node->data, akFunctor->rkStorage);
        if (!akFunctor->bSuccess)
            break;
    }
    _mm_mfence();
    _InterlockedCompareExchange(&lock, 0, 1);
}
}   // namespace ns_BSTCommonLLMessageQueue_ForEach_BSTSmartPointer

// @f4 0x14137a010  game/magic/MagicTarget.h:258
namespace ns_MagicTarget_ForEachActiveEffect_EffectEventRelayFunctor {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct MagicTarget {
    virtual void Unknown00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual Node* Get() = 0;  // vtable +0x38
    void ForEachActiveEffect(Arg* arg);
};

void BSTArray_ForEach_EffectEventRelayFunctor(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (Node* node = Get()) {
        ++node->busy;
        BSTArray_ForEach_EffectEventRelayFunctor(node, arFunc);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_EffectEventRelayFunctor

// @f4 0x14137a050  shared/misc/GridCell.h:118
namespace ns_GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_d9281a0a {
class TESFileArray;

struct GridCellArray
{
    void* field_00;
    void* field_08;
    unsigned int iDimension;
};

TESObjectCELL** GridCellArray_Get(GridCellArray* grid, unsigned int x, unsigned int y);
int TESObjectCELL_ForEachReference_lambda_d9281a0a(TESObjectCELL* entry, void* target);

int GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_d9281a0a(GridCellArray* grid, void** arFunctor, TESObjectCELL* apStartCell)
{
    int ok = 1;
    for (unsigned int x = 0; x < grid->iDimension && ok == 1; ++x)
    {
        for (unsigned int y = 0; y < grid->iDimension && ok == 1; ++y)
        {
            TESObjectCELL* entry = *GridCellArray_Get(grid, x, y);
            if (entry && entry->cCellState == 8)
            {
                if (apStartCell)
                {
                    if (apStartCell != entry)
                        continue;
                    apStartCell = 0;
                }
                ok = TESObjectCELL_ForEachReference_lambda_d9281a0a(entry, *arFunctor);
            }
        }
    }
    return ok;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_d9281a0a

// @f4 0x14137a100  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_SaveUserLogFunctor {
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->next; }

struct Iterator {
    Entry* current;
    Entry* limit;

    void Skip()
    {
        while (IsEmpty(current, limit))
            current++;
    }
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;

    Iterator begin()
    {
        Iterator it = { 0, 0 };
        if (entries) {
            it.current = entries;
            it.limit = entries + count;
            it.Skip();
        }
        return it;
    }

    Entry* end()
    {
        if (entries)
            return entries + count;
        return 0;
    }
};

extern int SaveUserLogFunctor_operator_call(void* visitor, Entry* entry, void* value);

// Calls a visitor on each used entry of a hash table until it returns something other than 1.
void BSTScatterTableBase_ForEachImpl_SaveUserLogFunctor(Table* table, void* aFunctor)
{
    Iterator it = table->begin();
    Entry* end = table->end();
    int result = 1;
    while (it.current != end && result == 1) {
        result = SaveUserLogFunctor_operator_call(aFunctor, it.current, it.current->value);
        do {
            it.current++;
        } while (it.current < it.limit && !it.current->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_SaveUserLogFunctor

// @f4 0x14137a1a0  shared/fileio/TES.h:522
namespace ns_TES_ForEachLoadedCell_ForEachReferenceFunc_lambda_d9281a0a {
// addr: 0x14053fd70
// src: Fallout4 PC_PDB_2019 0x14053fd70 TES::ForEachLoadedCell


struct ForEachReferenceFunc {
    void* pLambda;
};

struct TES {
    char pad[0x18];
    GridCellArray* pGridCellA;
    int ForEachLoadedCell(ForEachReferenceFunc& arFunc);
};

extern "C" void* tes_2;
extern "C" int GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_d9281a0a(void* apGrid, ForEachReferenceFunc& arFunc);
extern "C" TESObjectCELL* TES_GetSkyCell(const TES* apTES);
extern "C" int TESObjectCELL_ForEachReference_lambda_d9281a0a(TESObjectCELL* apCell, ForEachReferenceFunc aFunc);

int TES::ForEachLoadedCell(ForEachReferenceFunc& arFunc) {
    int iResult;
    TESObjectCELL* pInterior = *(TESObjectCELL**)((char*)tes_2 + 0x58);
    if (pInterior) {
        iResult = TESObjectCELL_ForEachReference_lambda_d9281a0a(pInterior, arFunc);
    } else {
        iResult = GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_d9281a0a(pGridCellA, arFunc);
        if (iResult == 1) {
            TESObjectCELL* pSky = TES_GetSkyCell(this);
            if (pSky && pSky->cCellState == 8)
                iResult = TESObjectCELL_ForEachReference_lambda_d9281a0a(pSky, arFunc);
        }
    }
    return iResult;
}
}   // namespace ns_TES_ForEachLoadedCell_ForEachReferenceFunc_lambda_d9281a0a

// @f4 0x14137a230  shared/fileio/TES.h:728
namespace ns_TES_ForEachLoadedReference_lambda_d9281a0a {
// src: PC_PDB_2019 0x14137a230
struct GridDistantArray;
struct NiDirectionalLight;
class lambda_d9281a0a2b23aa21a9e0a0f8519828da;
typedef lambda_d9281a0a2b23aa21a9e0a0f8519828da LoadedRefFunc;
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
using BSContainer::ForEachResult;
class TESObjectCELL;
class GridCellArray {
public:
    ForEachResult GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_d9281a0a(const ForEachReferenceFunc<LoadedRefFunc>& func, TESObjectCELL* apStartCell);
};


class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    ForEachResult TESObjectCELL_ForEachReference_lambda_d9281a0a(const LoadedRefFunc& func);
};

namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;

    TESObjectCELL* GetSkyCell() const;
    template<class F> ForEachResult ForEachLoadedReference(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* tes_2;

// src: PC_PDB_2019 0x14137a230
template<> ForEachResult TES::ForEachLoadedReference(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    TESObjectCELL* interior = tes_2->pInteriorCell;
    // Q14: End the grid callback's lifetime before visiting an individual cell.
    {
        ForEachReferenceFunc<LoadedRefFunc> func(arFunc);
        if (interior)
            goto visitInterior;
        result = pGridCellA->GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_d9281a0a(func, apStartCell);
    }
    if (result == BSContainer::kContinue) {
        TESObjectCELL* sky = GetSkyCell();
        if (sky && sky->cCellState == 8)
            result = sky->TESObjectCELL_ForEachReference_lambda_d9281a0a(arFunc);
    }
    goto done;

visitInterior:
    result = interior->TESObjectCELL_ForEachReference_lambda_d9281a0a(arFunc);
done:
    return result;
}
}   // namespace ns_TES_ForEachLoadedReference_lambda_d9281a0a

// @f4 0x14137a380  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameVM {
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameVM(HashMapCtl* map, BucketNode** apTable, unsigned int auiHashValue,
                   const unsigned long long* aKey, unsigned long long* aValue)
{
    BucketNode* hit = NULL;
    if (apTable != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & auiHashValue);
        BucketNode* nd = (BucketNode*)((unsigned char*)apTable + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *aKey;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *aValue = hit->value;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameVM

// @f4 0x14137a3f0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BasicEventHandler {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BasicEventHandler[];
extern void* BSTSingletonSDMBase_pinstanceS_BasicEventHandler;
void* GameScript_BasicEventHandler_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_BasicEventHandler(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BasicEventHandler == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BasicEventHandler = GameScript_BasicEventHandler_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BasicEventHandler, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BasicEventHandler

// @f4 0x14137a420  bscore/bstsingleton.h:186
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_FragmentEventHandler[];
extern void* BSTSingletonSDMBase_pinstanceS_FragmentEventHandler;
void* GameScript_FragmentEventHandler_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_FragmentEventHandler(void* apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_FragmentEventHandler == 0)
    {
        BSTSingletonSDMBase_pinstanceS_FragmentEventHandler = GameScript_FragmentEventHandler_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_FragmentEventHandler, apArg1);
    }
}

// @f4 0x14137a450  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_InventoryEventHandler {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_InventoryEventHandler[];
extern void* BSTSingletonSDMBase_pinstanceS_InventoryEventHandler;
void* GameScript_InventoryEventHandler_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_InventoryEventHandler(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_InventoryEventHandler == 0)
    {
        BSTSingletonSDMBase_pinstanceS_InventoryEventHandler = GameScript_InventoryEventHandler_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_InventoryEventHandler, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_InventoryEventHandler

// @f4 0x14137a480  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_TimerEventHandler {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_TimerEventHandler[];
extern void* BSTSingletonSDMBase_pinstanceS_TimerEventHandler;
void* GameScript_TimerEventHandler_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_TimerEventHandler(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_TimerEventHandler == 0)
    {
        BSTSingletonSDMBase_pinstanceS_TimerEventHandler = GameScript_TimerEventHandler_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_TimerEventHandler, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_TimerEventHandler

// @f4 0x14137a4b0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BasicEventHandler {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BasicEventHandler[];
extern void* BSTSingletonSDMBase_pinstanceS_BasicEventHandler;
void* GameScript_BasicEventHandler_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_BasicEventHandler(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BasicEventHandler == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BasicEventHandler = GameScript_BasicEventHandler_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BasicEventHandler, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BasicEventHandler

// @f4 0x14137a4e0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_FragmentEventHandler {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_FragmentEventHandler[];
extern void* BSTSingletonSDMBase_pinstanceS_FragmentEventHandler;
void* GameScript_FragmentEventHandler_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_FragmentEventHandler(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_FragmentEventHandler == 0)
    {
        BSTSingletonSDMBase_pinstanceS_FragmentEventHandler = GameScript_FragmentEventHandler_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_FragmentEventHandler, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_FragmentEventHandler

// @f4 0x14137a510  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_InventoryEventHandler {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_InventoryEventHandler[];
extern void* BSTSingletonSDMBase_pinstanceS_InventoryEventHandler;
void* GameScript_InventoryEventHandler_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_InventoryEventHandler(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_InventoryEventHandler == 0)
    {
        BSTSingletonSDMBase_pinstanceS_InventoryEventHandler = GameScript_InventoryEventHandler_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_InventoryEventHandler, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_InventoryEventHandler

// @f4 0x14137a540  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_TimerEventHandler {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_TimerEventHandler[];
extern void* BSTSingletonSDMBase_pinstanceS_TimerEventHandler;
void* GameScript_TimerEventHandler_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_TimerEventHandler(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_TimerEventHandler == 0)
    {
        BSTSingletonSDMBase_pinstanceS_TimerEventHandler = GameScript_TimerEventHandler_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_TimerEventHandler, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_TimerEventHandler

// @f4 0x14137a570  bscore/bstarrayalg.h:305
namespace ns_IsInArray_GameScript_StatsEvent_ArrayEqualFunctor {
struct BSTEventSinkGameScript_StatsEvent;  // BSTEventSink<GameScript::StatsEvent>

// BSTArray<BSTEventSink<GameScript::StatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkGameScript_StatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<GameScript::StatsEvent>*, BSTEventSink<GameScript::StatsEvent>*>: tells whether two items are the same.
struct BSTEventSinkGameScript_StatsEventEqualFunctor {
    bool operator()(const BSTEventSinkGameScript_StatsEvent* a, const BSTEventSinkGameScript_StatsEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkGameScript_StatsEventPtrArray& arArray, BSTEventSinkGameScript_StatsEvent*& arValue, BSTEventSinkGameScript_StatsEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkGameScript_StatsEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_GameScript_StatsEvent_ArrayEqualFunctor

// @f4 0x14137a5d0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_GameScript_StatsEvent {
struct BSTEventSinkGameScript_StatsEvent;  // BSTEventSink<GameScript::StatsEvent>

// BSTArray<BSTEventSink<GameScript::StatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkGameScript_StatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkGameScript_StatsEventPtrArray& arArray, BSTEventSinkGameScript_StatsEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkGameScript_StatsEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_GameScript_StatsEvent

// @f4 0x14137a630  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSScript_BoundScript_BSTSmartPointerIntrusiveRefCount {
struct ObjectPool;

struct RefSlot;
struct EntryObject;
// src: RTTI
struct Entry;

void BSScript_BoundScript_ClearProperties(void*);
void MemoryManager_Deallocate(ObjectPool*,void*,uint32_t);
void MemoryManager_UpdateInitState(ObjectPool*,int32_t*);
void BSFixedString_dtor(RefSlot*);

extern ObjectPool MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

struct EntryTable {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t EntryPages_Root_pVoidPrev;
    uint64_t EntryPages_Root_pVoidNext;
    Entry* entries;
};

// src: RTTI
struct Entry {
    void* unk00;
    EntryObject* object;
    int64_t unk10;
};

struct EntryObject {
    long refCount;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

int BSTScatterTableBase_KillTable_BSTSmartPointer_BSScript_BoundScript(EntryTable* self, void (*aFunctor)(Entry*, void*), bool abFreeMemory)
{
    Entry* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->unk10 != 0)
            {
                aFunctor(entry, &entry->object);
                EntryObject* object = entry->object;
                entry->unk10 = 0;
                if (object != nullptr)
                {
                    if (_InterlockedDecrement(&object->refCount) == 0)
                    {
                        BSScript_BoundScript_ClearProperties(object);
                        BSFixedString_dtor((RefSlot*)&object->unk08);
                        if (MemoryManager_Instance_uiinitFence != 2)
                        {
                            MemoryManager_UpdateInitState((ObjectPool*)&MemoryManager_Instance_cbuffer, (int32_t*)&MemoryManager_Instance_uiinitFence);
                        }
                        MemoryManager_Deallocate((ObjectPool*)&MemoryManager_Instance_cbuffer, object, 0);
                    }
                }
            }
            ++entry;
        }
        if (abFreeMemory)
        {
            Entry* released = self->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState((ObjectPool*)&MemoryManager_Instance_cbuffer, (int32_t*)&MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate((ObjectPool*)&MemoryManager_Instance_cbuffer, released, 0);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSScript_BoundScript_BSTSmartPointerIntrusiveRefCount

// @f4 0x14137a750  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_PackageFragments {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct SharedHolder
{
    long refCount;
};

void GameScript_FragmentSystem_PackageFragments_dtor(SharedHolder* holder);

struct Entry
{
    uint64_t field_00;
    SharedHolder* holder;
    void* payload;
};

typedef void (*EntryCallback)(Entry* entry, SharedHolder** holderSlot);

struct EntryList
{
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

// Runs a callback over each live entry, drops its shared reference, and optionally frees the storage.
void BSTScatterTableBase_KillTable_PackageFragments(EntryList* list, EntryCallback aFunctor, bool abFreeMemory)
{
    Entry* entry = list->entries;
    if (entry != 0)
    {
        uint32_t remaining = list->count;
        if (remaining != 0)
        {
            do
            {
                --remaining;
                if (entry->payload != 0)
                {
                    aFunctor(entry, &entry->holder);
                    SharedHolder* holder = entry->holder;
                    entry->payload = 0;
                    if (holder != 0 && _InterlockedDecrement(&holder->refCount) == 0)
                    {
                        GameScript_FragmentSystem_PackageFragments_dtor(holder);
                        if (MemoryManager_Instance_uiinitFence != 2)
                        {
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        }
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, holder, 0);
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory)
        {
            Entry* storage = list->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, 0);
            list->count = 0;
            list->entries = 0;
        }
    }
    else
    {
        list->count = 0;
    }
    list->field_08 = list->count;
    list->field_0c = list->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_PackageFragments

// @f4 0x14137a860  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_PerkFragments {
extern char BSTScatterTableKernel_NoOpFunctor_Fragment;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSTScatterTableBase_KillTable_Fragment(void* object, void* table, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

struct SharedBlock {
    long refCount;
    long field_04;
    void* field_08;
    char payload;
};

struct Entry {
    void* field_00;
    SharedBlock* shared;
    void* active;
};

typedef void (*EntryCallback)(Entry* entry, SharedBlock** shared);

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* EntryPages_Root_pVoidPrev;
    void* EntryPages_Root_pVoidNext;
    Entry* entries;
};

static inline void HeapFree(void* memory) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Runs a callback over every live entry, releases its shared block, and optionally frees the storage.
void BSTScatterTableBase_KillTable_PerkFragments(EntryTable* table, EntryCallback aFunctor, bool abFreeMemory) {
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->active) {
                    aFunctor(entry, &entry->shared);
                    SharedBlock* shared = entry->shared;
                    entry->active = 0;
                    if (shared) {
                        if (_InterlockedDecrement(&shared->refCount) == 0) {
                            BSTScatterTableBase_KillTable_Fragment(&shared->payload, &BSTScatterTableKernel_NoOpFunctor_Fragment, true);
                            HeapFree(shared);
                        }
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            HeapFree(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_PerkFragments

// @f4 0x14137a980  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_QuestFragments {
extern char BSTScatterTableKernel_NoOpFunctor_QuestStageFragments;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSTScatterTableBase_KillTable_QuestStageFragments(void* object, void* table, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

struct QuestFragments {
    long uiRefCount;
    long field_04;
    void* field_08;
    char payload;
};

struct Entry {
    void* field_00;
    QuestFragments* shared;
    void* active;
};

typedef void (*EntryCallback)(Entry* entry, QuestFragments** shared);

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* EntryPages_Root_pVoidPrev;
    void* EntryPages_Root_pVoidNext;
    Entry* entries;
};

static inline void HeapFree(void* memory) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Runs a callback over every live entry, releases its shared block, and optionally frees the storage.
void BSTScatterTableBase_KillTable_QuestFragments(EntryTable* table, EntryCallback aFunctor, bool abFreeMemory) {
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->active) {
                    aFunctor(entry, &entry->shared);
                    QuestFragments* shared = entry->shared;
                    entry->active = 0;
                    if (shared) {
                        if (_InterlockedDecrement(&shared->uiRefCount) == 0) {
                            BSTScatterTableBase_KillTable_QuestStageFragments(&shared->payload, &BSTScatterTableKernel_NoOpFunctor_QuestStageFragments, true);
                            HeapFree(shared);
                        }
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            HeapFree(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_QuestFragments

// @f4 0x14137aaa0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_SceneFragments {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct SharedHolder
{
    long refCount;
};

void GameScript_FragmentSystem_SceneFragments_dtor(SharedHolder* holder);

struct Entry
{
    uint64_t field_00;
    SharedHolder* holder;
    void* payload;
};

typedef void (*EntryCallback)(Entry* entry, SharedHolder** holderSlot);

struct EntryList
{
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

// Runs a callback over each live entry, drops its shared reference, and optionally frees the storage.
void BSTScatterTableBase_KillTable_SceneFragments(EntryList* list, EntryCallback aFunctor, bool abFreeMemory)
{
    Entry* entry = list->entries;
    if (entry != 0)
    {
        uint32_t remaining = list->count;
        if (remaining != 0)
        {
            do
            {
                --remaining;
                if (entry->payload != 0)
                {
                    aFunctor(entry, &entry->holder);
                    SharedHolder* holder = entry->holder;
                    entry->payload = 0;
                    if (holder != 0 && _InterlockedDecrement(&holder->refCount) == 0)
                    {
                        GameScript_FragmentSystem_SceneFragments_dtor(holder);
                        if (MemoryManager_Instance_uiinitFence != 2)
                        {
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        }
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, holder, 0);
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory)
        {
            Entry* storage = list->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, 0);
            list->count = 0;
            list->entries = 0;
        }
    }
    else
    {
        list->count = 0;
    }
    list->field_08 = list->count;
    list->field_0c = list->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_SceneFragments

// @f4 0x14137abb0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TerminalFragments {
extern char BSTScatterTableKernel_NoOpFunctor_Fragment;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSTScatterTableBase_KillTable_Fragment(void* object, void* table, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

struct SharedBlock {
    long refCount;
    long field_04;
    void* field_08;
    char payload;
};

struct Entry {
    void* field_00;
    SharedBlock* shared;
    void* active;
};

typedef void (*EntryCallback)(Entry* entry, SharedBlock** shared);

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* EntryPages_Root_pVoidPrev;
    void* EntryPages_Root_pVoidNext;
    Entry* entries;
};

static inline void HeapFree(void* memory) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Runs a callback over every live entry, releases its shared block, and optionally frees the storage.
void BSTScatterTableBase_KillTable_TerminalFragments(EntryTable* table, EntryCallback aFunctor, bool abFreeMemory) {
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->active) {
                    aFunctor(entry, &entry->shared);
                    SharedBlock* shared = entry->shared;
                    entry->active = 0;
                    if (shared) {
                        if (_InterlockedDecrement(&shared->refCount) == 0) {
                            BSTScatterTableBase_KillTable_Fragment(&shared->payload, &BSTScatterTableKernel_NoOpFunctor_Fragment, true);
                            HeapFree(shared);
                        }
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            HeapFree(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TerminalFragments

// @f4 0x14137acd0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSScript_ErrorLogger {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_BSScript_ErrorLogger(Container* container, void (*aFunctor)(Slot*, void**), bool abFreeMemory)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    aFunctor(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = container->data;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSScript_ErrorLogger

// @f4 0x14137ad90  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_ObjectBindPolicy_QueuedObject {
// Empties a hash table: hands every used entry to a callback, destroys its value and optionally frees the entry block.

// A reference-counted object; the class is not identified yet.
class Unknown_Object;

int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Returns a block to the engine heap, setting the heap up first if needed.
inline void FreeToEngineHeap(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Instance_cbuffer.Deallocate(block, false);
}

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            FreeToEngineHeap(held);
        }
    }

    Unknown_Object* object;
};

// An 8-byte member of a table value; the class is not identified yet.
struct Unknown_Member;
void BSScript_MergedBoundScript_dtor(Unknown_Member* member);

struct Unknown_Member
{
    ~Unknown_Member() { BSScript_MergedBoundScript_dtor(this); }

    uint64_t unk00;
};

// The part of a table value that only exists for type 1.
struct Unknown_ValueData
{
    Unknown_Ref ref;
    Unknown_Member member;
};

struct Unknown_Value
{
    uint32_t type;
    uint32_t unk04;
    Unknown_ValueData data;
    uint64_t unk20;
};

struct Unknown_Entry
{
    uint64_t key;
    Unknown_Value value;
    Unknown_Entry* next;
};

class Unknown_Table
{
public:
    typedef void (*EntryCallback)(Unknown_Entry* entry, Unknown_Value* value);

    void Clear(EntryCallback callback, bool freeEntries);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint64_t unk10;
    uint64_t unk18;
    Unknown_Entry* entries;
};

void Unknown_Table::Clear(EntryCallback aFunctor, bool abFreeMemory)
{
    if (entries) {
        Unknown_Entry* entry = entries;
        uint32_t count = capacity;
        while (count) {
            --count;
            if (entry->next) {
                Unknown_Value* value = &entry->value;
                aFunctor(entry, value);
                entry->next = 0;
                if (value->type == 1) {
                    value->data.member.~Unknown_Member();
                    value->data.ref.~Unknown_Ref();
                }
            }
            ++entry;
        }
        if (abFreeMemory) {
            FreeToEngineHeap(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    lastFree = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_ObjectBindPolicy_QueuedObject

// @f4 0x14137aec0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSTSmallSharedArray_BoundScript {
extern void BSScript_BoundScript_ClearProperties(void* p);
extern void BSFixedString_dtor(void* str);
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* initState);
extern void MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);

extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

__forceinline void BSFree(void* p) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, false);
}

struct BoundScript {
    volatile long refCount;
    uint32_t unk04;
    uint64_t str;
};

struct SmallSharedArr {
    uint32_t size;
    uint32_t unk04;
    BoundScript* ptr;

    __forceinline ~SmallSharedArr() {
        if (size == 1) {
            BoundScript* p = ptr;
            if (p && _InterlockedDecrement(&p->refCount) == 0) {
                BSScript_BoundScript_ClearProperties(p);
                BSFixedString_dtor(&p->str);
                BSFree(p);
            }
        }
    }
};

struct ScatterEntry {
    uint64_t key;
    SmallSharedArr value;
    ScatterEntry* next;

    __forceinline ~ScatterEntry() {
        next = 0;
    }
};

typedef void (*Callback)(const uint64_t&, const SmallSharedArr&);

struct ScatterTableBase {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    uint64_t unk18;
    ScatterEntry* entries;

    void KillTable(Callback fn, bool freeMem);
};

// src: PC_PDB_2019 0x14137aec0
void ScatterTableBase::KillTable(Callback aFunctor, bool abFreeMemory) {
    ScatterEntry* cur = entries;
    if (cur) {
        uint32_t rem = capacity;
        while (rem) {
            --rem;
            if (cur->next) {
                aFunctor(cur->key, cur->value);
                cur->~ScatterEntry();
            }
            ++cur;
        }
        if (abFreeMemory) {
            BSFree(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    freeCount = capacity;
    lastFreeIndex = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSTSmallSharedArray_BoundScript

// @f4 0x14137afe0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_UserLogDeleteFunctor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned) throw();

class ErrorLogger
{
public:
    virtual ~ErrorLogger();
};

struct Entry
{
    BSFixedString_dtor_ name;   // 0x00
    ErrorLogger* object;            // 0x08
    void* handle;                       // 0x10
};

struct Table
{
    char pad00[4];
    uint32_t count;             // 0x04
    uint32_t size;              // 0x08
    uint32_t size2;             // 0x0c
    char pad10[0x10];
    Entry* entries;   // 0x20

    void BSTScatterTableBase_KillTable_UserLogDeleteFunctor(void* unused, bool freeMemory);
};

void Table::BSTScatterTableBase_KillTable_UserLogDeleteFunctor(void* aFunctor, bool abFreeMemory)
{
    Entry* entry = entries;
    if (entry)
    {
        uint32_t n = count;
        if (n)
        {
            do
            {
                --n;
                if (entry->handle)
                {
                    if (entry->object)
                        delete entry->object;
                    entry->handle = 0;
                    entry->name.~BSFixedString_dtor_();
                }
                ++entry;
            } while (n != 0);
        }
        if (abFreeMemory)
        {
            void* memory = entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
            count = 0;
            entries = 0;
        }
    }
    else
        count = 0;
    size = count;
    size2 = count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_UserLogDeleteFunctor

// @f4 0x14137b0b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_char_16 {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_char_16(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_16

// @f4 0x14137b130  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_char_18 {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_char_18(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_18

// @f4 0x14137b1b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_char_21 {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_char_21(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_21

// @f4 0x14137b230  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_char_22 {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_char_22(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_22

// @f4 0x14137b2b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_char_25 {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_char_25(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_25

// @f4 0x14137b330  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_char_26 {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_char_26(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_26

// @f4 0x14137b3b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_char_37_BGSGameVM {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_char_37_BGSGameVM(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_37_BGSGameVM

// @f4 0x14137b430  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_char_44_BGSGameVM {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_char_44_BGSGameVM(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_44_BGSGameVM

// @f4 0x14137b4b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_char_45_BGSGameVM {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_char_45_BGSGameVM(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_45_BGSGameVM

// @f4 0x14137b530  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_char_50_BGSGameVM {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_char_50_BGSGameVM(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_50_BGSGameVM

// @f4 0x14137b5b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_char_54 {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_char_54(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_54

// @f4 0x14137b630  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_char_56_BGSGameVM {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_char_56_BGSGameVM(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_56_BGSGameVM

// @f4 0x14137b6b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_char_57_BGSGameVM {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_char_57_BGSGameVM(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_57_BGSGameVM

// @f4 0x14137b730  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_char_67 {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_char_67(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_67

// @f4 0x14137b7b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_char_72 {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_char_72(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_72

// @f4 0x14137b830  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_char_89 {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_char_89(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_89

// @f4 0x14137b8b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_char_101 {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_char_101(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_101

// @f4 0x14137b930  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_char_109 {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_char_109(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_109

// @f4 0x14137b9b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_char_15 {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_char_15(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_15

// @f4 0x14137ba30  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_char {
extern "C" void BSScript_ICachedErrorMessage_ctor(void* self);
extern "C" void BSFixedString_ctor(void* self);
extern "C" void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* msg, uint32_t flags);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSScript_ICachedErrorMessage_dtor(void* self);
extern "C" uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];

struct ErrorLogger {
    uint8_t unk00[0x10];
};

struct Msg {
    void* vftable;
    void* unk08;
    uint8_t unk10[0x10];
};

extern "C" void BSScript_ErrorLogger_PostError_char(ErrorLogger* self, void** aFunctorOrString, uint32_t aSeverity)
{
    void* rbx = *aFunctorOrString;
    Msg msg;
    BSScript_ICachedErrorMessage_ctor(&msg);
    msg.vftable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    msg.unk08 = rbx;
    BSFixedString_ctor(reinterpret_cast<uint8_t*>(&msg) + 0x10);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, &msg, aSeverity);
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(&msg) + 0x10);
    BSScript_ICachedErrorMessage_dtor(&msg);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char

// @f4 0x14137bab0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_06310060 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_06310060_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_06310060(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_06310060_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_06310060

// @f4 0x14137bb30  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_381c7b3e {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_381c7b3e_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_381c7b3e(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_381c7b3e_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_381c7b3e

// @f4 0x14137bbb0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_452e3826 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_452e3826_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_452e3826(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_452e3826_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_452e3826

// @f4 0x14137bc30  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_c44894a3 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_c44894a3_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_c44894a3(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_c44894a3_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_c44894a3

// @f4 0x14137bcb0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_f4e053b2 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_f4e053b2_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_f4e053b2(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_f4e053b2_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_f4e053b2

// @f4 0x14137c000  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_BSScript_ErrorLogger_NoOpPreviousValueFunctor {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry* m_next;     // 10

	ScatterEntry(const BSFixedString& a_key, void* const& a_value, ScatterEntry* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_ErrorLogger(ScatterEntry* a_entry, ScatterEntry* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry* m_eolPtr;   // 10

	ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSScript_ErrorLogger(ScatterEntry* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry* Find(ScatterEntry* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BSFixedString_BSScript_ErrorLogger_NoOpPreviousValueFunctor(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_BSFixedString_BSScript_ErrorLogger_NoOpPreviousValueFunctor(ScatterEntry* a_entries, unsigned int auiHashValue, const BSFixedString& aKey, void* const& aValue)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry* entry = &a_entries[auiHashValue & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry(aKey, aValue, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry* found = Find(entry, aKey);
			if (found) {
				found->m_value = aValue;
				inserted = true;
			} else {
				ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSScript_ErrorLogger(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_ErrorLogger(freeEntry, entry->m_next, aKey, aValue);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_ErrorLogger(entry, m_eolPtr, aKey, aValue);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_BSScript_ErrorLogger_NoOpPreviousValueFunctor

// @f4 0x14137c170  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BSScript_ErrorLogger_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BSScript_ErrorLogger(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSFixedString_BSScript_ErrorLogger_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSFixedString_BSScript_ErrorLogger_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_BSScript_ErrorLogger_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSScript_ErrorLogger(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BSScript_ErrorLogger_BSTScatterTableKernel

// @f4 0x14137c200  VC/xrefwrap:431
char* BSTObjectArena_Reserve_Object(char*);
void BSScript_Object_IncRef(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t std_Callable_obj_ApplyX_Object(char* self, char* _V0)
{
    char* value1 = *reinterpret_cast<char**>(self);
    char* value2 = *reinterpret_cast<char**>(_V0);
    char* result3 = BSTObjectArena_Reserve_Object(value1);
    if (result3 != 0) {
        *reinterpret_cast<char**>(result3) = value2;
        if (value2 != 0) {
            BSScript_Object_IncRef(value2);
        }
    }
    return 1;
}

// @f4 0x14137c3f0  bssystem/BSMemStorage.h:73
namespace ns_BSMemStorageAllocated_BSMemStorageHeapAllocator_ctor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct BSIntrusiveRefCounted
{
    uint32_t refCount;  // 08

    BSIntrusiveRefCounted() : refCount(0) {}
};

class BSStorage : public BSIntrusiveRefCounted
{
public:
    BSStorage() : upStreamBuffer__Myptr(0), UseStreamBuffer(false) {}

    virtual void* DeleteThis(uint32_t flags);

    void* upStreamBuffer__Myptr;  // 10
    bool UseStreamBuffer;   // 18
};

class BSMemStorage : public BSStorage
{
public:
    BSMemStorage() : position(0), data(0) {}

    uint64_t size;      // 20
    uint64_t position;  // 28
    void* data;         // 30
};


template <class Allocator>
class BSMemStorageAllocated : public BSMemStorage
{
public:
    BSMemStorageAllocated(uint64_t bufferSize);

    virtual void* DeleteThis(uint32_t flags);
};

// Allocates the storage's buffer from the heap.
template <>
BSMemStorageAllocated<BSMemStorageHeapAllocator>::BSMemStorageAllocated(uint64_t bufferSize)  // src: RTTI
{
    size = bufferSize;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    data = MemoryManager_Instance_cbuffer.Allocate(bufferSize, 0, false);
}
}   // namespace ns_BSMemStorageAllocated_BSMemStorageHeapAllocator_ctor

// @f4 0x14137c470  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_GameScript_StatsEvent_BSTArrayHeapAllocator_ctor {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_BSTEventSink_GameScript_StatsEvent_BSTArrayHeapAllocator_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_GameScript_StatsEvent_BSTArrayHeapAllocator_ctor

// @f4 0x14137c490  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSFixedString_uint64 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_BSFixedString_uint64: construct the array allocator and base, then return it.
void* BSTArray_ctor_BSFixedString_uint64(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_BSFixedString_uint64

// @f4 0x14137c4b0  bscore/BSTArray.inl:43
namespace ns_BSTArray_unsigned_int64_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_unsigned_int64_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_unsigned_int64_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_unsigned_int64_BSTArrayHeapAllocator_ctor

// @f4 0x14137c750  bscore/bstevent.h:126
namespace ns_BSTEventSource_GameScript_StatsEvent_ctor {
// One sink list of an event source: the array heap allocator and the element count.
// BSTArray<BSTEventSink<GameScript::StatsEvent>*, BSTArrayHeapAllocator>.  src: PDB 1.10.155
struct StatsSinkArray {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// The lock fields are aliased so the pair can be read back whole after the two
// count stores, as the real BSSpinLock's volatile count requires.  src: PDB 1.10.155
struct StatsEventSource {
    union {
        BSSpinLock mLock;                    // 0x00
        struct {
            unsigned mOwningThread;
            volatile unsigned mLockCount;
        };
        volatile unsigned __int64 mLockPair;
    };
    StatsSinkArray pSinksA;                  // 0x08
    StatsSinkArray pPendingRegistersA;       // 0x20
    StatsSinkArray pPendingUnregistersA;     // 0x38
    unsigned __int8 cNotifying;              // 0x50
};

BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* a);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a);

// BSTEventSource<GameScript::StatsEvent>::BSTEventSource<GameScript::StatsEvent>.  src: PDB 1.10.155
StatsEventSource* BSTEventSource_GameScript_StatsEvent_ctor(StatsEventSource* self)
{
    StatsSinkArray* pSinks = &self->pSinksA;
    self->mLock.owningThread = 0;
    self->mLockCount = 0;
    (void)self->mLockPair;
    BSTArrayHeapAllocator_ctor(&pSinks->allocator);
    BSTArrayBase_ctor(&pSinks->base);
    BSTArrayHeapAllocator_ctor(&self->pPendingRegistersA.allocator);
    BSTArrayBase_ctor(&self->pPendingRegistersA.base);
    BSTArrayHeapAllocator_ctor(&self->pPendingUnregistersA.allocator);
    BSTArrayBase_ctor(&self->pPendingUnregistersA.base);
    self->cNotifying = 0;
    return self;
}
}   // namespace ns_BSTEventSource_GameScript_StatsEvent_ctor

// @f4 0x14137cb40  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_Object {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_Object(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_Object

// @f4 0x14137cec0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BSScript_ErrorLogger_ctor {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_BSFixedString_BSScript_ErrorLogger_ctor(void* apArg1, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(apArg1, aKey, aValue);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(aValue);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BSScript_ErrorLogger_ctor

// @f4 0x14137cef0  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_ErrorLogger {
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_ErrorLogger(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_ErrorLogger(uint64_t apNext, const void* aKey, const uint64_t& aValue) {
    BSFixedString_ctor_2(&name, aKey);
    val = aValue;
    unk10 = apNext;
    return this;
}
}   // namespace ns_BSTScatterTableEntry_ctor_ErrorLogger

// @f4 0x14137d260  bscore/bstfreelist.h:350
namespace ns_BSTStaticFreeList_ctor_BSTSmartPointer {
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer
{
public:
    T* ptr;
};

namespace GameScript
{
class DelayFunctor;
}

template <class T, int N> class BSTStaticFreeList
{
public:
    struct Entry
    {
        Entry() throw() : next(0) {}
        char storage[sizeof(T)];
        Entry* next;
    };

    BSTStaticFreeList() throw();
    virtual ~BSTStaticFreeList() throw() {}

    volatile long lock;
    Entry* head;
    Entry entries[N];
};

template <class T, int N> BSTStaticFreeList<T, N>::BSTStaticFreeList() throw() : lock(0), head(0)
{
    head = &entries[0];
    while (_InterlockedCompareExchange(&lock, 1, 0) != 0)
    {
    }
    _mm_mfence();
    Entry* it = &entries[0];
    for (int i = 0; i < N - 1; ++i)
    {
        it->next = it + 1;
        ++it;
    }
    it->next = 0;
    _mm_mfence();
    _InterlockedCompareExchange(&lock, 0, 1);
}

template class BSTStaticFreeList<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>, 512>;
}   // namespace ns_BSTStaticFreeList_ctor_BSTSmartPointer

// @f4 0x14137d2f0  bscore/bstscrapstlallocator.h:48
namespace ns_BSTThreadScrapSTLAllocator_ctor_bool_BSScrapArray_Variable_BGSGameVM {
// Returns the object it is given. src: reasoned name (identity accessor)
void* BSTThreadScrapSTLAllocator_ctor_bool_BSScrapArray_Variable_BGSGameVM(void* self)
{
    return self;
}
}   // namespace ns_BSTThreadScrapSTLAllocator_ctor_bool_BSScrapArray_Variable_BGSGameVM

// @f4 0x14137d300  bscore/bstscrapstlallocator.h:41
// Returns the object it is given. src: reasoned name (identity accessor)
void* BSTThreadScrapSTLAllocator_ctor_bool_BSScrapArray_Variable_BGSGameVM_2(void* self)
{
    return self;
}

// @f4 0x14137d310  bscore/bstscrapstlallocator.h:48
namespace ns_BSTThreadScrapSTLAllocator_ctor_BSContainer_ForEachResult_Object_BGSGameVM {
// Returns the object it is given. src: reasoned name (identity accessor)
void* BSTThreadScrapSTLAllocator_ctor_BSContainer_ForEachResult_Object_BGSGameVM(void* self)
{
    return self;
}
}   // namespace ns_BSTThreadScrapSTLAllocator_ctor_BSContainer_ForEachResult_Object_BGSGameVM

// @f4 0x14137d320  bscore/bstscrapstlallocator.h:41
namespace ns_BSTThreadScrapSTLAllocator_ctor_BSContainer_ForEachResult_Object_BGSGameVM_2 {
// Returns the object it is given. src: reasoned name (identity accessor)
void* BSTThreadScrapSTLAllocator_ctor_BSContainer_ForEachResult_Object_BGSGameVM_2(void* self)
{
    return self;
}
}   // namespace ns_BSTThreadScrapSTLAllocator_ctor_BSContainer_ForEachResult_Object_BGSGameVM_2

// @f4 0x14137d330  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_06310060_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_06310060_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_06310060_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_06310060_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_06310060_ctor

// @f4 0x14137d370  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_381c7b3e_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_381c7b3e_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_381c7b3e_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_381c7b3e_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_381c7b3e_ctor

// @f4 0x14137d3b0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4483c9eb_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_4483c9eb_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_4483c9eb_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_4483c9eb_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4483c9eb_ctor

// @f4 0x14137d3f0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_452e3826_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_452e3826_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_452e3826_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_452e3826_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_452e3826_ctor

// @f4 0x14137d430  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4b1b5559_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_4b1b5559_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_4b1b5559_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_4b1b5559_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4b1b5559_ctor

// @f4 0x14137d470  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_70e12aa8_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_70e12aa8_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_70e12aa8_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_70e12aa8_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_70e12aa8_ctor

// @f4 0x14137d4b0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ad1e7e20_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_ad1e7e20_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_ad1e7e20_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_ad1e7e20_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ad1e7e20_ctor

// @f4 0x14137d4f0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c44894a3_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_c44894a3_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_c44894a3_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_c44894a3_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c44894a3_ctor

// @f4 0x14137d530  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f4e053b2_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_f4e053b2_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_f4e053b2_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_f4e053b2_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f4e053b2_ctor

// @f4 0x14137d680  game/script/BGSGameVM.cpp:784
namespace ns_EffectEventRelayFunctor_ctor {
uint64_t BSFixedString_ctor_2();
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

uint64_t EffectEventRelayFunctor_ctor(uint64_t self, uint64_t asEventName, uint64_t aArgs, uint64_t arVM, uint64_t aFilter, uint64_t apCallback)
{
    BSFixedString_ctor_2();
    *reinterpret_cast<uint64_t*>(self + 0x18) = aFilter;
    *reinterpret_cast<uint64_t*>(self + 0x8) = aArgs;
    *reinterpret_cast<uint64_t*>(self + 0x10) = arVM;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(apCallback);
    *reinterpret_cast<uint64_t*>(self + 0x20) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(apCallback);
    if (value7 == 0) {
        return self;
    }
    _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value7)->value);
    return self;
}
}   // namespace ns_EffectEventRelayFunctor_ctor

// @f4 0x14137d6e0  game/script/BGSGameVM.cpp:334
namespace ns_EventCallbackAdapter_ctor_BSTSmartPointer {
extern const unsigned char BaseCallbackAdapter_vftable[];
extern const unsigned char EventCallbackAdapter_vftable[];

// Intrusively reference-counted callback held by the adapter.  src: PDB 1.10.155
struct IEventCallback {
    const void* vftable;
    volatile long refCount;
};

// Smart pointer that keeps the callback alive.  src: PDB 1.10.155
struct CallbackSmartPointer {
    IEventCallback* ptr;
};

// Base of the callback adapters: a ref count, a spin lock, and the return value.  src: PDB 1.10.155
struct BaseCallbackAdapter {
    const void* volatile vftable;        // 0x00
    volatile uint32_t uiRefCount;        // 0x08
    union {
        BSSpinLock dataLock;             // 0x10
        struct {
            volatile uint32_t dataLockOwner;
            volatile uint32_t dataLockCount;
        };
        volatile uint64_t dataLockPair;
    };
    volatile uint32_t waitingCalls;      // 0x18
    union {
        volatile uint64_t complexTypeInfo; // 0x20
        volatile uint32_t rawType;         // 0x20
    } varType;
    volatile uint64_t returnValue;       // 0x28
};

// Adapter that forwards an event callback to the script stack.  src: PDB 1.10.155
struct EventCallbackAdapter : BaseCallbackAdapter {
    CallbackSmartPointer callback;       // 0x30
};

// src: PDB 1.10.155 (EventCallbackAdapter constructor)
EventCallbackAdapter* EventCallbackAdapter_ctor(EventCallbackAdapter* adapter, const CallbackSmartPointer* aspCallback)
{
    adapter->uiRefCount = 0;
    adapter->vftable = BaseCallbackAdapter_vftable;
    adapter->dataLock.owningThread = 0;
    adapter->dataLockCount = 0;
    (void)adapter->dataLockPair;
    adapter->waitingCalls = 0;
    adapter->varType.complexTypeInfo = 0;
    adapter->varType.rawType = 0;
    adapter->returnValue = 0;
    adapter->vftable = EventCallbackAdapter_vftable;
    adapter->callback.ptr = aspCallback->ptr;
    if (aspCallback->ptr != nullptr)
        _InterlockedIncrement(&aspCallback->ptr->refCount);
    return adapter;
}
}   // namespace ns_EventCallbackAdapter_ctor_BSTSmartPointer

// @f4 0x14137d730  game/script/BGSGameVM.cpp:327
namespace ns_EventCallbackAdapter_ctor_BGSGameVM {
extern const void* const BaseCallbackAdapter_vftable;  // src: RTTI, BaseCallbackAdapter dispatch table
extern const void* const EventCallbackAdapter_vftable;  // src: RTTI, EventCallbackAdapter dispatch table

namespace
{
// src: modding community
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : referenceCount(0) {}

    uint32_t referenceCount;
};

// src: reasoned name for the common callback object header
struct CallbackAdapterHeader
{
    CallbackAdapterHeader()
    {
        dispatchTable = &BaseCallbackAdapter_vftable;
    }

    const void* dispatchTable;
    BSIntrusiveRefCounted reference;
};

// src: reasoned name for a lock initialized for the callback queue
struct CallbackLock : BSSpinLock
{
    CallbackLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

// src: reasoned name for the queue's allocation state
union CallbackAllocation
{
    CallbackAllocation() : reserved(0) { capacity = 0; }

    uint64_t reserved;
    uint32_t capacity;
};

// src: reasoned name for the callback array
struct CallbackQueue
{
    CallbackQueue() : count(0), storage(), callbacks(0) {}

    uint32_t count;
    CallbackAllocation storage;
    uint64_t callbacks;
};

// src: RTTI
class BaseCallbackAdapter : protected CallbackAdapterHeader
{
protected:
    explicit BaseCallbackAdapter(const void* adapterTable) : lock(CallbackLock()), queue()
    {
        dispatchTable = adapterTable;
    }

private:
    CallbackLock lock;
    CallbackQueue queue;
};

// src: reasoned name for an optional script event reference
struct ScriptEventReference
{
    ScriptEventReference() : event(0) {}

    void* event;
};

// src: RTTI
class EventCallbackAdapter : public BaseCallbackAdapter
{
public:
    EventCallbackAdapter();

private:
    ScriptEventReference eventSource;
};

// src: PC_PDB_2019 0x14137d730
EventCallbackAdapter::EventCallbackAdapter() : BaseCallbackAdapter(&EventCallbackAdapter_vftable)
{
}
}
}   // namespace ns_EventCallbackAdapter_ctor_BGSGameVM

// @f4 0x14137d770  game/script/BGSGameVM.cpp:716
namespace ns_EventRelayFunctor_ctor {
class TESObjectREFR;
void BSFixedString_ctor_2(BSFixedString* self, const BSFixedString& other);

extern const void* EventRelayFunctor_vftable[];

struct IStackCallbackFunctor
{
    const void* const* vtable;
    long refCount;
};

struct TargetPointer
{
    IStackCallbackFunctor* object;
};

// Alias functor that relays a named event; holds the event name, four context values and a
// counted reference to the target.  src: RTTI (EventRelayFunctor, base TESObjectREFRDef::IAliasFunctor)
struct EventRelayFunctor
{
    const void* const* vtable;
    BSFixedString eventName;
    const void* ArgsGenerator;
    const void* pSender;
    const void* rVM;
    const void* EventFilter;
    TargetPointer target;

    EventRelayFunctor* EventRelayFunctor_ctor(const BSFixedString& name, const void* a, const TESObjectREFR* b, const void* c,
                                     const void* d, const TargetPointer& relayTarget);
};

EventRelayFunctor* EventRelayFunctor::EventRelayFunctor_ctor(const BSFixedString& asEventName, const void* aArgs, const TESObjectREFR* apSender,
                                                    const void* arVM, const void* aFilter, const TargetPointer& apCallback)
{
    vtable = EventRelayFunctor_vftable;
    BSFixedString_ctor_2(&eventName, asEventName);
    ArgsGenerator = aArgs;
    pSender = apSender;
    rVM = arVM;
    EventFilter = aFilter;
    target.object = apCallback.object;
    if (apCallback.object)
        _InterlockedIncrement(&apCallback.object->refCount);
    return this;
}
}   // namespace ns_EventRelayFunctor_ctor

// @f4 0x14137d810  game/script/BGSGameScriptFragmentSystem.h:37
namespace ns_GameScript_FragmentSystem_ctor {
extern uint32_t BSTScatterTableKernel_deadbeef_QuestFragments;
extern uint32_t BSTScatterTableKernel_deadbeef_BeginEndFragments;
extern uint32_t BSTScatterTableKernel_deadbeef_SceneFragments;
extern uint32_t BSTScatterTableKernel_deadbeef_PackageFragments;
extern uint32_t BSTScatterTableKernel_deadbeef_PerkFragments;
extern uint32_t BSTScatterTableKernel_deadbeef_TerminalFragments;
extern uint32_t BSTScatterTableKernel_deadbeef_BSScript_BoundScript_BSTSmartPointerIntrusiveRefCount;

#pragma pack(push, 4)
// src: reasoned
struct FragMap {
    uint32_t pad00, pad04, pad08;
    uint64_t counts;
    uint32_t freeIdx;
    const uint32_t* pEol;
    uint64_t pAlloc;
    uint64_t pEntries;
    void Init(const uint32_t* eol) { pEol = eol; counts = 0; freeIdx = 0; pEntries = 0; }
};
// src: reasoned
struct LockInit { union { struct { volatile uint32_t owningThread; volatile uint32_t lockCount; } f; volatile uint64_t q; }; void Init() { f.owningThread = 0; f.lockCount = 0; uint64_t t = q; (void)t; } };
#pragma pack(pop)

namespace GameScript {
struct FragmentSystem {
    FragMap m0;
    LockInit l0;
    FragMap m1;
    LockInit l1;
    FragMap m2;
    LockInit l2;
    FragMap m3;
    LockInit l3;
    FragMap m4;
    LockInit l4;
    FragMap m5;
    LockInit l5;
    FragMap m6;
    LockInit l6;
};
}
GameScript::FragmentSystem* GameScript_FragmentSystem_ctor(GameScript::FragmentSystem* self) {
    self->m0.Init(&BSTScatterTableKernel_deadbeef_QuestFragments);
    self->l0.Init();
    self->m1.Init(&BSTScatterTableKernel_deadbeef_BeginEndFragments);
    self->l1.Init();
    self->m2.Init(&BSTScatterTableKernel_deadbeef_SceneFragments);
    self->l2.Init();
    self->m3.Init(&BSTScatterTableKernel_deadbeef_PackageFragments);
    self->l3.Init();
    self->m4.Init(&BSTScatterTableKernel_deadbeef_PerkFragments);
    self->l4.Init();
    self->m5.Init(&BSTScatterTableKernel_deadbeef_TerminalFragments);
    self->l5.Init();
    self->m6.Init(&BSTScatterTableKernel_deadbeef_BSScript_BoundScript_BSTSmartPointerIntrusiveRefCount);
    self->l6.Init();
    return self;
}
}   // namespace ns_GameScript_FragmentSystem_ctor

// @f4 0x14137d960
namespace ns_GameScript_HandlePolicy_ctor {
extern "C" const unsigned char GameScript_HandlePolicy_vftable[];
extern "C" unsigned char BSTScatterTableKernel_deadbeef_uint64_uint[];
extern "C" unsigned char BSTScatterTableKernel_deadbeef_uint64_bool[];
extern "C" unsigned char BSTScatterTableKernel_deadbeef[];

namespace GameScript {
namespace {

// Recursive spin lock: the owner id and the count, plus the combined value
// read back after the two halves are published.
union SpinLock {
    struct {
        volatile uint32_t owningThread;
        volatile uint32_t lockCount;
    };
    volatile uint64_t combined;
};

// BSTHashMap's scatter-table storage in this build. The count fields, the
// terminator pointer and the table pointer are published independently.
#pragma pack(push, 1)
struct ScatterTable {
    uint8_t reserved00[12];
    volatile uint64_t uiSizeAndFree;
    volatile uint32_t uiLastFree;
    void* volatile pTerminator;
    uint8_t reserved20[8];
    void* volatile pTable;
};

struct ScatterTableChanged {
    uint8_t reserved00[12];
    volatile uint64_t uiSizeAndFree;
    uint32_t uiLastFree;
    void* pTerminator;
    uint8_t reserved20[8];
    void* pTable;
};
#pragma pack(pop)

class HandlePolicy {
public:
    HandlePolicy();

private:
    const unsigned char* vftable;
    SpinLock kPersistLock;
    ScatterTable kPersistRefCount;
    ScatterTable kQueuedPromotes;
    SpinLock remapLock;
    ScatterTableChanged changedFormIDs;
};

} // namespace
} // namespace GameScript

// src: PC_PDB_2019 0x14137d960
GameScript::HandlePolicy::HandlePolicy()
{
    vftable = GameScript_HandlePolicy_vftable;

    kPersistLock.owningThread = 0;
    kPersistLock.lockCount = 0;
    static_cast<void>(kPersistLock.combined);

    kPersistRefCount.uiSizeAndFree = 0;
    kPersistRefCount.uiLastFree = 0;
    kPersistRefCount.pTable = nullptr;
    kPersistRefCount.pTerminator = BSTScatterTableKernel_deadbeef_uint64_uint;

    kQueuedPromotes.uiSizeAndFree = 0;
    kQueuedPromotes.uiLastFree = 0;
    kQueuedPromotes.pTable = nullptr;
    kQueuedPromotes.pTerminator = BSTScatterTableKernel_deadbeef_uint64_bool;

    remapLock.owningThread = 0;
    remapLock.lockCount = 0;
    static_cast<void>(remapLock.combined);

    changedFormIDs.uiSizeAndFree = 0;
    changedFormIDs.pTerminator = BSTScatterTableKernel_deadbeef;
    changedFormIDs.uiLastFree = 0;
    changedFormIDs.pTable = nullptr;
}
}   // namespace ns_GameScript_HandlePolicy_ctor

// @f4 0x14137d9e0
extern const char BSScript_IClientVM_vftable[];

DispatchObject* BSScript_IClientVM_ctor(DispatchObject* self)
{
    self->dispatch = BSScript_IClientVM_vftable;
    return self;
}

// @f4 0x14137d9f0
namespace ns_BSScript_IObjectHandlePolicy_ctor {
extern const char BSScript_IObjectHandlePolicy_vftable[];

DispatchObject* BSScript_IObjectHandlePolicy_ctor(DispatchObject* self)
{
    self->dispatch = BSScript_IObjectHandlePolicy_vftable;
    return self;
}
}   // namespace ns_BSScript_IObjectHandlePolicy_ctor

// @f4 0x14137da00
namespace ns_BSScript_IProfilePolicy_ctor {
extern const char BSScript_IProfilePolicy_vftable[];

DispatchObject* BSScript_IProfilePolicy_ctor(DispatchObject* self)
{
    self->dispatch = BSScript_IProfilePolicy_vftable;
    return self;
}
}   // namespace ns_BSScript_IProfilePolicy_ctor

// @f4 0x14137da10
namespace ns_BSScript_ISavePatcherInterface_ctor {
extern const char BSScript_ISavePatcherInterface_vftable[];

DispatchObject* BSScript_ISavePatcherInterface_ctor(DispatchObject* self)
{
    self->dispatch = BSScript_ISavePatcherInterface_vftable;
    return self;
}
}   // namespace ns_BSScript_ISavePatcherInterface_ctor

// @f4 0x14137da20
extern void* BSScript_IStackCallbackFunctor_vftable[];

void** BSScript_IStackCallbackFunctor_ctor(void** apThis)
{
	*reinterpret_cast<unsigned int*>(apThis + 1) = 0;
	*apThis = BSScript_IStackCallbackFunctor_vftable;
	return apThis;
}

// @f4 0x14137da40
namespace ns_BSScript_IStackCallbackSaveInterface_ctor {
extern const char BSScript_IStackCallbackSaveInterface_vftable[];

DispatchObject* BSScript_IStackCallbackSaveInterface_ctor(DispatchObject* self)
{
    self->dispatch = BSScript_IStackCallbackSaveInterface_vftable;
    return self;
}
}   // namespace ns_BSScript_IStackCallbackSaveInterface_ctor

// @f4 0x14137da50  bsscript/bsscriptistore.h:26
namespace ns_BSScript_IStore_ctor {
struct IStore
{
	void** pVtable;
	unsigned int uiRefCount;
	char pad0c[0x4];
	unsigned __int64 upStreamBuffer;
	unsigned char UseStreamBuffer;
};
extern void* BSScript_IStore_vftable[];

IStore* BSScript_IStore_ctor(IStore* apThis)
{
	apThis->uiRefCount = 0;
	apThis->upStreamBuffer = 0;
	apThis->UseStreamBuffer = 0;
	apThis->pVtable = BSScript_IStore_vftable;
	return apThis;
}
}   // namespace ns_BSScript_IStore_ctor

// @f4 0x14137da70  bscore/BSTObjectArena.h:526
namespace ns_BSTObjectArena_Iterator_ctor_BSTSmartPointer_BSScript_Object_BSTSmartPointerIntrusiveRefCount_32_Page {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTObjectArena_Iterator_ctor_BSTSmartPointer_BSScript_Object_BSTSmartPointerIntrusiveRefCount_32_Page(PairB220* self, void* apCurrPos, void* apCurrPage)
{
    self->first = apCurrPos;
    self->second = apCurrPage;
    return self;
}
}   // namespace ns_BSTObjectArena_Iterator_ctor_BSTSmartPointer_BSScript_Object_BSTSmartPointerIntrusiveRefCount_32_Page

// @f4 0x14137da80  bscore/BSTObjectArena.h:474
namespace ns_BSTObjectArena_Iterator_ctor_BGSGameVM {

extern "C" TargetStruct* BSTObjectArena_Iterator_ctor_BGSGameVM(TargetStruct* self, TargetStruct* aRhs)
{
    self->unk00 = aRhs->unk00;
    self->unk08 = aRhs->unk08;

    return self;
}
}   // namespace ns_BSTObjectArena_Iterator_ctor_BGSGameVM

// @f4 0x14137daa0  game/script/BGSGameVM.cpp:376
namespace ns_LatentCallback_ctor_BSTSmartPointer_BSScript {
struct LatentCallback;
struct Object2;
struct IVirtualMachine;

struct LatentCallback
{
    void* volatile m0; // +0x0
    volatile uint32_t m8; // +0x8
    uint8_t padc[0x4]; // +0xc
    union {
        volatile uint64_t wide10; // +0x10
        struct {
            volatile uint32_t m10; // +0x10
            uint32_t m14; // +0x14
        } pair;
    };
    uint32_t m18; // +0x18
    uint8_t pad1c[4]; // +0x1c
    void* __restrict m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    uint32_t m38; // +0x38
    uint8_t m3c; // +0x3c
};

struct Object2
{
    IVirtualMachine* __restrict m0; // +0x0
};

struct IVirtualMachine
{
    uint8_t pad0[0x8];
    uint32_t m8; // +0x8
};

extern unsigned char BaseCallbackAdapter_vftable[];
extern unsigned char LatentCallback_vftable[];

LatentCallback* LatentCallback_ctor(LatentCallback* apArg1, Object2* aspVM, uint32_t aStackID)
{
    apArg1->m8 = 0;
    apArg1->m0 = BaseCallbackAdapter_vftable;
    apArg1->pair.m10 = 0;
    (&apArg1->pair.m14)[0] = 0;
    apArg1->wide10;
    (&apArg1->m18)[0] = 0;
    (&apArg1->m20)[0] = 0;
    (*(uint32_t*)&apArg1->m20) = 0;
    apArg1->m28 = 0;
    apArg1->m0 = LatentCallback_vftable;
    apArg1->m30 = aspVM->m0;
    if ((&aspVM->m0)[0] != 0)
    {
        _InterlockedIncrement((long*)&aspVM->m0->m8);
    }
    apArg1->m38 = aStackID;
    apArg1->m3c = 1;
    return apArg1;
}
}   // namespace ns_LatentCallback_ctor_BSTSmartPointer_BSScript

// @f4 0x14137db00  game/script/BGSGameVM.cpp:386
namespace ns_LatentCallback_ctor_NoReturnValueTag {
// src: PC_PDB_2019 0x14137db00 (`anonymous namespace'::LatentCallback::LatentCallback, Game/Script/BGSGameVM.cpp)
// The vftables of the file's anonymous-namespace classes are stored by address: their decorated names carry
// the original translation unit's namespace hash.

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int uiRefCount;   // 00
};

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::IVirtualMachine, reduced: BSIntrusiveRefCounted count after the vftable)
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();

        volatile long uiRefCount;   // 08
    };

    // src: PC_PDB_2019 (BSScript::TypeInfo, reduced)
    class TypeInfo
    {
    public:
        TypeInfo() : uiRawType(0) {}

        union
        {
            unsigned int eType;
            unsigned __int64 uiRawType;
        };
    };

    // src: PC_PDB_2019 (BSScript::Variable, reduced)
    class Variable
    {
    public:
        Variable()
        {
            varType.eType = 0;
            pValue = 0;
        }

        TypeInfo varType;   // 00
        void* pValue;       // 08
    };

    // src: PC_PDB_2019 (BSScript::IStackCallbackFunctor, reduced)
    class IStackCallbackFunctor : public BSIntrusiveRefCounted
    {
    public:
        IStackCallbackFunctor(const void* const* apVftable)
        {
            *reinterpret_cast<const void* const**>(this) = apVftable;
        }
        virtual ~IStackCallbackFunctor();
    };
}

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefCountPolicy>, reduced)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arPointer) : pPtr(arPointer.pPtr)
    {
        if (arPointer.pPtr)
            _InterlockedIncrement(&arPointer.pPtr->uiRefCount);
    }

    T* pPtr;
};

// A spin lock that starts unlocked.  Reasoned name.
struct ConstructedSpinLock : BSSpinLock
{
    ConstructedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

extern const void* const BaseCallbackAdapter_vftable[];   // `anonymous namespace'::BaseCallbackAdapter vftable
extern const void* const LatentCallback_vftable[];   // `anonymous namespace'::LatentCallback vftable

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::BaseCallbackAdapter)
    class __declspec(novtable) BaseCallbackAdapter : public BSScript::IStackCallbackFunctor
    {
    public:
        // apVftable: the most derived class's vftable, set once this part is built.
        BaseCallbackAdapter(const void* const* apVftable) : IStackCallbackFunctor(BaseCallbackAdapter_vftable), uiCount(0)
        {
            *reinterpret_cast<const void* const**>(this) = apVftable;
        }

        ConstructedSpinLock kLock;          // 10
        unsigned int uiCount;               // 18
        BSScript::Variable kReturnValue;    // 20
    };

    // src: PC_PDB_2019 (`anonymous namespace'::LatentCallback)
    class __declspec(novtable) LatentCallback : public BaseCallbackAdapter
    {
    public:
        struct NoReturnValueTag
        {
        };

        LatentCallback(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& aspVM, unsigned int aStackID, NoReturnValueTag);

        BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;   // 30
        unsigned int uiStackID;                                                               // 38
        bool bHasReturnValue;                                                                 // 3c
    };

    LatentCallback::LatentCallback(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& aspVM, unsigned int aStackID, NoReturnValueTag) :
        BaseCallbackAdapter(LatentCallback_vftable),
        spVM(aspVM),
        uiStackID(aStackID),
        bHasReturnValue(false)
    {
    }
}
}   // namespace ns_LatentCallback_ctor_NoReturnValueTag

// @f4 0x14137db60  game/script/BGSGameVM.cpp:365
namespace ns_LatentCallback_ctor_BGSGameVM {
extern const void* const BaseCallbackAdapter_vftable[];
extern const void* const LatentCallback_vftable[];

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    long uiRefCount;
};

template <class T>
class SmartPtr {
public:
    T* pObject;

    SmartPtr() : pObject(0) {}

    SmartPtr& operator=(const SmartPtr& rhs) {
        T* pNew = rhs.pObject;
        T* pOld = pObject;
        if (pNew != pOld) {
            if (pNew) {
                _InterlockedIncrement(&pNew->uiRefCount);
            }
            pObject = pNew;
            if (pOld && !_InterlockedDecrement(&pOld->uiRefCount)) {
                delete pOld;
            }
        }
        return *this;
    }
};

class GameVM {
public:
    uint64_t m00, m08, m10, m18, m20, m28, m30, m38;
    uint64_t m40, m48, m50, m58, m60, m68, m70, m78;
    uint64_t m80, m88, m90, m98, mA0, mA8;
    SmartPtr<IVirtualMachine> spVM;
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

struct SCRIPT_LOCAL {
    union {
        uint64_t raw;
        uint32_t uiID;
    };

    SCRIPT_LOCAL() {
        raw = 0;
        uiID = 0;
    }
};

struct ScriptVariable {
    SCRIPT_LOCAL varType;
    uint64_t value;

    ScriptVariable() : varType(), value(0) {}
};

struct SpinLockInit : public BSSpinLock {
    SpinLockInit() {
        owningThread = 0;
        lockCount = 0;
    }
};

struct BSIntrusiveRefCounted {
    uint32_t uiRefCount;

    BSIntrusiveRefCounted() : uiRefCount(0) {}
};

class IStackCallbackFunctor {
public:
    const void* const* vtable;
    BSIntrusiveRefCounted refCount;

    IStackCallbackFunctor()
        : refCount()
    {
        vtable = BaseCallbackAdapter_vftable;
    }
};

namespace {

class BaseCallbackAdapter : public IStackCallbackFunctor {
public:
    SpinLockInit lock;
    uint32_t state;
    ScriptVariable result;

    explicit BaseCallbackAdapter(const void* const* derivedVtable)
        : IStackCallbackFunctor()
        , lock()
        , state(0)
        , result()
    {
        vtable = derivedVtable;
    }
};

class LatentCallback : public BaseCallbackAdapter {
public:
    SmartPtr<IVirtualMachine> spVM;
    uint32_t stackId;
    bool active;

    LatentCallback();
};

// src: PC_PDB_2019 0x14137db60
LatentCallback::LatentCallback()
    : BaseCallbackAdapter(LatentCallback_vftable)
    , spVM()
    , stackId(0)
    , active(true)
{
    spVM = BSTSingletonSDMBase_pinstanceS_GameVM->spVM;
}

} // anonymous namespace
}   // namespace ns_LatentCallback_ctor_BGSGameVM

// @f4 0x14137dbf0  game/script/BGSGameScriptLogger.h:39
namespace ns_GameScript_Logger_ctor {
extern "C" void BSScript_ErrorLogger_ctor(void* self);
extern "C" void BSFixedString_ctor_char(void* self, const char* str);
extern "C" void* GameScript_Logger_vftable;

struct Logger {
    void* vtable;
    uint8_t unk08[0x98];
    void* unkA0;
    uint64_t unkA8;
};

extern "C" Logger* GameScript_Logger_ctor(Logger* self, const char* asLogName, const char* asLogFolder)
{
    BSScript_ErrorLogger_ctor(self);
    self->vtable = &GameScript_Logger_vftable;
    BSFixedString_ctor_char(&self->unkA0, asLogFolder);
    self->unkA8 = 0;
    return self;
}
}   // namespace ns_GameScript_Logger_ctor

// @f4 0x14137dc70  game/script/BGSGameScriptObjectBindPolicy.h:28
namespace ns_GameScript_ObjectBindPolicy_ctor {
// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase (not declared in BSTArray.h yet).
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// The empty-table sentinels of three scatter table instantiations.
extern uint32_t BSTScatterTableKernel_deadbeef_BSTSmallSharedArray_BoundScript;
extern uint32_t BSTScatterTableKernel_deadbeef_ObjectBindPolicy;
extern uint32_t BSTScatterTableKernel_deadbeef_uint64_BSTSetKeyValuePolicy;

// A spin lock that starts unlocked (the game's BSSpinLock has this inline default constructor).
struct UnlockedSpinLock : BSSpinLock {
    UnlockedSpinLock() {
        owningThread = 0;
        lockCount = 0;
    }
};

// The storage of a scatter table (BSTHashMap / BSTSet), constructed empty.
struct ScatterTable {
    ScatterTable(void* sentinel) {
        capacity = 0;
        free = 0;
        good = 0;
        eol = sentinel;
        entries = 0;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;   // +0x0c
    uint32_t free;       // +0x10
    uint32_t good;       // +0x14
    void* eol;           // +0x18
    uint64_t pad20;
    void* entries;       // +0x28
};

// BSTArray<uint64_t, BSTArrayHeapAllocator>.
struct HandleArray {
    HandleArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace BSScript {
class ObjectBindPolicy {
public:
    ObjectBindPolicy() : kObjectsTable(&BSTScatterTableKernel_deadbeef_BSTSmallSharedArray_BoundScript) {}
    virtual void EnsureBaseDataLoaded(uint64_t handle);

    uint64_t pad08;
    uint64_t pad10;
    UnlockedSpinLock kLock;          // +0x18
    ScatterTable kObjectsTable;      // +0x20
};
}  // namespace BSScript

namespace GameScript {
class ObjectBindPolicy : public BSScript::ObjectBindPolicy {
public:
    ObjectBindPolicy();

    UnlockedSpinLock kQueueLock;             // +0x50
    bool bResolveCalled;                     // +0x58
    bool bIgnoringClear;                     // +0x59
    bool bInitialLoadDone;                   // +0x5a
    ScatterTable kQueuedObjects;             // +0x60
    HandleArray kQueuedAliases;              // +0x90
    ScatterTable kInitiallyLoadedObjects;    // +0xa8
};

// src: PC_PDB_2019 0x14137dc70
ObjectBindPolicy::ObjectBindPolicy()
    : bResolveCalled(false),
      bIgnoringClear(false),
      bInitialLoadDone(false),
      kQueuedObjects(&BSTScatterTableKernel_deadbeef_ObjectBindPolicy),
      kInitiallyLoadedObjects(&BSTScatterTableKernel_deadbeef_uint64_BSTSetKeyValuePolicy) {}
}  // namespace GameScript
}   // namespace ns_GameScript_ObjectBindPolicy_ctor

// @f4 0x14137dd60  game/script/BGSGameScriptProfiler.h:64
namespace ns_GameScript_Profiler_ctor {
extern "C" void BSTArrayHeapAllocator_ctor(void*);
extern "C" void BSTArrayBase_ctor(void*);

extern uint8_t BSTScatterTableKernel_deadbeef_uint_BSLog;
extern uint8_t BSTScatterTableKernel_deadbeef_BSFixedString_BSLog;
extern uint8_t BSTScatterTableKernel_deadbeef_uint64_BSLog;

class BSTimer {
protected:
    void Init(uint32_t unk);
public:
    BSTimer() { Init(0); }
    uint8_t pad[0x20];
};

struct SpinLockInit : public BSSpinLock {
    SpinLockInit() {
        owningThread = 0;
        lockCount = 0;
    }
};

struct Scatter30 {
    uint32_t pad00[3];
    uint32_t a0;
    uint32_t a1;
    uint32_t b;
    void* sent;
    uint64_t pad20;
    uint64_t c;

    explicit Scatter30(void* s)
        : a0(0), a1(0), b(0), sent(s), c(0)
    {
    }
};

struct ArrWrap {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    ArrWrap() {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};

namespace GameScript {
    class Profiler {
    public:
        Profiler();
        virtual void Dummy();

        SpinLockInit lock08;
        uint64_t unk10;
        Scatter30 t1;
        Scatter30 t2;
        Scatter30 t3;
        ArrWrap arrA8;
        BSTimer timerC0;
    };

    Profiler::Profiler()
        : lock08()
        , unk10(0)
        , t1(&BSTScatterTableKernel_deadbeef_uint_BSLog)
        , t2(&BSTScatterTableKernel_deadbeef_BSFixedString_BSLog)
        , t3(&BSTScatterTableKernel_deadbeef_uint64_BSLog)
        , arrA8()
        , timerC0()
    {
    }
}
}   // namespace ns_GameScript_Profiler_ctor

// @f4 0x14137de90  game/script/BGSGameScriptStore.h:40
namespace ns_GameScript_Store_ctor {
struct BSFixedString;
void BSFixedString_ctor(BSFixedString* string) throw();
void BSFixedString_dtor(BSFixedString* string) throw();

// A pooled, shared string.  src: modding community
struct BSFixedString {
    BSFixedString() throw() { BSFixedString_ctor(this); }
    ~BSFixedString() throw() { BSFixedString_dtor(this); }

    void* data;
};

// The base of the script stores: a counted object with its own state.
class ScriptStoreBase {
public:
    ScriptStoreBase() throw() : refCount(0), unk10(0), unk18(false) {}
    virtual ~ScriptStoreBase() throw();

    uint32_t refCount;
    void* unk10;
    bool unk18;
};

// A pointer that starts out null.
struct OwnedPointer {
    OwnedPointer() throw() : pointer(0) {}

    void* pointer;
};

// A store that scripts are read from: the base with one more pointer.
class IStore : public ScriptStoreBase {
public:
    IStore() throw() : unk20(0) {}
    virtual ~IStore() throw();

    void* unk20;
};

namespace GameScript {

// The store the game's scripts are loaded from.  src: RTTI
class Store : public IStore {
public:
    Store() throw();
    virtual ~Store() throw();

    OwnedPointer unk28;
    BSFixedString unk30;
    bool unk38;
    bool unk39;
};

// Starts out with nothing open.
Store::Store() throw() : unk38(false), unk39(true)
{
}

}  // namespace GameScript
}   // namespace ns_GameScript_Store_ctor

// @f4 0x14137def0  bssystem/BSMemStorage.h:79
namespace ns_BSMemStorageAllocated_BSMemStorageHeapAllocator_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned) throw();

// Allocator for memory storage buffers on the game heap.  src: RTTI (class key)
class BSMemStorageHeapAllocator
{
public:
    static void Free(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }
};

// In-memory storage stream; its teardown runs out of line.
class MemStorage
{
public:
    virtual void Read();

    uint8_t pad08[0x28];
    void* buffer;  // 0x30
};

void BSMemStorage_dtor(MemStorage* storage) throw();

// Memory storage that owns its buffer, freed through Allocator.  src: RTTI
template <class Allocator>
class BSMemStorageAllocated : public MemStorage
{
public:
    virtual ~BSMemStorageAllocated() { Allocator::Free(buffer); }
};

// Owned heap storage.
class HeapMemStorage : public BSMemStorageAllocated<BSMemStorageHeapAllocator>
{
public:
    void BSMemStorageAllocated_BSMemStorageHeapAllocator_dtor();
};

// Destructor: frees the buffer and tears down the storage.
void HeapMemStorage::BSMemStorageAllocated_BSMemStorageHeapAllocator_dtor()
{
    this->BSMemStorageAllocated<BSMemStorageHeapAllocator>::~BSMemStorageAllocated();
    BSMemStorage_dtor(this);
}
}   // namespace ns_BSMemStorageAllocated_BSMemStorageHeapAllocator_dtor

// @f4 0x14137df50
namespace ns_BSScrapArray_BSScript_Internal_ReadableStringTable_StringEntry_dtor {
struct Entry
{
    uint64_t key;                           // 0x00
    BSFixedString_dtor_ name;       // 0x08
};

// Allocator with its own header word; its destructor is BSScrapArrayAllocator_Deallocate.
class LocalAllocator
{
public:
    void BSScrapArrayAllocator_Deallocate() throw();

    void* header;                           // 0x00
    Entry* data;                  // 0x08
    uint32_t capacity;                      // 0x10
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

class EntryArray : public LocalAllocator, public BSTArrayBase_dtor_
{
public:
    ~EntryArray() throw();
};

EntryArray::~EntryArray() throw()
{
    if (data)
    {
        uint32_t n = size;
        if (n != 0)
        {
            Entry* p = data;
            for (uint64_t i = n; i != 0; --i)
            {
                p->name.~BSFixedString_dtor_();
                ++p;
            }
        }
        BSScrapArrayAllocator_Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSScrapArray_BSScript_Internal_ReadableStringTable_StringEntry_dtor

// @f4 0x14137dfb0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_GameScript_StatsEvent_BSTArrayHeapAllocator_dtor {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_GameScript_StatsEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::BSTArray_BSTEventSink_GameScript_StatsEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_GameScript_StatsEvent_BSTArrayHeapAllocator_dtor

// @f4 0x14137dff0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_ReadableStringTable {
extern "C" void __fastcall BSScrapArrayAllocator_Deallocate(void* arr);
extern "C" void __fastcall BSTArrayBase_dtor(void* base);

extern "C" void __fastcall BSFixedString_dtor(void* p);

struct Elem {
    uint8_t pad0[0x8];
    void* name;
};

struct Arr {
    uint64_t pad0;
    Elem* data;
    uint32_t cap;
    uint32_t pad14;
    uint32_t size;

    // src: reasoned name
    void Clear();
};

void Arr::Clear() {
    Elem* p = data;
    if (p) {
        uint32_t n = size;
        for (uint32_t i = 0; i < n; ++i) {
            BSFixedString_dtor(&p[i].name);
        }
        BSScrapArrayAllocator_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(&size);
}
}   // namespace ns_BSTArray_dtor_ReadableStringTable

// @f4 0x14137e050  bscore/BSTArray.inl:155
namespace ns_BSTArray_unsigned_int64_BSTArrayHeapAllocator_dtor {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_unsigned_int64_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::BSTArray_unsigned_int64_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_unsigned_int64_BSTArrayHeapAllocator_dtor

// @f4 0x14137e0b0  bssystem/BSTMessageQueue.h:456
namespace ns_BSTCommonLLMessageQueue_dtor {
extern "C" void* BSTCommonLLMessageQueue_vftable;
extern "C" void* BSTMessageQueue_vftable_BSTSmartPointer;

struct Cls {
    void* vtable;
    volatile long lock;
};


extern "C" void BSTCommonLLMessageQueue_dtor(Cls* self)
{
    self->vtable = &BSTCommonLLMessageQueue_vftable;
    void* item = nullptr;
    long one = 1;
    for (;;) {
        long expected = 0;
        bool acquired = (_InterlockedCompareExchange(&self->lock, one, expected) == 0);
        if (acquired) {
            _mm_mfence();
            void** vtbl = *reinterpret_cast<void***>(self);
            bool r = reinterpret_cast<bool(*)(void*, void**)>(vtbl[6])(self, &item);
            _mm_mfence();
            long prev = _InterlockedCompareExchange(&self->lock, 0, one);
            if (r) {
                continue;
            }
        }
        break;
    }
    void* ptr = item;
    if (ptr != nullptr) {
        RefCounted* rc = static_cast<RefCounted*>(ptr);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, long)>(vtbl[0])(rc, 1);
        }
    }
    self->vtable = &BSTMessageQueue_vftable_BSTSmartPointer;
}
}   // namespace ns_BSTCommonLLMessageQueue_dtor

// @f4 0x14137e270
namespace ns_BSTEventSource_GameScript_StatsEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_GameScript_StatsEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_GameScript_StatsEvent_dtor

// @f4 0x14137e580  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_Object {
void BSTObjectArena_Clear_Object(void*, unsigned char);
void BSTObjectArenaScrapAllocBase_dtor(void*);

void BSTObjectArena_dtor_Object(void* apArg1)
{
    BSTObjectArena_Clear_Object(apArg1, 1);
    BSTObjectArenaScrapAllocBase_dtor(apArg1);
}
}   // namespace ns_BSTObjectArena_dtor_Object

// @f4 0x14137e5a0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_ReadableStringTable {
struct QueueItem
{
    char bytes[0x1010];
};

struct QueueBlock
{
    QueueItem   items[1];
    QueueBlock* next;
};

struct BlockQueue
{
    void*        unk00;
    QueueBlock*  head;      // 08
    QueueBlock** tailLink;  // 10
    QueueBlock*  tail;      // 18
    QueueBlock*  freeList;  // 20
    QueueItem*   writePos;  // 28
    QueueItem*   readPos;   // 30
    uint32_t     count;     // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockQueue* queue, QueueBlock* block);
void BSTObjectArenaScrapAllocBase_dtor(BlockQueue* queue);

void BSTObjectArena_dtor_ReadableStringTable(BlockQueue* queue)
{
    while (queue->count != 0)
    {
        QueueBlock* block = queue->head;
        queue->readPos++;
        if (queue->readPos >= &block->items[1])
        {
            QueueBlock* next = block->next;
            if (block == queue->tail)
            {
                queue->writePos = 0;
                queue->readPos = 0;
                queue->tailLink = &queue->head;
                queue->tail = 0;
            }
            else
            {
                queue->readPos = (QueueItem*)next;
            }
            BSTObjectArenaScrapAlloc_Deallocate(queue, block);
            queue->head = next;
        }
        queue->count--;
    }

    while (queue->head != 0)
    {
        QueueBlock* next = queue->head->next;
        if (queue->head == queue->tail)
        {
            queue->writePos = 0;
            queue->readPos = 0;
            queue->tailLink = &queue->head;
            queue->tail = 0;
        }
        else
        {
            queue->readPos = (QueueItem*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(queue, queue->head);
        queue->head = next;
    }

    queue->tail = 0;
    queue->writePos = 0;
    queue->readPos = 0;
    queue->tailLink = &queue->head;

    while (queue->freeList != 0)
    {
        QueueBlock* next = queue->freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(queue, queue->freeList);
        queue->freeList = next;
    }

    BSTObjectArenaScrapAllocBase_dtor(queue);
}
}   // namespace ns_BSTObjectArena_dtor_ReadableStringTable

// @f4 0x14137e7b0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSScript_ErrorLogger {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_BSScript_ErrorLogger(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool MemoryManager_Instance_cbuffer;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int MemoryManager_Instance_uiinitFence;

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_BSScript_ErrorLogger(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_BSScript_ErrorLogger(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSScript_ErrorLogger

// @f4 0x14137e880  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_uint64_uint {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_uint64_uint(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_uint64_uint(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_uint64_uint(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_uint64_uint

// @f4 0x14137ebd0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_06310060_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_06310060_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_06310060_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_06310060_dtor

// @f4 0x14137ebf0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_381c7b3e_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_381c7b3e_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_381c7b3e_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_381c7b3e_dtor

// @f4 0x14137ec10
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4483c9eb_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_4483c9eb_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_4483c9eb_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4483c9eb_dtor

// @f4 0x14137ec30
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_452e3826_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_452e3826_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_452e3826_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_452e3826_dtor

// @f4 0x14137ec50
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4b1b5559_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_4b1b5559_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_4b1b5559_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4b1b5559_dtor

// @f4 0x14137ec70
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_70e12aa8_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_70e12aa8_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_70e12aa8_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_70e12aa8_dtor

// @f4 0x14137ec90
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ad1e7e20_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_ad1e7e20_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_ad1e7e20_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ad1e7e20_dtor

// @f4 0x14137ecb0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c44894a3_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_c44894a3_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_c44894a3_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c44894a3_dtor

// @f4 0x14137ecd0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f4e053b2_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_f4e053b2_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_f4e053b2_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f4e053b2_dtor

// @f4 0x14137ed20  VC/Memory:1398
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void BSTObjectArena_dtor_ReadableStringTable(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_unique_ptr_dtor_ReadableStringTable(void* apArg1)
{
    void* arg1 = *(void**)apArg1;
    if (arg1 != 0)
    {
        BSTObjectArena_dtor_ReadableStringTable(arg1);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, arg1, 0);
    }
}

// @f4 0x14137edb0
namespace ns_BaseCallbackAdapter_dtor {
// BaseCallbackAdapter_dtor: runs BSScript_Variable_Cleanup on its part at +0x20, then BSScript_IStackCallbackFunctor_dtor on itself.
// src: reasoned (name unknown)
struct Variable {
    uint64_t VarType;  // 00

    void BSScript_Variable_Cleanup();
};

struct BaseCallbackAdapter {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t DataLock;  // 10
    uint64_t unk18;  // 18
    Variable part;  // 20

    void BSScript_IStackCallbackFunctor_dtor();
    void BaseCallbackAdapter_dtor();
};

void BaseCallbackAdapter::BaseCallbackAdapter_dtor()
{
    part.BSScript_Variable_Cleanup();
    BSScript_IStackCallbackFunctor_dtor();
}
}   // namespace ns_BaseCallbackAdapter_dtor

// @f4 0x14137edd0
namespace ns_BSScript_CompiledScriptLoader_dtor {
extern "C" void std_default_delete_operator_call_BSScrapArray(void* a, void* b);
extern "C" void BSTObjectArena_dtor_ReadableStringTable(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint8_t BSScript_ILoader_vftable[];
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" int MemoryManager_Instance_cbuffer;

struct CompiledScriptLoader {
    void* vtable;
    uint8_t unk08[8];
    void* pScriptStore;
    void* StringTable_spScrapPages;
    void* StringTable_spEntries;
};

extern "C" void BSScript_CompiledScriptLoader_dtor(CompiledScriptLoader* self)
{
    void* p20 = self->StringTable_spEntries;
    if (p20 != nullptr) {
        std_default_delete_operator_call_BSScrapArray(&self->StringTable_spEntries, p20);
    }
    void* p18 = self->StringTable_spScrapPages;
    if (p18 != nullptr) {
        BSTObjectArena_dtor_ReadableStringTable(p18);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p18, false);
    }
    void* p10 = self->pScriptStore;
    if (p10 != nullptr) {
        RefCounted* rc = static_cast<RefCounted*>(p10);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(p10);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(p10, 1);
        }
    }
    self->vtable = BSScript_ILoader_vftable;
}
}   // namespace ns_BSScript_CompiledScriptLoader_dtor

// @f4 0x14137ee70
namespace ns_EffectEventRelayFunctor_dtor {
// An object holding a counted pointer at +0x20.  src: reasoned name
struct EffectEventRelayFunctor {
    char unknown000[0x20];
    RefObject* pCallback;

    void EffectEventRelayFunctor_dtor();
};

void BSFixedString_dtor(EffectEventRelayFunctor* holder);

// Drops the held reference, then finishes the teardown.
void EffectEventRelayFunctor::EffectEventRelayFunctor_dtor()
{
    if (RefObject* held = pCallback) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    BSFixedString_dtor(this);
}
}   // namespace ns_EffectEventRelayFunctor_dtor

// @f4 0x14137eea0
namespace ns_EventCallbackAdapter_dtor {
void BSScript_Variable_Cleanup(char*);
void BSScript_IStackCallbackFunctor_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void EventCallbackAdapter_dtor(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x30));
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
        if (interlockedDecrement == 0) {
            char* value3 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        }
    }
    BSScript_Variable_Cleanup((self + 0x20));
    BSScript_IStackCallbackFunctor_dtor(self);
}
}   // namespace ns_EventCallbackAdapter_dtor

// @f4 0x14137eee0
namespace ns_EventRelayFunctor_dtor {
// Destructor body of a TESObjectREFRDef alias functor: releases the counted reference at +0x30, releases the string
// at +0x08, then the base TESObjectREFRDef::IAliasFunctor destructor resets the vtable.  src: RTTI (base vtable)

class IStackCallbackFunctor
{
public:
	virtual void DeleteThis(uint32_t a_flags);

	long uiRefCount;  // 08
};

struct BSFixedString
{
	void BSFixedString_dtor() throw();

	const char* data;  // 00
};

namespace TESObjectREFRDef
{
	class IAliasFunctor
	{
	public:
		virtual ~IAliasFunctor() {}
	};
}

class EventRelayFunctor : public TESObjectREFRDef::IAliasFunctor
{
public:
	void EventRelayFunctor_dtor();

	BSFixedString name;   // 08
	uint64_t ArgsGenerator;       // 10
	uint64_t pSender;       // 18
	uint64_t rVM;       // 20
	uint64_t EventFilter;       // 28
	IStackCallbackFunctor* pCallback;   // 30
};

void EventRelayFunctor::EventRelayFunctor_dtor()
{
	IStackCallbackFunctor* held = pCallback;
	if (held && _InterlockedDecrement(&held->uiRefCount) == 0)
		held->DeleteThis(1);
	name.BSFixedString_dtor();
	this->TESObjectREFRDef::IAliasFunctor::~IAliasFunctor();
}
}   // namespace ns_EventRelayFunctor_dtor

// @f4 0x14137ef30
namespace ns_GameScript_FragmentSystem_dtor {
uint64_t BSTScatterTableBase_KillTable_BSTSmartPointer_BSScript_BoundScript(uint64_t, uint64_t, uint8_t);
uint64_t BSTScatterTableBase_KillTable_TerminalFragments(uint64_t, uint64_t, uint8_t);
uint64_t BSTScatterTableBase_KillTable_PerkFragments(uint64_t, uint64_t, uint8_t);
uint64_t BSTScatterTableBase_KillTable_PackageFragments(uint64_t, uint64_t, uint8_t);
uint64_t BSTScatterTableBase_KillTable_SceneFragments(uint64_t, uint64_t, uint8_t);
uint64_t BSTScatterTableBase_KillTable_BeginEndFragments(uint64_t, uint64_t, uint8_t);
uint64_t BSTScatterTableBase_KillTable_QuestFragments(uint64_t, uint64_t, uint8_t);

extern unsigned char BSTScatterTableKernel_NoOpFunctor_BSScript_BoundScript_BSTSmartPointerIntrusiveRefCount[];
extern unsigned char BSTScatterTableKernel_NoOpFunctor_TerminalFragments[];
extern unsigned char BSTScatterTableKernel_NoOpFunctor_PerkFragments[];
extern unsigned char BSTScatterTableKernel_NoOpFunctor_PackageFragments[];
extern unsigned char BSTScatterTableKernel_NoOpFunctor_SceneFragments[];
extern unsigned char BSTScatterTableKernel_NoOpFunctor_BeginEndFragments[];
extern unsigned char BSTScatterTableKernel_NoOpFunctor_QuestFragments[];

uint64_t GameScript_FragmentSystem_dtor(uint64_t self)
{
    BSTScatterTableBase_KillTable_BSTSmartPointer_BSScript_BoundScript((self + 0x158), reinterpret_cast<uintptr_t>(BSTScatterTableKernel_NoOpFunctor_BSScript_BoundScript_BSTSmartPointerIntrusiveRefCount), 1);
    BSTScatterTableBase_KillTable_TerminalFragments(self + 0x120, reinterpret_cast<uintptr_t>(BSTScatterTableKernel_NoOpFunctor_TerminalFragments), 1);
    BSTScatterTableBase_KillTable_PerkFragments(self + 0xe8, reinterpret_cast<uintptr_t>(BSTScatterTableKernel_NoOpFunctor_PerkFragments), 1);
    BSTScatterTableBase_KillTable_PackageFragments(self + 0xb0, reinterpret_cast<uintptr_t>(BSTScatterTableKernel_NoOpFunctor_PackageFragments), 1);
    BSTScatterTableBase_KillTable_SceneFragments(self + 0x78, reinterpret_cast<uintptr_t>(BSTScatterTableKernel_NoOpFunctor_SceneFragments), 1);
    BSTScatterTableBase_KillTable_BeginEndFragments(self + 0x40, reinterpret_cast<uintptr_t>(BSTScatterTableKernel_NoOpFunctor_BeginEndFragments), 1);
    return BSTScatterTableBase_KillTable_QuestFragments(self + 0x8, reinterpret_cast<uintptr_t>(BSTScatterTableKernel_NoOpFunctor_QuestFragments), 1);
}
}   // namespace ns_GameScript_FragmentSystem_dtor

// @f4 0x14137efd0  game/script/BGSGameScriptHandlePolicy.h:29
namespace ns_GameScript_HandlePolicy_dtor {
struct Member18
{
	char data[0x30];
};

struct Member48
{
	char data[0x38];
};

struct Member80
{
	char data[0x8];
};

struct HandlePolicy
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
	Member48 k48;
	Member80 k80;
};
extern void* GameScript_HandlePolicy_vftable[];
void BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(void* apThis);
void BSTScatterTableBase_dtor_uint64_bool(void* apThis);
void BSTScatterTableBase_dtor_uint64_uint(void* apThis);
extern void* BSScript_IObjectHandlePolicy_vftable[];

void GameScript_HandlePolicy_dtor(HandlePolicy* apThis)
{
	apThis->pVtable = GameScript_HandlePolicy_vftable;
	BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(&apThis->k80);
	BSTScatterTableBase_dtor_uint64_bool(&apThis->k48);
	BSTScatterTableBase_dtor_uint64_uint(&apThis->k18);
	apThis->pVtable = BSScript_IObjectHandlePolicy_vftable;
}
}   // namespace ns_GameScript_HandlePolicy_dtor

// @f4 0x14137f030
namespace ns_LatentCallback_dtor {
void BSScript_Variable_Cleanup(char*);
void BSScript_IStackCallbackFunctor_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void LatentCallback_dtor(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x30));
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
        if (interlockedDecrement == 0) {
            char* value3 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        }
    }
    BSScript_Variable_Cleanup((self + 0x20));
    BSScript_IStackCallbackFunctor_dtor(self);
}
}   // namespace ns_LatentCallback_dtor

// @f4 0x14137f070
namespace ns_GameScript_ObjectBindPolicy_dtor {
// Body of GameScript::ObjectBindPolicy's destructor (called from the scalar deleting destructor in vtable slot 0 of
// ??_7ObjectBindPolicy@GameScript@@6B@); it tears down the members, then runs the BSScript::ObjectBindPolicy
// destructor.  src: RTTI

void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
void BSTScatterTableKernel_NoOpFunctor_ObjectBindPolicy(void* entry);

// Scatter table member whose entries are released through a callback.
struct ScatterTable {
    uint32_t unk00;
    uint32_t capacity;  // 04
    uint32_t freeCount; // 08
    uint32_t freeIndex; // 0C
    void* sentinel;     // 10
    void* unk18;        // 18
    void* entries;      // 20

    void BSTScatterTableBase_KillTable_ObjectBindPolicy_QueuedObject(void (*release)(void*), bool freeEntries);
};

// Second scatter table member, destroyed out of line.
struct HandleTable {
    uint32_t unk00;
    uint32_t capacity;  // 04
    uint32_t freeCount; // 08
    uint32_t freeIndex; // 0C
    void* sentinel;     // 10
    void* unk18;        // 18
    void* entries;      // 20

    void BSTScatterTableBase_dtor_uint64_BSTSetKeyValuePolicy();
};

// A BSTArray of plain elements.
struct PlainArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

namespace BSScript {
// The script VM's policy for binding script objects to game objects; its members are not modelled here.  src: RTTI
class ObjectBindPolicy {
public:
    virtual ~ObjectBindPolicy();

    uint8_t unk08[0x60];
};
}

// BSScript::ObjectBindPolicy's destructor body.
void BSScript_ObjectBindPolicy_dtor(BSScript::ObjectBindPolicy* policy);

namespace GameScript {
// The game's object bind policy.  src: RTTI
class ObjectBindPolicy : public BSScript::ObjectBindPolicy {
public:
    ScatterTable unk68; // 68
    PlainArray unk90;   // 90
    void* unkA8;        // A8
    HandleTable unkB0;  // B0

    void GameScript_ObjectBindPolicy_dtor();
};
}

void GameScript::ObjectBindPolicy::GameScript_ObjectBindPolicy_dtor()
{
    unkB0.BSTScatterTableBase_dtor_uint64_BSTSetKeyValuePolicy();
    unk90.Destroy();
    unk68.BSTScatterTableBase_KillTable_ObjectBindPolicy_QueuedObject(BSTScatterTableKernel_NoOpFunctor_ObjectBindPolicy, true);
    BSScript_ObjectBindPolicy_dtor(this);
}
}   // namespace ns_GameScript_ObjectBindPolicy_dtor

// @f4 0x14137f0f0
namespace ns_BSScript_Internal_ReadableStringTable_dtor {
extern "C" void std_default_delete_operator_call_BSScrapArray(void* a, void* b);
extern "C" void BSTObjectArena_dtor_ReadableStringTable(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct ReadableStringTable {
    void* spScrapPages;
    void* spEntries;
};

extern "C" void BSScript_Internal_ReadableStringTable_dtor(ReadableStringTable* self)
{
    void* rdx = self->spEntries;
    if (rdx != nullptr) {
        std_default_delete_operator_call_BSScrapArray(&self->spEntries, rdx);
    }
    void* rbx = self->spScrapPages;
    if (rbx != nullptr) {
        BSTObjectArena_dtor_ReadableStringTable(rbx);
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
    }
}
}   // namespace ns_BSScript_Internal_ReadableStringTable_dtor

// @f4 0x14137f160  game/script/BGSGameVM.cpp:173
namespace ns_ScriptFoundCallback_dtor {
void BSTScatterTableBase_dtor_BSFixedString_BSTSetKeyValuePolicy(void* member);
extern char ScriptFoundCallback_vftable[];
extern char BSResource_ArchiveFoundStreamCB_vftable[];

// src: reasoned name (a destructor body written out: stores its own vtable ScriptFoundCallback_vftable, destroys the member at offset 0x18
// with BSTScatterTableBase_dtor_BSFixedString_BSTSetKeyValuePolicy, then restores the base vtable BSResource_ArchiveFoundStreamCB_vftable).
void ScriptFoundCallback_dtor(void** object)
{
    object[0] = ScriptFoundCallback_vftable;
    BSTScatterTableBase_dtor_BSFixedString_BSTSetKeyValuePolicy(reinterpret_cast<char*>(object) + 0x18);
    object[0] = BSResource_ArchiveFoundStreamCB_vftable;
}
}   // namespace ns_ScriptFoundCallback_dtor

// @f4 0x14137f1c0  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_BGSGameVM {
// A reference-counted object; slot 0 is its deleting destructor.
struct DelayFunctor {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer {
    DelayFunctor* object;

    SmartPointer* BSTSmartPointer_operator_assign_BGSGameVM(const SmartPointer& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer* SmartPointer::BSTSmartPointer_operator_assign_BGSGameVM(const SmartPointer& aRhs)
{
    DelayFunctor* newObject = aRhs.object;
    DelayFunctor* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSGameVM

// @f4 0x14137f430  VC/functional:515
namespace ns_std_Func_class_operator_call_BGSGameVM {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void _Copy();
	virtual void _Move();
	virtual void _Do_call();
};

void std_Func_class_operator_call_BGSGameVM(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->_Do_call();
}
}   // namespace ns_std_Func_class_operator_call_BGSGameVM

// @f4 0x14137f450  VC/functional:515
namespace ns_std_Func_class_operator_call_BSScrapArray {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void _Copy();
	virtual void _Move();
	virtual void _Do_call();
};

void std_Func_class_operator_call_BSScrapArray(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->_Do_call();
}
}   // namespace ns_std_Func_class_operator_call_BSScrapArray

// @f4 0x14137f470  VC/Memory:1149
namespace ns_std_default_delete_operator_call_BSScrapArray {
extern void BSFixedString_dtor(void* value);
extern void BSScrapArrayAllocator_Deallocate(void* allocator);
extern void BSTArrayBase_dtor(BSTArrayBase* base);
extern void ScrapHeap_Deallocate(void* allocator, void* allocation);
struct StringPairEntry { void* key; void* value; };
// src: reasoned name; destroys pair values and releases their owning allocation.
void DestroyAllocatedStringPairs(void* context, void* _Ptr)
{
    if (_Ptr) {
        char* state = static_cast<char*>(_Ptr);
        StringPairEntry* entry = *reinterpret_cast<StringPairEntry**>(state + 8);
        if (entry) {
            unsigned int count = *reinterpret_cast<unsigned int*>(state + 0x18);
            if (count) {
                unsigned __int64 remaining = count;
                do {
                    BSFixedString_dtor(&entry->value);
                    ++entry;
                } while (--remaining);
            }
            BSScrapArrayAllocator_Deallocate(_Ptr);
            *reinterpret_cast<unsigned int*>(state + 0x18) = 0;
        }
        BSTArrayBase_dtor(reinterpret_cast<BSTArrayBase*>(state + 0x18));
        ScrapHeap_Deallocate(*reinterpret_cast<void**>(state - 8), state - 8);
    }
}
}   // namespace ns_std_default_delete_operator_call_BSScrapArray

// @f4 0x14137f4f0  VC/Memory:1149
namespace ns_std_default_delete_operator_call_StringTableScrapPage {
struct ObjectPool;

// Allocator instance used for the block and the lock word that guards it.
extern ObjectPool MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSTObjectArena_dtor_ReadableStringTable(void* object);
void MemoryManager_UpdateInitState(ObjectPool*,int32_t*);
void MemoryManager_Deallocate(ObjectPool*,void*,uint32_t);

// Runs the finaliser and hands the block to the default allocator.
void std_default_delete_operator_call_StringTableScrapPage(void* unused, void* _Ptr)
{
    if (_Ptr == nullptr)
        return;

    BSTObjectArena_dtor_ReadableStringTable(_Ptr);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState((ObjectPool*)&MemoryManager_Instance_cbuffer, (int32_t*)&MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate((ObjectPool*)&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_default_delete_operator_call_StringTableScrapPage

// @f4 0x14137f570  game/script/BGSGameVM.cpp:259
namespace ns_BaseCallbackAdapter_operator_call {
// Stand-ins (Q5 flagged until include/ has the classes).
struct RefSub {
    long f00;           // +0x00
    long f04;           // +0x04
};

class Adapter {
public:
    void* unk00;        // +0x00
    void* unk08;        // +0x08
    RefSub s10; // +0x10
    void* unk18;        // +0x18
    void* f20;          // +0x20

    void BaseCallbackAdapter_operator_call(void* a2);
};

extern void BSSpinLock_Lock(RefSub*, int);
extern void BSScript_Variable_Assign(void*, void*);
extern void BaseCallbackAdapter_DecrementWaitingAndCall(Adapter*);
extern void BSScript_Variable_Cleanup(void*);

void Adapter::BaseCallbackAdapter_operator_call(void* aRetVal)
{
    RefSub* s = &s10;
    BSSpinLock_Lock(s, 0);
    BSScript_Variable_Assign(&f20, aRetVal);
    if (s) {
        long v = s->f04;
        long n = v - 1;
        if (n == 0) {
            s->f00 = n;
            _mm_mfence();
            _InterlockedCompareExchange(&s->f04, n, v);
        } else {
            _InterlockedDecrement(&s->f04);
        }
    }
    BaseCallbackAdapter_DecrementWaitingAndCall(this);
    BSScript_Variable_Cleanup(aRetVal);
}
}   // namespace ns_BaseCallbackAdapter_operator_call

// @f4 0x14137f5e0  game/script/BGSGameVM.cpp:790
namespace ns_EffectEventRelayFunctor_operator_call {
struct NativeObject {
    uint8_t objectState[0x8c];
    uint16_t bindingCount;
};

struct ObjectHandlePolicy;
struct ScriptVm;
struct ScriptVisitor;
struct ScriptEvent;
struct EventArguments;
struct EventDispatchState;

struct HandlePolicyDispatch {
    void (*operations[7])();
    uint64_t (*GetHandle)(ObjectHandlePolicy* policy, uint32_t type, NativeObject* object);
};

struct ObjectHandlePolicy {
    const HandlePolicyDispatch* dispatch;
};

struct ScriptVmDispatch {
    void (*bindingOperations[43])();
    void (*DispatchEvent)(ScriptVm* vm, uint64_t handle, ScriptVisitor* sender,
                          const ScriptEvent* event, EventArguments* arguments,
                          EventDispatchState* state);
    void (*eventOperations[7])();
    ObjectHandlePolicy* (*GetHandlePolicy)(ScriptVm* vm);
};

struct ScriptVm {
    const ScriptVmDispatch* dispatch;
};

struct EventDispatchState {
    void* pendingCall;
};

struct ScriptVisitor {
    const void* dispatch;
    const ScriptEvent* event;
    ScriptVm* vm;
    EventArguments* arguments;
    EventDispatchState state;

    uint32_t EffectEventRelayFunctor_operator_call(NativeObject* const& object);
};

uint32_t ScriptVisitor::EffectEventRelayFunctor_operator_call(NativeObject* const& arspEffect) {
    if (arspEffect && arspEffect->bindingCount) {
        ObjectHandlePolicy* policy = vm->dispatch->GetHandlePolicy(vm);
        const uint64_t handle = policy->dispatch->GetHandle(policy, 0xa3, arspEffect);
        ScriptVm* runtime = vm;
        runtime->dispatch->DispatchEvent(runtime, handle, this, event, arguments, &state);
    }
    return BSContainer::Continue;
}
}   // namespace ns_EffectEventRelayFunctor_operator_call

// @f4 0x14137f660  game/script/BGSGameVM.cpp:722
namespace ns_EventRelayFunctor_operator_call {

struct CallbackPointer {
    void* object;
};

// Type record returned by a script object; its first word identifies the type.
struct ScriptTypeInfo {
    const void* id;
};

extern const void* BGSRefAlias_CollType;

struct BGSBaseAlias {
    virtual void Unk00();
    virtual void Load();
    virtual void InitItem();
    virtual ScriptTypeInfo* GetTypeInfo();
};

// Converts game objects to script handles.
struct IObjectHandlePolicy {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual uint64_t EmptyHandle();
    virtual uint64_t GetHandle(uint32_t type, const void* object);
};

// Base of a stored callable; slot 4 destroys it (freeing heap storage when asked).
struct FunctionImpl {
    virtual void _Copy();
    virtual void _Move();
    virtual void _Do_call();
    virtual void _Target_type();
    virtual void DeleteThis(bool deallocate);
};

// Empty allocator object handed to the callable's storage.
struct ScrapAllocator {
    ScrapAllocator() {}
    ScrapAllocator(const ScrapAllocator&) {}
    ~ScrapAllocator() {}
};

extern const void* std_Func_impl_vftable_lambda_6d02d13e[];

// The stored callable: it keeps the sending object.
struct ArgsImpl {
    const void* const* vtable;
    const void* capture;
    ScrapAllocator allocator;

    ArgsImpl(const void* owner, const ScrapAllocator& a = ScrapAllocator()) : vtable(std_Func_impl_vftable_lambda_6d02d13e), capture(owner), allocator(a) {}
};

// Callable that fills a script argument array, with its small-object storage.
struct ScriptArgsFunction {
    const void* const* vtable;
    const void* capture;
    uint64_t unk10;
    FunctionImpl* impl;
};

struct IVirtualMachine {
    virtual void Unk00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Unk16();
    virtual void Unk17();
    virtual void CreateStruct();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void BindNativeMethod();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Unk25();
    virtual void Unk26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual bool DispatchMethodCall(uint64_t handle, const FixedString& objectName, const ScriptArgsFunction& arguments, const void* functionName, const CallbackPointer& callback);
    virtual void DispatchStaticCall();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

struct ScriptEventSender {
    void* unk00;
    FixedString objectName;
    const ScriptArgsFunction* arguments;
    uint64_t unk18;
    IVirtualMachine* vm;
    const void* functionName;
    CallbackPointer callback;

    uint32_t EventRelayFunctor_operator_call(BGSBaseAlias* object);
};

// Sends the event to the script attached to object; typed objects get arguments built from this sender.
uint32_t ScriptEventSender::EventRelayFunctor_operator_call(BGSBaseAlias* arRefAlias) {
    BGSBaseAlias* typed = 0;
    if (arRefAlias && arRefAlias->GetTypeInfo()->id == BGSRefAlias_CollType) typed = arRefAlias;
    IObjectHandlePolicy* policy = vm->GetObjectHandlePolicy();
    uint64_t handle = policy->EmptyHandle();
    if (typed) {
        handle = policy->GetHandle(0xA5, arRefAlias);
        if (handle != policy->EmptyHandle()) {
            ScriptArgsFunction builder;
            ::new (&builder) ArgsImpl(this);
            builder.impl = reinterpret_cast<FunctionImpl*>(&builder);
            vm->DispatchMethodCall(handle, objectName, builder, functionName, callback);
            if (builder.impl) builder.impl->DeleteThis(builder.impl != reinterpret_cast<FunctionImpl*>(&builder));
        }
    } else {
        handle = policy->GetHandle(0xA1, arRefAlias);
        if (handle != policy->EmptyHandle()) vm->DispatchMethodCall(handle, objectName, *arguments, functionName, callback);
    }
    return BSContainer::Continue;
}
}   // namespace ns_EventRelayFunctor_operator_call

// @f4 0x14137f7b0  game/script/BGSGameVM.cpp:816
namespace ns_ExitToMainMenuCallback_operator_call {
struct Type;

struct Type
{
	char pad00[0x25];
	unsigned char u25;
};

extern Type* appMain;

void ExitToMainMenuCallback_operator_call()
{
	Type* v0 = appMain;
	appMain->u25 = 1;
}
}   // namespace ns_ExitToMainMenuCallback_operator_call

// @f4 0x14137f7c0  game/script/BGSGameVM.cpp:690
namespace ns_SaveDelayedFunctorsFunctor_operator_call {
class BSStorage;

namespace GameScript
{
    class DelayFunctor
    {
    public:
        bool Save(BSStorage& arStorage) const;
    };
}

class BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    T* pPtr;
};

namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

// Stand-in for `anonymous namespace'::SaveDelayedFunctorsFunctor (BGSGameVM.cpp)
struct LocalSaveDelayedFunctorsFunctor
{
    bool bSuccess;
    BSStorage* pStorage;

    BSContainer::ForEachResult SaveDelayedFunctorsFunctor_operator_call(const BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>& arkFunctor);
};

// src: PC_PDB_2019 0x14137f7c0 (`anonymous namespace'::SaveDelayedFunctorsFunctor::operator())
BSContainer::ForEachResult LocalSaveDelayedFunctorsFunctor::SaveDelayedFunctorsFunctor_operator_call(const BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>& arkFunctor)
{
    bSuccess = bSuccess && arkFunctor->Save(*pStorage);
    return bSuccess ? BSContainer::FER_CONTINUE : BSContainer::FER_STOP;
}
}   // namespace ns_SaveDelayedFunctorsFunctor_operator_call

// @f4 0x14137f800  game/script/BGSGameVM.cpp:631
namespace ns_SaveUserLogFunctor_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}


namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0,
    };

    // The buffer a streaming storage writes into: its start, its size and the write position (names assumed).
    struct StreamBuffer
    {
        char* pBuffer;                 // 0x00
        unsigned __int64 uiSize;       // 0x08
        char* pPos;                    // 0x10

        // Writes a string: its length, then its characters.
        __forceinline void WriteString(const char* apString)
        {
            const unsigned int uiLength = apString ? static_cast<unsigned int>(strlen(apString)) : 0;
            *reinterpret_cast<unsigned int*>(pPos) = uiLength;
            pPos += sizeof(unsigned int);
            if (uiLength)
            {
                memcpy_s(pPos, pBuffer + uiSize - pPos, apString, uiLength);
                pPos += uiLength;
            }
        }
    };
}

// src: PC_PDB_2019 (BSStorage, 32 bytes: its BSIntrusiveRefCounted base at 0x08, the stream buffer at 0x10)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual BSStorageDefs::ErrorCode WriteBytes(unsigned __int64 auiNumBytes, const void* apBuffer);   // slot 5 (name assumed)

    template <class T>
    BSStorageDefs::ErrorCode Write(T aValue);

    // Writes a string: its length, then its characters (straight into the stream buffer when streaming). True when
    // it was written.
    __forceinline bool WriteString(const char* apString)
    {
        const unsigned int uiLength = apString ? static_cast<unsigned int>(strlen(apString)) : 0;
        if (UseStreamBuffer && upStreamBuffer)
        {
            if (PrepareStreamBuffer(uiLength + sizeof(unsigned int)) != BSStorageDefs::kSuccess)
                return false;
            upStreamBuffer->WriteString(apString);
            return true;
        }
        if (Write(uiLength) != BSStorageDefs::kSuccess)
            return false;
        if (uiLength && WriteBytes(uiLength, apString) != BSStorageDefs::kSuccess)
            return false;
        return true;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);

public:
    unsigned int uiRefCount;                       // 0x08 (BSIntrusiveRefCounted)
    BSStorageDefs::StreamBuffer* upStreamBuffer;   // 0x10
    bool UseStreamBuffer;                          // 0x18
};

namespace BSScript
{
    class ErrorLogger;
}

namespace
{
    // Saves the names of the user logs while every write succeeds.
    // src: PC_PDB_2019 (anonymous SaveUserLogFunctor)
    class SaveUserLogFunctor
    {
    public:
        BSContainer::ForEachResult operator()(const BSFixedString& arName, const BSScript::ErrorLogger* apLogger);

        bool bSuccess;          // 0x00
        BSStorage* pStorage;    // 0x08
    };

    // src: PC_PDB_2019 0x14137f800
    BSContainer::ForEachResult SaveUserLogFunctor::operator()(const BSFixedString& arName, const BSScript::ErrorLogger* apLogger)
    {
        bSuccess = bSuccess && pStorage->WriteString(arName.QString());
        return bSuccess ? BSContainer::Continue : BSContainer::Stop;
    }
}
}   // namespace ns_SaveUserLogFunctor_operator_call

// @f4 0x14137fa10  game/script/BGSGameVM.cpp:591
namespace ns_UserLogDeleteFunctor_operator_call {
struct ErrorLogger
{
    virtual void* Destroy(uint32_t flags);
};

int UserLogDeleteFunctor_operator_call(void* a, void* b, ErrorLogger* apLogger)
{
    if (apLogger)
        apLogger->Destroy(1);
    return BSContainer::Continue;
}
}   // namespace ns_UserLogDeleteFunctor_operator_call

// @f4 0x14137faa0
namespace ns_BSMemStorageAllocated_BSMemStorageHeapAllocator_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();


class Base_BSMemStorage_dtor
{
public:
    ~Base_BSMemStorage_dtor() throw();
    virtual void Dummy0();

    char pad08[0x30 - 0x8];
    void* storage;                  // 0x30
};

inline void FreeMemory(void* memory) throw()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
}

template <class Allocator>
class BSMemStorageAllocated : public Base_BSMemStorage_dtor
{
public:
    virtual ~BSMemStorageAllocated() throw()
    {
        FreeMemory(storage);
    }

    static void operator delete(void* memory)
    {
        FreeMemory(memory);
    }

    void* BSMemStorageAllocated_BSMemStorageHeapAllocator_scalar_deleting_dtor(uint32_t flags);
};

template <class Allocator>
void* BSMemStorageAllocated<Allocator>::BSMemStorageAllocated_BSMemStorageHeapAllocator_scalar_deleting_dtor(uint32_t flags)
{
    this->BSMemStorageAllocated<Allocator>::~BSMemStorageAllocated();
    if (flags & 1)
        operator delete(this);
    return this;
}

template class BSMemStorageAllocated<BSMemStorageHeapAllocator>;
}   // namespace ns_BSMemStorageAllocated_BSMemStorageHeapAllocator_scalar_deleting_dtor

// @f4 0x14137fb40
namespace ns_BSScrapArray_scalar_deleting_dtor {
struct BSFixedString { void* data; ~BSFixedString(); };
struct Entry { void* key; BSFixedString name; };
void BSScrapArrayAllocator_Deallocate(void*);
void BSTArrayBase_dtor(void*);
void ScrapHeap_Deallocate(void*, void*);
struct EntryArray {
    void* vt; Entry* data; char pad[8]; unsigned int size;
    EntryArray* BSScrapArray_scalar_deleting_dtor(unsigned int flags);
};
EntryArray* EntryArray::BSScrapArray_scalar_deleting_dtor(unsigned int flags) {
    Entry* e = data;
    if (e) {
        unsigned int n = size;
        if (n) {
            unsigned __int64 count = n;
            BSFixedString* s = &e->name;
            do { s->~BSFixedString(); s = (BSFixedString*)((char*)s + sizeof(Entry)); } while (--count);
        }
        BSScrapArrayAllocator_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    if (flags & 1) {
        void** block = (void**)this - 1;
        ScrapHeap_Deallocate(*block, block);
    }
    return this;
}
}   // namespace ns_BSScrapArray_scalar_deleting_dtor

// @f4 0x14137fbd0
namespace ns_BSTCommonLLMessageQueue_scalar_deleting_dtor_BSTSmartPointer {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTCommonLLMessageQueue_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTCommonLLMessageQueue_scalar_deleting_dtor_BSTSmartPointer(void* apArg1, int apArg2)
{
    BSTCommonLLMessageQueue_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTCommonLLMessageQueue_scalar_deleting_dtor_BSTSmartPointer

// @f4 0x14137fc30
namespace ns_BSTCommonMessageQueue_scalar_deleting_dtor_BSTSmartPointer {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct BSTSmartPointerIntrusiveRefCount;

namespace GameScript {
    class DelayFunctor;
}

template <class T> class BSTCommonMessageQueue;

template <class T> class BSTMessageQueue;

template <class T0, class T1> class BSTSmartPointer;

// src: RTTI (.?AV?$BSTMessageQueue@V?$BSTSmartPointer@VDelayFunctor@GameScript@@UBSTSmartPointerIntrusiveRefCount@@@@@@)
template <>
class BSTMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>> {
public:
    virtual ~BSTMessageQueue() {}
};

// src: RTTI (.?AV?$BSTCommonMessageQueue@V?$BSTSmartPointer@VDelayFunctor@GameScript@@UBSTSmartPointerIntrusiveRefCount@@@@@@)
template <>
class BSTCommonMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>> : public BSTMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>> {
public:
    virtual ~BSTCommonMessageQueue() {}
};

// src: RTTI (slot 0 of BSTCommonMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTCommonMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>>* object, unsigned int flags)
{
    object->BSTCommonMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>>::~BSTCommonMessageQueue();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTCommonMessageQueue_scalar_deleting_dtor_BSTSmartPointer

// @f4 0x14137fc80
namespace ns_BSTEventSink_BSScript_StatsEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace BSScript {
    struct StatsEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UStatsEvent@BSScript@@@@)
template <>
class BSTEventSink<BSScript::StatsEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSScript::StatsEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSScript::StatsEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BSScript::StatsEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_BSScript_StatsEvent_scalar_deleting_dtor

// @f4 0x14137fcd0
namespace ns_BSTEventSink_TESFormDeleteEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESFormDeleteEvent;

// src: RTTI (BSTEventSink<TESFormDeleteEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESFormDeleteEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESFormDeleteEvent>::BSTEventSink_TESFormDeleteEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESFormDeleteEvent_scalar_deleting_dtor

// @f4 0x14137fd20
namespace ns_BSTEventSink_TESFormIDRemapEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESFormIDRemapEvent;

// src: RTTI (BSTEventSink<TESFormIDRemapEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESFormIDRemapEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESFormIDRemapEvent>::BSTEventSink_TESFormIDRemapEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESFormIDRemapEvent_scalar_deleting_dtor

// @f4 0x14137fd70
namespace ns_BSTEventSink_TESInitScriptEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESInitScriptEvent;

// src: RTTI (BSTEventSink<TESInitScriptEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESInitScriptEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESInitScriptEvent>::BSTEventSink_TESInitScriptEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESInitScriptEvent_scalar_deleting_dtor

// @f4 0x14137fdc0
namespace ns_BSTEventSink_TESResolveNPCTemplatesEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESResolveNPCTemplatesEvent;

// src: RTTI (BSTEventSink<TESResolveNPCTemplatesEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESResolveNPCTemplatesEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESResolveNPCTemplatesEvent>::BSTEventSink_TESResolveNPCTemplatesEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESResolveNPCTemplatesEvent_scalar_deleting_dtor

// @f4 0x14137fe10
namespace ns_BSTEventSink_TESUniqueIDChangeEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESUniqueIDChangeEvent;

// src: RTTI (BSTEventSink<TESUniqueIDChangeEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESUniqueIDChangeEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESUniqueIDChangeEvent>::BSTEventSink_TESUniqueIDChangeEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESUniqueIDChangeEvent_scalar_deleting_dtor

// @f4 0x14137fe60
namespace ns_BSTEventSink_InputEnableLayerDestroyedEvent_scalar_deleting_dtor {
// vftable of BSTEventSink<InputEnableLayerDestroyedEvent>.  src: RTTI
extern const void* const BSTEventSink_InputEnableLayerDestroyedEvent_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for BSTEventSink<InputEnableLayerDestroyedEvent>.
struct EventSink {
    const void* const* vftable;

    EventSink* BSTEventSink_InputEnableLayerDestroyedEvent_scalar_deleting_dtor(uint32_t flags);
};

// src: RTTI - BSTEventSink<InputEnableLayerDestroyedEvent>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::BSTEventSink_InputEnableLayerDestroyedEvent_scalar_deleting_dtor(uint32_t flags)
{
    vftable = BSTEventSink_InputEnableLayerDestroyedEvent_vftable;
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
}   // namespace ns_BSTEventSink_InputEnableLayerDestroyedEvent_scalar_deleting_dtor

// @f4 0x14137feb0
namespace ns_BSTFreeList_scalar_deleting_dtor_BSTSmartPointer {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct BSTSmartPointerIntrusiveRefCount;

namespace GameScript {
    class DelayFunctor;
}

template <class T> class BSTFreeList;

template <class T0, class T1> class BSTSmartPointer;

// src: RTTI (.?AV?$BSTFreeList@V?$BSTSmartPointer@VDelayFunctor@GameScript@@UBSTSmartPointerIntrusiveRefCount@@@@@@)
template <>
class BSTFreeList<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>> {
public:
    virtual ~BSTFreeList() {}
};

// src: RTTI (slot 0 of BSTFreeList<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTFreeList<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>>* object, unsigned int flags)
{
    object->BSTFreeList<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>>::~BSTFreeList();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTFreeList_scalar_deleting_dtor_BSTSmartPointer

// @f4 0x14137ff00
namespace ns_BSTMessageQueue_scalar_deleting_dtor_BSTSmartPointer {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct BSTSmartPointerIntrusiveRefCount;

namespace GameScript {
    class DelayFunctor;
}

template <class T> class BSTMessageQueue;

template <class T0, class T1> class BSTSmartPointer;

// src: RTTI (.?AV?$BSTMessageQueue@V?$BSTSmartPointer@VDelayFunctor@GameScript@@UBSTSmartPointerIntrusiveRefCount@@@@@@)
template <>
class BSTMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>> {
public:
    virtual ~BSTMessageQueue() {}
};

// src: RTTI (slot 0 of BSTMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>>* object, unsigned int flags)
{
    object->BSTMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>>::~BSTMessageQueue();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTMessageQueue_scalar_deleting_dtor_BSTSmartPointer

// @f4 0x14137ff50
namespace ns_BSTObjectArena_scalar_deleting_dtor_BSScript {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTObjectArena_dtor_ReadableStringTable(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTObjectArena_scalar_deleting_dtor_BSScript(void* apArg1, int apArg2)
{
    BSTObjectArena_dtor_ReadableStringTable(apArg1, apArg2);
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
}   // namespace ns_BSTObjectArena_scalar_deleting_dtor_BSScript

// @f4 0x14137ffb0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_ErrorLogger(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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

// @f4 0x141380010
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSTSmallSharedArray_BoundScript {
// src: PC_PDB_2019 0x141380010
// Game/Script/BGSGameVM.cpp
// BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript>>,
//                      BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'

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

namespace BSScript
{
class BoundScript;
}

// BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount>
struct BoundScriptPointer
{
    // BSTSmartPointer's `scalar deleting destructor', called with 0 to destroy the pointer in place.
    void* BSTSmartPointer_scalar_deleting_dtor_BoundScript(unsigned int uiFlags);

    BSScript::BoundScript* pObject;
};

// A shared array that stores a single element in place.
struct BSTSmallSharedArray_BoundScriptPointer
{
    ~BSTSmallSharedArray_BoundScriptPointer()
    {
        if (uiSize == 1)
            reinterpret_cast<BoundScriptPointer*>(&kData)->BSTSmartPointer_scalar_deleting_dtor_BoundScript(0);
    }

    unsigned int uiSize;
    union
    {
        BoundScriptPointer* pHeap;
        unsigned __int64 auiLocal[(sizeof(BoundScriptPointer) + 7) / 8];
    } kData;
};

struct BoundScriptEntry
{
    ~BoundScriptEntry() { pNext = 0; }

    unsigned __int64 kKey;
    BSTSmallSharedArray_BoundScriptPointer kValue;
    BoundScriptEntry* pNext;
};

void* BSTScatterTableEntry_scalar_deleting_dtor_BSTSmallSharedArray_BoundScript(BoundScriptEntry* pEntry, unsigned int uiFlags)
{
    pEntry->~BoundScriptEntry();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pEntry, false);
    return pEntry;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSTSmallSharedArray_BoundScript

// @f4 0x141380080
namespace ns_BSTSmartPointer_scalar_deleting_dtor_DelayFunctor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTSmartPointer_scalar_deleting_dtor_DelayFunctor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_DelayFunctor

// @f4 0x1413800f0
namespace ns_BSTStaticFreeList_scalar_deleting_dtor_BSTSmartPointer {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct BSTSmartPointerIntrusiveRefCount;

namespace GameScript {
    class DelayFunctor;
}

template <class T> class BSTFreeList;

template <class T0, class T1> class BSTSmartPointer;

template <class T0, int T1> class BSTStaticFreeList;

// src: RTTI (.?AV?$BSTFreeList@V?$BSTSmartPointer@VDelayFunctor@GameScript@@UBSTSmartPointerIntrusiveRefCount@@@@@@)
template <>
class BSTFreeList<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>> {
public:
    virtual ~BSTFreeList() {}
};

// src: RTTI (.?AV?$BSTStaticFreeList@V?$BSTSmartPointer@VDelayFunctor@GameScript@@UBSTSmartPointerIntrusiveRefCount@@@@$0CAA@@@)
template <>
class BSTStaticFreeList<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>, 512> : public BSTFreeList<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>> {
public:
    virtual ~BSTStaticFreeList() {}
};

// src: RTTI (slot 0 of BSTStaticFreeList<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>, 512>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTStaticFreeList<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>, 512>* object, unsigned int flags)
{
    object->BSTStaticFreeList<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>, 512>::~BSTStaticFreeList();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTStaticFreeList_scalar_deleting_dtor_BSTSmartPointer

// @f4 0x141380140
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_06310060 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_06310060 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_06310060* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_06310060* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_06310060* CachedErrorMessageImpl_06310060::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_06310060

// @f4 0x1413801b0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_381c7b3e {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_381c7b3e {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_381c7b3e* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_381c7b3e* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_381c7b3e* CachedErrorMessageImpl_381c7b3e::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_381c7b3e

// @f4 0x141380220
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_4483c9eb {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct BSFixedString
{
    void BSFixedString_dtor();
};

struct ObjectWithState
{
    void* dispatchTable;
    void* owner;
    BSFixedString state;

    void BSScript_ICachedErrorMessage_dtor();
};

ObjectWithState* BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_4483c9eb(ObjectWithState* object, uint32_t deletionFlags)
{
    object->state.BSFixedString_dtor();
    object->BSScript_ICachedErrorMessage_dtor();
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_4483c9eb

// @f4 0x141380290
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_452e3826 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_452e3826 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_452e3826* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_452e3826* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_452e3826* CachedErrorMessageImpl_452e3826::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_452e3826

// @f4 0x141380300
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_4b1b5559 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_4b1b5559 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_4b1b5559* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_4b1b5559* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_4b1b5559* CachedErrorMessageImpl_4b1b5559::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_4b1b5559

// @f4 0x141380370
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_70e12aa8 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_70e12aa8 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_70e12aa8* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_70e12aa8* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_70e12aa8* CachedErrorMessageImpl_70e12aa8::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_70e12aa8

// @f4 0x1413803e0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_ad1e7e20 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct LocalCachedErrorMessageImpl {
    const void* const* vtable;
    void* capture;
    void* message;

    LocalCachedErrorMessageImpl* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(LocalCachedErrorMessageImpl* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
LocalCachedErrorMessageImpl* LocalCachedErrorMessageImpl::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_ad1e7e20

// @f4 0x141380450
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_c44894a3 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_c44894a3 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_c44894a3* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_c44894a3* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_c44894a3* CachedErrorMessageImpl_c44894a3::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_c44894a3

// @f4 0x1413804c0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_f4e053b2 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_f4e053b2 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_f4e053b2* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_f4e053b2* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_f4e053b2* CachedErrorMessageImpl_f4e053b2::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_f4e053b2

// @f4 0x141380530
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_6d02d13e {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_6d02d13e(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_6d02d13e

// @f4 0x141380580
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_f3f42e8e {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSContainer_ForEachResult[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_f3f42e8e(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSContainer_ForEachResult;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_f3f42e8e

// @f4 0x1413805d0
namespace ns_BSResource_ArchiveFoundStreamCB_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVArchiveFoundStreamCB@BSResource@@)
namespace BSResource {
    class ArchiveFoundStreamCB {
    public:
        virtual ~ArchiveFoundStreamCB() {}
    };
}

// src: RTTI (slot 0 of BSResource::ArchiveFoundStreamCB's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSResource::ArchiveFoundStreamCB* object, unsigned int flags)
{
    object->BSResource::ArchiveFoundStreamCB::~ArchiveFoundStreamCB();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSResource_ArchiveFoundStreamCB_scalar_deleting_dtor

// @f4 0x141380620
namespace ns_BSCounterStorage_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSStorage_dtor(void*, int);

void* BSCounterStorage_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSStorage_dtor(apArg1, apArg2);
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
}   // namespace ns_BSCounterStorage_scalar_deleting_dtor

// @f4 0x141380680
namespace ns_BaseCallbackAdapter_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Variable
{
	char data[0x8];
};

struct BaseCallbackAdapter
{
	char pad00[0x20];
	Variable ValueToReturn;
};
void BSScript_Variable_Cleanup(void* apThis);
void BSScript_IStackCallbackFunctor_dtor(BaseCallbackAdapter* apThis);

BaseCallbackAdapter* BaseCallbackAdapter_scalar_deleting_dtor(BaseCallbackAdapter* apThis, unsigned int auiFlags)
{
	BSScript_Variable_Cleanup(&apThis->ValueToReturn);
	BSScript_IStackCallbackFunctor_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BaseCallbackAdapter_scalar_deleting_dtor

// @f4 0x1413806f0
namespace ns_EventCallbackAdapter_scalar_deleting_dtor {
struct EventCallbackAdapter;
struct IEventCallback;

struct EventCallbackAdapter
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    IEventCallback* spCallback; // +0x30
};

struct IEventCallback
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSScript_Variable_Cleanup(void*);
void* BSScript_IStackCallbackFunctor_dtor(void*);

void* EventCallbackAdapter_scalar_deleting_dtor(EventCallbackAdapter* apArg1, int apArg2)
{
    if (apArg1->spCallback != 0)
    {
        IEventCallback* value = apArg1->spCallback;
        if (_InterlockedDecrement((long*)&apArg1->spCallback->uiRefCount) == 0)
        {
            value->vf0(1);
        }
    }
    BSScript_Variable_Cleanup(&apArg1->m20);
    BSScript_IStackCallbackFunctor_dtor(apArg1);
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
}   // namespace ns_EventCallbackAdapter_scalar_deleting_dtor

// @f4 0x141380770
namespace ns_EventRelayFunctor_scalar_deleting_dtor {
struct EventRelayFunctor;
struct IStackCallbackFunctor;

struct EventRelayFunctor
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x27];
    IStackCallbackFunctor* pCallback; // +0x30
};

struct IStackCallbackFunctor
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char TESObjectREFRDef_IAliasFunctor_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* EventRelayFunctor_scalar_deleting_dtor(EventRelayFunctor* apArg1, int apArg2)
{
    if (apArg1->pCallback != 0)
    {
        IStackCallbackFunctor* value = apArg1->pCallback;
        if (_InterlockedDecrement((long*)&apArg1->pCallback->uiRefCount) == 0)
        {
            value->vf0(1);
        }
    }
    BSFixedString_dtor(&apArg1->m8);
    apArg1->m0 = TESObjectREFRDef_IAliasFunctor_vftable;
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
}   // namespace ns_EventRelayFunctor_scalar_deleting_dtor

// @f4 0x1413807f0
namespace ns_ExitToMainMenuCallback_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IMessageBoxCallback, vtable slot 0 is its scalar deleting destructor)
class IMessageBoxCallback
{
public:
	virtual ~IMessageBoxCallback() {}

	void* ExitToMainMenuCallback_scalar_deleting_dtor(unsigned int flags);
};

void* IMessageBoxCallback::ExitToMainMenuCallback_scalar_deleting_dtor(unsigned int flags)
{
	this->IMessageBoxCallback::~IMessageBoxCallback();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_ExitToMainMenuCallback_scalar_deleting_dtor

// @f4 0x141380840
namespace ns_GameVM_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void GameVM_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameVM_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    GameVM_dtor(apArg1, apArg2);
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
}   // namespace ns_GameVM_scalar_deleting_dtor

// @f4 0x1413808a0
namespace ns_GameScript_HandlePolicy_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member18
{
	char data[0x30];
};

struct Member48
{
	char data[0x38];
};

struct Member80
{
	char data[0x8];
};

struct HandlePolicy
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
	Member48 k48;
	Member80 k80;
};
extern void* GameScript_HandlePolicy_vftable[];
void BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(void* apThis);
void BSTScatterTableBase_dtor_uint64_bool(void* apThis);
void BSTScatterTableBase_dtor_uint64_uint(void* apThis);
extern void* BSScript_IObjectHandlePolicy_vftable[];

HandlePolicy* GameScript_HandlePolicy_scalar_deleting_dtor(HandlePolicy* apThis, unsigned int auiFlags)
{
	apThis->pVtable = GameScript_HandlePolicy_vftable;
	BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(&apThis->k80);
	BSTScatterTableBase_dtor_uint64_bool(&apThis->k48);
	BSTScatterTableBase_dtor_uint64_uint(&apThis->k18);
	apThis->pVtable = BSScript_IObjectHandlePolicy_vftable;
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_GameScript_HandlePolicy_scalar_deleting_dtor

// @f4 0x141380920
namespace ns_BSScript_IClientVM_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_IClientVM_dtor(void*, int);

void* BSScript_IClientVM_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_IClientVM_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_IClientVM_scalar_deleting_dtor

// @f4 0x141380980
namespace ns_BSScript_ILoader_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AUILoader@BSScript@@)
namespace BSScript {
    struct ILoader {
    public:
        virtual ~ILoader() {}
    };
}

// src: RTTI (slot 0 of BSScript::ILoader's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSScript::ILoader* object, unsigned int flags)
{
    object->BSScript::ILoader::~ILoader();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSScript_ILoader_scalar_deleting_dtor

// @f4 0x1413809d0
namespace ns_BSScript_IObjectHandlePolicy_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AUIObjectHandlePolicy@BSScript@@)
namespace BSScript {
    struct IObjectHandlePolicy {
    public:
        virtual ~IObjectHandlePolicy() {}
    };
}

// src: RTTI (slot 0 of BSScript::IObjectHandlePolicy's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSScript::IObjectHandlePolicy* object, unsigned int flags)
{
    object->BSScript::IObjectHandlePolicy::~IObjectHandlePolicy();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSScript_IObjectHandlePolicy_scalar_deleting_dtor

// @f4 0x141380a20
namespace ns_BSScript_IProfilePolicy_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_IProfilePolicy_dtor(void*, int);

void* BSScript_IProfilePolicy_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_IProfilePolicy_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_IProfilePolicy_scalar_deleting_dtor

// @f4 0x141380a80
namespace ns_BSScript_ISavePatcherInterface_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_ISavePatcherInterface_dtor(void*, int);

void* BSScript_ISavePatcherInterface_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_ISavePatcherInterface_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_ISavePatcherInterface_scalar_deleting_dtor

// @f4 0x141380ae0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_IStackCallbackFunctor_dtor(void*, int);

void* BSScript_IStackCallbackFunctor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_IStackCallbackFunctor_dtor(apArg1, apArg2);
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

// @f4 0x141380b40
namespace ns_BSScript_IStackCallbackSaveInterface_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_IStackCallbackSaveInterface_dtor(void*, int);

void* BSScript_IStackCallbackSaveInterface_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_IStackCallbackSaveInterface_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_IStackCallbackSaveInterface_scalar_deleting_dtor

// @f4 0x141380ba0
namespace ns_LatentCallback_scalar_deleting_dtor {
struct LatentCallback;
struct IVirtualMachine;

struct LatentCallback
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    IVirtualMachine* spVM; // +0x30
};

struct IVirtualMachine
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSScript_Variable_Cleanup(void*);
void* BSScript_IStackCallbackFunctor_dtor(void*);

void* LatentCallback_scalar_deleting_dtor(LatentCallback* apArg1, int apArg2)
{
    if (apArg1->spVM != 0)
    {
        IVirtualMachine* value = apArg1->spVM;
        if (_InterlockedDecrement((long*)&apArg1->spVM->uiRefCount) == 0)
        {
            value->vf0(1);
        }
    }
    BSScript_Variable_Cleanup(&apArg1->m20);
    BSScript_IStackCallbackFunctor_dtor(apArg1);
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
}   // namespace ns_LatentCallback_scalar_deleting_dtor

// @f4 0x141380c20
namespace ns_BSScript_ObjectBindPolicy_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_ObjectBindPolicy_dtor(void*, int);

void* BSScript_ObjectBindPolicy_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_ObjectBindPolicy_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_ObjectBindPolicy_scalar_deleting_dtor

// @f4 0x141380c80
namespace ns_GameScript_ObjectBindPolicy_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void GameScript_ObjectBindPolicy_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_ObjectBindPolicy_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    GameScript_ObjectBindPolicy_dtor(apArg1, apArg2);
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
}   // namespace ns_GameScript_ObjectBindPolicy_scalar_deleting_dtor

// @f4 0x141380ce0
namespace ns_ScriptFoundCallback_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member18
{
	char data[0x8];
};

struct ScriptFoundCallback
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
};
extern void* ScriptFoundCallback_vftable[];
void BSTScatterTableBase_dtor_BSFixedString_BSTSetKeyValuePolicy(void* apThis);
extern void* BSResource_ArchiveFoundStreamCB_vftable[];

ScriptFoundCallback* ScriptFoundCallback_scalar_deleting_dtor(ScriptFoundCallback* apThis, unsigned int auiFlags)
{
	apThis->pVtable = ScriptFoundCallback_vftable;
	BSTScatterTableBase_dtor_BSFixedString_BSTSetKeyValuePolicy(&apThis->k18);
	apThis->pVtable = BSResource_ArchiveFoundStreamCB_vftable;
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_ScriptFoundCallback_scalar_deleting_dtor

// @f4 0x141380d50
namespace ns_BSScript_Internal_ReadableStringTable_StringEntry_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSScript_Internal_ReadableStringTable_StringEntry_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace ns_BSScript_Internal_ReadableStringTable_StringEntry_scalar_deleting_dtor

// @f4 0x141380df0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_GameScript_StatsEvent_BSTArrayHeapAllocator_Add {
struct ScriptValue;
struct ScriptValueArray;
extern const void* const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

struct ArrayAllocator
{
    const void* dispatch;
    ScriptValueArray* array;

    explicit ArrayAllocator(ScriptValueArray* owner) : dispatch(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable), array(owner) {}
};

uint32_t BSTArrayBase_AddUninitialized(uint32_t* count, ArrayAllocator* allocator, uint32_t capacity, uint32_t elementSize);

struct ScriptValueArray
{
    ScriptValue** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t BSTArray_BSTEventSink_GameScript_StatsEvent_BSTArrayHeapAllocator_Add(ScriptValue* const& value);
};

uint32_t ScriptValueArray::BSTArray_BSTEventSink_GameScript_StatsEvent_BSTArrayHeapAllocator_Add(ScriptValue* const& aValue)
{
    const uint32_t available = capacity;
    ArrayAllocator allocator(this);
    const uint32_t index = BSTArrayBase_AddUninitialized(&count, &allocator, available, sizeof(*entries));
    if (index != UINT32_MAX)
        new (entries + index) ScriptValue*(aValue);
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_GameScript_StatsEvent_BSTArrayHeapAllocator_Add

// @f4 0x141380e50  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_GameScript_StatsEvent {
struct BSTEventSinkGameScript_StatsEvent;  // BSTEventSink<GameScript::StatsEvent>

// BSTArray<BSTEventSink<GameScript::StatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkGameScript_StatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkGameScript_StatsEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkGameScript_StatsEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_GameScript_StatsEvent

// @f4 0x141380e90  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSScript_ErrorLogger {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSScript_ErrorLogger(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSScript_ErrorLogger

// @f4 0x141380ee0  bssystem/BSMemStorage.h:88
namespace ns_BSMemStorageHeapAllocator_Allocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSMemStorageHeapAllocator_Allocate(size_t auiBufferSize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiBufferSize, 0, false);
}
}   // namespace ns_BSMemStorageHeapAllocator_Allocate

// @f4 0x141380f20  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_Object {
struct PageOwner;

struct RecordPage
{
    unsigned char data[0x100];
    unsigned char* next;
};

struct RecordIterator
{
    unsigned char* position;
    PageOwner* owner;
};

struct RecordRange
{
    void* dispatch;
    PageOwner* owner;
    RecordPage* firstPage;
    RecordPage* currentPage;
    unsigned char* first;
    unsigned char* position;
    unsigned char* boundary;

    RecordIterator EndOfPage(unsigned char* position) const
    {
        if (currentPage && position >= reinterpret_cast<const unsigned char*>(&currentPage->next))
        {
            if (currentPage->next)
                position = currentPage->next;
        }
        RecordIterator result = {position, 0};
        return result;
    }

    RecordIterator CurrentEnd(unsigned char* boundary) const
    {
        PageOwner* pageOwner = owner;
        RecordIterator result = {pageOwner ? boundary : 0, pageOwner};
        return result;
    }

    RecordIterator BSTObjectArena_Begin_BSScript() const;
};

RecordIterator RecordRange::BSTObjectArena_Begin_BSScript() const
{
    unsigned char* end = boundary;
    unsigned char* current = position;
    return end == current ? EndOfPage(current) : CurrentEnd(end);
}
}   // namespace ns_BSTObjectArena_Begin_Object

// @f4 0x141380fd0  game/script/BGSGameVM.cpp:240
namespace ns_BaseCallbackAdapter_CallCanceled {
void BaseCallbackAdapter_DecrementWaitingAndCall();

void BaseCallbackAdapter_CallCanceled(void)
{
    BaseCallbackAdapter_DecrementWaitingAndCall();
    return;
}
}   // namespace ns_BaseCallbackAdapter_CallCanceled

// @f4 0x141380fe0  game/script/BGSGameVM.cpp:234
namespace ns_BaseCallbackAdapter_CallQueued {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// Stand-in for the anonymous-namespace BaseCallbackAdapter (src: RTTI).
class BaseCallbackAdapter
{
public:
    void BaseCallbackAdapter_CallQueued();

    void* vtable;           // 0x00
    char pad08[0x10 - 0x8];
    BSSpinLock lock;        // 0x10
    uint32_t WaitingCalls;         // 0x18
};

// Virtual slot 1: increments the count under the lock.
void BaseCallbackAdapter::BaseCallbackAdapter_CallQueued()
{
    BSAutoLock guard(&lock);
    ++WaitingCalls;
}
}   // namespace ns_BaseCallbackAdapter_CallQueued

// @f4 0x141381040  game/script/BGSGameVM.cpp:274
// Always true (a trivial override).
bool BaseCallbackAdapter_CanSave()
{
    return true;
}

// @f4 0x141381050  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_GameScript_StatsEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkGameScript_StatsEvent;  // BSTEventSink<GameScript::StatsEvent>

// BSTArray<BSTEventSink<GameScript::StatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkGameScript_StatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkGameScript_StatsEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_GameScript_StatsEvent_BSTArrayHeapAllocator_Clear

// @f4 0x141381080  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_ReadableStringTable {
struct BSFixedString
{
    uint64_t pData;
    ~BSFixedString();
};

struct Object
{
    uint8_t pData[0x8];
    BSFixedString* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

void BSScrapArrayAllocator_Deallocate(Object* object);

void BSTArray_Clear_ReadableStringTable(Object* object, bool abFreeMemory)
{
    BSFixedString* entries = object->entries;
    if (entries != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            BSFixedString* current = entries + 1;
            uint64_t remaining = count;
            do
            {
                current->~BSFixedString();
                current += 2;
            } while (--remaining != 0);
        }
        if (abFreeMemory)
            BSScrapArrayAllocator_Deallocate(object);
        object->count = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ReadableStringTable

// @f4 0x1413810f0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_Object {
// Empties a block-linked queue of object references, releasing each held reference and either
// freeing the blocks or keeping them on the queue's free list.

// A reference-counted object; the class is not identified yet.
class Unknown_Object;

int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(held, false);
        }
    }

    Unknown_Object* object;
};

// One block of queued references, linked to the next block.
struct Unknown_Block
{
    Unknown_Ref items[32];
    Unknown_Block* next;
};

class Unknown_Queue;
void BSTObjectArenaScrapAlloc_Deallocate(Unknown_Queue* queue, Unknown_Block* block);

class Unknown_Queue
{
public:
    void BSTObjectArena_Clear_Object(bool freeBlocks);

private:
    void PopBlock(bool freeBlocks)
    {
        Unknown_Block* next = head->next;
        if (head == tail) {
            writePos = 0;
            readPos = 0;
            tailLink = &head;
            tail = 0;
        } else {
            readPos = next->items;
        }
        if (freeBlocks) {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        } else {
            head->next = freeList;
            freeList = head;
        }
        head = next;
    }

    uint64_t unk00;
    Unknown_Block* head;
    Unknown_Block** tailLink;
    Unknown_Block* tail;
    Unknown_Block* freeList;
    Unknown_Ref* writePos;
    Unknown_Ref* readPos;
    uint32_t count;
};

void Unknown_Queue::BSTObjectArena_Clear_Object(bool abFreeMemory)
{
    while (count != 0) {
        readPos->~Unknown_Ref();
        ++readPos;
        if (readPos >= head->items + 32) {
            PopBlock(abFreeMemory);
        }
        --count;
    }
    while (head) {
        PopBlock(abFreeMemory);
    }
    tail = 0;
    writePos = 0;
    readPos = 0;
    tailLink = &head;
    if (abFreeMemory) {
        while (freeList) {
            Unknown_Block* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_Object

// @f4 0x141381290  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_ReadableStringTable {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* arena, void* page);

// BSTObjectArena<T>::Clear  // src: modding community
class BSTObjectArena {
public:
    struct Elem {
        uint8_t data[4112];
    };

    struct Page {
        Elem items[1];
        Page* next;
    };

    void* vftable;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Elem* cur;
    Elem* end;
    uint32_t count;

    void Clear(bool freePages);
};

void BSTObjectArena::Clear(bool abFreeMemory) {
    while (count != 0) {
        ++end;
        Page* h = head;
        if (end >= h->items + 1) {
            Page* nextPage = h->next;
            if (h == tail) {
                cur = nullptr;
                end = nullptr;
                tailNext = &head;
                tail = nullptr;
            } else {
                end = nextPage->items;
            }
            if (abFreeMemory) {
                BSTObjectArenaScrapAlloc_Deallocate(this, h);
            } else {
                h->next = freeList;
                freeList = head;
            }
            head = nextPage;
        }
        --count;
    }

    while (head != nullptr) {
        Page* nextPage = head->next;
        if (head == tail) {
            cur = nullptr;
            end = nullptr;
            tailNext = &head;
            tail = nullptr;
        } else {
            end = nextPage->items;
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        } else {
            head->next = freeList;
            freeList = head;
        }
        head = nextPage;
    }

    tail = nullptr;
    cur = nullptr;
    end = nullptr;
    tailNext = &head;

    if (abFreeMemory) {
        while (freeList != nullptr) {
            Page* nextFree = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = nextFree;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_ReadableStringTable

// @f4 0x1413813e0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_Object {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

uint32_t BSScript_Object_DecRef(char*);
void BSScript_Object_dtor(char*);
void BSTObjectArena_RemoveHeadPage_Object(char*, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTObjectArena_ClearFront_Object(char* self, uint8_t abFreeMemory)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x30));
    char* value2 = *reinterpret_cast<char**>(value1);
    if (value2 != 0) {
        uint32_t result3 = BSScript_Object_DecRef(value2);
        if (result3 == 0) {
            BSScript_Object_dtor(value2);
            int value5 = MemoryManager_Instance_uiinitFence;
            if (value5 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value2, false);
        }
    }
    char* value11 = *reinterpret_cast<char**>((self + 0x8));
    *reinterpret_cast<uint64_t*>((self + 0x30)) += 0x8;
    char* value12 = *reinterpret_cast<char**>((self + 0x30));
    if (value12 >= (value11 + 0x100)) {
        BSTObjectArena_RemoveHeadPage_Object(self, abFreeMemory);
    }
    *reinterpret_cast<uint32_t*>((self + 0x38)) -= 1;
}
}   // namespace ns_BSTObjectArena_ClearFront_Object

// @f4 0x141381480  bscore/BSTObjectArena.h:346
// src: PC_PDB_2019 0x141381480 (declaration types; members are read and written at byte offsets)

void BSTObjectArenaScrapAlloc_Deallocate(uint8_t*, uint8_t*);

void BSTObjectArena_ClearFront_ReadableStringTable(uint8_t* self, bool abFreeMemory)
{
    uint64_t t0;
    uint64_t t1;
    *(uint64_t*)(self + 0x30) = (*(uint64_t*)(self + 0x30) + (uint64_t)0x1010);
    t0 = *(uint64_t*)((self + 0x8));
    if ((*(uint64_t*)(self + 0x30) >= (t0 + (uint64_t)0x1010))) {
        t1 = *(uint64_t*)((uint8_t*)(uint8_t*)(t0 + (uint64_t)0x1010));
        if ((t0 == *(uint64_t*)(self + 0x18))) {
            *(uint64_t*)(self + 0x10) = (uint64_t)(self + 0x8);
            *(uint64_t*)(self + 0x28) = (uint64_t)0;
            *(uint64_t*)(self + 0x30) = (uint64_t)0;
            *(uint64_t*)(self + 0x18) = (uint64_t)0;
        } else {
            *(uint64_t*)(self + 0x30) = t1;
        }
        if (((uint8_t)(uint8_t)abFreeMemory != (uint8_t)0x0)) {
            BSTObjectArenaScrapAlloc_Deallocate(self, (uint8_t*)t0);
        } else {
            *(uint64_t*)((uint8_t*)(uint8_t*)(t0 + (uint64_t)0x1010)) = *(uint64_t*)(self + 0x20);
            *(uint64_t*)(self + 0x20) = *(uint64_t*)((self + 0x8));
        }
        *(uint64_t*)((self + 0x8)) = t1;
    }
    *(uint32_t*)(self + 0x38) = (*(uint32_t*)(self + 0x38) - 1);
}

// @f4 0x141381510  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_ErrorLogger {
void BSFixedString_ctor_2(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_ErrorLogger(ChainTarget* apEntry, void* apNext, void* aKey, void** aValue)
{
    if (apEntry == 0)
        return;
    BSFixedString_ctor_2(apEntry, aKey);
    apEntry->unk08 = *aValue;
    apEntry->unk10 = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_ErrorLogger

// @f4 0x141381600  bscore/bstfreelist.h:171
namespace ns_BSTFreeList_Deallocate {
// Reference-counted object deleted through its virtual destructor.
struct DelayFunctor
{
    virtual ~DelayFunctor();

    long refCount;  // 0x08
};

// Pooled node holding one reference.
struct PoolNode
{
    DelayFunctor* object;  // 0x00
    PoolNode* next;      // 0x08
};

// Free list of nodes guarded by a simple lock word.
struct NodePool
{
    void* owner;         // 0x00
    long lock;           // 0x08
    uint32_t pad0c;
    PoolNode* freeList;  // 0x10

    void BSTFreeList_Deallocate(PoolNode*& node);
};

// Drops the node's reference and returns the node to the free list, clearing the caller's pointer.
void NodePool::BSTFreeList_Deallocate(PoolNode*& apElem)
{
    DelayFunctor* object = apElem->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        delete object;

    while (_InterlockedCompareExchange(&lock, 1, 0) != 0)
    {
    }
    _mm_mfence();
    apElem->next = freeList;
    freeList = apElem;
    apElem = 0;
    _mm_mfence();
    _InterlockedCompareExchange(&lock, 0, 1);
}
}   // namespace ns_BSTFreeList_Deallocate

// @f4 0x141381670  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSScript_ErrorLogger {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSScript_ErrorLogger(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSScript_ErrorLogger

// @f4 0x1413816b0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSTSmallSharedArray_BoundScript {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSTSmallSharedArray_BoundScript(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSTSmallSharedArray_BoundScript

// @f4 0x1413817c0  bssystem/BSMemStorage.h:89
namespace ns_BSMemStorageHeapAllocator_Destroy {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSMemStorageHeapAllocator_Destroy(void* apBuffer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBuffer, false);
}
}   // namespace ns_BSMemStorageHeapAllocator_Destroy

// @f4 0x141381860  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_ReadableStringTable {
struct Element
{
    void* first;                            // 0x00
    BSFixedString_dtor_ name;       // 0x08
};

struct Container
{
    void* pad;                              // 0x00
    Element* elements;            // 0x08
    void BSTArray_DestructItems_ReadableStringTable(uint32_t start, uint32_t count);
};

void Container::BSTArray_DestructItems_ReadableStringTable(uint32_t aiStartIndex, uint32_t aiCount)
{
    Element* item = elements + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
        item[i].~Element();
}
}   // namespace ns_BSTArray_DestructItems_ReadableStringTable

// @f4 0x141381950  bssystem/BSTMessageQueue.h:513
namespace ns_BSTCommonLLMessageQueue_DoTryPop {
namespace GameScript {
    // src: RTTI (intrusive count at +0x08, deleting destructor in vtable slot 0)
    class DelayFunctor {
    public:
        virtual ~DelayFunctor();

        long uiRefCount;
    };
}

struct BSTSmartPointerIntrusiveRefCount;

// Intrusive smart pointer.  src: PC_PDB_2019
template <class T, class RefManager>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0) {
            delete object;
        }
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* object = other.pPtr;
        T* old = pPtr;
        if (object != old) {
            if (object) {
                _InterlockedIncrement(&object->uiRefCount);
            }
            pPtr = object;
            if (old && _InterlockedDecrement(&old->uiRefCount) == 0) {
                delete old;
            }
        }
        return *this;
    }

    T* pPtr;
};

typedef BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> DelayFunctorPtr;

// src: PC_PDB_2019 (class names)
template <class T>
struct BSTFreeListElem {
    T elem;
    BSTFreeListElem* next;
};

// A free list guarded by a non-reentrant spin lock.  src: PC_PDB_2019 (class name)
template <class T>
class BSTFreeList {
public:
    void Release(BSTFreeListElem<T>* element)
    {
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
        }
        _mm_mfence();
        element->next = free;
        free = element;
        _mm_mfence();
        _InterlockedCompareExchange(&lock, 0, 1);
    }

    void* vtable;
    long lock;
    BSTFreeListElem<T>* free;
};

// src: PC_PDB_2019
template <class T>
class BSTCommonMessageQueue {
public:
    virtual ~BSTCommonMessageQueue();
    virtual bool Push(const T& aMessage);
    virtual bool TryPush(const T& aMessage);
    virtual bool Pop(T& aMessage);
    virtual bool TryPop(T& aMessage);
    virtual bool DoTryPush(const T& aMessage);
    virtual bool DoTryPop(T& aMessage);

    long lock;
};

// src: PC_PDB_2019
template <class T>
class BSTCommonLLMessageQueue : public BSTCommonMessageQueue<T> {
public:
    virtual bool DoTryPop(T& aMessage);

    BSTFreeList<T>* pFreeList;
    BSTFreeListElem<T>* pHead;
    BSTFreeListElem<T>** ppTail;
};

// src: PC_PDB_2019 0x141381950
template <>
bool BSTCommonLLMessageQueue<DelayFunctorPtr>::DoTryPop(DelayFunctorPtr& aMessage)
{
    BSTFreeListElem<DelayFunctorPtr>* head = pHead;
    if (head) {
        aMessage = head->elem;
        pHead = head->next;
        BSTFreeList<DelayFunctorPtr>* freeList = pFreeList;
        head->elem.~DelayFunctorPtr();
        freeList->Release(head);
        return true;
    }
    return false;
}
}   // namespace ns_BSTCommonLLMessageQueue_DoTryPop

// @f4 0x141381a20  bssystem/BSTMessageQueue.h:85
namespace ns_BSTCommonMessageQueue_DoTryPop {
// Always false (a trivial override).
bool BSTCommonMessageQueue_DoTryPop()
{
    return false;
}
}   // namespace ns_BSTCommonMessageQueue_DoTryPop

// @f4 0x141381a30  bssystem/BSTMessageQueue.h:489
namespace ns_BSTCommonLLMessageQueue_DoTryPush {
char BSTFreeList_Allocate(__int64, __int64, __int64);

namespace GameScript {
// A script functor held alive by an intrusive reference count.  src: PDB 1.10.155
class DelayFunctor {
public:
    virtual ~DelayFunctor();

    long uiRefCount;    // 08
};
}

// An owning reference: the payload of a queued message.  src: PDB 1.10.155
struct DelayMessage {
    GameScript::DelayFunctor* pPtr;    // 00
};

// One linked slot of the message queue's free list.  src: PDB 1.10.155
struct FreeListElem {
    DelayMessage value;    // 00
    FreeListElem* pNext;   // 08
};

// A FIFO of messages stored in slots from a free list.  src: RTTI
class MessageQueue {
public:
    void* reserved[2];       // 00
    void* pFreeList;         // 10
    FreeListElem* pHead;     // 18
    FreeListElem** ppTail;   // 20
};

// BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor> >::DoTryPush.  src: PDB 1.10.155
bool BSTCommonLLMessageQueue_DoTryPush(MessageQueue* self, const DelayMessage* aMessage)
{
    FreeListElem* pElem = nullptr;
    if (self->pFreeList != nullptr)
    {
        DelayMessage adopted;
        adopted.pPtr = aMessage->pPtr;
        if (adopted.pPtr)
            _InterlockedIncrement(&adopted.pPtr->uiRefCount);

        if (BSTFreeList_Allocate((__int64)self->pFreeList, (__int64)&pElem, (__int64)&adopted))
        {
            if (self->pHead == nullptr)
                self->ppTail = &self->pHead;

            FreeListElem** nextSlot = (FreeListElem**)pElem;
            *self->ppTail = pElem;
            *++nextSlot = nullptr;
            self->ppTail = nextSlot;
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSTCommonLLMessageQueue_DoTryPush

// @f4 0x141381ab0  bssystem/BSTMessageQueue.h:84
namespace ns_BSTCommonMessageQueue_DoTryPush {
// Always false (a trivial override).
bool BSTCommonMessageQueue_DoTryPush()
{
    return false;
}
}   // namespace ns_BSTCommonMessageQueue_DoTryPush

// @f4 0x141381ac0  bscore/bstfreelist.h:122
namespace ns_BSTFreeListElem_Elem {
void* BSTFreeListElem_Elem(void* value)
{
    return value;
}
}   // namespace ns_BSTFreeListElem_Elem

// @f4 0x141381ad0  bscore/BSTObjectArena.h:535
namespace ns_BSTObjectArena_End_Object {
struct PagedBuffer
{
    uint8_t unknown000[0x18];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;

    Position BSTObjectArena_End_BSScript() const;
};

Position PagedBuffer::BSTObjectArena_End_BSScript() const
{
    unsigned char* where = start;
    if (page && where >= page->data + 0x100 && page->next)
        where = page->next->data;
    return Position(where, 0);
}
}   // namespace ns_BSTObjectArena_End_Object

// @f4 0x141381b10  bscore/BSTScatterTable.h:1340
namespace ns_BSTScatterTableBase_EndImpl_ErrorLogger {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* BSTScatterTableBase_EndImpl_ErrorLogger(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;


        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);

        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}
}   // namespace ns_BSTScatterTableBase_EndImpl_ErrorLogger

// @f4 0x141381b40  game/script/BGSGameVM.cpp:252
void BaseCallbackAdapter_DecrementWaitingAndCall();

void BaseCallbackAdapter_EndMultiDispatch(void)
{
    BaseCallbackAdapter_DecrementWaitingAndCall();
    return;
}

// @f4 0x141381b50  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_ErrorLogger {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_BSScript_ErrorLogger(void*);

void BSTHashMapBase_GetAt_ErrorLogger(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_BSScript_ErrorLogger(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_ErrorLogger

// @f4 0x141381b60  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameVM_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameVM_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameVM_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameVM_2

// @f4 0x141381bc0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSScript_ErrorLogger {
struct ScatterEntry {
    const void* key;
    void* value;
    ScatterEntry* next;
};

struct ScatterTable {
    uint32_t reserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    ScatterEntry* sentinel;
    void* allocator;
    ScatterEntry* entries;

    bool Get(const void** key, void** value);
};

extern void BSCRC32_GenerateCRC_uint64(unsigned int* hash, const void* key, unsigned int seed);

// src: reasoned name (finds the key in the scatter table and copies out its value)
bool ScatterTable::Get(const void** aKey, void** aValue)
{
    unsigned int hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    ScatterEntry* result = 0;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    bool found = result != 0;
    if (found) {
        *aValue = result->value;
    }
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSScript_ErrorLogger

// @f4 0x141381c60  game/script/BGSGameVM.cpp:341
namespace ns_EventCallbackAdapter_GetCallbackType {
// Returns the fixed value 0x1; what the value means is not known yet.
int EventCallbackAdapter_GetCallbackType()
{
    return 0x1;
}
}   // namespace ns_EventCallbackAdapter_GetCallbackType

// @f4 0x141381c70  game/script/BGSGameVM.cpp:393
// Returns the fixed value 0x2; what the value means is not known yet.
int LatentCallback_GetCallbackType()
{
    return 0x2;
}

// @f4 0x141381c80  bsscript/BSScriptMemoryPagePolicy.h:162
namespace ns_BSScript_SimpleAllocMemoryPagePolicy_GetCurrentMemorySize {
struct SimpleAllocMemoryPagePolicy
{
    int unk00;
    int unk04;
    int uiMinPageSizeC;
    int uiMaxPageSizeC;
    int uiMaxAllocatedMemoryC;
    int MaxStackDepthC;
    int unk18;
    int kDataLock_OwningThread;
    int kDataLock_uiLockCount;
    int uiCurrentMemorySize;
    int GetCurrentMemorySize() const;
};
int SimpleAllocMemoryPagePolicy::GetCurrentMemorySize() const
{
    return uiCurrentMemorySize;
}
}   // namespace ns_BSScript_SimpleAllocMemoryPagePolicy_GetCurrentMemorySize

// @f4 0x141381c90  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_06310060_GetErrorMsg {
struct BSFixedString {
    const char* pData;
};

struct WordHolder {
    uint16_t value;
};

struct Source {
    WordHolder* holder;
};

struct Object {
    uint64_t unk00;
    Source* source;
    BSFixedString name;
};

struct FormatState {
    char buffer[0x400];
    const char* formatted;
    uint32_t unk404;
};

extern "C" int BSFixedString_QEmptyString_local_static_guard;
extern "C" BSFixedString BSFixedString_QEmptyString_empty;
extern "C" const char str_empty;
extern "C" const char str_GameVM_save_file_version_number_is_too_n;
extern "C" char atexit_BSFixedString_QEmptyString_empty;

void BSFixedString_ctor_char(void* obj, const char* text);
void BSFixedString_operator_shl(void* obj, const char* text);
void atexit_atonexit(void* target);
void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(FormatState* state, const char* format, int arg1, int arg2);
int BSFixedString_operator_assign(void* target, BSFixedString* name);

int BSScript_Internal_CachedErrorMessageImpl_lambda_06310060_GetErrorMsg(Object* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
    }

    if (object->name.pData == BSFixedString_QEmptyString_empty.pData) {
        FormatState state;
        state.formatted = 0;
        state.unk404 = 0;
        BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&state, &str_GameVM_save_file_version_number_is_too_n, 0x11, object->source->holder->value);
        const char* text = state.formatted;
        BSFixedString_operator_shl(&object->name, text ? text : &str_empty);
    }

    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_06310060_GetErrorMsg

// @f4 0x141381d70  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_381c7b3e_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameVM_lambda_381c7b3e_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_381c7b3e_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameVM_lambda_381c7b3e_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_381c7b3e_GetErrorMsg

// @f4 0x141381df0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4483c9eb_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameVM_lambda_4483c9eb_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_4483c9eb_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameVM_lambda_4483c9eb_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4483c9eb_GetErrorMsg

// @f4 0x141381e70  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_452e3826_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameVM_lambda_452e3826_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_452e3826_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameVM_lambda_452e3826_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_452e3826_GetErrorMsg

// @f4 0x141381ef0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4b1b5559_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameVM_lambda_4b1b5559_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_4b1b5559_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameVM_lambda_4b1b5559_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4b1b5559_GetErrorMsg

// @f4 0x141381f70  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_70e12aa8_GetErrorMsg {

struct ErrorSource;
struct CachedErrorMessage
{
    const void* dispatch;
    ErrorSource* source;
    BSFixedString message;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_70e12aa8_GetErrorMsg(BSFixedString& output);
};

extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;

void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*cleanup)());
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void BSFixedString_operator_assign(BSFixedString* string, const BSFixedString* source);
void BGSGameVM_lambda_70e12aa8_operator_call(ErrorSource* source, BSFixedString* message);

inline const BSFixedString& EmptyString()
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

void CachedErrorMessage::BSScript_Internal_CachedErrorMessageImpl_lambda_70e12aa8_GetErrorMsg(BSFixedString& arMessage)
{
    if (message.pData == EmptyString().pData)
        BGSGameVM_lambda_70e12aa8_operator_call(source, &message);
    BSFixedString_operator_assign(&arMessage, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_70e12aa8_GetErrorMsg

// @f4 0x141381ff0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ad1e7e20_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameVM_lambda_ad1e7e20_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_ad1e7e20_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameVM_lambda_ad1e7e20_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ad1e7e20_GetErrorMsg

// @f4 0x141382070  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c44894a3_GetErrorMsg {
// Engine string handle, stored as one pointer-sized field.
struct BSFixedString {
    const char* handle;
};

struct CachedErrorMessageStandIn {
    void* field_00;
    void*** field_08;
    BSFixedString name;
};

struct FormattedMessageBuffer {
    char text[0x400];
    const char* formatted;
    int length;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern char str_empty[];
extern char str_Count_of_s_stacks_is_over_our_warning_th[];

void BSFixedString_ctor_char(BSFixedString* message, const char* text);
void BSFixedString_operator_shl(BSFixedString* message, const char* text);
void atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty();
void* BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(FormattedMessageBuffer* buffer, const char* format, void* argument);
void* BSFixedString_operator_assign(void* name, BSFixedString* message);

// Virtual slot 1: formats the message once and binds it when the name is still the default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_c44894a3_GetErrorMsg(CachedErrorMessageStandIn* self, void* arMessage) {
    const char* text = str_empty;
    uint32_t guard = BSFixedString_QEmptyString_local_static_guard;
    if ((guard & 1) == 0) {
        guard |= 1;
        BSFixedString_QEmptyString_local_static_guard = guard;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, text);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (self->name.handle == BSFixedString_QEmptyString_empty.handle) {
        FormattedMessageBuffer buffer;
        buffer.formatted = 0;
        buffer.length = 0;
        BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, str_Count_of_s_stacks_is_over_our_warning_th, **self->field_08);
        if (buffer.formatted != 0) {
            text = buffer.formatted;
        }
        BSFixedString_operator_shl(&self->name, text);
    }
    return BSFixedString_operator_assign(arMessage, &self->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c44894a3_GetErrorMsg

// @f4 0x141382140  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f4e053b2_GetErrorMsg {
struct CachedErrorMessage {
    void* vtable;
    void* context;
    void* message;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern void* BSFixedString_QEmptyString_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();
void BSFixedString_ctor_char(void** str, const char* text);
int atexit_atonexit(void (*func)());
void BGSGameVM_lambda_f4e053b2_operator_call(void* context, void** message);
void BSFixedString_operator_assign(void** out, void** message);

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda> (virtual slot 1): builds the message on first use
// and copies it out.
void CachedErrorMessageImpl_GetErrorMessage(CachedErrorMessage* self, void** arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (self->message == BSFixedString_QEmptyString_empty) {
        BGSGameVM_lambda_f4e053b2_operator_call(self->context, &self->message);
    }
    BSFixedString_operator_assign(arMessage, &self->message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f4e053b2_GetErrorMsg

// @f4 0x1413821c0  game/script/BGSGameScriptObjectBindPolicy.h:92
int GameScript_ObjectBindPolicy_GetExtraInfoSize()
{
    return 0;
}

// @f4 0x1413821d0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSScript_ErrorLogger {
// BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger*>: one slot of the hash table.
struct BSFixedStringBSScript_ErrorLoggerEntry {
    void* key;
    void* value;
    BSFixedStringBSScript_ErrorLoggerEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSScript::ErrorLogger*: the counts of a hash table.
struct BSFixedStringBSScript_ErrorLoggerEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSScript_ErrorLoggerEntry* GetNewEntry(BSFixedStringBSScript_ErrorLoggerEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSScript_ErrorLoggerEntry* BSFixedStringBSScript_ErrorLoggerEntryKernel::GetNewEntry(BSFixedStringBSScript_ErrorLoggerEntry* apTable)
{
    BSFixedStringBSScript_ErrorLoggerEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSScript_ErrorLogger

// @f4 0x141382250  game/script/BGSGameScriptHandlePolicy.h:108
namespace ns_GameScript_HandlePolicy_GetPersistCount {
struct BSSpinLock
{
    uint32_t OwningThread;
    volatile long depth;
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);

struct SpinLockScope
{
    BSSpinLock* lock;

    void Enter(BSSpinLock* acquiredLock)
    {
        lock = acquiredLock;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
        {
            const long depth = lock->depth;
            const long remaining = depth - 1;
            if (remaining == 0)
            {
                lock->OwningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->depth, remaining, depth);
            }
            else
            {
                _InterlockedDecrement(&lock->depth);
            }
        }
    }
};

struct HandlePolicy
{
    void* vtable;
    BSSpinLock kPersistLock;
    void* allocator;
    uint32_t growth;
    uint32_t kPersistRefCount_uiSize;
    uint32_t kPersistRefCount_uiFree;
    uint32_t GetPersistCount();
};

uint32_t HandlePolicy::GetPersistCount()
{
    SpinLockScope scope;
    scope.Enter(&kPersistLock);
    const uint32_t used = kPersistRefCount_uiSize - kPersistRefCount_uiFree;
    scope.Leave();
    return used;
}
}   // namespace ns_GameScript_HandlePolicy_GetPersistCount

// @f4 0x1413822b0  game/script/BGSGameVM.cpp:345
namespace ns_EventCallbackAdapter_HasCallback {
// EventCallbackAdapter_HasCallback: whether the pointer at +0x30 is set.
// src: reasoned (name unknown)
struct EventCallbackAdapter {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t DataLock;  // 10
    uint64_t unk18;  // 18
    uint64_t ValueToReturn_VarType;  // 20
    uint64_t ValueToReturn_uiValue;  // 28
    void*    spCallback;  // 30

    bool EventCallbackAdapter_HasCallback();
};

bool EventCallbackAdapter::EventCallbackAdapter_HasCallback()
{
    return spCallback != 0;
}
}   // namespace ns_EventCallbackAdapter_HasCallback

// @f4 0x1413822c0  game/script/BGSGameVM.cpp:397
// Always true (a trivial override).
bool LatentCallback_HasCallback()
{
    return true;
}

// @f4 0x1413822d0  bscore/BSTScatterTable.h:217
namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameVM {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameVM(void* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameVM

// @f4 0x1413822f0  bscore/BSTScatterTable.h:215
namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameVM_2 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameVM_2(void* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameVM_2

// @f4 0x141382310  bscore/BSTScatterTable.h:213
namespace ns_BSTScatterTableKernel_HashToIndex_ErrorLogger {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_ErrorLogger(unsigned int* ring, unsigned int auiHashValue)
{
    return (ring[1] - 1) & auiHashValue;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_ErrorLogger

// @f4 0x141382320  bsscript/BSScriptMemoryPagePolicy.h:174
namespace ns_BSScript_SimpleAllocMemoryPagePolicy_IgnoreUpperMemoryLimit {
struct SimpleAllocMemoryPagePolicy
{
    int unk00;
    int unk04;
    int uiMinPageSizeC;
    int uiMaxPageSizeC;
    int uiMaxAllocatedMemoryC;
    int MaxStackDepthC;
    unsigned char bIgnoreMemoryLimit;
    void IgnoreUpperMemoryLimit(bool value);
};
void SimpleAllocMemoryPagePolicy::IgnoreUpperMemoryLimit(bool abIgnoreLimit)
{
    bIgnoreMemoryLimit = abIgnoreLimit;
}
}   // namespace ns_BSScript_SimpleAllocMemoryPagePolicy_IgnoreUpperMemoryLimit

// @f4 0x141382330  bscore/bstfreelist.h:233
namespace ns_BSTFreeList_Init {
// Free-list node: an eight-byte payload followed by the link to the next node.
struct BSTFreeListElem {
    unsigned char m_payload[8];
    BSTFreeListElem* pNext;
};

// Free-list header: vtable pointer, lock word, padding, head pointer.
struct BSTFreeList {
    void* m_vftable;
    volatile long uiLock;
    unsigned int m_pad0;
    BSTFreeListElem* pFree;
    void Init(unsigned int auiNumElem, BSTFreeListElem* apElem);
};

// src: PDB 1.10.155  BSTFreeList<BSTSmartPointer<GameScript::DelayFunctor,BSTSmartPointerIntrusiveRefCount> >::Init
void BSTFreeList::Init(unsigned int auiNumElem, BSTFreeListElem* apElem)
{
    pFree = apElem;

    while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0)
        ;

    _mm_mfence();

    unsigned int count = auiNumElem - 1;
    if (count != 0)
    {
        unsigned __int64 remaining = count;
        do
        {
            apElem->pNext = apElem + 1;
            ++apElem;
            --remaining;
        } while (remaining != 0);
    }

    apElem->pNext = nullptr;

    _mm_mfence();
    _InterlockedCompareExchange(&uiLock, 0, 1);
}
}   // namespace ns_BSTFreeList_Init

// @f4 0x141382390  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_CombatEventHandler {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_CombatEventHandler;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_CombatEventHandler;
Singleton* GameScript_CombatEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_CombatEventHandler()
{
    if (!BSTSingletonSDMBase_pinstanceS_CombatEventHandler)
        BSTSingletonSDMBase_pinstanceS_CombatEventHandler = GameScript_CombatEventHandler_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_CombatEventHandler);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_CombatEventHandler

// @f4 0x1413823c0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_CustomEventHandler {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_CustomEventHandler;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_CustomEventHandler;
Singleton* GameScript_CustomEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_CustomEventHandler()
{
    if (!BSTSingletonSDMBase_pinstanceS_CustomEventHandler)
        BSTSingletonSDMBase_pinstanceS_CustomEventHandler = GameScript_CustomEventHandler_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_CustomEventHandler);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_CustomEventHandler

// @f4 0x1413823f0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_DistanceEventHandler {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_DistanceEventHandler;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_DistanceEventHandler;
Singleton* GameScript_DistanceEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_DistanceEventHandler()
{
    if (!BSTSingletonSDMBase_pinstanceS_DistanceEventHandler)
        BSTSingletonSDMBase_pinstanceS_DistanceEventHandler = GameScript_DistanceEventHandler_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_DistanceEventHandler);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_DistanceEventHandler

// @f4 0x141382420  bscore/bstsingleton.h:184
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_LOSEventHandler;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_GameScript_LOSEventHandler_QBuffer_cBuffer;
Singleton* GameScript_LOSEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_LOSEventHandler()
{
    if (!BSTSingletonSDMBase_pinstanceS_LOSEventHandler)
        BSTSingletonSDMBase_pinstanceS_LOSEventHandler = GameScript_LOSEventHandler_ctor(&BSTSingletonSDMOpStaticBuffer_GameScript_LOSEventHandler_QBuffer_cBuffer);
}

// @f4 0x141382450  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_MenuEventHandler {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_MenuEventHandler;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_MenuEventHandler;
Singleton* GameScript_MenuEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_MenuEventHandler()
{
    if (!BSTSingletonSDMBase_pinstanceS_MenuEventHandler)
        BSTSingletonSDMBase_pinstanceS_MenuEventHandler = GameScript_MenuEventHandler_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_MenuEventHandler);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_MenuEventHandler

// @f4 0x141382480  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_PathingCallbackMgr {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_PathingCallbackMgr;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_PathingCallbackMgr;
Singleton* GameScript_PathingCallbackMgr_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_PathingCallbackMgr()
{
    if (!BSTSingletonSDMBase_pinstanceS_PathingCallbackMgr)
        BSTSingletonSDMBase_pinstanceS_PathingCallbackMgr = GameScript_PathingCallbackMgr_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_PathingCallbackMgr);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_PathingCallbackMgr

// @f4 0x1413824b0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_SleepEventHandler {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_SleepEventHandler;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_SleepEventHandler;
Singleton* GameScript_SleepEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_SleepEventHandler()
{
    if (!BSTSingletonSDMBase_pinstanceS_SleepEventHandler)
        BSTSingletonSDMBase_pinstanceS_SleepEventHandler = GameScript_SleepEventHandler_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_SleepEventHandler);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_SleepEventHandler

// @f4 0x1413824e0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_TeleportEventHandler {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_TeleportEventHandler;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_TeleportEventHandler;
Singleton* GameScript_TeleportEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_TeleportEventHandler()
{
    if (!BSTSingletonSDMBase_pinstanceS_TeleportEventHandler)
        BSTSingletonSDMBase_pinstanceS_TeleportEventHandler = GameScript_TeleportEventHandler_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_TeleportEventHandler);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_TeleportEventHandler

// @f4 0x141382510  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_TrackedStatsEventHandler {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_TrackedStatsEventHandler;
Singleton* GameScript_TrackedStatsEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_TrackedStatsEventHandler()
{
    if (!BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler)
        BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler = GameScript_TrackedStatsEventHandler_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_TrackedStatsEventHandler);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_TrackedStatsEventHandler

// @f4 0x141382540  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_WaitEventHandler {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_WaitEventHandler;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_WaitEventHandler;
Singleton* GameScript_WaitEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_WaitEventHandler()
{
    if (!BSTSingletonSDMBase_pinstanceS_WaitEventHandler)
        BSTSingletonSDMBase_pinstanceS_WaitEventHandler = GameScript_WaitEventHandler_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_WaitEventHandler);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_WaitEventHandler

// @f4 0x141382570  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_CombatEventHandler {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_CombatEventHandler;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_CombatEventHandler;
Singleton* GameScript_CombatEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_CombatEventHandler()
{
    if (!BSTSingletonSDMBase_pinstanceS_CombatEventHandler)
        BSTSingletonSDMBase_pinstanceS_CombatEventHandler = GameScript_CombatEventHandler_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_CombatEventHandler);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_CombatEventHandler

// @f4 0x1413825a0  bscore/bstsingleton.h:101
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_CustomEventHandler;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_CustomEventHandler;
Singleton* GameScript_CustomEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_CustomEventHandler()
{
    if (!BSTSingletonSDMBase_pinstanceS_CustomEventHandler)
        BSTSingletonSDMBase_pinstanceS_CustomEventHandler = GameScript_CustomEventHandler_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_CustomEventHandler);
}

// @f4 0x1413825d0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_DistanceEventHandler {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_DistanceEventHandler;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_DistanceEventHandler;
Singleton* GameScript_DistanceEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_DistanceEventHandler()
{
    if (!BSTSingletonSDMBase_pinstanceS_DistanceEventHandler)
        BSTSingletonSDMBase_pinstanceS_DistanceEventHandler = GameScript_DistanceEventHandler_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_DistanceEventHandler);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_DistanceEventHandler

// @f4 0x141382600  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_LOSEventHandler {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_LOSEventHandler;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_GameScript_LOSEventHandler_QBuffer_cBuffer;
Singleton* GameScript_LOSEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_LOSEventHandler()
{
    if (!BSTSingletonSDMBase_pinstanceS_LOSEventHandler)
        BSTSingletonSDMBase_pinstanceS_LOSEventHandler = GameScript_LOSEventHandler_ctor(&BSTSingletonSDMOpStaticBuffer_GameScript_LOSEventHandler_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_LOSEventHandler

// @f4 0x141382630  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_MenuEventHandler {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_MenuEventHandler;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_MenuEventHandler;
Singleton* GameScript_MenuEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_MenuEventHandler()
{
    if (!BSTSingletonSDMBase_pinstanceS_MenuEventHandler)
        BSTSingletonSDMBase_pinstanceS_MenuEventHandler = GameScript_MenuEventHandler_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_MenuEventHandler);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_MenuEventHandler

// @f4 0x141382660  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_PathingCallbackMgr {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_PathingCallbackMgr;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_PathingCallbackMgr;
Singleton* GameScript_PathingCallbackMgr_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_PathingCallbackMgr()
{
    if (!BSTSingletonSDMBase_pinstanceS_PathingCallbackMgr)
        BSTSingletonSDMBase_pinstanceS_PathingCallbackMgr = GameScript_PathingCallbackMgr_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_PathingCallbackMgr);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_PathingCallbackMgr

// @f4 0x141382690  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_SleepEventHandler {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_SleepEventHandler;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_SleepEventHandler;
Singleton* GameScript_SleepEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_SleepEventHandler()
{
    if (!BSTSingletonSDMBase_pinstanceS_SleepEventHandler)
        BSTSingletonSDMBase_pinstanceS_SleepEventHandler = GameScript_SleepEventHandler_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_SleepEventHandler);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_SleepEventHandler

// @f4 0x1413826c0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_TeleportEventHandler {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_TeleportEventHandler;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_TeleportEventHandler;
Singleton* GameScript_TeleportEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_TeleportEventHandler()
{
    if (!BSTSingletonSDMBase_pinstanceS_TeleportEventHandler)
        BSTSingletonSDMBase_pinstanceS_TeleportEventHandler = GameScript_TeleportEventHandler_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_TeleportEventHandler);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_TeleportEventHandler

// @f4 0x1413826f0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_TrackedStatsEventHandler {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_TrackedStatsEventHandler;
Singleton* GameScript_TrackedStatsEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_TrackedStatsEventHandler()
{
    if (!BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler)
        BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler = GameScript_TrackedStatsEventHandler_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_TrackedStatsEventHandler);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_TrackedStatsEventHandler

// @f4 0x141382720  bscore/bstsingleton.h:101
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_WaitEventHandler;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_WaitEventHandler;
Singleton* GameScript_WaitEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_WaitEventHandler()
{
    if (!BSTSingletonSDMBase_pinstanceS_WaitEventHandler)
        BSTSingletonSDMBase_pinstanceS_WaitEventHandler = GameScript_WaitEventHandler_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_WaitEventHandler);
}

// @f4 0x141382770  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BasicEventHandler {
class BasicEventHandler {
public:
    virtual void Destroy(bool releaseStorage);
};
extern BasicEventHandler* BSTSingletonSDMBase_pinstanceS_BasicEventHandler;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM_BasicEventHandler() {
    if (BSTSingletonSDMBase_pinstanceS_BasicEventHandler) {
        BSTSingletonSDMBase_pinstanceS_BasicEventHandler->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_BasicEventHandler = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BasicEventHandler

// @f4 0x1413827a0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_CombatEventHandler {
// GameScript::CombatEventHandler: the singleton object (destroyed through its virtual destructor).
class CombatEventHandler {
public:
    virtual ~CombatEventHandler();
};

extern CombatEventHandler* BSTSingletonSDMBase_pinstanceS_CombatEventHandler_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::CombatEventHandler,BSTSingletonSDMOpStaticBuffer>
struct GameScript_CombatEventHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_CombatEventHandlerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_CombatEventHandler_global) {
        BSTSingletonSDMBase_pinstanceS_CombatEventHandler_global->~CombatEventHandler();
        BSTSingletonSDMBase_pinstanceS_CombatEventHandler_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_CombatEventHandler

// @f4 0x1413827d0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_CustomEventHandler {
// GameScript::CustomEventHandler: the singleton object (destroyed through its virtual destructor).
class CustomEventHandler {
public:
    virtual ~CustomEventHandler();
};

extern CustomEventHandler* BSTSingletonSDMBase_pinstanceS_CustomEventHandler_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::CustomEventHandler,BSTSingletonSDMOpStaticBuffer>
struct GameScript_CustomEventHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_CustomEventHandlerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_CustomEventHandler_global) {
        BSTSingletonSDMBase_pinstanceS_CustomEventHandler_global->~CustomEventHandler();
        BSTSingletonSDMBase_pinstanceS_CustomEventHandler_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_CustomEventHandler

// @f4 0x141382800  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_DistanceEventHandler {
// GameScript::DistanceEventHandler: the singleton object (destroyed through its virtual destructor).
class DistanceEventHandler {
public:
    virtual ~DistanceEventHandler();
};

extern DistanceEventHandler* BSTSingletonSDMBase_pinstanceS_DistanceEventHandler_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::DistanceEventHandler,BSTSingletonSDMOpStaticBuffer>
struct GameScript_DistanceEventHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_DistanceEventHandlerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_DistanceEventHandler_global) {
        BSTSingletonSDMBase_pinstanceS_DistanceEventHandler_global->~DistanceEventHandler();
        BSTSingletonSDMBase_pinstanceS_DistanceEventHandler_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_DistanceEventHandler

// @f4 0x141382830  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_FragmentEventHandler {
// GameScript::FragmentEventHandler: the singleton object (destroyed through its virtual destructor).
class FragmentEventHandler {
public:
    virtual ~FragmentEventHandler();
};

extern FragmentEventHandler* BSTSingletonSDMBase_pinstanceS_FragmentEventHandler;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::FragmentEventHandler,BSTSingletonSDMOpStaticBuffer>
struct GameScript_FragmentEventHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_FragmentEventHandlerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_FragmentEventHandler) {
        BSTSingletonSDMBase_pinstanceS_FragmentEventHandler->~FragmentEventHandler();
        BSTSingletonSDMBase_pinstanceS_FragmentEventHandler = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_FragmentEventHandler

// @f4 0x141382860  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_InventoryEventHandler {
// GameScript::InventoryEventHandler: the singleton object (destroyed through its virtual destructor).
class InventoryEventHandler {
public:
    virtual ~InventoryEventHandler();
};

extern InventoryEventHandler* BSTSingletonSDMBase_pinstanceS_InventoryEventHandler;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::InventoryEventHandler,BSTSingletonSDMOpStaticBuffer>
struct GameScript_InventoryEventHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_InventoryEventHandlerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_InventoryEventHandler) {
        BSTSingletonSDMBase_pinstanceS_InventoryEventHandler->~InventoryEventHandler();
        BSTSingletonSDMBase_pinstanceS_InventoryEventHandler = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_InventoryEventHandler

// @f4 0x141382890  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_LOSEventHandler {
// GameScript::LOSEventHandler: the singleton object (destroyed through its virtual destructor).
class LOSEventHandler {
public:
    virtual ~LOSEventHandler();
};

extern LOSEventHandler* BSTSingletonSDMBase_pinstanceS_LOSEventHandler_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::LOSEventHandler,BSTSingletonSDMOpStaticBuffer>
struct GameScript_LOSEventHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_LOSEventHandlerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_LOSEventHandler_global) {
        BSTSingletonSDMBase_pinstanceS_LOSEventHandler_global->~LOSEventHandler();
        BSTSingletonSDMBase_pinstanceS_LOSEventHandler_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_LOSEventHandler

// @f4 0x1413828c0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_MenuEventHandler {
// GameScript::MenuEventHandler: the singleton object (destroyed through its virtual destructor).
class MenuEventHandler {
public:
    virtual ~MenuEventHandler();
};

extern MenuEventHandler* BSTSingletonSDMBase_pinstanceS_MenuEventHandler_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::MenuEventHandler,BSTSingletonSDMOpStaticBuffer>
struct GameScript_MenuEventHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_MenuEventHandlerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_MenuEventHandler_global) {
        BSTSingletonSDMBase_pinstanceS_MenuEventHandler_global->~MenuEventHandler();
        BSTSingletonSDMBase_pinstanceS_MenuEventHandler_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_MenuEventHandler

// @f4 0x1413828f0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_SleepEventHandler {
// GameScript::SleepEventHandler: the singleton object (destroyed through its virtual destructor).
class SleepEventHandler {
public:
    virtual ~SleepEventHandler();
};

extern SleepEventHandler* BSTSingletonSDMBase_pinstanceS_SleepEventHandler_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::SleepEventHandler,BSTSingletonSDMOpStaticBuffer>
struct GameScript_SleepEventHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_SleepEventHandlerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_SleepEventHandler_global) {
        BSTSingletonSDMBase_pinstanceS_SleepEventHandler_global->~SleepEventHandler();
        BSTSingletonSDMBase_pinstanceS_SleepEventHandler_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_SleepEventHandler

// @f4 0x141382920  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_TeleportEventHandler {
struct TeleportEventHandler {
    virtual void Destroy(uint32_t deleteFlags);
};

extern TeleportEventHandler* BSTSingletonSDMBase_pinstanceS_TeleportEventHandler;

void BSTSingletonSDM_KillSDM_TeleportEventHandler()
{
    if (BSTSingletonSDMBase_pinstanceS_TeleportEventHandler) {
        BSTSingletonSDMBase_pinstanceS_TeleportEventHandler->Destroy(0);
        BSTSingletonSDMBase_pinstanceS_TeleportEventHandler = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_TeleportEventHandler

// @f4 0x141382950  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_TimerEventHandler {
// GameScript::TimerEventHandler: the singleton object (destroyed through its virtual destructor).
class TimerEventHandler {
public:
    virtual ~TimerEventHandler();
};

extern TimerEventHandler* BSTSingletonSDMBase_pinstanceS_TimerEventHandler;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::TimerEventHandler,BSTSingletonSDMOpStaticBuffer>
struct GameScript_TimerEventHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_TimerEventHandlerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_TimerEventHandler) {
        BSTSingletonSDMBase_pinstanceS_TimerEventHandler->~TimerEventHandler();
        BSTSingletonSDMBase_pinstanceS_TimerEventHandler = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_TimerEventHandler

// @f4 0x141382980  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_TrackedStatsEventHandler {
// GameScript::TrackedStatsEventHandler: the singleton object (destroyed through its virtual destructor).
class TrackedStatsEventHandler {
public:
    virtual ~TrackedStatsEventHandler();
};

extern TrackedStatsEventHandler* BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::TrackedStatsEventHandler,BSTSingletonSDMOpStaticBuffer>
struct GameScript_TrackedStatsEventHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_TrackedStatsEventHandlerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler_global) {
        BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler_global->~TrackedStatsEventHandler();
        BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_TrackedStatsEventHandler

// @f4 0x1413829b0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_WaitEventHandler {
// GameScript::WaitEventHandler: the singleton object (destroyed through its virtual destructor).
class WaitEventHandler {
public:
    virtual ~WaitEventHandler();
};

extern WaitEventHandler* BSTSingletonSDMBase_pinstanceS_WaitEventHandler_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::WaitEventHandler,BSTSingletonSDMOpStaticBuffer>
struct GameScript_WaitEventHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_WaitEventHandlerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_WaitEventHandler_global) {
        BSTSingletonSDMBase_pinstanceS_WaitEventHandler_global->~WaitEventHandler();
        BSTSingletonSDMBase_pinstanceS_WaitEventHandler_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_WaitEventHandler

// @f4 0x1413829e0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BasicEventHandler {
// GameScript::BasicEventHandler: the singleton object (destroyed through its virtual destructor).
class BasicEventHandler {
public:
    virtual ~BasicEventHandler();
};

extern BasicEventHandler* BSTSingletonSDMBase_pinstanceS_BasicEventHandler_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::BasicEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::BasicEventHandler>>>
struct GameScript_BasicEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_BasicEventHandlerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BasicEventHandler_global) {
        BSTSingletonSDMBase_pinstanceS_BasicEventHandler_global->~BasicEventHandler();
        BSTSingletonSDMBase_pinstanceS_BasicEventHandler_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BasicEventHandler

// @f4 0x141382a10  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_CombatEventHandler {
// GameScript::CombatEventHandler: the singleton object (destroyed through its virtual destructor).
class CombatEventHandler {
public:
    virtual ~CombatEventHandler();
};

extern CombatEventHandler* BSTSingletonSDMBase_pinstanceS_CombatEventHandler_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::CombatEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::CombatEventHandler>>>
struct GameScript_CombatEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_CombatEventHandlerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_CombatEventHandler_global) {
        BSTSingletonSDMBase_pinstanceS_CombatEventHandler_global->~CombatEventHandler();
        BSTSingletonSDMBase_pinstanceS_CombatEventHandler_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_CombatEventHandler

// @f4 0x141382a40  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_CustomEventHandler {
// GameScript::CustomEventHandler: the singleton object (destroyed through its virtual destructor).
class CustomEventHandler {
public:
    virtual ~CustomEventHandler();
};

extern CustomEventHandler* BSTSingletonSDMBase_pinstanceS_CustomEventHandler_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::CustomEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::CustomEventHandler>>>
struct GameScript_CustomEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_CustomEventHandlerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_CustomEventHandler_global) {
        BSTSingletonSDMBase_pinstanceS_CustomEventHandler_global->~CustomEventHandler();
        BSTSingletonSDMBase_pinstanceS_CustomEventHandler_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_CustomEventHandler

// @f4 0x141382a70  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_DistanceEventHandler {
// GameScript::DistanceEventHandler: the singleton object (destroyed through its virtual destructor).
class DistanceEventHandler {
public:
    virtual ~DistanceEventHandler();
};

extern DistanceEventHandler* BSTSingletonSDMBase_pinstanceS_DistanceEventHandler_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::DistanceEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::DistanceEventHandler>>>
struct GameScript_DistanceEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_DistanceEventHandlerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_DistanceEventHandler_global) {
        BSTSingletonSDMBase_pinstanceS_DistanceEventHandler_global->~DistanceEventHandler();
        BSTSingletonSDMBase_pinstanceS_DistanceEventHandler_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_DistanceEventHandler

// @f4 0x141382aa0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_FragmentEventHandler {
// GameScript::FragmentEventHandler: the singleton object (destroyed through its virtual destructor).
class FragmentEventHandler {
public:
    virtual ~FragmentEventHandler();
};

extern FragmentEventHandler* BSTSingletonSDMBase_pinstanceS_FragmentEventHandler;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::FragmentEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::FragmentEventHandler>>>
struct GameScript_FragmentEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_FragmentEventHandlerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_FragmentEventHandler) {
        BSTSingletonSDMBase_pinstanceS_FragmentEventHandler->~FragmentEventHandler();
        BSTSingletonSDMBase_pinstanceS_FragmentEventHandler = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_FragmentEventHandler

// @f4 0x141382ad0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_InventoryEventHandler {
// GameScript::InventoryEventHandler: the singleton object (destroyed through its virtual destructor).
class InventoryEventHandler {
public:
    virtual ~InventoryEventHandler();
};

extern InventoryEventHandler* BSTSingletonSDMBase_pinstanceS_InventoryEventHandler;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::InventoryEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::InventoryEventHandler>>>
struct GameScript_InventoryEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_InventoryEventHandlerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_InventoryEventHandler) {
        BSTSingletonSDMBase_pinstanceS_InventoryEventHandler->~InventoryEventHandler();
        BSTSingletonSDMBase_pinstanceS_InventoryEventHandler = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_InventoryEventHandler

// @f4 0x141382b00  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_LOSEventHandler {
// GameScript::LOSEventHandler: the singleton object (destroyed through its virtual destructor).
class LOSEventHandler {
public:
    virtual ~LOSEventHandler();
};

extern LOSEventHandler* BSTSingletonSDMBase_pinstanceS_LOSEventHandler_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::LOSEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::LOSEventHandler>>>
struct GameScript_LOSEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_LOSEventHandlerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_LOSEventHandler_global) {
        BSTSingletonSDMBase_pinstanceS_LOSEventHandler_global->~LOSEventHandler();
        BSTSingletonSDMBase_pinstanceS_LOSEventHandler_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_LOSEventHandler

// @f4 0x141382b30  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_MenuEventHandler {
// GameScript::MenuEventHandler: the singleton object (destroyed through its virtual destructor).
class MenuEventHandler {
public:
    virtual ~MenuEventHandler();
};

extern MenuEventHandler* BSTSingletonSDMBase_pinstanceS_MenuEventHandler_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::MenuEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::MenuEventHandler>>>
struct GameScript_MenuEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_MenuEventHandlerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_MenuEventHandler_global) {
        BSTSingletonSDMBase_pinstanceS_MenuEventHandler_global->~MenuEventHandler();
        BSTSingletonSDMBase_pinstanceS_MenuEventHandler_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_MenuEventHandler

// @f4 0x141382b60  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_SleepEventHandler {
// GameScript::SleepEventHandler: the singleton object (destroyed through its virtual destructor).
class SleepEventHandler {
public:
    virtual ~SleepEventHandler();
};

extern SleepEventHandler* BSTSingletonSDMBase_pinstanceS_SleepEventHandler_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::SleepEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::SleepEventHandler>>>
struct GameScript_SleepEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_SleepEventHandlerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_SleepEventHandler_global) {
        BSTSingletonSDMBase_pinstanceS_SleepEventHandler_global->~SleepEventHandler();
        BSTSingletonSDMBase_pinstanceS_SleepEventHandler_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_SleepEventHandler

// @f4 0x141382b90  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_TeleportEventHandler {
// GameScript::TeleportEventHandler: the singleton object (destroyed through its virtual destructor).
class TeleportEventHandler {
public:
    virtual ~TeleportEventHandler();
};

extern TeleportEventHandler* BSTSingletonSDMBase_pinstanceS_TeleportEventHandler_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::TeleportEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::TeleportEventHandler>>>
struct GameScript_TeleportEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_TeleportEventHandlerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_TeleportEventHandler_global) {
        BSTSingletonSDMBase_pinstanceS_TeleportEventHandler_global->~TeleportEventHandler();
        BSTSingletonSDMBase_pinstanceS_TeleportEventHandler_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_TeleportEventHandler

// @f4 0x141382bc0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_TimerEventHandler {
// GameScript::TimerEventHandler: the singleton object (destroyed through its virtual destructor).
class TimerEventHandler {
public:
    virtual ~TimerEventHandler();
};

extern TimerEventHandler* BSTSingletonSDMBase_pinstanceS_TimerEventHandler;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::TimerEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::TimerEventHandler>>>
struct GameScript_TimerEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_TimerEventHandlerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_TimerEventHandler) {
        BSTSingletonSDMBase_pinstanceS_TimerEventHandler->~TimerEventHandler();
        BSTSingletonSDMBase_pinstanceS_TimerEventHandler = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_TimerEventHandler

// @f4 0x141382bf0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_TrackedStatsEventHandler {
// GameScript::TrackedStatsEventHandler: the singleton object (destroyed through its virtual destructor).
class TrackedStatsEventHandler {
public:
    virtual ~TrackedStatsEventHandler();
};

extern TrackedStatsEventHandler* BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::TrackedStatsEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::TrackedStatsEventHandler>>>
struct GameScript_TrackedStatsEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_TrackedStatsEventHandlerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler_global) {
        BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler_global->~TrackedStatsEventHandler();
        BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_TrackedStatsEventHandler

// @f4 0x141382c20  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_WaitEventHandler {
// GameScript::WaitEventHandler: the singleton object (destroyed through its virtual destructor).
class WaitEventHandler {
public:
    virtual ~WaitEventHandler();
};

extern WaitEventHandler* BSTSingletonSDMBase_pinstanceS_WaitEventHandler_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::WaitEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::WaitEventHandler>>>
struct GameScript_WaitEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_WaitEventHandlerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_WaitEventHandler_global) {
        BSTSingletonSDMBase_pinstanceS_WaitEventHandler_global->~WaitEventHandler();
        BSTSingletonSDMBase_pinstanceS_WaitEventHandler_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_WaitEventHandler

// @f4 0x141382c50  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_GameScript_StatsEvent {
struct BSTEventSinkGameScript_StatsEvent;  // BSTEventSink<GameScript::StatsEvent>

// BSTArray<BSTEventSink<GameScript::StatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkGameScript_StatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkGameScript_StatsEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkGameScript_StatsEvent*));
}
}   // namespace ns_BSTArray_MoveItems_GameScript_StatsEvent

// @f4 0x141382c80  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSScript_BoundScript_BSTSmartPointerIntrusiveRefCount {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_BSScript_BoundScript_BSTSmartPointerIntrusiveRefCount()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSScript_BoundScript_BSTSmartPointerIntrusiveRefCount

// @f4 0x141382c90  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_PackageFragments {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_PackageFragments()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_PackageFragments

// @f4 0x141382ca0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_PerkFragments {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_PerkFragments()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_PerkFragments

// @f4 0x141382cb0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_QuestFragments {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_QuestFragments()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_QuestFragments

// @f4 0x141382cc0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_SceneFragments {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_SceneFragments()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_SceneFragments

// @f4 0x141382cd0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_TerminalFragments {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_TerminalFragments()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TerminalFragments

// @f4 0x141382ce0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSScript_ErrorLogger {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSScript_ErrorLogger()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSScript_ErrorLogger

// @f4 0x141382cf0  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_ObjectBindPolicy()
{
}

// @f4 0x141382d00  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSTSmallSharedArray_BoundScript {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSTSmallSharedArray_BoundScript()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSTSmallSharedArray_BoundScript

// @f4 0x141382d10  bscore/bstevent.h:207
namespace ns_BSTEventSource_GameScript_StatsEvent_Notify {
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

    void BSTEventSource_GameScript_StatsEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_GameScript_StatsEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_GameScript_StatsEvent_Notify

// @f4 0x141383040  bssystem/BSTMessageQueue.h:119
namespace ns_BSTCommonMessageQueue_Pop {
struct LockedCaller;
typedef bool (*LocalFn)(LockedCaller* self, void* arg);
struct LockedCaller { LocalFn* vtable; volatile long lock; bool CallLocked(void* arg); };
bool LockedCaller::CallLocked(void* aMessage) { for (;;) { bool got = _InterlockedCompareExchange(&lock, 1, 0) == 0; if (got) break; } _mm_mfence(); bool r = vtable[6](this, aMessage); _mm_mfence(); _InterlockedCompareExchange(&lock, 0, 1); return r; }
}   // namespace ns_BSTCommonMessageQueue_Pop

// @f4 0x141383090  bssystem/BSTMessageQueue.h:97
namespace ns_BSTCommonMessageQueue_Push {
// BSTCommonMessageQueue<T>::Push(const T&): locks, forwards to the virtual
// PushInternal (slot 5) and unlocks.
class Queue
{
public:
	virtual void v00();
	virtual bool Push(const void* item);
	virtual void TryPush();
	virtual void Pop();
	virtual void TryPop();
	virtual bool PushInternal(const void* item);
	bool BSTCommonMessageQueue_Push(const void* item);

	long lock;		// 0x08
};

bool Queue::BSTCommonMessageQueue_Push(const void* aMessage)
{
	bool acquired;
	do {
		acquired = _InterlockedCompareExchange(&lock, 1, 0) == 0;
	} while (!acquired);
	_mm_mfence();
	bool result = PushInternal(aMessage);
	_mm_mfence();
	_InterlockedCompareExchange(&lock, 0, 1);
	return result;
}
}   // namespace ns_BSTCommonMessageQueue_Push

// @f4 0x1413831f0  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_ScriptFoundCallback_QInstance {
extern const unsigned int BSTScatterTableKernel_deadbeef_BSFixedString_BSTSetKeyValuePolicy;
extern long BSTSingletonImplicit_ScriptFoundCallback_QInstance_initBarrier;
extern unsigned int BSTSingletonImplicit_ScriptFoundCallback_QInstance_local_static_guard;
extern const void* ScriptFoundCallback_vftable;
void atexit_BSTSingletonImplicit_instance_ScriptFoundCallback();

class ScriptMap
{
public:
    ScriptMap()
        : m_size(0), m_freeCount(0), m_growThreshold(0), m_chainEnd(&BSTScatterTableKernel_deadbeef_BSFixedString_BSTSetKeyValuePolicy), m_table(0)
    {
    }

    ~ScriptMap();

    void* m_pAllocator;             // 0x00
    unsigned int m_pad08;           // 0x08
    unsigned int m_size;            // 0x0C
    unsigned int m_freeCount;       // 0x10
    unsigned int m_growThreshold;   // 0x14
    const void* m_chainEnd;         // 0x18
    void* m_pad20;                  // 0x20
    void* m_table;                  // 0x28
};

namespace
{
    struct CallbackLock : BSSpinLock
    {
        CallbackLock()
        {
            owningThread = 0;
            lockCount = 0;
        }
    };

    class ScriptFoundCallback
    {
    public:
        ScriptFoundCallback()
            : m_vftable(&ScriptFoundCallback_vftable), m_lock(CallbackLock())
        {
        }

    private:
        const void* m_vftable;      // 0x00
        CallbackLock m_lock;        // 0x08
        ScriptMap m_scripts;        // 0x10
    };
}

extern ScriptFoundCallback BSTSingletonImplicit_ScriptFoundCallback_QInstance_instance;

// src: PC_PDB_2019 0x1413831f0
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance()
    {
        long& initBarrier = BSTSingletonImplicit_ScriptFoundCallback_QInstance_initBarrier;

        long state = initBarrier;
        if (state != 2)
        {
            state = _InterlockedCompareExchange(&initBarrier, 1, 0);
            if (state == 1)
            {
                unsigned int spin = 0;
                for (;;)
                {
                    if (spin < 10000)
                    {
                        ++spin;
                        Sleep(0);
                    }
                    else
                        Sleep(1);
                    const long newState = initBarrier;
                    state = newState;
                    if (newState != 1)
                        break;
                }
            }
        }

        if ((BSTSingletonImplicit_ScriptFoundCallback_QInstance_local_static_guard & 1) == 0)
        {
            BSTSingletonImplicit_ScriptFoundCallback_QInstance_local_static_guard |= 1;
            new (&BSTSingletonImplicit_ScriptFoundCallback_QInstance_instance) T();
            atexit(atexit_BSTSingletonImplicit_instance_ScriptFoundCallback);
        }

        if (state == 0)
        {
            _mm_mfence();
            initBarrier = 2;
        }
        return BSTSingletonImplicit_ScriptFoundCallback_QInstance_instance;
    }
};

template class BSTSingletonImplicit<ScriptFoundCallback>;
}   // namespace ns_BSTSingletonImplicit_ScriptFoundCallback_QInstance

// @f4 0x1413836c0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSScript_ErrorLogger {

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSFixedString_BSScript_ErrorLogger_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BSScript_ErrorLogger(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BSFixedString_BSScript_ErrorLogger_BSTScatterTableHeapAllocator(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSScript_ErrorLogger

// @f4 0x1413837f0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_ErrorLogger {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_ErrorLogger(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_ErrorLogger(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_ErrorLogger(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_ErrorLogger

// @f4 0x141383840  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_ErrorLogger {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_ErrorLogger(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_ErrorLogger(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_ErrorLogger(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_ErrorLogger

// @f4 0x141383860  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_GameScript_StatsEvent {
void BSTArray_RemoveFast_GameScript_StatsEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_GameScript_StatsEvent
