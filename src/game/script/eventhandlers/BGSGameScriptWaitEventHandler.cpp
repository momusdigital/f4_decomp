// Functions of game/script/eventhandlers/BGSGameScriptWaitEventHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include "BSSpinLock.h"
#include <new>
#include <string.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "shared/BSStringT.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/Member20_Object.h"
#include "shared/FixedLengthMemoryManagementPol.h"
#include "BSFixedString.h"

// @f4 0x14147f7e0  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSGameScriptWaitEventHandler_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x14147f800  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool StoreIfPicksAgree(void **item);
};

bool HolderStub::StoreIfPicksAgree(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x14147f840  game/script/eventhandlers/BGSGameScriptWaitEventHandler.cpp:35
namespace ns_GameScript_WaitEventHandler_ctor {
void GameScript_Internal_BroadcastEventManager_ctor(void* p);

extern void* BSTSingletonSDMBase_pinstanceS_WaitEventHandler;
extern void* BSTSingletonSDMBase_pinstanceS_GameVM;
extern char GameScript_WaitEventHandler_vftable_TESWaitStartEvent[];
extern char GameScript_WaitEventHandler_vftable_TESWaitStopEvent[];

struct IVirtualMachine
{
    virtual void Destroy(int) = 0;
    long refCount;
};

struct BSTSmartPointer
{
    IVirtualMachine* ptr;

    BSTSmartPointer& operator=(const BSTSmartPointer& rhs)
    {
        IVirtualMachine* old = ptr;
        IVirtualMachine* neu = rhs.ptr;
        if (neu != old)
        {
            if (neu)
            {
                _InterlockedIncrement(&neu->refCount);
            }
            ptr = neu;
            if (old)
            {
                if (_InterlockedDecrement(&old->refCount) == 0)
                {
                    old->Destroy(1);
                }
            }
        }
        return *this;
    }
};

struct WaitEventHandler
{
    void* vt0;
    void* vt8;
    void* pad;
    BSTSmartPointer spVM;
    uint8_t eventManager[0x20];
};

void* GameScript_WaitEventHandler_ctor(WaitEventHandler* self)
{
    void* p = (uint8_t*)self + 0x10;
    BSTSingletonSDMBase_pinstanceS_WaitEventHandler = p ? (void*)((uint8_t*)p - 0x10) : 0;

    self->vt0 = GameScript_WaitEventHandler_vftable_TESWaitStartEvent;
    (&self->vt8)[0] = GameScript_WaitEventHandler_vftable_TESWaitStopEvent;
    self->spVM.ptr = 0;
    GameScript_Internal_BroadcastEventManager_ctor((uint8_t*)self + 0x20);
    self->spVM = *(BSTSmartPointer*)((uint8_t*)BSTSingletonSDMBase_pinstanceS_GameVM + 0xb0);
    return self;
}
}   // namespace ns_GameScript_WaitEventHandler_ctor

// @f4 0x14147f8e0  game/script/eventhandlers/BGSGameScriptWaitEventHandler.cpp:41
namespace ns_GameScript_WaitEventHandler_dtor {
uint64_t BSTArray_Clear_BSScript_Object(uint64_t, uint8_t);
uint64_t BSTArrayBase_dtor(uint64_t);
uint64_t BSTArrayHeapAllocator_dtor(uint64_t);
class IVirtualMachine {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char GameScript_WaitEventHandler_vftable_TESWaitStartEvent[];
extern unsigned char GameScript_WaitEventHandler_vftable_TESWaitStopEvent[];
extern unsigned char BSTEventSink_TESWaitStopEvent_vftable[];
extern unsigned char BSTEventSink_TESWaitStartEvent_vftable[];
extern uint64_t BSTSingletonSDMBase_pinstanceS_WaitEventHandler;

uint64_t GameScript_WaitEventHandler_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(GameScript_WaitEventHandler_vftable_TESWaitStartEvent);
    *reinterpret_cast<uint64_t*>((self + 0x28) - 0x20) = reinterpret_cast<uintptr_t>(GameScript_WaitEventHandler_vftable_TESWaitStopEvent);
    BSTArray_Clear_BSScript_Object((self + 0x28), 1);
    BSTArrayBase_dtor(self + 0x38);
    BSTArrayHeapAllocator_dtor(self + 0x28);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    if (value6 == 0) {
        *reinterpret_cast<uint64_t*>(self + 0x8) = reinterpret_cast<uintptr_t>(BSTEventSink_TESWaitStopEvent_vftable);
        *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSTEventSink_TESWaitStartEvent_vftable);
        BSTSingletonSDMBase_pinstanceS_WaitEventHandler = 0;
        return reinterpret_cast<uintptr_t>(BSTEventSink_TESWaitStartEvent_vftable);
    }
    const uint32_t atomicValue7 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value6 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue7 != 0) {
        *reinterpret_cast<uint64_t*>(self + 0x8) = reinterpret_cast<uintptr_t>(BSTEventSink_TESWaitStopEvent_vftable);
        *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSTEventSink_TESWaitStartEvent_vftable);
        BSTSingletonSDMBase_pinstanceS_WaitEventHandler = 0;
        return reinterpret_cast<uintptr_t>(BSTEventSink_TESWaitStartEvent_vftable);
    }
    reinterpret_cast<IVirtualMachine*>(value6)->Invoke(1);
    *reinterpret_cast<uint64_t*>(self + 0x8) = reinterpret_cast<uintptr_t>(BSTEventSink_TESWaitStopEvent_vftable);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSTEventSink_TESWaitStartEvent_vftable);
    BSTSingletonSDMBase_pinstanceS_WaitEventHandler = 0;
    return reinterpret_cast<uintptr_t>(BSTEventSink_TESWaitStartEvent_vftable);
}
}   // namespace ns_GameScript_WaitEventHandler_dtor

