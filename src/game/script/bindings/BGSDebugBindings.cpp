// Functions of game/script/bindings/BGSDebugBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <utility>
#include "BSFixedString.h"
#include <intrin.h>
#include <windows.h>
#include <cstdlib>
#include "shared/Collector.h"
#include "shared/EntryManager.h"
#include "shared/FixedString.h"
#include "shared/HandlePolicy.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/PapyrusVariable.h"
#include "shared/SavedContext.h"
#include "shared/ScriptObjectRef.h"
#include "shared/RefBase.h"
#include "MemoryManager.h"
#include "shared/Form.h"
#include "shared/StringHandle.h"
#include "types/Main.h"
#include "enums/BSContainer.h"
#include "enums/WARNING_TYPES.h"

// @f4 0x1413b8f60  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSDebugBindings_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1413b8f80  bsmain/BSModelDB.h:365
void BSTSmartPointerPrivate_IfHelperDummy();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &BSTSmartPointerPrivate_IfHelperDummy;
}

bool BGSDebugBindings_lambda_3763db3e_operator_call(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}

// @f4 0x1413b8fc0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSDebugBindings_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1413b8fd0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSDebugBindings_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSDebugBindings_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSDebugBindings_lambda_3917b636_operator_call

// @f4 0x1413b9020  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSDebugBindings_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSDebugBindings_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_BGSDebugBindings_lambda_4b841932_operator_call

// @f4 0x1413b9080  game/ai/AIProcess.h:1380
namespace ns_BGSDebugBindings_lambda_8e87a220_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* target);

int32_t BGSDebugBindings_lambda_8e87a220_operator_call(void** owner)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_BGSDebugBindings_lambda_8e87a220_operator_call

// @f4 0x1413b90b0  game/ai/AIProcess.h:1395
namespace ns_BGSDebugBindings_lambda_c418db3e_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* target);

int32_t BGSDebugBindings_lambda_c418db3e_operator_call(void** owner)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_BGSDebugBindings_lambda_c418db3e_operator_call

// @f4 0x1413b90d0  shared/tesforms/character/BGSBaseAlias.h:166
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// BGSDebugBindings_lambda_9cd50435_operator_call: notify the optional object, then report success.
int BGSDebugBindings_lambda_9cd50435_operator_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}

// @f4 0x1413b9100  shared/tesforms/character/BGSBaseAlias.h:166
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
int BGSDebugBindings_lambda_9cd50435_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x1413b91f0  game/script/bindings/BGSDebugBindings.cpp:177
namespace ns_GameScript_latentST_Debug_CenterOnCellAndWait {
struct Variable;

struct IVirtualMachine {
    virtual void unk00() = 0;
    virtual void SetLoader() = 0;
    virtual void SetLinkedCallback() = 0;
    virtual void Update() = 0;
    virtual void UpdateTasklets() = 0;
    virtual void SetOverstressed() = 0;
    virtual void IsCompletelyFrozen() = 0;
    virtual void RegisterObjectType() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void GetTypeIDForScriptObject() = 0;
    virtual void GetScriptObjectsWithATypeID() = 0;
    virtual void GetParentNativeType() = 0;
    virtual void TypeIsValid() = 0;
    virtual void ReloadType() = 0;
    virtual void TasksToJobs() = 0;
    virtual void CalculateFullReloadList() = 0;
    virtual void GetScriptStructType() = 0;
    virtual void GetScriptStructTypeNoLoad() = 0;
    virtual void GetChildStructTypes() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void CreateStruct() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void BindNativeMethod() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void ForEachBoundObject() = 0;
    virtual void FindBoundObject() = 0;
    virtual void MoveBoundObjects() = 0;
    virtual void ResetAllBoundObjects() = 0;
    virtual void CastObject() = 0;
    virtual void SetPropertyValue() = 0;
    virtual void GetPropertyValue() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void HandleImplementsEvent() = 0;
    virtual void AddEventRelay() = 0;
    virtual void RemoveEventRelay() = 0;
    virtual void RemoveAllEventRelays() = 0;
    virtual void SendEvent() = 0;
    virtual void DispatchStaticCall() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void DispatchUnboundMethodCall() = 0;
    virtual void IsWaitingOnLatent() = 0;
    virtual void ReturnFromLatent(uint32_t arg, void* data) = 0;
};

union First {
    uint64_t packed;
    uint32_t tag;
    float number;
};

struct Block {
    First first;
    uint64_t unk08;
    uint64_t unk10;
};

void* BSTSingletonImplicit_GameScript_LatentPlayerMover_QInstance(IVirtualMachine* obj, uint32_t arg2, void* arg3, void* arg4);
bool GameScript_LatentPlayerMover_TryMovePlayer(void* result, void* arg4, uint32_t zero, uint32_t arg2, IVirtualMachine* obj);
int BSScript_TypeInfo_GetRawType(void* data);
void BSScript_Variable_Cleanup(Variable*);

bool GameScript_latentST_Debug_CenterOnCellAndWait(IVirtualMachine* apVM, uint32_t auiStackID, void* arg3, void* arg1)
{
    void* result = BSTSingletonImplicit_GameScript_LatentPlayerMover_QInstance(apVM, auiStackID, arg3, arg1);
    if (GameScript_LatentPlayerMover_TryMovePlayer(result, arg1, 0, auiStackID, apVM))
        return true;

    Block block;
    block.first.packed = 0;
    block.first.tag = 4;
    uint64_t bits = block.first.packed;
    block.first.number = 0.0f;
    block.unk10 = 0;
    block.unk08 = bits;

    if (BSScript_TypeInfo_GetRawType(&block.unk08) == 4)
        block.unk10 = block.first.tag;

    apVM->ReturnFromLatent(auiStackID, &block.unk08);
    BSScript_Variable_Cleanup((Variable*)&block.unk08);
    return true;
}
}   // namespace ns_GameScript_latentST_Debug_CenterOnCellAndWait

// @f4 0x1413b92a0  game/script/bindings/BGSDebugBindings.cpp:196
namespace ns_GameScript_latentST_Debug_PlayerMoveToAndWait {
// src: PC_PDB_2019 0x1413b92a0
namespace BSScript {
class TypeInfo {
public:
    enum RawType { kNone = 0, kOther, kInt, kFloat = 4, kString, kBool };
    union { unsigned __int64 raw; struct { unsigned int type; unsigned int reserved; }; };
    RawType GetRawType() const;
};
class Variable {
public:
    TypeInfo VarType;
    unsigned __int64 uiValue;
private:
    void Cleanup();
    friend struct VariableAccess;
};
struct VariableAccess { static void cleanup(Variable& v) { v.Cleanup(); } };
} // namespace BSScript
extern "C" void* BSTSingletonImplicit_GameScript_LatentPlayerMover_QInstance(void);
extern "C" bool GameScript_LatentPlayerMover_TryMovePlayer(void* mover, void const* text, unsigned int one, unsigned int stackID, void* vm);
struct VmTable {
    void* pad[0x188 / 8];
    void (*setVariable)(void* vm, unsigned int stackID, BSScript::Variable* value);
};
struct Frame { BSScript::TypeInfo temp; BSScript::Variable var; };
extern "C" bool GameScript_latentST_Debug_PlayerMoveToAndWait(void* apVM, unsigned int auiStackID, void* a3, BSFixedString const& arg1)
{
    if (GameScript_LatentPlayerMover_TryMovePlayer(BSTSingletonImplicit_GameScript_LatentPlayerMover_QInstance(), (void const*)&arg1, 1, auiStackID, apVM))
        return true;
    Frame frame;
    frame.temp.raw = 0;
    frame.temp.type = BSScript::TypeInfo::kFloat;
    unsigned __int64 saved = frame.temp.raw;
    *(float*)&frame.temp = 0.0f;
    BSScript::Variable& var = frame.var;
    var.VarType.raw = saved;
    var.uiValue = 0;
    if (var.VarType.GetRawType() == BSScript::TypeInfo::kFloat)
        var.uiValue = *(unsigned int*)&frame.temp;
    VmTable* table = *(VmTable**)apVM;
    table->setVariable(apVM, auiStackID, &var);
    BSScript::VariableAccess::cleanup(var);
    return true;
}
}   // namespace ns_GameScript_latentST_Debug_PlayerMoveToAndWait

// @f4 0x1413b9350  game/script/bindings/BGSDebugBindings.cpp:214
namespace ns_GameScript_st_Debug_CloseUserLog {
namespace BSScript {
class IVirtualMachine;
struct StaticFunctionTag;
}

class GameVM
{
public:
    void CloseUserLog(const BSFixedString& arLogName);
};
extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;   // the script virtual machine of the game

namespace GameScript {

// src: STRING "CloseUserLog" (native function of the script class Debug)
void CloseUserLog(BSScript::IVirtualMachine*, unsigned int, BSScript::StaticFunctionTag*, const BSFixedString& arg1)
{
    BSTSingletonSDMBase_pinstanceS_GameVM->CloseUserLog(arg1);
}

}
}   // namespace ns_GameScript_st_Debug_CloseUserLog

// @f4 0x1413b9650  game/script/bindings/BGSDebugBindings.cpp:336
namespace ns_GameScript_st_Debug_EnableAI {
namespace BSScript {
class IVirtualMachine;
struct StaticFunctionTag;
}

class ProcessLists
{
public:
    void EnableAI(bool abEnable);   // stores the switch and stops high-process movement when it is off
};
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;   // the actor process lists

namespace GameScript {

// src: STRING "EnableAI" (native function of the script class Debug)
void EnableAI(BSScript::IVirtualMachine*, unsigned int, BSScript::StaticFunctionTag*, bool arg1)
{
    BSTSingletonSDMBase_pinstanceS_ProcessLists->EnableAI(arg1);
}

}
}   // namespace ns_GameScript_st_Debug_EnableAI

// @f4 0x1413b9670  game/script/bindings/BGSDebugBindings.cpp:350
namespace ns_GameScript_st_Debug_EnableCollisions {
namespace BSScript {
class IVirtualMachine;
struct StaticFunctionTag;
}

class TES
{
public:
    void SetCollisionState(bool abDisabled);   // passes the switch to the physics world
};
extern TES* tes;
extern bool TES_bCollisionDisable;   // collisions are off

namespace GameScript {

// src: STRING "EnableCollisions" (native function of the script class Debug)
void EnableCollisions(BSScript::IVirtualMachine*, unsigned int, BSScript::StaticFunctionTag*, bool arg1)
{
    TES_bCollisionDisable = !arg1;
    tes->SetCollisionState(TES_bCollisionDisable);
}

}
}   // namespace ns_GameScript_st_Debug_EnableCollisions

