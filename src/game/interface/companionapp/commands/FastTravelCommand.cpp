// Functions of game/interface/companionapp/commands/FastTravelCommand in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "shared/EntryManager.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "types/PipboyCommandResult.h"
#include "types/FastTravelCommand.h"
#include "types/CheckHardcoreFastTravelCommand.h"

// @f4 0x1409f8560  bsmain/BSQueuedResourceCollection.h:216
namespace ns_FastTravelCommand_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FastTravelCommand_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_FastTravelCommand_lambda_3917b636_operator_call

// @f4 0x1409f85b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FastTravelCommand_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FastTravelCommand_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_FastTravelCommand_lambda_4b841932_operator_call

// @f4 0x1409f8600  game/interface/companionapp/commands/FastTravelCommand.cpp:39
namespace ns_FastTravelCommand_ctor {
struct FastTravelCommand
{
	void** pVtable;
	char pad08[0x20];
	unsigned int uiMarkerId;
};
extern void* FastTravelCommand_vftable[];
void PipboyCommand_ctor(FastTravelCommand* apThis);

FastTravelCommand* FastTravelCommand_ctor(FastTravelCommand* apThis)
{
	PipboyCommand_ctor(apThis);
	apThis->pVtable = FastTravelCommand_vftable;
	apThis->uiMarkerId = 0xffffffff;
	return apThis;
}
}   // namespace ns_FastTravelCommand_ctor

// @f4 0x1409f8630  game/interface/companionapp/commands/FastTravelCommand.cpp:46
namespace ns_FastTravelCommand_Init {

void* Json_Value_operator_index_uint_jsoncpp(void* source, uint32_t index);  // the source's entry
uint32_t Json_Value_asUInt(void* entry);  // the entry's value

// src: reasoned name (one instance of a template). Stores the value of the source's first entry.
void FastTravelCommand_Init(FastTravelCommand* record, void* arParams)
{
    record->uiMarkerId = Json_Value_asUInt(Json_Value_operator_index_uint_jsoncpp(arParams, 0));
}
}   // namespace ns_FastTravelCommand_Init

// @f4 0x1409f8660  game/interface/companionapp/commands/FastTravelCommand.cpp:54
namespace ns_FastTravelCommand_DoValidate {
class BSString;
class FastTravelCommand;
class MemoryManager;
namespace SendHUDMessage { void ShowHUDMessage(char const *, char const *, bool, bool); }
namespace nsPipboyMenu { bool CheckHardcoreFastTravel(unsigned int); }
class BSString {
public:
    bool Set(char const *, unsigned __int64);
};
class FastTravelCommand {
public:
    virtual PipboyCommandResult const * DoValidate() const;
};
class MemoryManager {
    friend class FastTravelCommand;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t * sNoFastTravelSurvivalMode_uValue_str;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t * pPlayer_2;

uint64_t FastTravelCommandResult_ctor(uint8_t *, uint32_t, bool, bool, uint8_t *);

bool PlayerCharacter_CanFastTravel(uint8_t *, uint32_t, uint8_t *);

// src: PC_PDB_2019 0x1409f8660
PipboyCommandResult const * FastTravelCommand::DoValidate() const
{
    uint8_t *self = (uint8_t *)this;
    bool v1;
    uint8_t *this_00;
    uint8_t *v2;
    char *v3;
    struct { char *f0; uint32_t f1; } fastTravelFailureMessage;

    v2 = (uint8_t *)0x0;
    fastTravelFailureMessage.f0 = (char *)0x0;
    fastTravelFailureMessage.f1 = 0;
    v1 = nsPipboyMenu::CheckHardcoreFastTravel(*(uint32_t *)(self + 0x28));
    if (!v1) {
        ((BSString *)((uint8_t *)&fastTravelFailureMessage.f0))->Set((char const *)((char *)(sNoFastTravelSurvivalMode_uValue_str)), 0);
    }
    else {
        v1 = PlayerCharacter_CanFastTravel(pPlayer_2,*(uint32_t *)(self + 0x28), (uint8_t *)&fastTravelFailureMessage.f0);
        if (v1) goto LAB;
    }
    v3 = "";
    if (fastTravelFailureMessage.f0 != (char *)0x0) {
        v3 = fastTravelFailureMessage.f0;
    }
    SendHUDMessage::ShowHUDMessage((char const *)(v3), (char const *)((char *)0x0), true, true);
LAB:
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    this_00 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x28, 0, false)));
    if (this_00 != (uint8_t *)0x0) {
        v2 = (uint8_t *) FastTravelCommandResult_ctor (this_00,*(uint32_t *)(self + 8),v1,v1, (uint8_t *)&fastTravelFailureMessage.f0);
    }
    v3 = fastTravelFailureMessage.f0;
    if (fastTravelFailureMessage.f0 != (char *)0x0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
        }
        ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)((uint8_t *)(v3)), false);
    }
    return (PipboyCommandResult const *)(v2);
}
}   // namespace ns_FastTravelCommand_DoValidate