// @f4 0x14147f970  game/script/eventhandlers/BGSGameScriptWaitEventHandler.cpp:47
namespace ns_GameScript_WaitEventHandler_RegisterForAllGameEvents {
void TESObjectREFR_Events_RegisterForWaitStartEvent(void* object);
void TESObjectREFR_Events_RegisterForWaitStopEvent(void* part);

struct WaitEventHandler {
    void* unk00;   // 00
    char part[8];  // 08
    void RegisterForAllGameEvents();
};

// src: reasoned; TESObjectREFR_Events_RegisterForWaitStartEvent on the object, then TESObjectREFR_Events_RegisterForWaitStopEvent on its +8 base part (null-safe). Name unknown.
void WaitEventHandler::RegisterForAllGameEvents()
{
    TESObjectREFR_Events_RegisterForWaitStartEvent(this);
    TESObjectREFR_Events_RegisterForWaitStopEvent(this ? part : 0);
}
}   // namespace ns_GameScript_WaitEventHandler_RegisterForAllGameEvents

// @f4 0x14147f9b0  game/script/eventhandlers/BGSGameScriptWaitEventHandler.cpp:54
namespace ns_GameScript_WaitEventHandler_UnregisterForAllGameEvents {
void TESObjectREFR_Events_UnregisterForWaitStartEvent(void* object);
void TESObjectREFR_Events_UnregisterForWaitStopEvent(void* part);

struct WaitEventHandler {
    void* unk00;   // 00
    char part[8];  // 08
    void UnregisterForAllGameEvents();
};

// src: reasoned; TESObjectREFR_Events_UnregisterForWaitStartEvent on the object, then TESObjectREFR_Events_UnregisterForWaitStopEvent on its +8 base part (null-safe). Name unknown.
void WaitEventHandler::UnregisterForAllGameEvents()
{
    TESObjectREFR_Events_UnregisterForWaitStartEvent(this);
    TESObjectREFR_Events_UnregisterForWaitStopEvent(this ? part : 0);
}
}   // namespace ns_GameScript_WaitEventHandler_UnregisterForAllGameEvents

// @f4 0x14147f9f0  game/script/eventhandlers/BGSGameScriptWaitEventHandler.cpp:61
namespace ns_GameScript_WaitEventHandler_DropAllRunningData {
struct WaitEventHandler;

struct WaitEventHandler
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    void DropAllRunningData();
};

void GameScript_Internal_BroadcastEventManager_DropAllRunningData(void*);

void WaitEventHandler::DropAllRunningData()
{
    GameScript_Internal_BroadcastEventManager_DropAllRunningData(&m20);
}
}   // namespace ns_GameScript_WaitEventHandler_DropAllRunningData

// @f4 0x14147fa00  game/script/eventhandlers/BGSGameScriptWaitEventHandler.cpp:70
namespace ns_GameScript_WaitEventHandler_SaveGame {
struct WaitEventHandler;

struct WaitEventHandler
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    void SaveGame();
};