// @f4 0x1413b9750  game/script/bindings/BGSDebugBindings.cpp:378
namespace ns_BGSDebugBindings_lambda_da6d0106_operator_call {
void ActorKnowledge_ClearDetectionState(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t BGSDebugBindings_lambda_da6d0106_operator_call(void* self, void* parameter0, char* arpKnowledge)
{
    char* v1 = *reinterpret_cast<char**>(arpKnowledge);
    ActorKnowledge_ClearDetectionState(v1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSDebugBindings_lambda_da6d0106_operator_call

// @f4 0x1413b9770  game/script/bindings/BGSDebugBindings.cpp:381
namespace ns_BGSDebugBindings_lambda_da6d0106_helper_func_cdecl {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

void ActorKnowledge_ClearDetectionState(unsigned __int64);

unsigned int BGSDebugBindings_lambda_da6d0106_helper_func_cdecl(void*, Arg1* arpKnowledge)
{
	ActorKnowledge_ClearDetectionState(arpKnowledge->u0);
	return BSContainer::Continue;
}
}   // namespace ns_BGSDebugBindings_lambda_da6d0106_helper_func_cdecl

// @f4 0x1413b97b0  game/script/bindings/BGSDebugBindings.cpp:385
namespace ns_BGSDebugBindings_lambda_92bab009_operator_call {

struct Target {
    char pad[0x20];
    RefBase ref;
    char pad2[0x300 - 0x20 - 16];
    void* handler;
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t* id, Target** out) throw();
void AIProcess_ForEachActorKnowledge_lambda_da6d0106(void* handler, void* arg) throw();

struct Visitor {
    void* arg;

    bool BGSDebugBindings_lambda_92bab009_operator_call(const uint32_t* id);
};

bool Visitor::BGSDebugBindings_lambda_92bab009_operator_call(const uint32_t* ahActor)
{
    Target* spactor = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ahActor, &spactor);
    Target* obj = spactor;
    if (obj) {
        if (obj->handler)
            AIProcess_ForEachActorKnowledge_lambda_da6d0106(obj->handler, arg);
        RefBase* r = &obj->ref;
        if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0)
            r->Destroy();
    }
    return true;
}
}   // namespace ns_BGSDebugBindings_lambda_92bab009_operator_call

// @f4 0x1413b9830  game/script/bindings/BGSDebugBindings.cpp:407
namespace ns_GameScript_st_Debug_EnableMenus {
namespace BSScript {
class IVirtualMachine;
struct StaticFunctionTag;
}

class UI
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8;
    uint64_t unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240;
    bool bMenusEnabled;   // 0x248
};
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;   // the menu system

namespace GameScript {

// src: STRING "EnableMenus" (native function of the script class Debug)
void EnableMenus(BSScript::IVirtualMachine*, unsigned int, BSScript::StaticFunctionTag*, bool arg1)
{
    BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->bMenusEnabled = arg1;
}

}
}   // namespace ns_GameScript_st_Debug_EnableMenus

// @f4 0x1413b9850  game/script/bindings/BGSDebugBindings.cpp:421
namespace ns_GameScript_st_Debug_GetConfigName {
char* BGSVersion_GetConfigName();
void BSFixedString_ctor_char(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* GameScript_st_Debug_GetConfigName(char* arg0)
{
    char* result1 = BGSVersion_GetConfigName();
    BSFixedString_ctor_char(arg0, result1);
    return arg0;
}
}   // namespace ns_GameScript_st_Debug_GetConfigName

// @f4 0x1413b9880  game/script/bindings/BGSDebugBindings.cpp:437
namespace ns_GameScript_st_Debug_GetPlatformName {
char* BGSVersion_GetTargetFileName();
void BSFixedString_ctor_char(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* GameScript_st_Debug_GetPlatformName(char* arg0)
{
    char* result1 = BGSVersion_GetTargetFileName();
    BSFixedString_ctor_char(arg0, result1);
    return arg0;
}
}   // namespace ns_GameScript_st_Debug_GetPlatformName

// @f4 0x1413b98b0  game/script/bindings/BGSDebugBindings.cpp:453
namespace ns_GameScript_st_Debug_GetVersionNumber {
char* BGSVersion_GetVersionNumber();
void BSFixedString_ctor_char(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* GameScript_st_Debug_GetVersionNumber(char* arg0)
{
    char* result1 = BGSVersion_GetVersionNumber();
    BSFixedString_ctor_char(arg0, result1);
    return arg0;
}
}   // namespace ns_GameScript_st_Debug_GetVersionNumber

// @f4 0x1413b98e0  game/script/bindings/BGSDebugBindings.cpp:469
namespace ns_GameScript_st_Debug_MessageBox {
extern void* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;

void MessageMenuManager_CreateOKMessage(void*, const char*, void*, int, uint32_t, uint8_t);
void* BSFixedString_QString(void*);

void GameScript_st_Debug_MessageBox(void*, void*, void*, void* arg1)
{
    MessageMenuManager_CreateOKMessage(BSTSingletonSDMBase_pinstanceS_MessageMenuManager, "DEBUG", BSFixedString_QString(arg1), 0, WARN_SCRIPTS, 0);
}
}   // namespace ns_GameScript_st_Debug_MessageBox

// @f4 0x1413b9920  game/script/bindings/BGSDebugBindings.cpp:491
namespace ns_GameScript_st_Debug_Notification {
void SendHUDMessage_ShowHUDMessage(void*, int, bool, bool);
void* BSFixedString_QString(void*);
uint32_t BSFixedString_QLength(void*);

void GameScript_st_Debug_Notification(void*, void*, void*, void* arg1)
{
    if (BSFixedString_QLength(arg1) != 0) {
        SendHUDMessage_ShowHUDMessage(BSFixedString_QString(arg1), 0, true, true);
    }
}
}   // namespace ns_GameScript_st_Debug_Notification

// @f4 0x1413b9960  game/script/bindings/BGSDebugBindings.cpp:508
namespace ns_GameScript_st_Debug_OpenUserLog {
namespace BSScript {
class IVirtualMachine;
struct StaticFunctionTag;
}

class GameVM
{
public:
    bool OpenUserLog(const BSFixedString& arLogName);
};
extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;   // the script virtual machine of the game

namespace GameScript {

// src: STRING "OpenUserLog" (native function of the script class Debug)
bool OpenUserLog(BSScript::IVirtualMachine*, unsigned int, BSScript::StaticFunctionTag*, const BSFixedString& arg1)
{
    return BSTSingletonSDMBase_pinstanceS_GameVM->OpenUserLog(arg1);
}

}
}   // namespace ns_GameScript_st_Debug_OpenUserLog

// @f4 0x1413b9980  game/script/bindings/BGSDebugBindings.cpp:523
namespace ns_GameScript_st_Debug_QuitGame {
namespace BSScript {
class IVirtualMachine;
struct StaticFunctionTag;
}

extern Main* appMain;   // the main program object

namespace GameScript {

// src: STRING "QuitGame" (native function of the script class Debug)
void QuitGame(BSScript::IVirtualMachine*, unsigned int, BSScript::StaticFunctionTag*)
{
    appMain->bQuitGame = true;
}

}
}   // namespace ns_GameScript_st_Debug_QuitGame

// @f4 0x1413b99a0  game/script/bindings/BGSDebugBindings.cpp:536
namespace ns_GameScript_st_Debug_SetGodMode {
class PlayerCharacter { public: static void SetGodMode(bool); };

void GameScript_st_Debug_SetGodMode(void*, void*, void*, bool arg1)
{
    PlayerCharacter::SetGodMode(arg1);
}
}   // namespace ns_GameScript_st_Debug_SetGodMode

// @f4 0x1413b9b80  game/script/bindings/BGSDebugBindings.cpp:588
namespace ns_GameScript_st_Debug_StartStackProfiling {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
extern char str_Script_profiling_is_disabled_profiling_r;
extern void* BSTSingletonSDMBase_pinstanceS_GameVM;

void* GameVM_GetProfiler(void* object);
void GameScript_Profiler_RegisterStackForProfile(void* object, uint32_t stackId);
void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    const char* lambda;
    void* cachedMessage;
};

void GameScript_st_Debug_StartStackProfiling(void* apVM, uint32_t auiStackID, void* base)
{
    void* gameVM = GameVM_GetProfiler(BSTSingletonSDMBase_pinstanceS_GameVM);
    if (gameVM != 0) {
        GameScript_Profiler_RegisterStackForProfile(gameVM, auiStackID);
    } else {
        CachedErrorMessageImpl message;
        BSScript_ICachedErrorMessage_ctor(&message);
        message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        message.lambda = &str_Script_profiling_is_disabled_profiling_r;
        BSFixedString_ctor(&message.cachedMessage);

        void** vmVtable = *(void***)apVM;
        typedef void (*ReportFn)(void*, void*, uint32_t, uint32_t);
        ReportFn report = (ReportFn)vmVtable[0x1e0 / 8];
        report(apVM, &message, auiStackID, 1);

        BSFixedString_dtor(&message.cachedMessage);
        BSScript_ICachedErrorMessage_dtor(&message);
    }
}
}   // namespace ns_GameScript_st_Debug_StartStackProfiling

// @f4 0x1413b9c20  game/script/bindings/BGSDebugBindings.cpp:606
namespace ns_GameScript_st_Debug_StartStackRootProfiling {
// GameScript::`anonymous namespace'::st_Debug_StartStackRootProfiling  // src: PDB 1.10.155

struct BSIntrusiveRefCounted  // src: PDB 1.10.155
{
    virtual ~BSIntrusiveRefCounted() {}
    long refCount;
};

struct ObjectTypeInfo : BSIntrusiveRefCounted  // src: PDB 1.10.155
{
    char pad10[0x30];
    unsigned int eLinkedValid;
};

struct SmartTypePtr  // src: PDB 1.10.155
{
    ObjectTypeInfo* pPtr;
};

struct IObjectHandlePolicy;  // src: PDB 1.10.155

struct IObjectHandlePolicyVtbl  // src: PDB 1.10.155
{
    char pad0[0x30];
    unsigned __int64 (__fastcall *EmptyHandle)(IObjectHandlePolicy* self);
};

struct IObjectHandlePolicy  // src: PDB 1.10.155
{
    IObjectHandlePolicyVtbl* vftable;
};

struct IVirtualMachine;  // src: PDB 1.10.155

enum ErrorSeverity : unsigned int  // src: PDB 1.10.155
{
    ERR_WARNING = 1,
    ERR_ERROR = 2,
};

struct ICachedErrorMessage;  // src: PDB 1.10.155

struct IVirtualMachineVtbl  // src: PDB 1.10.155
{
    char pad0[0x40];
    bool (__fastcall *GetScriptObjectType)(IVirtualMachine* self, const BSFixedString* name, SmartTypePtr* out);
    char pad48[0x150];
    IObjectHandlePolicy* (__fastcall *GetObjectHandlePolicy)(IVirtualMachine* self);
    char pad198[0x40];
    void (__fastcall *PostCachedErrorToLogger)(IVirtualMachine* self, const void* msg, unsigned int stackID, ErrorSeverity severity);
};

struct IVirtualMachine  // src: PDB 1.10.155
{
    IVirtualMachineVtbl* vftable;
};

// BSScript::ICachedErrorMessage / CachedErrorMessageImpl: vftable, Message, sCachedValue.  // src: PDB 1.10.155
struct CachedErrorMessage
{
    const void* vftable;
    const void* Message;
    BSFixedString sCachedValue;
};

struct Profiler;  // src: PDB 1.10.155

struct StartRootFunctor  // src: PDB 1.10.155
{
    const BSFixedString* arg1;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_GameVM;
extern const unsigned char BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern const char str_Script_profiling_is_disabled_profiling_r[];
extern const unsigned char BSScript_Internal_CachedErrorMessageImpl_lambda_32cb6b89_vftable[];

extern "C" {
    Profiler* GameVM_GetProfiler(unsigned __int64 instance);
    void GameScript_Profiler_RegisterStackRootForProfile(Profiler* profiler, const BSFixedString* name, unsigned __int64 handle);
    unsigned __int64 BSScript_Object_GetHandle(const void* object);
    void BSScript_IVirtualMachine_PostErrorToLogger_lambda_68a6c319(IVirtualMachine* vm, const StartRootFunctor* functor, unsigned int stackID, ErrorSeverity severity);
    void BSFixedString_ctor(BSFixedString* self);
    void BSFixedString_dtor(BSFixedString* self);
    void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* self);
    void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* self);
}

void GameScript_st_Debug_StartStackRootProfiling(IVirtualMachine* apVM, unsigned int auiStackID, void* formal,
                   const BSFixedString* arg1, const void* arg2)
{
    SmartTypePtr pobjType;
    StartRootFunctor functor;
    const BSFixedString* messageArg;
    CachedErrorMessage typeError;
    const BSFixedString** typeMessage;
    CachedErrorMessage disabledError;
    const char* disabledText;
    Profiler* profiler;

    profiler = GameVM_GetProfiler(BSTSingletonSDMBase_pinstanceS_GameVM);
    if (profiler != nullptr)
    {
        pobjType.pPtr = nullptr;
        if (apVM->vftable->GetScriptObjectType(apVM, arg1, &pobjType) && pobjType.pPtr != nullptr)
        {
            if ((pobjType.pPtr->eLinkedValid & 3) == 3)
            {
                unsigned __int64 handle;
                if (arg2 != nullptr)
                {
                    handle = BSScript_Object_GetHandle(arg2);
                }
                else
                {
                    IObjectHandlePolicy* policy = apVM->vftable->GetObjectHandlePolicy(apVM);
                    handle = policy->vftable->EmptyHandle(policy);
                }
                GameScript_Profiler_RegisterStackRootForProfile(profiler, arg1, handle);
            }
            else
            {
                functor.arg1 = arg1;
                BSScript_IVirtualMachine_PostErrorToLogger_lambda_68a6c319(apVM, &functor, auiStackID, ERR_ERROR);
            }
        }
        else
        {
            messageArg = arg1;
            BSScript_ICachedErrorMessage_ctor(&typeError);
            typeError.vftable = BSScript_Internal_CachedErrorMessageImpl_lambda_32cb6b89_vftable;
            typeMessage = &messageArg;
            typeError.Message = typeMessage;
            BSFixedString_ctor(&typeError.sCachedValue);
            apVM->vftable->PostCachedErrorToLogger(apVM, &typeError, auiStackID, ERR_ERROR);
            BSFixedString_dtor(&typeError.sCachedValue);
            BSScript_ICachedErrorMessage_dtor(&typeError);
        }

        ObjectTypeInfo* pPtr = pobjType.pPtr;
        if (pPtr != nullptr && _InterlockedDecrement(&pPtr->refCount) == 0)
        {
            delete pPtr;
        }
    }
    else
    {
        BSScript_ICachedErrorMessage_ctor(&disabledError);
        disabledError.vftable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        disabledText = str_Script_profiling_is_disabled_profiling_r;
        disabledError.Message = disabledText;
        BSFixedString_ctor(&disabledError.sCachedValue);
        apVM->vftable->PostCachedErrorToLogger(apVM, &disabledError, auiStackID, ERR_WARNING);
        BSFixedString_dtor(&disabledError.sCachedValue);
        BSScript_ICachedErrorMessage_dtor(&disabledError);
    }
}
}   // namespace ns_GameScript_st_Debug_StartStackRootProfiling

// @f4 0x1413b9df0  game/script/bindings/BGSDebugBindings.cpp:627
namespace ns_BGSDebugBindings_lambda_68a6c319_operator_call {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);

    const char* data;
};

struct LocalString
{
    char buffer[0x400];
    char* text;
    uint32_t length;

    LocalString() : text(0), length(0) {}
    const char* c_str() const { return text ? text : ""; }
};

extern const char str_Script_s_is_not_valid_ignoring_profiling[];

void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(LocalString* string, const char* format, ...);
const char* BSFixedString_QString(void* name);

void BGSDebugBindings_lambda_68a6c319_operator_call(void** name, BSFixedString* arError)
{
    LocalString buffer;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, str_Script_s_is_not_valid_ignoring_profiling, BSFixedString_QString(*name));
    *arError = buffer.c_str();
}
}   // namespace ns_BGSDebugBindings_lambda_68a6c319_operator_call

// @f4 0x1413b9e70  game/script/bindings/BGSDebugBindings.cpp:637
namespace ns_BGSDebugBindings_lambda_32cb6b89_operator_call {
extern char str_empty[];
extern char str_Script_s_does_not_exist_ignoring_profili[];
struct Buffer {
    char data[0x400];
    char* text;       // 400
    uint32_t length;  // 408
};
const char* BSFixedString_QString(void* name);
void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(Buffer* buffer, const char* format, ...);
void BSFixedString_operator_shl(void* message, const char* text);

// Formats the heading (format at 0x14307efd0) for the name into a buffer and copies its text (empty when none) into the message.
void BGSDebugBindings_lambda_32cb6b89_operator_call(void** name, void* arError)
{
    Buffer buffer;
    buffer.text = 0;
    buffer.length = 0;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, str_Script_s_does_not_exist_ignoring_profili, BSFixedString_QString(*name));
    BSFixedString_operator_shl(arError, buffer.text ? buffer.text : str_empty);
}
}   // namespace ns_BGSDebugBindings_lambda_32cb6b89_operator_call