// @f4 0x1409f88b0  game/interface/companionapp/commands/FastTravelCommand.cpp:93
namespace ns_CheckHardcoreFastTravelCommand_ctor {
struct CheckHardcoreFastTravelCommand
{
	void** pVtable;
	char pad08[0x20];
	unsigned int uiMarkerId;
};
extern void* CheckHardcoreFastTravelCommand_vftable[];
void PipboyCommand_ctor(CheckHardcoreFastTravelCommand* apThis);

CheckHardcoreFastTravelCommand* CheckHardcoreFastTravelCommand_ctor(CheckHardcoreFastTravelCommand* apThis)
{
	PipboyCommand_ctor(apThis);
	apThis->pVtable = CheckHardcoreFastTravelCommand_vftable;
	apThis->uiMarkerId = 0xffffffff;
	return apThis;
}
}   // namespace ns_CheckHardcoreFastTravelCommand_ctor

// @f4 0x1409f88e0  game/interface/companionapp/commands/FastTravelCommand.cpp:100
namespace ns_CheckHardcoreFastTravelCommand_Init {

void* Json_Value_operator_index_uint_jsoncpp(void* source, uint32_t index);  // the source's entry
uint32_t Json_Value_asUInt(void* entry);  // the entry's value

// src: reasoned name (one instance of a template). Stores the value of the source's first entry.
void CheckHardcoreFastTravelCommand_Init(CheckHardcoreFastTravelCommand* record, void* arParams)
{
    record->uiMarkerId = Json_Value_asUInt(Json_Value_operator_index_uint_jsoncpp(arParams, 0));
}
}   // namespace ns_CheckHardcoreFastTravelCommand_Init

// @f4 0x1409f8a10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_FastTravelCommand_lambda_b2a66d3b_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FastTravelCommand_lambda_b2a66d3b_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_FastTravelCommand_lambda_b2a66d3b_operator_call

// @f4 0x1409f8a90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_FastTravelCommand_lambda_1aaebbe9_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FastTravelCommand_lambda_1aaebbe9_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_FastTravelCommand_lambda_1aaebbe9_operator_call

// @f4 0x1409f8b20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FastTravelCommand_lambda_bc991f82_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool FastTravelCommand_lambda_bc991f82_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_FastTravelCommand_lambda_bc991f82_operator_call

// @f4 0x1409f8b40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FastTravelCommand_lambda_bc991f82_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FastTravelCommand_lambda_bc991f82_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_FastTravelCommand_lambda_bc991f82_helper_func_cdecl

// @f4 0x1409f8b90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FastTravelCommand_lambda_c4d82778_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FastTravelCommand_lambda_c4d82778_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_FastTravelCommand_lambda_c4d82778_operator_call

// @f4 0x1409f8be0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FastTravelCommand_lambda_c4d82778_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FastTravelCommand_lambda_c4d82778_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_FastTravelCommand_lambda_c4d82778_helper_func_cdecl

// @f4 0x1409f8c60
namespace ns_CheckHardcoreFastTravelCommand_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PipboyCommand_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CheckHardcoreFastTravelCommand_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    PipboyCommand_dtor(apArg1, apArg2);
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
}   // namespace ns_CheckHardcoreFastTravelCommand_scalar_deleting_dtor

// @f4 0x1409f8cc0
namespace ns_FastTravelCommand_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PipboyCommand_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* FastTravelCommand_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    PipboyCommand_dtor(apArg1, apArg2);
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
}   // namespace ns_FastTravelCommand_scalar_deleting_dtor

// @f4 0x142a75f80  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FastTravelCommand();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FastTravelCommand() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FastTravelCommand);
}

// @f4 0x142a75fb0  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_FastTravelCommand()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a75fc0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FastTravelCommand {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FastTravelCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FastTravelCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FastTravelCommand);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FastTravelCommand

// @f4 0x142a75fd0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FastTravelCommand {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FastTravelCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FastTravelCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FastTravelCommand);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FastTravelCommand

// @f4 0x142a75fe0  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FastTravelCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FastTravelCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FastTravelCommand);
}