void GameScript_Internal_BroadcastEventManager_SaveGame(void*);

void WaitEventHandler::SaveGame()
{
    GameScript_Internal_BroadcastEventManager_SaveGame(&m20);
}
}   // namespace ns_GameScript_WaitEventHandler_SaveGame

// @f4 0x14147fa10  game/script/eventhandlers/BGSGameScriptWaitEventHandler.cpp:80
namespace ns_GameScript_WaitEventHandler_LoadGame {
struct WaitEventHandler;

struct WaitEventHandler
{
	char pad00[0x18];
	unsigned __int64 spVM;
	Member20_Object k20;
    void LoadGame(unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3);
};

extern char str_wait[];
void GameScript_Internal_BroadcastEventManager_LoadGame(void*, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned __int64);

void WaitEventHandler::LoadGame(unsigned __int64 aSaveLoadInterface, unsigned __int64 aStorage, unsigned __int64 arDataValid)
{
	GameScript_Internal_BroadcastEventManager_LoadGame(&k20, aSaveLoadInterface, aStorage, arDataValid, str_wait, spVM);
}
}   // namespace ns_GameScript_WaitEventHandler_LoadGame

// @f4 0x14147fa40  game/script/eventhandlers/BGSGameScriptWaitEventHandler.cpp:87
namespace ns_GameScript_WaitEventHandler_RegisterObjForEvents {
struct WaitEventHandler;

struct WaitEventHandler
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    void RegisterObjForEvents();
};

void GameScript_Internal_BroadcastEventManager_Register(void*);

void WaitEventHandler::RegisterObjForEvents()
{
    GameScript_Internal_BroadcastEventManager_Register(&m20);
}
}   // namespace ns_GameScript_WaitEventHandler_RegisterObjForEvents

// @f4 0x14147fa50  game/script/eventhandlers/BGSGameScriptWaitEventHandler.cpp:94
namespace ns_GameScript_WaitEventHandler_UnregisterObjForEvents {
struct WaitEventHandler;

struct WaitEventHandler
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    void UnregisterObjForEvents();
};

void GameScript_Internal_BroadcastEventManager_Unregister(void*);

void WaitEventHandler::UnregisterObjForEvents()
{
    GameScript_Internal_BroadcastEventManager_Unregister(&m20);
}
}   // namespace ns_GameScript_WaitEventHandler_UnregisterObjForEvents

// @f4 0x14147fc40  game/script/eventhandlers/BGSGameScriptWaitEventHandler.cpp:140
namespace ns_GameScript_WaitEventHandler_DumpEventInformationToLog {
// src: PC_PDB_2019 0x14147fc40 (declaration types; members are read and written at byte offsets)

extern uint8_t str_empty[];
extern uint8_t str_s_7[];
extern uint8_t str_wait[];
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_231741e1_vftable[];
void BSStringT_char_64_FixedLengthMemoryManagementPol_SPrintF(uint8_t*, uint8_t*, uint8_t*);
void GameScript_Internal_BroadcastEventManager_DumpEventInformationToLog(uint8_t*, uint8_t*, uint8_t*, uint64_t, uint8_t*, uint8_t*);
void BSFixedString_ctor(uint8_t*);
void BSFixedString_dtor(uint8_t*);
void BSScript_ICachedErrorMessage_ctor(uint8_t*);
void BSScript_ICachedErrorMessage_dtor(uint8_t*);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(uint8_t*, uint8_t*, int32_t);

void GameScript_WaitEventHandler_DumpEventInformationToLog(uint8_t* self, uint8_t* apLinePrefix, uint64_t aObject, uint8_t* aScriptName, uint8_t* arLogger)
{
    uint64_t l78[2];
    uint64_t l68[2];
    uint64_t indentedPrefix[10];
    uint64_t h8;
    *(uint64_t*)((uint8_t*)indentedPrefix + 0x40) = (uint64_t)0;
    *(uint32_t*)((uint8_t*)indentedPrefix + 0x48) = 0;
    BSStringT_char_64_FixedLengthMemoryManagementPol_SPrintF(((uint8_t*)indentedPrefix), str_s_7, apLinePrefix);
    h8 = (uint64_t)apLinePrefix;
    BSScript_ICachedErrorMessage_ctor(((uint8_t*)l78));
    *(uint64_t*)(l78) = (uint64_t)BSScript_Internal_CachedErrorMessageImpl_lambda_231741e1_vftable;
    *(uint64_t*)((uint8_t*)l78 + 0x8) = (uint64_t)(uint8_t*)&h8;
    BSFixedString_ctor(((uint8_t*)l68));
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(arLogger, ((uint8_t*)l78), 0);
    BSFixedString_dtor(((uint8_t*)l68));
    BSScript_ICachedErrorMessage_dtor(((uint8_t*)l78));
    GameScript_Internal_BroadcastEventManager_DumpEventInformationToLog((self + 0x20), (uint8_t*)((*(uint64_t*)((uint8_t*)indentedPrefix + 0x40) != (uint64_t)0) ? *(uint64_t*)((uint8_t*)indentedPrefix + 0x40) : (uint64_t)str_empty), str_wait, aObject, aScriptName, arLogger);
}
}   // namespace ns_GameScript_WaitEventHandler_DumpEventInformationToLog