// @f4 0x1413b9fa0  game/script/bindings/BGSDebugBindings.cpp:673
namespace ns_GameScript_st_Debug_StopStackProfiling {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
extern char str_Script_profiling_is_disabled_profiling_r;
extern void* BSTSingletonSDMBase_pinstanceS_GameVM;

void* GameVM_GetProfiler(void* object);
void GameScript_Profiler_UnregisterStackForProfile(void* object, uint32_t stackId);
void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    const char* lambda;
    void* cachedMessage;
};

void GameScript_st_Debug_StopStackProfiling(void* apVM, uint32_t auiStackID, void* base)
{
    void* gameVM = GameVM_GetProfiler(BSTSingletonSDMBase_pinstanceS_GameVM);
    if (gameVM != 0) {
        GameScript_Profiler_UnregisterStackForProfile(gameVM, auiStackID);
    } else {
        CachedErrorMessageImpl message;
        BSScript_ICachedErrorMessage_ctor(&message);
        message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        message.lambda = &str_Script_profiling_is_disabled_profiling_r;
        BSFixedString_ctor(&message.cachedMessage);

        void** vmVtable = *(void***)apVM;
        typedef void (*ReportFn)(void*, void*, uint32_t, uint32_t);
        ReportFn report = (ReportFn)vmVtable[0x1e0 / 8];
        report(apVM, &message, auiStackID, 1);

        BSFixedString_dtor(&message.cachedMessage);
        BSScript_ICachedErrorMessage_dtor(&message);
    }
}
}   // namespace ns_GameScript_st_Debug_StopStackProfiling

// @f4 0x1413ba040  game/script/bindings/BGSDebugBindings.cpp:691
namespace ns_GameScript_st_Debug_StopStackRootProfiling {
struct IVirtualMachine;
struct IObjectHandlePolicy;

struct IVirtualMachine
{
    virtual void vf0();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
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
    virtual void vf22();
    virtual void vf23();
    virtual void CreateStruct();
    virtual void vf25();
    virtual void vf26();
    virtual void BindNativeMethod();
    virtual void vf28();
    virtual void vf29();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void vf37();
    virtual void vf38();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void vf45();
    virtual void vf46();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual IObjectHandlePolicy* vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void* vf60(void*, int, int);
};

struct IObjectHandlePolicy
{
    virtual void vf0();
    virtual void HandleIsType();
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void* EmptyHandle();
};

struct StackObj20
{
    void* m0; // +0x0
    const char* m8; // +0x8
};

extern unsigned char BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_GameVM;
void* GameScript_Profiler_UnregisterStackRootForProfile(void*, void*, void*);
void* GameVM_GetProfiler(void*, int, void*);
void* BSFixedString_ctor(void*);
void* BSFixedString_dtor(void*);
void* BSScript_Object_GetHandle(void*);
void* BSScript_ICachedErrorMessage_ctor(void*);
void* BSScript_ICachedErrorMessage_dtor(void*);

void GameScript_st_Debug_StopStackRootProfiling(IVirtualMachine* apVM, int auiStackID, void* apArg3, void* arg1, void* arg2)
{
    StackObj20 tmp;
    unsigned char tmp2[16];
    void* result = GameVM_GetProfiler(BSTSingletonSDMBase_pinstanceS_GameVM, auiStackID, apArg3);
    if (result != 0)
    {
        if (arg2 != 0)
        {
            void* result2 = BSScript_Object_GetHandle(arg2);
            GameScript_Profiler_UnregisterStackRootForProfile(result, arg1, result2);
            return;
        }
        IObjectHandlePolicy* result4 = apVM->vf51();
        void* result5 = result4->EmptyHandle();
        GameScript_Profiler_UnregisterStackRootForProfile(result, arg1, result5);
    }
    else
    {
        BSScript_ICachedErrorMessage_ctor(&tmp);
        tmp.m0 = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        tmp.m8 = "Script profiling is disabled - profiling request ignored";
        BSFixedString_ctor(tmp2);
        apVM->vf60(&tmp, auiStackID, 1);
        BSFixedString_dtor(tmp2);
        BSScript_ICachedErrorMessage_dtor(&tmp);
    }
}
}   // namespace ns_GameScript_st_Debug_StopStackRootProfiling

// @f4 0x1413ba130  game/script/bindings/BGSDebugBindings.cpp:715
namespace ns_GameScript_st_Debug_Trace {
// Papyrus Debug.Trace native (name is context only). Severity 0 to 2 goes to the VM trace log;
// anything higher reports an out-of-range error through the VM first.

extern char bVMEnableTrace_uValue_str;        // trace enable flag
extern void *BSTSingletonSDMBase_pinstanceS_GameVM;       // VM singleton pointer
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;        // error message vtable

struct CachedErrorMessage {
    void *vtable;                 // +0x00
    char *message;                // +0x08
};

struct StringTemporary {
    void *field_00;
};

typedef void (*LogErrorFunction)(void *virtualMachine, CachedErrorMessage *message, uint32_t stackId, uint32_t category);

int BSsprintf_char_uint64(char *buffer, size_t size, const char *format, ...);
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage *object);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage *object);
void BSFixedString_ctor(StringTemporary *string);
void BSFixedString_dtor(StringTemporary *string);
const char *BSFixedString_QString(const void *text);
void GameVM_LogMessage(void *virtualMachine, const char *message, uint32_t severity);

void GameScript_st_Debug_Trace(void *apVM, uint32_t auiStackID, void *unused, const void *arg1, uint32_t arg2)
{
    if (bVMEnableTrace_uValue_str != 0) {
        if (arg2 >= 3) {
            char sbuffer[0x80];
            BSsprintf_char_uint64(sbuffer, 0x80, "Trace error severity is out of range: %u", arg2);
            CachedErrorMessage errorMessage;
            BSScript_ICachedErrorMessage_ctor(&errorMessage);
            errorMessage.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;
            errorMessage.message = sbuffer;
            StringTemporary messageName;
            BSFixedString_ctor(&messageName);
            void **vtable = *reinterpret_cast<void ***>(apVM);
            reinterpret_cast<LogErrorFunction>(vtable[60])(apVM, &errorMessage, auiStackID, 2);
            BSFixedString_dtor(&messageName);
            BSScript_ICachedErrorMessage_dtor(&errorMessage);
        } else {
            const char *message = BSFixedString_QString(arg1);
            GameVM_LogMessage(BSTSingletonSDMBase_pinstanceS_GameVM, message, arg2);
        }
    }
}
}   // namespace ns_GameScript_st_Debug_Trace

// @f4 0x1413ba220  game/script/bindings/BGSDebugBindings.cpp:742
namespace ns_GameScript_st_Debug_TraceFunction {
extern char bVMEnableTrace_uValue_str;
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;
extern void* BSTSingletonSDMBase_pinstanceS_GameVM;

struct CachedErrorMessage {
    void* vtable;
    char* text;
};

struct StaticFunctionTag;

struct IVirtualMachine {
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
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
    virtual void Slot22();
    virtual void Slot23();
    virtual void CreateStruct();
    virtual void Slot25();
    virtual void Slot26();
    virtual void BindNativeMethod();
    virtual void Slot28();
    virtual void Slot29();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot37();
    virtual void Slot38();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot45();
    virtual void Slot46();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void TraceStack(const CachedErrorMessage& message, unsigned int stackId, int severity);
};

int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);
void BSFixedString_ctor(BSFixedString* temp);
void BSFixedString_dtor(BSFixedString* temp);
const char* BSFixedString_QString(const BSFixedString* text);
void GameVM_LogMessage(void* gameVM, const char* text, unsigned int severity);
void GameVM_DumpStackFrameToLog(void* gameVM, unsigned int stackId, int flag);

// Papyrus native body: traces a message through the game VM, or traces a range error when the severity is 3 or more.
void GameScript_st_Debug_TraceFunction(IVirtualMachine* apVM, unsigned int auiStackID, StaticFunctionTag* tag, const BSFixedString* arg1, unsigned int arg2)
{
    if (bVMEnableTrace_uValue_str != 0) {
        if (arg2 >= 3) {
            char sbuffer[0x80];
            BSsprintf_char_uint64(sbuffer, 0x80, "Trace error severity is out of range: %u", arg2);
            CachedErrorMessage message;
            BSScript_ICachedErrorMessage_ctor(&message);
            message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;
            message.text = sbuffer;
            BSFixedString temp;
            BSFixedString_ctor(&temp);
            apVM->TraceStack(message, auiStackID, 2);
            BSFixedString_dtor(&temp);
            BSScript_ICachedErrorMessage_dtor(&message);
        } else {
            const char* plainText = BSFixedString_QString(arg1);
            GameVM_LogMessage(BSTSingletonSDMBase_pinstanceS_GameVM, plainText, arg2);
            GameVM_DumpStackFrameToLog(BSTSingletonSDMBase_pinstanceS_GameVM, auiStackID, 1);
        }
    }
}
}   // namespace ns_GameScript_st_Debug_TraceFunction

// @f4 0x1413ba320  game/script/bindings/BGSDebugBindings.cpp:772
namespace ns_GameScript_st_Debug_TraceStack {
struct IVirtualMachine;

struct IVirtualMachine
{
    virtual void vf0();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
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
    virtual void vf22();
    virtual void vf23();
    virtual void CreateStruct();
    virtual void vf25();
    virtual void vf26();
    virtual void BindNativeMethod();
    virtual void vf28();
    virtual void vf29();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void vf37();
    virtual void vf38();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void vf45();
    virtual void vf46();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void* vf60(void*, int, uint32_t);
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern unsigned char BSScript_Internal_CachedErrorMessageImpl_char_vftable_2[];
extern unsigned char bVMEnableTrace_uValue_str;
void* BSsprintf_char_uint64(void*, int, const char*, uint32_t);
void* BSFixedString_ctor(void*);
void* BSFixedString_dtor(void*);
void* BSFixedString_QString(void*, int, void*, void*);
void* BSScript_ICachedErrorMessage_ctor(void*);
void* BSScript_ICachedErrorMessage_dtor(void*);

void GameScript_st_Debug_TraceStack(IVirtualMachine* apVM, int auiStackID, void* apArg3, void* arg1, uint32_t arg2)
{
    unsigned char sbuffer[128];
    StackObj20 tmp2;
    unsigned char tmp3[16];
    if (bVMEnableTrace_uValue_str != 0)
    {
        if (arg2 >= 3)
        {
            BSsprintf_char_uint64(sbuffer, 0x80, "Trace error severity is out of range: %u", arg2);
            BSScript_ICachedErrorMessage_ctor(&tmp2);
            tmp2.m0 = BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;
            tmp2.m8 = sbuffer;
            BSFixedString_ctor(tmp3);
            apVM->vf60(&tmp2, auiStackID, 2);
            BSFixedString_dtor(tmp3);
            BSScript_ICachedErrorMessage_dtor(&tmp2);
            return;
        }
        void* result7 = BSFixedString_QString(arg1, auiStackID, apArg3, arg1);
        BSScript_ICachedErrorMessage_ctor(&tmp2);
        tmp2.m8 = result7;
        tmp2.m0 = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        BSFixedString_ctor(tmp3);
        apVM->vf60(&tmp2, auiStackID, arg2);
        BSFixedString_dtor(tmp3);
        BSScript_ICachedErrorMessage_dtor(&tmp2);
    }
}
}   // namespace ns_GameScript_st_Debug_TraceStack

// @f4 0x1413ba570  game/script/bindings/BGSDebugBindings.cpp:842
namespace ns_GameScript_BindDebugToScript {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised
extern __declspec(thread) int32_t etMemContextS; // allocation context of the current thread

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateScriptMemory(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Saves the thread's allocation context on entry and puts it back on exit.
struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

// Type descriptor of a script value: a primitive kind, or a pointer to a complex type.
struct ScriptType
{
    enum Kind
    {
        kNone = 0,
        kString = 2,
        kInteger = 3,
        kFloat = 4,
        kBoolean = 5
    };

    struct Primitive
    {
        uint32_t kind;
        uint32_t detail;
    };

    union
    {
        uint64_t encoding;
        Primitive primitive;
    };

    explicit ScriptType(Kind kind) : encoding(0) { primitive.kind = kind; }
    ScriptType& operator=(const ScriptType& other)
    {
        encoding = other.encoding;
        return *this;
    }
};

struct ScriptParameter
{
    const char* name;
    ScriptType type;
};

typedef void (*NativeCallback)();

// Layout of BSScript::NF_util::NativeFunctionBase followed by the callback of the NativeFunction classes.
struct NativeFunction
{
    const void* dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    ScriptParameter* parameters;
    uint16_t parameterCount;
    uint16_t parameterCapacity;
    uint32_t parameterFlags;
    bool isStatic;
    bool isCallableFromTasklets;
    bool isLatent;
    uint32_t userFlags;
    const char* documentation;
    NativeCallback callback;
};

struct IVirtualMachine
{
    virtual void Method00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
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
    virtual void Method22();
    virtual void Method23();
    virtual void CreateStruct();
    virtual void Method25();
    virtual void Method26();
    virtual void BindNativeMethod(NativeFunction* function);
    virtual void Method28();
    virtual void SetCallableFromTasklets(const char* scriptClass, const char* name, bool callable);
};

// Dispatch tables of the BSScript native function classes used by the Debug script.
extern const void* const BSScript_NativeFunction0_BSScript_StaticFunctionTag_void_vftable[]; // NativeFunction0<StaticFunctionTag, void>
extern const void* const BSScript_NativeFunction1_vftable_StaticFunctionTag_BSFixedString[]; // NativeFunction1<StaticFunctionTag, void, const BSFixedString&>
extern const void* const BSScript_NativeFunction1_vftable_bool_BSFixedString[]; // NativeFunction1<StaticFunctionTag, bool, const BSFixedString&>
extern const void* const BSScript_NativeLatentFunction1_vftable_StaticFunctionTag_float_BSFixedString[]; // NativeLatentFunction1<StaticFunctionTag, float, const BSFixedString&>
extern const void* const BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_bool_vftable[]; // NativeFunction1<StaticFunctionTag, void, bool>
extern const void* const BSScript_NativeFunction0_vftable[]; // NativeFunction0<StaticFunctionTag, BSFixedString>
extern const void* const BSScript_NativeFunction2_vftable_StaticFunctionTag_BSFixedString_uint[]; // NativeFunction2<StaticFunctionTag, void, const BSFixedString&, unsigned int>
extern const void* const BSScript_NativeFunction3_vftable_uint[]; // NativeFunction3<StaticFunctionTag, bool, const BSFixedString&, const BSFixedString&, unsigned int>

NativeFunction* BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunction* function, const char* name, const char* scriptClass, bool isStatic,
                              uint32_t parameterCount);

// Out-of-line constructors of the functions whose parameter is a script object type.
NativeFunction* BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_TESQuest_ctor(NativeFunction* function, const char* name, const char* scriptClass,
                              NativeCallback callback, IVirtualMachine*& machine);
NativeFunction* BSScript_NativeFunction1_ctor_StaticFunctionTag_Object(NativeFunction* function, const char* name, const char* scriptClass,
                              NativeCallback callback, IVirtualMachine*& machine);
NativeFunction* BSScript_NativeFunction1_ctor_StaticFunctionTag_TESObjectREFR(NativeFunction* function, const char* name, const char* scriptClass,
                              NativeCallback callback, IVirtualMachine*& machine);
NativeFunction* BSScript_NativeFunction2_ctor_StaticFunctionTag_Object(NativeFunction* function, const char* name, const char* scriptClass,
                              NativeCallback callback, IVirtualMachine*& machine);

// Native implementations of the Debug script functions.
void GameScript_st_Debug_CenterOnCell();
void GameScript_latentST_Debug_CenterOnCellAndWait();
void GameScript_latentST_Debug_PlayerMoveToAndWait();
void GameScript_st_Debug_CloseUserLog();
void GameScript_st_Debug_DumpAliasData();
void GameScript_st_Debug_DumpEventRegistrations();
void GameScript_st_Debug_EnableAI();
void GameScript_st_Debug_EnableCollisions();
void GameScript_st_Debug_EnableDetection();
void GameScript_st_Debug_EnableMenus();
void GameScript_st_Debug_GetConfigName();
void GameScript_st_Debug_GetPlatformName();
void GameScript_st_Debug_GetVersionNumber();
void GameScript_st_Debug_MessageBox();
void GameScript_st_Debug_Notification();
void GameScript_st_Debug_OpenUserLog();
void GameScript_st_Debug_QuitGame();
void GameScript_st_Debug_SetGodMode();
void GameScript_BindDebugToScript_st_Debug_ShowRefPosition_Debug_ShowRefPosition();
void GameScript_st_Debug_StartScriptProfiling();
void GameScript_st_Debug_StartStackProfiling();
void GameScript_st_Debug_StartStackRootProfiling();
void GameScript_st_Debug_StopScriptProfiling();
void GameScript_st_Debug_StopStackProfiling();
void GameScript_st_Debug_StopStackRootProfiling();
void GameScript_st_Debug_Trace();
void GameScript_st_Debug_TraceFunction();
void GameScript_st_Debug_TraceStack();
void GameScript_st_Debug_TraceUser();

inline NativeFunction* ConstructFunction0(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, name, scriptClass, true, 0);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    context.Leave();
    return function;
}

inline NativeFunction* ConstructFunction1(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, name, scriptClass, true, 1);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    context.Leave();
    return function;
}