// @f4 0x142a75ff0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_FastTravelCommand {
extern float DEG_1_FastTravelCommand;
extern float real_41700000;
extern float DEG_15_FastTravelCommand;

void init_DEG_15_FastTravelCommand()
{
	DEG_15_FastTravelCommand = real_41700000 * DEG_1_FastTravelCommand;
}
}   // namespace ns_init_DEG_15_FastTravelCommand

// @f4 0x142a76010  bscore/bscoremath.h:44
namespace ns_init_DEG_1_FastTravelCommand {
extern float DEG_TO_RAD_FastTravelCommand;
extern float DEG_1_FastTravelCommand;

void init_DEG_1_FastTravelCommand()
{
    DEG_1_FastTravelCommand = DEG_TO_RAD_FastTravelCommand;
}
}   // namespace ns_init_DEG_1_FastTravelCommand

// @f4 0x142a76030  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_FastTravelCommand[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_FastTravelCommand()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_FastTravelCommand, 0);
}

// @f4 0x142a76040  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_FastTravelCommand;
extern float fBS2HkScaleSC_FastTravelCommand;

float init_bhkConvert_fBS2HkScaleSC_FastTravelCommand()
{
    fBS2HkScaleSC_FastTravelCommand = 1.0f / fHk2BSScaleSC_FastTravelCommand;
    return 1.0f / fHk2BSScaleSC_FastTravelCommand;
}

// @f4 0x142a76060  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_FastTravelCommand {
extern float DEG_15_FastTravelCommand;
extern float fMaxAngleToConsiderForwardC_FastTravelCommand;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_FastTravelCommand()
{
    fMaxAngleToConsiderForwardC_FastTravelCommand = DEG_15_FastTravelCommand;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_FastTravelCommand

// @f4 0x142a76080  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_FastTravelCommand {
extern float DEG_1_FastTravelCommand;
extern float fSmallAngleS_FastTravelCommand;

void init_Movement_Constants_fSmallAngleS_FastTravelCommand()
{
    fSmallAngleS_FastTravelCommand = DEG_1_FastTravelCommand;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_FastTravelCommand

// @f4 0x142a760a0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_FastTravelCommand {
extern float DEG_1_FastTravelCommand;
extern float fSmallAngleSpeedS_FastTravelCommand;

void init_Movement_Constants_fSmallAngleSpeedS_FastTravelCommand()
{
    fSmallAngleSpeedS_FastTravelCommand = DEG_1_FastTravelCommand;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_FastTravelCommand

// @f4 0x142a760c0  bshavok/bhkconvert.h:61
// Fills a three-float global (x, y, z) with one value from another global.
// src: reasoned name unknown; kept as the placeholder.

extern float fBS2HkScaleSC_FastTravelCommand;
extern float vBS2HkScaleSC_FastTravelCommand;
extern float vBS2HkScaleSC_m128_f32_1_FastTravelCommand;
extern float vBS2HkScaleSC_m128_f32_2_FastTravelCommand;

void init_bhkConvert_vBS2HkScaleSC_FastTravelCommand()
{
    float value = fBS2HkScaleSC_FastTravelCommand;
    vBS2HkScaleSC_FastTravelCommand = value;
    vBS2HkScaleSC_m128_f32_1_FastTravelCommand = value;
    vBS2HkScaleSC_m128_f32_2_FastTravelCommand = value;
}

// @f4 0x142a760f0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_FastTravelCommand {
extern float fHk2BSScaleSC_FastTravelCommand;
extern float vHk2BSScaleSC_FastTravelCommand;
extern float vHk2BSScaleSC_m128_f32_1_FastTravelCommand;
extern float vHk2BSScaleSC_m128_f32_2_FastTravelCommand;

void init_bhkConvert_vHk2BSScaleSC_FastTravelCommand()
{
	vHk2BSScaleSC_FastTravelCommand = fHk2BSScaleSC_FastTravelCommand;
	vHk2BSScaleSC_m128_f32_1_FastTravelCommand = fHk2BSScaleSC_FastTravelCommand;
	vHk2BSScaleSC_m128_f32_2_FastTravelCommand = fHk2BSScaleSC_FastTravelCommand;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_FastTravelCommand

// @f4 0x142bc7310
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FastTravelCommand {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FastTravelCommand()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FastTravelCommand

// @f4 0x142bc7370
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FastTravelCommand {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FastTravelCommand()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FastTravelCommand

// @f4 0x142bc7380
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FastTravelCommand()
{
}

// @f4 0x142bc7390
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FastTravelCommand {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FastTravelCommand()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FastTravelCommand