// @f4 0x14147ff60  game/script/eventhandlers/BGSGameScriptWaitEventHandler.cpp:146
namespace ns_BGSGameScriptWaitEventHandler_lambda_231741e1_operator_call {
// src: modding community (shared symbol map)
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);

    const char* data;
};

struct LocalString
{
    char buffer[0x400];         // 0x000
    char* text;                 // 0x400
    uint32_t length;            // 0x408

    LocalString() : text(0), length(0) {}
    const char* c_str() const { return text ? text : ""; }
};

void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(LocalString* string, const char* format, ...);

// Builds "<prefix>Wait Events:" (src: STRING "%sWait Events:") into the fixed string.
void BGSGameScriptWaitEventHandler_lambda_231741e1_operator_call(const char** prefix, BSFixedString* arMessage)
{
    LocalString buffer;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, "%sWait Events:", *prefix);
    *arMessage = buffer.c_str();
}
}   // namespace ns_BGSGameScriptWaitEventHandler_lambda_231741e1_operator_call

// @f4 0x14147ffd0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptWaitEventHandler_lambda_f84bc338_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSGameScriptWaitEventHandler_lambda_f84bc338_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSGameScriptWaitEventHandler_lambda_f84bc338_operator_call

// @f4 0x141480050  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptWaitEventHandler_lambda_3b89cbdc_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BGSGameScriptWaitEventHandler_lambda_3b89cbdc_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BGSGameScriptWaitEventHandler_lambda_3b89cbdc_operator_call

// @f4 0x1414800e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptWaitEventHandler_lambda_6327d2db_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptWaitEventHandler_lambda_6327d2db_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSGameScriptWaitEventHandler_lambda_6327d2db_operator_call

// @f4 0x141480130  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptWaitEventHandler_lambda_6327d2db_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptWaitEventHandler_lambda_6327d2db_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSGameScriptWaitEventHandler_lambda_6327d2db_helper_func_cdecl

// @f4 0x1414801b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptWaitEventHandler_lambda_04e5917e_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSGameScriptWaitEventHandler_lambda_04e5917e_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSGameScriptWaitEventHandler_lambda_04e5917e_operator_call

// @f4 0x1414801d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptWaitEventHandler_lambda_04e5917e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSGameScriptWaitEventHandler_lambda_04e5917e_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_BGSGameScriptWaitEventHandler_lambda_04e5917e_helper_func_cdecl

// @f4 0x141480720  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_231741e1 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_231741e1_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_231741e1(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_231741e1_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_231741e1

// @f4 0x141480b90  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_231741e1_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_231741e1_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_231741e1_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_231741e1_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_231741e1_ctor

// @f4 0x141480ca0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_231741e1_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_231741e1_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_231741e1_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_231741e1_dtor

// @f4 0x141480cf0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_231741e1 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_231741e1 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_231741e1* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_231741e1* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_231741e1* CachedErrorMessageImpl_231741e1::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_231741e1