inline NativeFunction* ConstructLatentFunction1(NativeFunction* function, const char* name, const char* scriptClass,
                                                NativeCallback callback, const void* baseDispatch,
                                                const void* dispatch, ScriptType::Kind result, ScriptType::Kind first)
{
    ConstructFunction1(function, name, scriptClass, callback, baseDispatch, ScriptType::kBoolean, first);
    function->dispatch = dispatch;
    function->returnType = ScriptType(result);
    function->isLatent = true;
    return function;
}

inline NativeFunction* ConstructFunction2(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first, ScriptType::Kind second)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, name, scriptClass, true, 2);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    function->parameters[1].type = ScriptType(second);
    context.Leave();
    return function;
}

inline NativeFunction* ConstructFunction3(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first, ScriptType::Kind second, ScriptType::Kind third)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, name, scriptClass, true, 3);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    function->parameters[1].type = ScriptType(second);
    function->parameters[2].type = ScriptType(third);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction0(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction0(function, name, scriptClass, callback, dispatch, result) : 0;
}

inline NativeFunction* NewFunction1(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction1(function, name, scriptClass, callback, dispatch, result, first) : 0;
}

inline NativeFunction* NewLatentFunction1(const char* name, const char* scriptClass, NativeCallback callback,
                                          const void* baseDispatch, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function
        ? ConstructLatentFunction1(function, name, scriptClass, callback, baseDispatch, dispatch, result, first)
        : 0;
}

inline NativeFunction* NewFunction2(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first,
                                    ScriptType::Kind second)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction2(function, name, scriptClass, callback, dispatch, result, first, second) : 0;
}

inline NativeFunction* NewFunction3(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first,
                                    ScriptType::Kind second, ScriptType::Kind third)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function
        ? ConstructFunction3(function, name, scriptClass, callback, dispatch, result, first, second, third)
        : 0;
}

typedef NativeFunction* (*ObjectFunctionConstructor)(NativeFunction* function, const char* name,
                                                     const char* scriptClass, NativeCallback callback,
                                                     IVirtualMachine*& machine);

inline NativeFunction* NewObjectFunction(ObjectFunctionConstructor construct, const char* name,
                                         const char* scriptClass, NativeCallback callback, IVirtualMachine*& machine)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? construct(function, name, scriptClass, callback, machine) : 0;
}

// Registers the native functions of the Debug script with the virtual machine.
void GameScript_BindDebugToScript(IVirtualMachine*& apVM)
{
    AllocationContext context;
    context.Enter(0x17);

    apVM->BindNativeMethod(NewFunction1("CenterOnCell", "Debug", GameScript_st_Debug_CenterOnCell, BSScript_NativeFunction1_vftable_StaticFunctionTag_BSFixedString,
                                           ScriptType::kNone, ScriptType::kString));
    apVM->BindNativeMethod(NewLatentFunction1("CenterOnCellAndWait", "Debug", GameScript_latentST_Debug_CenterOnCellAndWait, BSScript_NativeFunction1_vftable_bool_BSFixedString,
                                                 BSScript_NativeLatentFunction1_vftable_StaticFunctionTag_float_BSFixedString, ScriptType::kFloat, ScriptType::kString));
    apVM->BindNativeMethod(NewLatentFunction1("PlayerMoveToAndWait", "Debug", GameScript_latentST_Debug_PlayerMoveToAndWait, BSScript_NativeFunction1_vftable_bool_BSFixedString,
                                                 BSScript_NativeLatentFunction1_vftable_StaticFunctionTag_float_BSFixedString, ScriptType::kFloat, ScriptType::kString));
    apVM->BindNativeMethod(NewFunction1("CloseUserLog", "Debug", GameScript_st_Debug_CloseUserLog, BSScript_NativeFunction1_vftable_StaticFunctionTag_BSFixedString,
                                           ScriptType::kNone, ScriptType::kString));
    apVM->SetCallableFromTasklets("Debug", "CloseUserLog", true);
    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_TESQuest_ctor, "DumpAliasData", "Debug", GameScript_st_Debug_DumpAliasData, apVM));
    apVM->SetCallableFromTasklets("Debug", "DumpAliasData", true);
    apVM->BindNativeMethod(
        NewObjectFunction(BSScript_NativeFunction1_ctor_StaticFunctionTag_Object, "DumpEventRegistrations", "Debug", GameScript_st_Debug_DumpEventRegistrations, apVM));
    apVM->SetCallableFromTasklets("Debug", "DumpEventRegistrations", true);
    apVM->BindNativeMethod(NewFunction1("EnableAI", "Debug", GameScript_st_Debug_EnableAI, BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_bool_vftable, ScriptType::kNone,
                                           ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction1("EnableCollisions", "Debug", GameScript_st_Debug_EnableCollisions, BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_bool_vftable,
                                           ScriptType::kNone, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction1("EnableDetection", "Debug", GameScript_st_Debug_EnableDetection, BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_bool_vftable,
                                           ScriptType::kNone, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction1("EnableMenus", "Debug", GameScript_st_Debug_EnableMenus, BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_bool_vftable,
                                           ScriptType::kNone, ScriptType::kBoolean));
    apVM->BindNativeMethod(
        NewFunction0("GetConfigName", "Debug", GameScript_st_Debug_GetConfigName, BSScript_NativeFunction0_vftable, ScriptType::kString));
    apVM->SetCallableFromTasklets("Debug", "GetConfigName", true);
    apVM->BindNativeMethod(
        NewFunction0("GetPlatformName", "Debug", GameScript_st_Debug_GetPlatformName, BSScript_NativeFunction0_vftable, ScriptType::kString));
    apVM->SetCallableFromTasklets("Debug", "GetPlatformName", true);
    apVM->BindNativeMethod(
        NewFunction0("GetVersionNumber", "Debug", GameScript_st_Debug_GetVersionNumber, BSScript_NativeFunction0_vftable, ScriptType::kString));
    apVM->SetCallableFromTasklets("Debug", "GetVersionNumber", true);
    apVM->BindNativeMethod(NewFunction1("MessageBox", "Debug", GameScript_st_Debug_MessageBox, BSScript_NativeFunction1_vftable_StaticFunctionTag_BSFixedString, ScriptType::kNone,
                                           ScriptType::kString));
    apVM->BindNativeMethod(NewFunction1("Notification", "Debug", GameScript_st_Debug_Notification, BSScript_NativeFunction1_vftable_StaticFunctionTag_BSFixedString,
                                           ScriptType::kNone, ScriptType::kString));
    apVM->BindNativeMethod(NewFunction1("OpenUserLog", "Debug", GameScript_st_Debug_OpenUserLog, BSScript_NativeFunction1_vftable_bool_BSFixedString,
                                           ScriptType::kBoolean, ScriptType::kString));
    apVM->SetCallableFromTasklets("Debug", "OpenUserLog", true);
    apVM->BindNativeMethod(NewFunction0("QuitGame", "Debug", GameScript_st_Debug_QuitGame, BSScript_NativeFunction0_BSScript_StaticFunctionTag_void_vftable, ScriptType::kNone));
    apVM->BindNativeMethod(NewFunction1("SetGodMode", "Debug", GameScript_st_Debug_SetGodMode, BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_bool_vftable, ScriptType::kNone,
                                           ScriptType::kBoolean));
    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_ctor_StaticFunctionTag_TESObjectREFR, "ShowRefPosition", "Debug", GameScript_BindDebugToScript_st_Debug_ShowRefPosition_Debug_ShowRefPosition, apVM));
    apVM->BindNativeMethod(NewFunction1("StartScriptProfiling", "Debug", GameScript_st_Debug_StartScriptProfiling, BSScript_NativeFunction1_vftable_StaticFunctionTag_BSFixedString,
                                           ScriptType::kNone, ScriptType::kString));
    apVM->SetCallableFromTasklets("Debug", "StartScriptProfiling", true);
    apVM->BindNativeMethod(
        NewFunction0("StartStackProfiling", "Debug", GameScript_st_Debug_StartStackProfiling, BSScript_NativeFunction0_BSScript_StaticFunctionTag_void_vftable, ScriptType::kNone));
    apVM->SetCallableFromTasklets("Debug", "StartStackProfiling", true);
    apVM->BindNativeMethod(
        NewObjectFunction(BSScript_NativeFunction2_ctor_StaticFunctionTag_Object, "StartStackRootProfiling", "Debug", GameScript_st_Debug_StartStackRootProfiling, apVM));
    apVM->SetCallableFromTasklets("Debug", "StartStackRootProfiling", true);
    apVM->BindNativeMethod(NewFunction1("StopScriptProfiling", "Debug", GameScript_st_Debug_StopScriptProfiling, BSScript_NativeFunction1_vftable_StaticFunctionTag_BSFixedString,
                                           ScriptType::kNone, ScriptType::kString));
    apVM->SetCallableFromTasklets("Debug", "StopScriptProfiling", true);
    apVM->BindNativeMethod(
        NewFunction0("StopStackProfiling", "Debug", GameScript_st_Debug_StopStackProfiling, BSScript_NativeFunction0_BSScript_StaticFunctionTag_void_vftable, ScriptType::kNone));
    apVM->SetCallableFromTasklets("Debug", "StopStackProfiling", true);
    apVM->BindNativeMethod(
        NewObjectFunction(BSScript_NativeFunction2_ctor_StaticFunctionTag_Object, "StopStackRootProfiling", "Debug", GameScript_st_Debug_StopStackRootProfiling, apVM));
    apVM->SetCallableFromTasklets("Debug", "StopStackRootProfiling", true);
    apVM->BindNativeMethod(NewFunction2("Trace", "Debug", GameScript_st_Debug_Trace, BSScript_NativeFunction2_vftable_StaticFunctionTag_BSFixedString_uint, ScriptType::kNone,
                                           ScriptType::kString, ScriptType::kInteger));
    apVM->SetCallableFromTasklets("Debug", "Trace", true);
    apVM->BindNativeMethod(NewFunction2("TraceFunction", "Debug", GameScript_st_Debug_TraceFunction, BSScript_NativeFunction2_vftable_StaticFunctionTag_BSFixedString_uint,
                                           ScriptType::kNone, ScriptType::kString, ScriptType::kInteger));
    apVM->SetCallableFromTasklets("Debug", "TraceFunction", true);
    apVM->BindNativeMethod(NewFunction2("TraceStack", "Debug", GameScript_st_Debug_TraceStack, BSScript_NativeFunction2_vftable_StaticFunctionTag_BSFixedString_uint, ScriptType::kNone,
                                           ScriptType::kString, ScriptType::kInteger));
    apVM->SetCallableFromTasklets("Debug", "TraceStack", true);
    apVM->BindNativeMethod(NewFunction3("TraceUser", "Debug", GameScript_st_Debug_TraceUser, BSScript_NativeFunction3_vftable_uint,
                                           ScriptType::kBoolean, ScriptType::kString, ScriptType::kString,
                                           ScriptType::kInteger));
    apVM->SetCallableFromTasklets("Debug", "TraceUser", true);

    context.Leave();
}
}   // namespace ns_GameScript_BindDebugToScript

// @f4 0x1413bbae0  game/script/bindings/BGSDebugBindings.cpp:866
namespace ns_GameScript_BindDebugToScript_st_Debug_ShowRefPosition_Debug_ShowRefPosition {
// Same code as 0x140043a30 (matched). Original name unknown.

void GameScript_BindDebugToScript_st_Debug_ShowRefPosition_Debug_ShowRefPosition()
{
}
}   // namespace ns_GameScript_BindDebugToScript_st_Debug_ShowRefPosition_Debug_ShowRefPosition

// @f4 0x1413bbaf0  game/script/bindings/BGSDebugBindings.cpp:882
namespace ns_GameScript_CleanupDebugBindings {
extern __declspec(thread) uint32_t etMemContextS;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    void Deallocate(void* apMemory, bool abAligned);

    // The heap manager lives in a static buffer and is set up on first use.
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

class BSLog
{
public:
    ~BSLog();

    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }
};

namespace BSScript
{
    class IVirtualMachine;
}

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;   // 0x00
};

extern BSLog* pAliasDumpLog;
extern BSSpinLock kAliasDumpLogLock;

namespace GameScript
{
    // Deletes the alias dump log under its lock.
    // src: PC_PDB_2019 0x1413bbaf0
    void CleanupDebugBindings(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>&)
    {
        SavedContext saved = { etMemContextS };
        etMemContextS = 0x17;
        kAliasDumpLogLock.Lock();
        delete pAliasDumpLog;
        kAliasDumpLogLock.Unlock();
        etMemContextS = saved.value;
    }
}
}   // namespace ns_GameScript_CleanupDebugBindings

// @f4 0x1413bbbe0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSDebugBindings_lambda_af6afab6_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSDebugBindings_lambda_af6afab6_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSDebugBindings_lambda_af6afab6_operator_call

// @f4 0x1413bbc60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSDebugBindings_lambda_4eaa5818_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSDebugBindings_lambda_4eaa5818_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSDebugBindings_lambda_4eaa5818_operator_call

// @f4 0x1413bbd10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSDebugBindings_lambda_06c0e42b_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSDebugBindings_lambda_06c0e42b_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSDebugBindings_lambda_06c0e42b_operator_call

// @f4 0x1413bbd30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSDebugBindings_lambda_06c0e42b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSDebugBindings_lambda_06c0e42b_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_BGSDebugBindings_lambda_06c0e42b_helper_func_cdecl

// @f4 0x1413bbd80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSDebugBindings_lambda_1db732e0_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSDebugBindings_lambda_1db732e0_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSDebugBindings_lambda_1db732e0_operator_call

// @f4 0x1413bbdd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSDebugBindings_lambda_1db732e0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSDebugBindings_lambda_1db732e0_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSDebugBindings_lambda_1db732e0_helper_func_cdecl