// @f4 0x141480d60
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_4c3a9600 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const std_Func_base_vftable_BSScrapArray[];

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

    EventSink* std_Func_impl_scalar_deleting_dtor_lambda_4c3a9600(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_impl_scalar_deleting_dtor_lambda_4c3a9600(uint32_t flags)
{
    vftable = std_Func_base_vftable_BSScrapArray;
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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_4c3a9600

// @f4 0x141480db0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_4d6e63e2 {
extern char std_Func_base_vftable_BSScrapArray;
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;         // +0x00

    Cls* std_Func_impl_scalar_deleting_dtor_lambda_4d6e63e2(int flags);
};

Cls* Cls::std_Func_impl_scalar_deleting_dtor_lambda_4d6e63e2(int flags)
{
    vtbl = &std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_4d6e63e2

// @f4 0x141480e00
namespace ns_GameScript_WaitEventHandler_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void GameScript_WaitEventHandler_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_WaitEventHandler_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    GameScript_WaitEventHandler_dtor(apArg1, apArg2);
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
}   // namespace ns_GameScript_WaitEventHandler_scalar_deleting_dtor

// @f4 0x141480e60  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_231741e1_GetErrorMsg {
// src: PC_PDB_2019 0x141480e60
// BSScript::Internal::CachedErrorMessageImpl<lambda>::GetErrorMsg, for the wait events message

void BSFixedString_dtor(void* apString) throw();  // BSFixedString destructor

class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() { BSFixedString_dtor(this); }

    BSFixedString& operator=(const char* apString);
    BSFixedString& operator=(const BSFixedString& arString);
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    const char* pData;
};


typedef BSStringT<char, 1024, FixedLengthMemoryManagementPol> ErrorText;

struct WaitEventsMessageFunctor
{
    static void Print(BSFixedString& arMessage, const char* apPrefix)
    {
        ErrorText message;
        message.SPrintF("%sWait Events:", apPrefix);
        arMessage = message.c_str();
    }

    void operator()(BSFixedString& arMessage) const { Print(arMessage, *ppPrefix); }

    const char* const* ppPrefix;    // reference capture
};

class __declspec(novtable) ICachedErrorMessage
{
public:
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& arMessage) const;
};

class CachedWaitEventsMessage : public ICachedErrorMessage
{
public:
    virtual void GetErrorMsg(BSFixedString& arMessage) const;

    WaitEventsMessageFunctor functor;     // 08 lambda
    mutable BSFixedString sCachedMessage;   // 10
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;          // guard of the shared empty string
extern BSFixedString BSFixedString_QEmptyString_empty;     // empty BSFixedString
void atexit_BSFixedString_QEmptyString_empty();                   // atexit destructor of the empty string
extern "C" int atexit(void (*apFunc)());

void CachedWaitEventsMessage::GetErrorMsg(BSFixedString& arMessage) const
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString("");
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (sCachedMessage == BSFixedString_QEmptyString_empty) {
        functor(sCachedMessage);
    }
    arMessage = sCachedMessage;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_231741e1_GetErrorMsg

// @f4 0x141480f30  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_4c3a9600 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_4c3a9600;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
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

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_4c3a9600039c37368088ffe3a15909dc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_4c3a9600_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_4c3a9600;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_4c3a9600

// @f4 0x141480fb0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_4d6e63e2 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_4d6e63e2;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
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

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_4d6e63e22afb2d37e36510106c6a6393>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_4d6e63e2_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_4d6e63e2;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_4d6e63e2

// @f4 0x141481030  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_4c3a9600 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_4c3a9600...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda4c3a9600FuncImpl
{
    virtual Lambda4c3a9600FuncImpl* _Copy(void* where) = 0;
    virtual Lambda4c3a9600FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda4c3a9600FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda4c3a9600FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_4c3a9600

// @f4 0x141481090  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_4d6e63e2 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_4d6e63e2...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda4d6e63e2FuncImpl
{
    virtual Lambda4d6e63e2FuncImpl* _Copy(void* where) = 0;
    virtual Lambda4d6e63e2FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda4d6e63e2FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda4d6e63e2FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_4d6e63e2

// @f4 0x1414810f0  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_4c3a9600 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptWaitEventHandler_lambda_4c3a9600_operator_call(void*);

void std_Func_impl_Do_call_lambda_4c3a9600(Object* apArg1)
{
    BGSGameScriptWaitEventHandler_lambda_4c3a9600_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_4c3a9600

// @f4 0x141481100  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_4d6e63e2 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptWaitEventHandler_lambda_4d6e63e2_operator_call(void*);

void std_Func_impl_Do_call_lambda_4d6e63e2(Object* apArg1)
{
    BGSGameScriptWaitEventHandler_lambda_4d6e63e2_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_4d6e63e2

// @f4 0x141481110  VC/xrefwrap:326
void* std_Callable_base_lambda_4c3a9600_0_Get_BGSGameScriptWaitEventHandler(void* value)
{
    return value;
}

// @f4 0x141481120  VC/xrefwrap:321
void* std_Callable_base_lambda_4c3a9600_0_Get_BGSGameScriptWaitEventHandler_2(void* value)
{
    return value;
}

// @f4 0x141481130  VC/xrefwrap:326
void* std_Callable_base_lambda_4d6e63e2_0_Get_BGSGameScriptWaitEventHandler(void* value)
{
    return value;
}

// @f4 0x141481140  VC/xrefwrap:321
void* std_Callable_base_lambda_4d6e63e2_0_Get_BGSGameScriptWaitEventHandler_2(void* value)
{
    return value;
}

// @f4 0x141481150  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_4c3a9600 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_4c3a9600(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_4c3a9600

// @f4 0x141481160  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_4d6e63e2 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_4d6e63e2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_4d6e63e2

// @f4 0x141481170  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_4c3a9600 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_4c3a9600;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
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

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_4c3a9600039c37368088ffe3a15909dc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_4c3a9600_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_4c3a9600;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_4c3a9600

// @f4 0x1414811f0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_4d6e63e2 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_4d6e63e2;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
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

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_4d6e63e22afb2d37e36510106c6a6393>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_4d6e63e2_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_4d6e63e2;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_4d6e63e2

// @f4 0x141481270  VC/functional:239
// src: reasoned name

extern unsigned char lambda_4c3a9600_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_4c3a9600()
{
    return lambda_4c3a9600_RTTI_Type_Descriptor;
}

// @f4 0x141481280  VC/functional:239
// src: reasoned name

extern unsigned char lambda_4d6e63e2_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_4d6e63e2()
{
    return lambda_4d6e63e2_RTTI_Type_Descriptor;
}

// @f4 0x141481290  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_4c3a9600 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_4c3a9600(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_4c3a9600

// @f4 0x1414812e0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_4d6e63e2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_4d6e63e2(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_4d6e63e2

// @f4 0x141481330  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_4c3a9600 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_4c3a9600(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_4c3a9600

// @f4 0x141481380  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_4d6e63e2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_4d6e63e2(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_4d6e63e2

// @f4 0x142adf270  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSGameScriptWaitEventHandler[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptWaitEventHandler()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSGameScriptWaitEventHandler, 0);
}

// @f4 0x142adf280  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_BGSGameScriptWaitEventHandler;
extern float fBS2HkScaleSC_BGSGameScriptWaitEventHandler;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSGameScriptWaitEventHandler()
{
    fBS2HkScaleSC_BGSGameScriptWaitEventHandler = 1.0f / fHk2BSScaleSC_BGSGameScriptWaitEventHandler;
}

// @f4 0x142adf2a0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptWaitEventHandler {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSGameScriptWaitEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptWaitEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptWaitEventHandler()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameScriptWaitEventHandler, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptWaitEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptWaitEventHandler

// @f4 0x142adf2d0  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptWaitEventHandler {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSGameScriptWaitEventHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptWaitEventHandler();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptWaitEventHandler()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptWaitEventHandler, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptWaitEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptWaitEventHandler

// @f4 0x142adf300  game/script/eventhandlers/BGSGameScriptWaitEventHandler.cpp:27
namespace ns_init_sOnPlayerWaitStartEventC {
class BSFixedString;
extern BSFixedString sOnPlayerWaitStartEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnPlayerWaitStartEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnPlayerWaitStart" event literal.
void InitializeOnPlayerWaitStartFixedString()
{
    BSFixedString_ctor_char(&sOnPlayerWaitStartEventC, "OnPlayerWaitStart");
    atexit_atonexit(atexit_sOnPlayerWaitStartEventC);
}
}   // namespace ns_init_sOnPlayerWaitStartEventC

// @f4 0x142adf330  game/script/eventhandlers/BGSGameScriptWaitEventHandler.cpp:28
namespace ns_init_sOnPlayerWaitStopEventC {
class BSFixedString;
extern BSFixedString sOnPlayerWaitStopEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnPlayerWaitStopEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnPlayerWaitStop" event literal.
void InitializeOnPlayerWaitStopFixedString()
{
    BSFixedString_ctor_char(&sOnPlayerWaitStopEventC, "OnPlayerWaitStop");
    atexit_atonexit(atexit_sOnPlayerWaitStopEventC);
}
}   // namespace ns_init_sOnPlayerWaitStopEventC

// @f4 0x142adf360  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptWaitEventHandler {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSGameScriptWaitEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptWaitEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSGameScriptWaitEventHandler()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameScriptWaitEventHandler, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptWaitEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptWaitEventHandler

// @f4 0x142adf390  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptWaitEventHandler {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSGameScriptWaitEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptWaitEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSGameScriptWaitEventHandler()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameScriptWaitEventHandler, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptWaitEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptWaitEventHandler

// @f4 0x142adf3c0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptWaitEventHandler {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSGameScriptWaitEventHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptWaitEventHandler();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptWaitEventHandler()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSGameScriptWaitEventHandler, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptWaitEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptWaitEventHandler

// @f4 0x142adf3f0  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_BGSGameScriptWaitEventHandler;
extern float vBS2HkScaleSC_BGSGameScriptWaitEventHandler;
extern float vBS2HkScaleSC_m128_f32_1_BGSGameScriptWaitEventHandler;
extern float vBS2HkScaleSC_m128_f32_2_BGSGameScriptWaitEventHandler;

void init_bhkConvert_vBS2HkScaleSC_BGSGameScriptWaitEventHandler()
{
	vBS2HkScaleSC_BGSGameScriptWaitEventHandler = fBS2HkScaleSC_BGSGameScriptWaitEventHandler;
	vBS2HkScaleSC_m128_f32_1_BGSGameScriptWaitEventHandler = fBS2HkScaleSC_BGSGameScriptWaitEventHandler;
	vBS2HkScaleSC_m128_f32_2_BGSGameScriptWaitEventHandler = fBS2HkScaleSC_BGSGameScriptWaitEventHandler;
}

// @f4 0x142adf420  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptWaitEventHandler {
extern float fHk2BSScaleSC_BGSGameScriptWaitEventHandler;
extern float vHk2BSScaleSC_BGSGameScriptWaitEventHandler;
extern float vHk2BSScaleSC_m128_f32_1_BGSGameScriptWaitEventHandler;
extern float vHk2BSScaleSC_m128_f32_2_BGSGameScriptWaitEventHandler;

void init_bhkConvert_vHk2BSScaleSC_BGSGameScriptWaitEventHandler()
{
	vHk2BSScaleSC_BGSGameScriptWaitEventHandler = fHk2BSScaleSC_BGSGameScriptWaitEventHandler;
	vHk2BSScaleSC_m128_f32_1_BGSGameScriptWaitEventHandler = fHk2BSScaleSC_BGSGameScriptWaitEventHandler;
	vHk2BSScaleSC_m128_f32_2_BGSGameScriptWaitEventHandler = fHk2BSScaleSC_BGSGameScriptWaitEventHandler;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptWaitEventHandler

// @f4 0x142bfbd70
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptWaitEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSGameScriptWaitEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptWaitEventHandler() { BSFixedString_dtor(&sBaseObjectNameC_BGSGameScriptWaitEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptWaitEventHandler

// @f4 0x142bfbd80
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptWaitEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSGameScriptWaitEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptWaitEventHandler() { BSFixedString_dtor(&sEmptyStateNameC_BGSGameScriptWaitEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptWaitEventHandler

// @f4 0x142bfbd90
namespace ns_atexit_sOnPlayerWaitStartEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnPlayerWaitStartEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnPlayerWaitStartEventC() { BSFixedString_dtor(&sOnPlayerWaitStartEventC); }
}   // namespace ns_atexit_sOnPlayerWaitStartEventC

// @f4 0x142bfbda0
namespace ns_atexit_sOnPlayerWaitStopEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnPlayerWaitStopEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnPlayerWaitStopEventC() { BSFixedString_dtor(&sOnPlayerWaitStopEventC); }
}   // namespace ns_atexit_sOnPlayerWaitStopEventC

// @f4 0x142bfbdb0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptWaitEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSGameScriptWaitEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptWaitEventHandler() { BSFixedString_dtor(&sSelfVarNameC_BGSGameScriptWaitEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptWaitEventHandler

// @f4 0x142bfbdc0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptWaitEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSGameScriptWaitEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptWaitEventHandler() { BSFixedString_dtor(&sStateVarNameC_BGSGameScriptWaitEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptWaitEventHandler

// @f4 0x142bfbdd0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSGameScriptWaitEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptWaitEventHandler() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameScriptWaitEventHandler); }