// @f4 0x1413bbe90  game/ai/AIProcess.h:1441
namespace ns_BGSDebugBindings_lambda_e515f5b9_operator_call {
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

uint32_t BGSDebugBindings_lambda_e515f5b9_operator_call(const FormTypeFilter* filter, TESForm* const& arEquippedItem)
{
    if (arEquippedItem->formType == *filter->formType)
    {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*filter->array, arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSDebugBindings_lambda_e515f5b9_operator_call

// @f4 0x1413bbed0  game/ai/AIProcess.h:1453
// Callback: runs BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add on the object the captured reference points at; returns 1 (continue).

struct CallbackTarget
{
	void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add();
};

struct CallbackContext
{
	uint32_t BGSDebugBindings_lambda_3c123966_operator_call();

	CallbackTarget** target;  // 00
};

uint32_t CallbackContext::BGSDebugBindings_lambda_3c123966_operator_call()
{
	(*target)->BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add();
	return 1;
}

// @f4 0x1413bbf00  game/ai/AIProcess.h:1724
namespace ns_BGSDebugBindings_lambda_e4ed6564_operator_call {
void ActorKnowledge_ClearDetectionState(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t BGSDebugBindings_lambda_e4ed6564_operator_call(void* self, char* arData)
{
    char* v1 = *reinterpret_cast<char**>((arData + 0x8));
    ActorKnowledge_ClearDetectionState(v1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSDebugBindings_lambda_e4ed6564_operator_call

// @f4 0x1413bbf40  game/ai/AIProcess.h:1441
namespace ns_BGSDebugBindings_lambda_7f52398e_operator_call {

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

uint32_t BGSDebugBindings_lambda_7f52398e_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_BGSDebugBindings_lambda_7f52398e_operator_call

// @f4 0x1413bbf70  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_e4ed6564 {
struct MenuEntry;
void ActorKnowledge_ClearDetectionState(MenuEntry* entry);

struct MenuEntryRecord
{
    void* key;
    MenuEntry* entry;
};

struct MenuEntryArray
{
    MenuEntryRecord* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t BSTArray_ForEach_lambda_e4ed6564() const;
};

uint32_t MenuEntryArray::BSTArray_ForEach_lambda_e4ed6564() const
{
    MenuEntryRecord* end = 0;
    MenuEntryRecord* current = end;
    const uint32_t length = count;
    if (length)
        current = entries;
    if (count)
        end = entries + count;

    for (; current != end; ++current)
        ActorKnowledge_ClearDetectionState(current->entry);
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_e4ed6564

// @f4 0x1413bbfc0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_AliasDumpFunctor {
struct Item;
int GameScript_AliasDumpFunctor_operator_call(void* visitor, Item* item);

struct ItemList
{
    Item** data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Item** begin() { return size == 0 ? 0 : data; }
    Item** end() { return size == 0 ? 0 : data + size; }
};

// Visits every item; stops at the first result other than 1 and returns it.
int BSTArray_ForEach_AliasDumpFunctor(ItemList* list, void* functor)
{
    Item** it = list->begin();
    Item** last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = GameScript_AliasDumpFunctor_operator_call(functor, *it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_AliasDumpFunctor

// @f4 0x1413bc450  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_32cb6b89_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_32cb6b89_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_32cb6b89_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_32cb6b89_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_32cb6b89_ctor

// @f4 0x1413bc490  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_68a6c319_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_68a6c319_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_68a6c319_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_68a6c319_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_68a6c319_ctor

// @f4 0x1413bc4d0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_BSScript_StaticFunctionTag_BSFixedString_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction0_BSScript_StaticFunctionTag_BSFixedString_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, true, 0);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction0_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(2);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_BSScript_StaticFunctionTag_BSFixedString_ctor

// @f4 0x1413bc850  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_bool_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_bool_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_bool_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, true, 1);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_bool_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_bool_ctor

// @f4 0x1413bc8f0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_ctor_bool_BSFixedString {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_vftable_bool_BSFixedString[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_ctor_bool_BSFixedString(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, true, 1);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction1_vftable_bool_BSFixedString;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(5);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_ctor_bool_BSFixedString

// @f4 0x1413bc990  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction2_ctor_BGSDebugBindings {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction2_vftable_StaticFunctionTag_BSFixedString_uint[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction2_ctor_BGSDebugBindings(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, true, 2);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction2_vftable_StaticFunctionTag_BSFixedString_uint;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
		kArray[1].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction2_ctor_BGSDebugBindings

// @f4 0x1413bcb60  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction3_ctor_StaticFunctionTag_BSFixedString {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction3_vftable_uint[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction3_ctor_StaticFunctionTag_BSFixedString(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, true, 3);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction3_vftable_uint;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(5);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
		kArray[1].kType = TypeInfo(2);
		kArray[2].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction3_ctor_StaticFunctionTag_BSFixedString

// @f4 0x1413bcc30  bsscript/bsscriptnativelatentfunctionimpl.inl:59
namespace ns_BSScript_NativeLatentFunction1_ctor_StaticFunctionTag_float_BSFixedString {
extern const void* const BSScript_NativeLatentFunction1_vftable_StaticFunctionTag_float_BSFixedString; // ??_7?$NativeLatentFunction1@UStaticFunctionTag@BSScript@@MAEBVBSFixedString@@@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction1<BSScript::StaticFunctionTag, float, ...> (vtable ??_7?$NativeLatentFunction1@UStaticFunctionTag@BSScript@@MAEBVBSFixedString@@@BSScript@@6B@): a latent native member function of BSScript::StaticFunctionTag.
class StaticFunctionTagLatentNativeFunction1
{
public:
    typedef void* Callback;

    StaticFunctionTagLatentNativeFunction1(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction1_ctor_bool_BSFixedString(BSScript::StaticFunctionTagLatentNativeFunction1* function, const char* name, const char* className,
                   BSScript::StaticFunctionTagLatentNativeFunction1::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction1<BSScript::StaticFunctionTag, float, ...> vtable); float is script type 4
StaticFunctionTagLatentNativeFunction1::StaticFunctionTagLatentNativeFunction1(const char* asName, const char* asObjName, Callback apStub, TypeInfo apVM)
{
    BSScript_NativeFunction1_ctor_bool_BSFixedString(this, asName, asObjName, apStub, apVM);
    vtable = &BSScript_NativeLatentFunction1_vftable_StaticFunctionTag_float_BSFixedString;
    apVM = TypeInfo(4); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = apVM;
    isLatent = true;
}
}
}   // namespace ns_BSScript_NativeLatentFunction1_ctor_StaticFunctionTag_float_BSFixedString

// @f4 0x1413bcc90  game/script/bindings/BGSDebugBindings.cpp:75
namespace ns_GameScript_LatentPlayerMover_ctor {
struct LatentPlayerMover
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned int u20;
	unsigned char u24;
};
extern void* GameScript_LatentPlayerMover_vftable[];
void BSPrecisionTimer_Initialize(LatentPlayerMover* apThis);

LatentPlayerMover* GameScript_LatentPlayerMover_ctor(LatentPlayerMover* apThis)
{
	apThis->pVtable = GameScript_LatentPlayerMover_vftable;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u24 = 0;
	BSPrecisionTimer_Initialize(apThis);
	return apThis;
}
}   // namespace ns_GameScript_LatentPlayerMover_ctor

// @f4 0x1413bcce0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_32cb6b89_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_32cb6b89_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_32cb6b89_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_32cb6b89_dtor

// @f4 0x1413bcd00
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_68a6c319_dtor {
// Entry with a name after a 16-byte base part.
struct NamedEntry
{
    uint8_t baseData[0x10];
    FixedString name;  // 0x10
};

void BSFixedString_dtor(FixedString* string);
void BSScript_ICachedErrorMessage_dtor(NamedEntry* entry);

// Releases the name, then tears down the base part.
void BSScript_Internal_CachedErrorMessageImpl_lambda_68a6c319_dtor(NamedEntry* entry)
{
    BSFixedString_dtor(&entry->name);
    BSScript_ICachedErrorMessage_dtor(entry);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_68a6c319_dtor

// @f4 0x1413bcdc0  game/script/bindings/BGSDebugBindings.cpp:76
namespace ns_GameScript_LatentPlayerMover_dtor {
extern char BSTEventSink_BGSActorCellEvent_vftable[];
extern char GameScript_LatentPlayerMover_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_LatentPlayerMover_dtor(char* self)
{
    *reinterpret_cast<char**>(self) = GameScript_LatentPlayerMover_vftable;
    char* value1 = *reinterpret_cast<char**>((self + 0x18));
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
        if (interlockedDecrement == 0) {
            char* value3 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        }
    }
    *reinterpret_cast<char**>(self) = BSTEventSink_BGSActorCellEvent_vftable;
}
}   // namespace ns_GameScript_LatentPlayerMover_dtor

// @f4 0x1413bcfd0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_32cb6b89 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_32cb6b89 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_32cb6b89* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_32cb6b89* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_32cb6b89* CachedErrorMessageImpl_32cb6b89::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_32cb6b89

// @f4 0x1413bd040
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_68a6c319 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);


struct ScriptObject
{
    const void* dispatch;
    uint32_t references;
    StringHandle name;

    ScriptObject* BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_68a6c319(uint32_t deletionFlags);
};

void BSFixedString_dtor(StringHandle*);
void BSScript_ICachedErrorMessage_dtor(ScriptObject*);

ScriptObject* ScriptObject::BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_68a6c319(uint32_t deletionFlags)
{
    BSFixedString_dtor(&name);
    BSScript_ICachedErrorMessage_dtor(this);
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_68a6c319

// @f4 0x1413bd0b0
namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_BSFixedString {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_dtor_BSFixedString(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_BSFixedString

// @f4 0x1413bd110
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_Object {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_Object(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_Object

// @f4 0x1413bd170
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_TESObjectREFR {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_TESObjectREFR(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_TESObjectREFR

// @f4 0x1413bd1d0
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_TESQuest {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_TESQuest(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_TESQuest

// @f4 0x1413bd230
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSDebugBindings {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct NativeFunction;
void BSScript_NF_util_NativeFunctionBase_dtor(NativeFunction* function);

struct NativeFunction
{
    NativeFunction* BSScript_NativeFunction1_scalar_deleting_dtor_BGSDebugBindings(uint32_t deletionFlags);
};

NativeFunction* NativeFunction::BSScript_NativeFunction1_scalar_deleting_dtor_BGSDebugBindings(uint32_t deletionFlags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(this);
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSDebugBindings

// @f4 0x1413bd290
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_bool_BSFixedString {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_bool_BSFixedString(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_bool_BSFixedString

// @f4 0x1413bd2f0
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BGSDebugBindings {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_BGSDebugBindings(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BGSDebugBindings

// @f4 0x1413bd350
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_StaticFunctionTag_Object {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_StaticFunctionTag_Object(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_StaticFunctionTag_Object

// @f4 0x1413bd3b0
namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_StaticFunctionTag_BSFixedString {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction3_scalar_deleting_dtor_StaticFunctionTag_BSFixedString(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_StaticFunctionTag_BSFixedString

// @f4 0x1413bd410
namespace ns_BSScript_NativeLatentFunction1_scalar_deleting_dtor_StaticFunctionTag_float_BSFixedString {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction1_scalar_deleting_dtor_StaticFunctionTag_float_BSFixedString(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeLatentFunction1_scalar_deleting_dtor_StaticFunctionTag_float_BSFixedString

// @f4 0x1413bd470
namespace ns_GameScript_LatentPlayerMover_scalar_deleting_dtor {
struct LatentPlayerMover;
struct IVirtualMachine;

struct LatentPlayerMover
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    IVirtualMachine* m18; // +0x18
};

struct IVirtualMachine
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTEventSink_BGSActorCellEvent_vftable[];
extern unsigned char GameScript_LatentPlayerMover_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* GameScript_LatentPlayerMover_scalar_deleting_dtor(LatentPlayerMover* apArg1, int apArg2)
{
    apArg1->m0 = GameScript_LatentPlayerMover_vftable;
    if (apArg1->m18 != 0)
    {
        IVirtualMachine* value = apArg1->m18;
        if (_InterlockedDecrement((long*)&apArg1->m18->uiRefCount) == 0)
        {
            value->vf0(1);
        }
    }
    apArg1->m0 = BSTEventSink_BGSActorCellEvent_vftable;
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
}   // namespace ns_GameScript_LatentPlayerMover_scalar_deleting_dtor

// @f4 0x1413bd4f0  bsscript/bsscriptnativefunctionimpl.inl:100
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BSFixedString {
// A value's type: a small type code, or a pointer to a complex type.
union TypeInfo
{
    TypeInfo() {}
    TypeInfo(uint32_t code)
    {
        raw = 0;
        this->code = code;
    }

    uint32_t code;
    uint64_t raw;
};

struct Variable
{
    void BSScript_Variable_FromString(void* text); // stores a string
    void BSScript_Variable_Cleanup();           // destructor

    TypeInfo type;  // 0x00
    uint64_t           value; // 0x08
};

template <class T>
inline void Swap(T& left, T& right)
{
    T temp = left;
    left = right;
    right = temp;
}

struct Name
{
    uint64_t unk00;
};

void BSFixedString_dtor(Name* name); // destructor

typedef void* (*Getter)(Name* name, void* object, uint32_t index, uint32_t unk);

struct Owner
{
    bool BSScript_NativeFunction0_StubHandler_CallStub_BSFixedString(Getter getter, void* object, uint32_t index, Variable* result);
};

// Calls the getter and returns its text as a string variable.
bool Owner::BSScript_NativeFunction0_StubHandler_CallStub_BSFixedString(Getter apStub, void* apVM, uint32_t auiStackID, Variable* arRetValue)
{
    Name name;
    void* text = apStub(&name, apVM, auiStackID, 0);
    Variable variable;
    variable.type = TypeInfo(2);
    variable.value = 0;
    variable.BSScript_Variable_FromString(text);
    Swap(variable.type, arRetValue->type);
    Swap(variable.value, arRetValue->value);
    variable.BSScript_Variable_Cleanup();
    BSFixedString_dtor(&name);
    return true;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BSFixedString

// @f4 0x1413bd580  bsscript/bsscriptnativefunctionimpl.inl:130
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BGSDebugBindings {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* base, void* first, uint32_t second);

// src: reasoned name (calls the static native function pointer with no base object and two arguments, then resets the result to none)
bool CallNativeFunction(void* stack, NativeFunction apStub, void* p1, uint32_t p2, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    apStub(apVM, auiStackID, 0, p1, p2);
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return true;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BGSDebugBindings

// @f4 0x1413bd630  bsscript/bsscriptnativefunctionimpl.inl:130
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_Object {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_Object: calls a callback that takes no item, with two extra values; then the script result is reset to a copy
// of the empty value (a static built on first use). Always returns true.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, void* secondExtra);

bool BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_Object(ItemSource*, ItemCallback apStub, void* p1, void* p2, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    apStub(apVM, auiStackID, 0, p1, p2);
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return true;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_Object

// @f4 0x1413bd6e0  bsscript/bsscriptnativefunctionimpl.inl:130
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_Object {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_Object: calls a callback that takes no item, with one extra value; then the script result is reset to a
// copy of the empty value (a static built on first use). Always returns true.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra);

bool BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_Object(ItemSource*, ItemCallback apStub, void* p1, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    apStub(apVM, auiStackID, 0, p1);
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return true;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_Object

// @f4 0x1413bd790  bsscript/bsscriptnativefunctionimpl.inl:130
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_TESObjectREFR_1 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_TESObjectREFR_1: calls a callback that takes no item, with one extra value; then the script result is reset to a
// copy of the empty value (a static built on first use). Always returns true.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra);

bool BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_TESObjectREFR_1(ItemSource*, ItemCallback apStub, void* p1, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    apStub(apVM, auiStackID, 0, p1);
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return true;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_TESObjectREFR_1

// @f4 0x1413bd840  bsscript/bsscriptnativefunctionimpl.inl:130
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_TESQuest {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_TESQuest: calls a callback that takes no item, with one extra value; then the script result is reset to a
// copy of the empty value (a static built on first use). Always returns true.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra);

bool BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_TESQuest(ItemSource*, ItemCallback apStub, void* p1, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    apStub(apVM, auiStackID, 0, p1);
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return true;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_TESQuest

// @f4 0x1413bd8f0  bsscript/bsscriptnativefunctionimpl.inl:130
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSDebugBindings {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* base, bool first);

// src: reasoned name (calls the static native function pointer with no base object and one argument, then resets the result to none)
bool CallNativeFunction(void* stack, NativeFunction apStub, bool p1, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    apStub(apVM, auiStackID, 0, p1);
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return true;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSDebugBindings

// @f4 0x1413bda40  bsscript/bsscriptnativefunctionimpl.inl:100
namespace ns_BSScript_NativeFunction3_StubHandler_CallStub_StaticFunctionTag_BSFixedString_1 {
// src: PC_PDB_2019 0x1413bda40
typedef bool (*StubFn)(void*, unsigned int, void*, BSFixedString const&, BSFixedString const&, unsigned int);
namespace BSScript { class Variable; }
bool BSScript_NativeFunction3_StubHandler_CallStub_StaticFunctionTag_BSFixedString_1(void*, StubFn, BSFixedString const&, BSFixedString const&, unsigned int, void*, unsigned int, BSScript::Variable&);
namespace BSScript {
class TypeInfo {
public:
    union { unsigned __int64 raw; struct { unsigned int type; unsigned int reserved; }; };
    enum RawType { RT_Int = 5 };
    RawType GetRawType() const;
};
class Variable {
public:
    TypeInfo VarType;
    unsigned __int64 uiValue;
private:
    void Cleanup();
    friend bool ns_BSScript_NativeFunction3_StubHandler_CallStub_StaticFunctionTag_BSFixedString_1::BSScript_NativeFunction3_StubHandler_CallStub_StaticFunctionTag_BSFixedString_1(void*, StubFn, BSFixedString const&, BSFixedString const&, unsigned int, void*, unsigned int, BSScript::Variable&);
};
}
bool BSScript_NativeFunction3_StubHandler_CallStub_StaticFunctionTag_BSFixedString_1(void* formal, StubFn apStub, BSFixedString const& p1,
    BSFixedString const& p2, unsigned int p3, void* apVM, unsigned int auiStackID,
    BSScript::Variable& arRetValue)
{
    bool b = apStub(apVM, auiStackID, 0, p1, p2, p3);
    BSScript::TypeInfo ti;
    ti.raw = 0;
    ti.type = BSScript::TypeInfo::RT_Int;
    BSScript::Variable var;
    var.VarType = ti;
    var.uiValue = 0;
    unsigned __int64 result = (var.VarType.GetRawType() == BSScript::TypeInfo::RT_Int)
                            ? (b ? 1 : 0) : var.uiValue;
    unsigned __int64 oldType = arRetValue.VarType.raw;
    arRetValue.VarType.raw = var.VarType.raw;
    unsigned __int64 oldValue = arRetValue.uiValue;
    var.VarType.raw = oldType;
    var.uiValue = oldValue;
    arRetValue.uiValue = result;
    var.Cleanup();
    return true;
}
}   // namespace ns_BSScript_NativeFunction3_StubHandler_CallStub_StaticFunctionTag_BSFixedString_1

// @f4 0x1413bdaf0  bsscript/bsscripttypetraitsobject.inl:102
namespace ns_BSScript_TypeTraits_BSScript_Object_ExtractFromVariable {
struct Ret {
    void* m_value;
};

extern "C" void* BSScript_Variable_AsObjectReference();
void* BSScript_TypeTraits_BSScript_Object_ExtractFromVariable() { return *(void**)((char*)BSScript_Variable_AsObjectReference() + 0x0); }
}   // namespace ns_BSScript_TypeTraits_BSScript_Object_ExtractFromVariable

// @f4 0x1413bdb10  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_TESQuest_ExtractFromVariable {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x93)
void* BSScript_TypeTraits_TESQuest_ExtractFromVariable(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x50u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x50u, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_TESQuest_ExtractFromVariable

// @f4 0x1413bdbd0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_32cb6b89_GetErrorMsg {
struct BSStringPool {
    struct Entry; // src: PDB 1.10.155
};

struct BSStringT_char_1024 { // src: PDB 1.10.155
    char buffer[1024];
    char* pString;
    unsigned int sLen;
    unsigned int sMaxLen;
};

struct CachedErrorMessageImpl_lambda_65ce { // src: PDB 1.10.155
    void* vtable;
    BSStringPool::Entry** Functor; // src: PDB 1.10.155 (offset 0x8, double pointer)
    BSFixedString sCachedValue; // src: PDB 1.10.155 (offset 0x10)
};

// Callee declarations
extern "C" void BSFixedString_ctor_char(BSFixedString* dest, const void* src);
extern "C" void BSFixedString_operator_shl(BSFixedString* dest, const char* src);
extern "C" void BSFixedString_operator_assign(BSFixedString* dest, const BSFixedString* src);
extern "C" BSStringPool::Entry* BSFixedString_QString(BSStringPool::Entry* str);
extern "C" void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(BSStringT_char_1024* dest, const char* format, BSStringPool::Entry* arg);
extern "C" __int64 atexit_atonexit(void (*func)(void));
extern "C" void atexit_BSFixedString_QEmptyString_empty(void);

// Globals (from DECLS.txt)
extern const unsigned char str_empty[];
extern const char str_Script_s_does_not_exist_ignoring_profili[];
extern unsigned __int64 BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;

// BSScript_Internal_CachedErrorMessageImpl_lambda_32cb6b89_GetErrorMsg: GetErrorMsg // src: PDB 1.10.155
void BSScript_Internal_CachedErrorMessageImpl_lambda_32cb6b89_GetErrorMsg(CachedErrorMessageImpl_lambda_65ce* self, BSFixedString* arMessage) {
    const char* pString = (char*)&str_empty;

    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1u;
        BSFixedString_ctor_char((BSFixedString*)&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }

    if (self->sCachedValue.pData == (void*)BSFixedString_QEmptyString_empty) {
        BSStringT_char_1024 v6;
        v6.pString = nullptr;
        v6.sLen = 0u;

        BSStringPool::Entry* pTypeName = *self->Functor;
        BSStringPool::Entry* string = BSFixedString_QString(pTypeName);
        BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&v6, str_Script_s_does_not_exist_ignoring_profili, string);

        if (v6.pString != nullptr)
            pString = v6.pString;

        BSFixedString_operator_shl(&self->sCachedValue, pString);
    }

    BSFixedString_operator_assign(arMessage, &self->sCachedValue);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_32cb6b89_GetErrorMsg

// @f4 0x1413bdca0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_68a6c319_GetErrorMsg {
struct BSStringPool {
    struct Entry; // src: PDB 1.10.155
};

struct BSStringT_char_1024 { // src: PDB 1.10.155
    char buffer[1024];
    char* pString;
    unsigned int sLen;
    unsigned int sMaxLen;
};

struct CachedErrorMessageImpl_lambda_65ce { // src: PDB 1.10.155
    void* vtable;
    BSStringPool::Entry** Functor; // src: PDB 1.10.155 (offset 0x8, double pointer)
    BSFixedString sCachedValue; // src: PDB 1.10.155 (offset 0x10)
};

// Callee declarations
extern "C" void BSFixedString_ctor_char(BSFixedString* dest, const void* src);
extern "C" void BSFixedString_operator_shl(BSFixedString* dest, const char* src);
extern "C" void BSFixedString_operator_assign(BSFixedString* dest, const BSFixedString* src);
extern "C" BSStringPool::Entry* BSFixedString_QString(BSStringPool::Entry* str);
extern "C" void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(BSStringT_char_1024* dest, const char* format, BSStringPool::Entry* arg);
extern "C" __int64 atexit_atonexit(void (*func)(void));
extern "C" void atexit_BSFixedString_QEmptyString_empty(void);

// Globals (from DECLS.txt)
extern const unsigned char str_empty[];
extern const char str_Script_s_is_not_valid_ignoring_profiling[];
extern unsigned __int64 BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;

// BSScript_Internal_CachedErrorMessageImpl_lambda_68a6c319_GetErrorMsg: GetErrorMsg // src: PDB 1.10.155
void BSScript_Internal_CachedErrorMessageImpl_lambda_68a6c319_GetErrorMsg(CachedErrorMessageImpl_lambda_65ce* self, BSFixedString* arMessage) {
    const char* pString = (char*)&str_empty;

    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1u;
        BSFixedString_ctor_char((BSFixedString*)&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }

    if (self->sCachedValue.pData == (void*)BSFixedString_QEmptyString_empty) {
        BSStringT_char_1024 v6;
        v6.pString = nullptr;
        v6.sLen = 0u;

        BSStringPool::Entry* pTypeName = *self->Functor;
        BSStringPool::Entry* string = BSFixedString_QString(pTypeName);
        BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&v6, str_Script_s_is_not_valid_ignoring_profiling, string);

        if (v6.pString != nullptr)
            pString = v6.pString;

        BSFixedString_operator_shl(&self->sCachedValue, pString);
    }

    BSFixedString_operator_assign(arMessage, &self->sCachedValue);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_68a6c319_GetErrorMsg

// @f4 0x1413bdd70  bsscript/bsscripttypetraitsobject.inl:113
namespace ns_BSScript_TypeTraits_BSScript_Object_GetFromStackFrame {
char* BSScript_Stack_GetStackFrameVariable(char*, char*, uint32_t, uint32_t);
char* BSScript_Variable_AsObjectReference(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSScript_TypeTraits_BSScript_Object_GetFromStackFrame(char* akFrame, uint32_t auiIndex, uint32_t auiPageHint)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((akFrame + 0x38));
    if (auiIndex < value1) {
        char* value2 = *reinterpret_cast<char**>(akFrame);
        char* result3 = BSScript_Stack_GetStackFrameVariable(value2, akFrame, auiIndex, auiPageHint);
        char* result4 = BSScript_Variable_AsObjectReference(result3);
        char* value5 = *reinterpret_cast<char**>(result4);
        return value5;
    }
    return 0;
}
}   // namespace ns_BSScript_TypeTraits_BSScript_Object_GetFromStackFrame

// @f4 0x1413bddb0  bsscript/bsscripttypetraitsobject.inl:340
namespace ns_BSScript_TypeTraits_TESQuest_GetFromStackFrame {
// Looks up element a_index (when in range) through BSScript_Stack_GetStackFrameVariable and passes the result with a_arg to
// BSScript_TypeTraits_TESQuest_ExtractFromVariable; out-of-range indices give null.

struct StackFrame;

void* BSScript_Stack_GetStackFrameVariable(void* a_owner, StackFrame* a_table, uint32_t a_index, uint32_t a_flags);
void* BSScript_TypeTraits_TESQuest_ExtractFromVariable(void* a_element, void* a_arg);

struct StackFrame
{
	void* BSScript_TypeTraits_TESQuest_GetFromStackFrame(uint32_t a_index, uint32_t a_flags, void* a_arg);

	void* owner;      // 00
	uint64_t unk08;   // 08
	uint64_t unk10;   // 10
	uint64_t unk18;   // 18
	uint64_t unk20;   // 20
	uint64_t unk28;   // 28
	uint64_t unk30;   // 30
	uint32_t count;   // 38
};

void* StackFrame::BSScript_TypeTraits_TESQuest_GetFromStackFrame(uint32_t auiIndex, uint32_t auiPageHint, void* arVM)
{
	if (auiIndex < count)
		return BSScript_TypeTraits_TESQuest_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(owner, this, auiIndex, auiPageHint), arVM);
	return 0;
}
}   // namespace ns_BSScript_TypeTraits_TESQuest_GetFromStackFrame

// @f4 0x1413bddf0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_HasStub_BSFixedString {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_HasStub_BSFixedString(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_HasStub_BSFixedString

// @f4 0x1413bde00  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_HasStub_StaticFunctionTag_Object {
struct Object
{
    bool BSScript_NativeFunction1_HasStub_StaticFunctionTag_Object() const;

    uint8_t unk00[0x50];
    void*   unk50; // 0x50
};

// Whether the pointer at 0x50 is set.
bool Object::BSScript_NativeFunction1_HasStub_StaticFunctionTag_Object() const
{
    return unk50 != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_HasStub_StaticFunctionTag_Object

// @f4 0x1413bde10  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_HasStub_StaticFunctionTag_TESObjectREFR {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_StaticFunctionTag_TESObjectREFR(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_HasStub_StaticFunctionTag_TESObjectREFR

// @f4 0x1413bde20  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_HasStub_TESQuest {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_TESQuest(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_HasStub_TESQuest

// @f4 0x1413bde30  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_bool_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_bool_HasStub

// @f4 0x1413bde40  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_HasStub_bool_BSFixedString {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_bool_BSFixedString(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_HasStub_bool_BSFixedString

// @f4 0x1413bde50  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_HasStub_StaticFunctionTag_BSFixedString_uint {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_StaticFunctionTag_BSFixedString_uint(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_StaticFunctionTag_BSFixedString_uint

// @f4 0x1413bde60  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_HasStub_StaticFunctionTag_Object {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_StaticFunctionTag_Object(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_StaticFunctionTag_Object

// @f4 0x1413bde70  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction3_HasStub_StaticFunctionTag_uint {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction3_HasStub_StaticFunctionTag_uint(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction3_HasStub_StaticFunctionTag_uint

// @f4 0x1413bde80  shared/tesforms/character/BGSLocAlias.h:61
// Returns its argument when the object reached through the third virtual slot
// refers to the shared target, and null otherwise.
// src: no string or fourcc is loaded here and the pack gives no class/owner;
// the body only makes one vtable-slot call and compares one global, so the
// class name is unknown and the placeholder is kept.

struct Ref
{
    uint64_t field0;
};

extern uint64_t BGSLocAlias_Type;

struct Node
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual Ref* query();
};

Node* BGSLocAlias_IsLocAlias_BGSDebugBindings(Node* node)
{
    Node* result = 0;
    if (node != 0)
    {
        Ref* ref = node->query();
        if (ref->field0 == BGSLocAlias_Type)
            result = node;
    }
    return result;
}

// @f4 0x1413bdec0  game/script/BGSGameVM.h:194
namespace ns_GameVM_LogMessage {
struct ErrorLogger
{
    const void* dispatch;
};
struct StringReference
{
    const void* entry;
};

struct CachedMessage
{
    const void* dispatch;
    const char* text;
    StringReference cachedText;
};

struct GameVM
{
    uint8_t executionState[0x130];
    ErrorLogger kLogger;
    void LogMessage(const char* text, uint32_t severity);
};

extern const void* BSScript_Internal_CachedErrorMessageImpl_char_vftable[];

void BSScript_ICachedErrorMessage_ctor(CachedMessage* message);
void BSScript_ICachedErrorMessage_dtor(CachedMessage* message);
void BSFixedString_ctor(StringReference* string);
void BSFixedString_dtor(StringReference* string);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(ErrorLogger* logger, CachedMessage* message, uint32_t severity);

void GameVM::LogMessage(const char* asMsg, uint32_t aeSeverity)
{
    CachedMessage message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.text = asMsg;
    message.dispatch = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor(&message.cachedText);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&kLogger, &message, aeSeverity);
    BSFixedString_dtor(&message.cachedText);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_GameVM_LogMessage

// @f4 0x1413bdf40  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_BSFixedString {
class BSFixedString;
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_BSFixedString(BSScript::Variable& baseValue, BSScript::NativeFunction0<BSScript::StaticFunctionTag, BSFixedString>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_BSFixedString(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<BSScript::StaticFunctionTag, BSFixedString>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_BSFixedString

// @f4 0x1413bdfa0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_Object {
namespace BSScript {

class Object;
struct StaticFunctionTag;
class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
BSScript::Object** BSScript_Variable_AsObjectReference(const BSScript::Variable* var);
bool BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_Object(BSScript::Variable& baseValue, void* callback, BSScript::Object* arg1, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1>
class NativeFunction1 {
public:
    virtual ~NativeFunction1() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, BSScript::Object*>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    BSScript::Object* arg1 = 0 < arStackFrame.size ? *BSScript_Variable_AsObjectReference(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page)) : nullptr;
    return BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_Object(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_Object

// @f4 0x1413be040  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_TESObjectREFR {
class TESObjectREFR;
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
TESObjectREFR* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_TESObjectREFR_1(BSScript::Variable& baseValue, BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, TESObjectREFR*>::Callback callback, TESObjectREFR* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_TESObjectREFR_1(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<BSScript::StaticFunctionTag, void, TESObjectREFR*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_TESObjectREFR

// @f4 0x1413be0e0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_TESQuest {
class TESQuest;
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
TESQuest* BSScript_TypeTraits_TESQuest_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_TESQuest(BSScript::Variable& baseValue, BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, TESQuest*>::Callback callback, TESQuest* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_TESQuest_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_TESQuest(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<BSScript::StaticFunctionTag, void, TESQuest*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_TESQuest

// @f4 0x1413be180  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSDebugBindings {
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};

class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 1 argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* variable);

inline bool UnpackBool(BSScript::Variable* variable)
{
    return BSScript_TypeInfo_GetRawType(variable) == 5 ? variable->value.raw != 0 : false;
}

bool BSScript_NativeFunction1_StubHandler_CallStub_BGSDebugBindings(BSScript::Variable& baseValue, BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, bool>::Callback callback, bool arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page)) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSDebugBindings(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<BSScript::StaticFunctionTag, void, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSDebugBindings

// @f4 0x1413be230  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_bool_BSFixedString {
struct NativeFunctionOwner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    void* handler;
};

struct StackFrame {
    void* rkParent;
    uint64_t pPreviousFrame;
    uint64_t pOwningFunction;
    uint64_t pOwningObjectType;
    uint64_t field_20;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(BSFixedString* name, const char* text);
void atexit_atonexit(void (*function)());
int32_t BSScript_Stack_GetPageForFrame(void* object, StackFrame* block);
void* BSScript_Stack_GetStackFrameVariable(void* object, StackFrame* block, int32_t zero, int32_t value);
void* BSScript_Variable_AsStringReference(void* object);
uint64_t BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_bool_BSFixedString_1(void* first, void* handler, void* name, void* second, int32_t flag, void* last);

uint64_t BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_bool(NativeFunctionOwner* owner, void* arSelf, void* arVM, int32_t auiStackID, void* arRetVal, StackFrame* arStackFrame)
{
    int32_t value = BSScript_Stack_GetPageForFrame(arStackFrame->rkParent, arStackFrame);
    BSFixedString* name;
    if (arStackFrame->uiSize > 0) {
        name = static_cast<BSFixedString*>(BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(arStackFrame->rkParent, arStackFrame, 0, value)));
    } else {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
        }
        name = &BSFixedString_QEmptyString_empty;
    }
    return BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_bool_BSFixedString_1(arSelf, owner->handler, name, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_bool_BSFixedString

// @f4 0x1413be300  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSDebugBindings {
struct StackFrame {
    void* rkParent;
    uint8_t unk08[0x30];
    uint32_t uiSize;
};

struct Item {
    uint64_t unk00;
    int32_t value;
};

struct Context {
    uint8_t unk00[0x50];
    void* unk50;
};


extern "C" uint32_t BSFixedString_QEmptyString_local_static_guard;
extern "C" BSFixedString BSFixedString_QEmptyString_empty;
extern "C" const char str_empty[];
extern "C" uint8_t atexit_BSFixedString_QEmptyString_empty_address;

uint32_t BSScript_Stack_GetPageForFrame(void* manager, StackFrame* record);
void* BSScript_Stack_GetStackFrameVariable(void* manager, StackFrame* record, int kind, uint32_t index);
void* BSScript_Variable_AsStringReference(void* item);
void atexit_atonexit(uint8_t*);
int BSScript_TypeInfo_GetRawType(void*);
uint32_t BSScript_NativeFunction2_StubHandler_CallStub_BGSDebugBindings(void* target, void* field, BSFixedString* name, int32_t value, void* arg3, uint32_t arg4, void* arg5);
void BSFixedString_ctor_char(BSFixedString* str, const char* text);

uint32_t BSScript_NativeFunction2_MarshallAndDispatch_BGSDebugBindings(Context* context, void* arSelf, void* arVM, uint32_t auiStackID, void* arRetVal, StackFrame* arStackFrame)
{
    uint32_t index = BSScript_Stack_GetPageForFrame(arStackFrame->rkParent, arStackFrame);

    BSFixedString* name;
    if (arStackFrame->uiSize > 0) {
        void* item = BSScript_Stack_GetStackFrameVariable(arStackFrame->rkParent, arStackFrame, 0, index);
        name = (BSFixedString*)BSScript_Variable_AsStringReference(item);
    } else {
        name = &BSFixedString_QEmptyString_empty;
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(name, str_empty);
            atexit_atonexit((uint8_t*)&atexit_BSFixedString_QEmptyString_empty_address);
        }
    }

    int32_t value;
    if (arStackFrame->uiSize > 1) {
        Item* item = (Item*)BSScript_Stack_GetStackFrameVariable(arStackFrame->rkParent, arStackFrame, 1, index);
        if (BSScript_TypeInfo_GetRawType(item) == 3) {
            int32_t raw = item->value;
            value = raw < 0 ? 0 : raw;
        } else {
            value = 0;
        }
    } else {
        value = 0;
    }

    return BSScript_NativeFunction2_StubHandler_CallStub_BGSDebugBindings(arSelf, context->unk50, name, value, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSDebugBindings

// @f4 0x1413be420  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_StaticFunctionTag_Object {
extern unsigned int BSScript_Stack_GetPageForFrame(void* context, void* arguments);
extern void* BSScript_Stack_GetStackFrameVariable(void* context, void* arguments, unsigned int index, unsigned int type);
extern void* BSScript_Variable_AsStringReference(void* argument);
extern void** BSScript_Variable_AsObjectReference(void* argument);
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern void* BSFixedString_QEmptyString_empty;
extern const char str_empty[];
extern void BSFixedString_ctor_char(void* string, const char* text);
extern void atexit_BSFixedString_QEmptyString_empty();
extern int atexit_atonexit(void (*callback)());
extern bool BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_Object(void* target, void* owner, void* name, void* object, void* context, unsigned int flags, void* result);
// src: reasoned name; unwraps optional string and object arguments for a native call.
bool InvokeNativeWithOptionalNameAndObject(void* self, void* arSelf, void* arVM,
    unsigned int auiStackID, void* arRetVal, void* arStackFrame)
{
    char* values = static_cast<char*>(arStackFrame);
    unsigned int type = BSScript_Stack_GetPageForFrame(*static_cast<void**>(arStackFrame), arStackFrame);
    void* name;
    if (*reinterpret_cast<unsigned int*>(values + 0x38) > 0) {
        void* argument = BSScript_Stack_GetStackFrameVariable(*static_cast<void**>(arStackFrame), arStackFrame, 0, type);
        name = BSScript_Variable_AsStringReference(argument);
    } else {
        name = &BSFixedString_QEmptyString_empty;
        if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
        }
    }
    void* object;
    if (*reinterpret_cast<unsigned int*>(values + 0x38) > 1) {
        void* argument = BSScript_Stack_GetStackFrameVariable(*static_cast<void**>(arStackFrame), arStackFrame, 1, type);
        object = *BSScript_Variable_AsObjectReference(argument);
    } else {
        object = 0;
    }
    return BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_Object(arSelf, *reinterpret_cast<void**>(static_cast<char*>(self) + 0x50),
        name, object, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_StaticFunctionTag_Object

// @f4 0x1413be530  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_StaticFunctionTag_BSFixedString {

struct Variable {
    uint64_t type;
    union {
        int32_t intVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;
};

struct NativeFunction {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable& self,
        void* vm,
        uint32_t stackId,
        Variable& outResult,
        const StackFrame& frame) const;
};

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(void* parent, const StackFrame* frame);
const Variable* BSScript_Stack_GetStackFrameVariable(void* parent, const StackFrame* frame, uint32_t idx, uint32_t baseIdx);
extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty;
extern void (*atexit_BSFixedString_QEmptyString_empty_address)();
const BSFixedString* BSScript_Variable_AsStringReference(const Variable* var);
void BSFixedString_ctor_char(BSFixedString* dst, const char* src);
int atexit_atonexit(void (*fn)());
uint32_t BSScript_TypeInfo_GetRawType(const Variable* var);
bool BSScript_NativeFunction3_StubHandler_CallStub_StaticFunctionTag_BSFixedString_1(Variable* self, void* callback, const BSFixedString* a0, const BSFixedString* a1, uint32_t a2, void* vm, uint32_t stackId, Variable* outResult);
}

static inline const BSFixedString* UnpackString(const StackFrame& frame, uint32_t idx, uint32_t baseIdx) {
    if (idx < frame.size) {
        return BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, idx, baseIdx));
    }
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(reinterpret_cast<void (*)()>(&atexit_BSFixedString_QEmptyString_empty_address));
    }
    return &BSFixedString_QEmptyString_empty;
}

static inline uint32_t UnpackUInt(const StackFrame& frame, uint32_t idx, uint32_t baseIdx) {
    if (idx < frame.size) {
        const Variable* v = BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, idx, baseIdx);
        if (BSScript_TypeInfo_GetRawType(v) == 3) {
            int32_t raw = v->intVal;
            return raw < 0 ? 0 : static_cast<uint32_t>(raw);
        }
    }
    return 0;
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x1413be530
bool NativeFunction::MarshallAndDispatch(
    Variable& arSelf,
    void* arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const
{
    uint32_t baseIdx = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    const BSFixedString* a0 = UnpackString(arStackFrame, 0, baseIdx);
    const BSFixedString* a1 = UnpackString(arStackFrame, 1, baseIdx);
    uint32_t a2 = UnpackUInt(arStackFrame, 2, baseIdx);
    return BSScript_NativeFunction3_StubHandler_CallStub_StaticFunctionTag_BSFixedString_1(&arSelf, this->callback, a0, a1, a2, arVM, auiStackID, &arRetVal);
}
}   // namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_StaticFunctionTag_BSFixedString

// @f4 0x1413bea10  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_GameScript_LatentPlayerMover_QInstance {
extern long BSTSingletonImplicit_GameScript_LatentPlayerMover_QInstance_initBarrier;
extern unsigned int BSTSingletonImplicit_local_static_guard_GameScript;
extern const void* GameScript_LatentPlayerMover_vftable;
void atexit_BSTSingletonImplicit_instance_GameScript();

class BSPrecisionTimer
{
public:
    static void Initialize() throw();
};

namespace GameScript
{
namespace
{
    class LatentPlayerMover : public BSPrecisionTimer
    {
    public:
        LatentPlayerMover()
            : m_vftable(&GameScript_LatentPlayerMover_vftable)
            , m_pUnk08(0)
            , m_pUnk10(0)
            , m_pUnk18(0)
            , m_iUnk20(0)
            , m_bUnk24(false)
        {
            Initialize();
        }

    private:
        const void* m_vftable;  // 0x00
        void* m_pUnk08;         // 0x08
        void* m_pUnk10;         // 0x10
        void* m_pUnk18;         // 0x18
        int m_iUnk20;           // 0x20
        bool m_bUnk24;          // 0x24
    };
}
}

extern GameScript::LatentPlayerMover BSTSingletonImplicit_GameScript_LatentPlayerMover_QInstance_instance;

// src: PC_PDB_2019 0x1413bea10
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance()
    {
        long& initBarrier = BSTSingletonImplicit_GameScript_LatentPlayerMover_QInstance_initBarrier;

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

        if ((BSTSingletonImplicit_local_static_guard_GameScript & 1) == 0)
        {
            BSTSingletonImplicit_local_static_guard_GameScript |= 1;
            new (&BSTSingletonImplicit_GameScript_LatentPlayerMover_QInstance_instance) T();
            atexit(atexit_BSTSingletonImplicit_instance_GameScript);
        }

        if (state == 0)
        {
            _mm_mfence();
            initBarrier = 2;
        }
        return BSTSingletonImplicit_GameScript_LatentPlayerMover_QInstance_instance;
    }
};

template class BSTSingletonImplicit<GameScript::LatentPlayerMover>;
}   // namespace ns_BSTSingletonImplicit_GameScript_LatentPlayerMover_QInstance

// @f4 0x1413beb00  bsscript/bsscripttypetraitsobject.inl:80
namespace ns_BSScript_TypeTraits_BSScript_Object_QTypeInfo {
struct ObjectTypeInfo
{
	void** vtable;
	long uiRefCount;
};

struct ObjectTypeInfo;

struct SmartPointer
{
	ObjectTypeInfo* ptr;
};

struct TypeInfo
{
	uint64_t data;
};

struct VirtualMachineVTable
{
	void (*pad00[8])();
	bool (*GetObjectTypeInfo)(void* vm, void* type, SmartPointer* out);
};

struct VirtualMachine
{
	VirtualMachineVTable* vtable;
};

extern uint8_t sBaseObjectNameC_BGSDebugBindings;

extern "C" TypeInfo* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(TypeInfo* out, SmartPointer* ptr, bool flag);

TypeInfo* BSScript_TypeTraits_BSScript_Object_QTypeInfo(TypeInfo* out, VirtualMachine* vm)
{
	SmartPointer pobjType;
	pobjType.ptr = nullptr;
	TypeInfo converted;
	TypeInfo constant;
	TypeInfo* value;

	if (vm->vtable->GetObjectTypeInfo(vm, &sBaseObjectNameC_BGSDebugBindings, &pobjType))
		value = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&converted, &pobjType, false);
	else
	{
		constant.data = 0;
		*reinterpret_cast<uint32_t*>(&constant) = 1;
		value = &constant;
	}

	*out = *value;

	ObjectTypeInfo* held = pobjType.ptr;
	if (held != nullptr && _InterlockedDecrement(&held->uiRefCount) == 0)
		reinterpret_cast<void (*)(ObjectTypeInfo*, int)>(held->vtable[0])(held, 1);

	return out;
}
}   // namespace ns_BSScript_TypeTraits_BSScript_Object_QTypeInfo

// @f4 0x1413bec80  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_TESQuest_TypeMatches {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* akVar) {
    bool ok = (BSScript_TypeInfo_GetRawType(akVar) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(akVar);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x50, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_TESQuest_TypeMatches

// @f4 0x142ad8800  bscore/bscoremath.h:47
extern float DEG_1_BGSDebugBindings;
extern float DEG_15_BGSDebugBindings;

// Derives one global setting from another at startup.
void init_DEG_15_BGSDebugBindings()
{
    DEG_15_BGSDebugBindings = DEG_1_BGSDebugBindings * 15.0f;
}

// @f4 0x142ad8820  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSDebugBindings {
extern float DEG_TO_RAD_BGSDebugBindings;
extern float DEG_1_BGSDebugBindings;

void init_DEG_1_BGSDebugBindings()
{
    DEG_1_BGSDebugBindings = DEG_TO_RAD_BGSDebugBindings;
}
}   // namespace ns_init_DEG_1_BGSDebugBindings

// @f4 0x142ad8840  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSDebugBindings[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSDebugBindings()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSDebugBindings, 0);
}

// @f4 0x142ad88b0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSDebugBindings {
extern float fHk2BSScaleSC_BGSDebugBindings;
extern float fBS2HkScaleSC_BGSDebugBindings;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSDebugBindings()
{
    fBS2HkScaleSC_BGSDebugBindings = 1.0f / fHk2BSScaleSC_BGSDebugBindings;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSDebugBindings

// @f4 0x142ad88d0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSDebugBindings {
extern float DEG_15_BGSDebugBindings;
extern float fMaxAngleToConsiderForwardC_BGSDebugBindings;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSDebugBindings()
{
    fMaxAngleToConsiderForwardC_BGSDebugBindings = DEG_15_BGSDebugBindings;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSDebugBindings

// @f4 0x142ad88f0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSDebugBindings {
extern float DEG_15_BGSDebugBindings;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSDebugBindings;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSDebugBindings()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSDebugBindings = DEG_15_BGSDebugBindings;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSDebugBindings

// @f4 0x142ad8910  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSDebugBindings {
extern float DEG_1_BGSDebugBindings;
extern float fSmallAngleS_BGSDebugBindings;

void init_Movement_Constants_fSmallAngleS_BGSDebugBindings()
{
    fSmallAngleS_BGSDebugBindings = DEG_1_BGSDebugBindings;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSDebugBindings

// @f4 0x142ad8930  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSDebugBindings {
extern float DEG_1_BGSDebugBindings;
extern float fSmallAngleSpeedS_BGSDebugBindings;

void init_Movement_Constants_fSmallAngleSpeedS_BGSDebugBindings()
{
    fSmallAngleSpeedS_BGSDebugBindings = DEG_1_BGSDebugBindings;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSDebugBindings

// @f4 0x142ad8950  game/script/bindings/BGSDebugBindings.cpp:225
extern uint32_t kAliasDumpLogLock_uiLockCount;

void init_GameScript_kAliasDumpLogLock()
{
    kAliasDumpLogLock_uiLockCount = 0;
}

// @f4 0x142ad8960  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSDebugBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSDebugBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSDebugBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSDebugBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSDebugBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSDebugBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSDebugBindings

// @f4 0x142ad8990  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSDebugBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSDebugBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSDebugBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSDebugBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSDebugBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSDebugBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSDebugBindings

// @f4 0x142ad89c0  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSDebugBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSDebugBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSDebugBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSDebugBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSDebugBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSDebugBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSDebugBindings

// @f4 0x142ad89f0  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSDebugBindings {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSDebugBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSDebugBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSDebugBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSDebugBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSDebugBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSDebugBindings

// @f4 0x142ad8a20  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSDebugBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSDebugBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSDebugBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSDebugBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSDebugBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSDebugBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSDebugBindings

// @f4 0x142ad8a50  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSDebugBindings {
extern float fBS2HkScaleSC_BGSDebugBindings;
extern float vBS2HkScaleSC_BGSDebugBindings;
extern float vBS2HkScaleSC_m128_f32_1_BGSDebugBindings;
extern float vBS2HkScaleSC_m128_f32_2_BGSDebugBindings;

void init_bhkConvert_vBS2HkScaleSC_BGSDebugBindings()
{
	vBS2HkScaleSC_BGSDebugBindings = fBS2HkScaleSC_BGSDebugBindings;
	vBS2HkScaleSC_m128_f32_1_BGSDebugBindings = fBS2HkScaleSC_BGSDebugBindings;
	vBS2HkScaleSC_m128_f32_2_BGSDebugBindings = fBS2HkScaleSC_BGSDebugBindings;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSDebugBindings

// @f4 0x142ad8a80  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSDebugBindings {
extern float fHk2BSScaleSC_BGSDebugBindings;
extern float vHk2BSScaleSC_BGSDebugBindings;
extern float vHk2BSScaleSC_m128_f32_1_BGSDebugBindings;
extern float vHk2BSScaleSC_m128_f32_2_BGSDebugBindings;

void init_bhkConvert_vHk2BSScaleSC_BGSDebugBindings() {
    float v = fHk2BSScaleSC_BGSDebugBindings;
    vHk2BSScaleSC_BGSDebugBindings = v;
    vHk2BSScaleSC_m128_f32_1_BGSDebugBindings = v;
    vHk2BSScaleSC_m128_f32_2_BGSDebugBindings = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSDebugBindings

// @f4 0x142bf9380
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

// @f4 0x142bf9480
namespace ns_atexit_BSTSingletonImplicit_instance_GameScript {
extern "C" void* instance_pVM_pPtr;
extern "C" void* BSTSingletonImplicit_GameScript_LatentPlayerMover_QInstance_instance;
extern "C" void* GameScript_LatentPlayerMover_vftable;
extern "C" void* BSTEventSink_BGSActorCellEvent_vftable;

struct IVirtualMachine {
    virtual void Destroy(int flag);
    volatile long refCount;
};

extern "C" void atexit_BSTSingletonImplicit_instance_GameScript()
{
    IVirtualMachine* obj = static_cast<IVirtualMachine*>(instance_pVM_pPtr);
    BSTSingletonImplicit_GameScript_LatentPlayerMover_QInstance_instance = &GameScript_LatentPlayerMover_vftable;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            obj->Destroy(1);
        }
    }
    BSTSingletonImplicit_GameScript_LatentPlayerMover_QInstance_instance = &BSTEventSink_BGSActorCellEvent_vftable;
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_GameScript

// @f4 0x142bf94d0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSDebugBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSDebugBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSDebugBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSDebugBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSDebugBindings

// @f4 0x142bf94e0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSDebugBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSDebugBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSDebugBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSDebugBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSDebugBindings

// @f4 0x142bf94f0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSDebugBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSDebugBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSDebugBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSDebugBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSDebugBindings

// @f4 0x142bf9500
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSDebugBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSDebugBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSDebugBindings() { BSFixedString_dtor(&sStateVarNameC_BGSDebugBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSDebugBindings

// @f4 0x142bf9510
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSDebugBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSDebugBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSDebugBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSDebugBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSDebugBindings
