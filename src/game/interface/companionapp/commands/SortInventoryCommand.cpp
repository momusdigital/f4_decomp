// Functions of game/interface/companionapp/commands/SortInventoryCommand in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "types/PipboyCommandResult.h"

// @f4 0x1409fac70  bsmain/BSQueuedResourceCollection.h:216
namespace ns_SortInventoryCommand_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool SortInventoryCommand_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_SortInventoryCommand_lambda_3917b636_operator_call

// @f4 0x1409facc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SortInventoryCommand_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SortInventoryCommand_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_SortInventoryCommand_lambda_4b841932_operator_call

// @f4 0x1409fad10  game/interface/companionapp/commands/SortInventoryCommand.cpp:30
struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned int uiValue;
};
extern void* SortInventoryCommand_vftable[];
void PipboyCommand_ctor(Object* apThis);

Object* SortInventoryCommand_ctor(Object* apThis)
{
	PipboyCommand_ctor(apThis);
	apThis->pVtable = SortInventoryCommand_vftable;
	apThis->uiValue = 0x7fffffff;
	return apThis;
}

// @f4 0x1409fad40  game/interface/companionapp/commands/SortInventoryCommand.cpp:36
uint64_t Json_Value_size(uint64_t);
uint64_t Json_Value_operator_index_uint_jsoncpp(uint64_t, uint32_t);
uint64_t Json_Value_isInt(uint64_t);
uint64_t Json_Value_asInt(uint64_t);

uint64_t SortInventoryCommand_Init(uint64_t self, uint64_t arParams)
{
    const uint64_t callResult1 = Json_Value_size(arParams);
    if (static_cast<uint32_t>(callResult1) != 1) {
        return callResult1;
    }
    const uint64_t callResult2 = Json_Value_operator_index_uint_jsoncpp(arParams, 0);
    const uint64_t callResult3 = Json_Value_isInt(callResult2);
    if (static_cast<uint8_t>(callResult3) == 0) {
        return callResult3;
    }
    const uint64_t callResult4 = Json_Value_operator_index_uint_jsoncpp(arParams, 0);
    const uint64_t callResult5 = Json_Value_asInt(callResult4);
    *reinterpret_cast<uint32_t*>(self + 0x28) = static_cast<uint32_t>(callResult5);
    return callResult5;
}

// @f4 0x1409fada0  game/interface/companionapp/commands/SortInventoryCommand.cpp:50
namespace ns_SortInventoryCommand_DoValidate {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern int32_t MemoryManager_Instance_uiinitFence;

extern "C" void MemoryManager_UpdateInitState(void* __restrict manager, int32_t* __restrict state);
extern "C" void* MemoryManager_Allocate(void* manager, size_t size, uint64_t alignment, bool aligned);


class PipboyCommand {
public:
    virtual ~PipboyCommand();
    virtual void Init();
    uint32_t CommandId;
    uint32_t field0c;
    uint64_t pValidationResult;
    uint64_t pExecutionResult;
    uint64_t field20;
};

class SortInventoryCommand : public PipboyCommand {
public:
    virtual PipboyCommandResult const* DoValidate() const;
    int32_t CurrentFilterIndex;
};

extern "C" PipboyCommandResult* PipboyCommandResult_ctor(PipboyCommandResult* __restrict result, uint32_t commandId, bool succeeded, bool shouldReply);

// src: PC_PDB_2019 0x1409fada0
PipboyCommandResult const* SortInventoryCommand::DoValidate() const
{
    if (2 != MemoryManager_Instance_uiinitFence)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    PipboyCommandResult* result = static_cast<PipboyCommandResult*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, false));
    if (result) {
        return 0 <= CurrentFilterIndex && static_cast<unsigned int>(CurrentFilterIndex) < 7 ? PipboyCommandResult_ctor(result, CommandId, true, 0) : PipboyCommandResult_ctor(result, CommandId, false, 0);
    }
    return nullptr;
}
}   // namespace ns_SortInventoryCommand_DoValidate

// @f4 0x1409fae30  game/interface/companionapp/commands/SortInventoryCommand.cpp:56
struct MemoryManager;
struct InventoryCommand;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Takes memory from the game heap, setting the heap up first if needed.
inline void* GameHeapAllocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Command that re-sorts an inventory menu.
struct SortInventoryCommand
{
    void* vtable;
    uint32_t menuMode;   // 0x08
    uint8_t pad0c[0x1c];
    uint32_t sortType;   // 0x28

    InventoryCommand* DoExecute();
};

void PipboyInventoryMenu_SortItems(uint32_t sortType);
InventoryCommand* PipboyCommandResult_ctor(void* memory, uint32_t menuMode, bool refresh, void* item);

// Applies the sort, then creates the follow-up refresh command.
InventoryCommand* SortInventoryCommand::DoExecute()
{
    PipboyInventoryMenu_SortItems(sortType);
    void* memory = GameHeapAllocate(0x10);
    return memory ? PipboyCommandResult_ctor(memory, menuMode, true, 0) : 0;
}

// @f4 0x1409faeb0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_SortInventoryCommand_lambda_cb42747c_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool SortInventoryCommand_lambda_cb42747c_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_SortInventoryCommand_lambda_cb42747c_operator_call

// @f4 0x1409faf30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_SortInventoryCommand_lambda_fe057d82_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool SortInventoryCommand_lambda_fe057d82_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_SortInventoryCommand_lambda_fe057d82_operator_call

// @f4 0x1409fafc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SortInventoryCommand_lambda_762dbd03_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool SortInventoryCommand_lambda_762dbd03_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_SortInventoryCommand_lambda_762dbd03_operator_call

// @f4 0x1409fafe0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SortInventoryCommand_lambda_762dbd03_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool SortInventoryCommand_lambda_762dbd03_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_SortInventoryCommand_lambda_762dbd03_helper_func_cdecl

// @f4 0x1409fb030  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SortInventoryCommand_lambda_de0a3106_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SortInventoryCommand_lambda_de0a3106_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_SortInventoryCommand_lambda_de0a3106_operator_call

// @f4 0x1409fb080  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SortInventoryCommand_lambda_de0a3106_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SortInventoryCommand_lambda_de0a3106_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_SortInventoryCommand_lambda_de0a3106_helper_func_cdecl

// @f4 0x1409fb0f0
namespace ns_SortInventoryCommand_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PipboyCommand_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* SortInventoryCommand_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_SortInventoryCommand_scalar_deleting_dtor

// @f4 0x142a76a70  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SortInventoryCommand {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SortInventoryCommand();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SortInventoryCommand() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SortInventoryCommand);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SortInventoryCommand

// @f4 0x142a76aa0  bsmain/bspointerhandlemanager.h:614
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
extern void BSReadWriteLock_ctor(void* object);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_SortInventoryCommand() {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a76ab0  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a76b00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SortInventoryCommand {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SortInventoryCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SortInventoryCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SortInventoryCommand);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SortInventoryCommand

// @f4 0x142a76b10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SortInventoryCommand {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SortInventoryCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SortInventoryCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SortInventoryCommand);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SortInventoryCommand

// @f4 0x142a76b20  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SortInventoryCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SortInventoryCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SortInventoryCommand);
}

// @f4 0x142a76b30  bscore/bscoremath.h:47
namespace ns_init_DEG_15_SortInventoryCommand {
extern float DEG_1_SortInventoryCommand;
extern float real_41700000;
extern float DEG_15_SortInventoryCommand;

void init_DEG_15_SortInventoryCommand()
{
	DEG_15_SortInventoryCommand = real_41700000 * DEG_1_SortInventoryCommand;
}
}   // namespace ns_init_DEG_15_SortInventoryCommand

// @f4 0x142a76b50  bscore/bscoremath.h:44
namespace ns_init_DEG_1_SortInventoryCommand {
extern float DEG_TO_RAD_SortInventoryCommand;
extern float DEG_1_SortInventoryCommand;

void init_DEG_1_SortInventoryCommand()
{
    DEG_1_SortInventoryCommand = DEG_TO_RAD_SortInventoryCommand;
}
}   // namespace ns_init_DEG_1_SortInventoryCommand

// @f4 0x142a76b70  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_SortInventoryCommand[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_SortInventoryCommand()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_SortInventoryCommand, 0);
}

// @f4 0x142a76b80  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_SortInventoryCommand {
extern float fHk2BSScaleSC_SortInventoryCommand;
extern float fBS2HkScaleSC_SortInventoryCommand;

float init_bhkConvert_fBS2HkScaleSC_SortInventoryCommand()
{
    fBS2HkScaleSC_SortInventoryCommand = 1.0f / fHk2BSScaleSC_SortInventoryCommand;
    return 1.0f / fHk2BSScaleSC_SortInventoryCommand;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_SortInventoryCommand

// @f4 0x142a76ba0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_SortInventoryCommand {
extern float DEG_15_SortInventoryCommand;
extern float fMaxAngleToConsiderForwardC_SortInventoryCommand;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_SortInventoryCommand()
{
    fMaxAngleToConsiderForwardC_SortInventoryCommand = DEG_15_SortInventoryCommand;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_SortInventoryCommand

// @f4 0x142a76bc0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_SortInventoryCommand {
extern float DEG_1_SortInventoryCommand;
extern float fSmallAngleS_SortInventoryCommand;

void init_Movement_Constants_fSmallAngleS_SortInventoryCommand()
{
    fSmallAngleS_SortInventoryCommand = DEG_1_SortInventoryCommand;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_SortInventoryCommand

// @f4 0x142a76be0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_SortInventoryCommand {
extern float DEG_1_SortInventoryCommand;
extern float fSmallAngleSpeedS_SortInventoryCommand;

void init_Movement_Constants_fSmallAngleSpeedS_SortInventoryCommand()
{
    fSmallAngleSpeedS_SortInventoryCommand = DEG_1_SortInventoryCommand;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_SortInventoryCommand

// @f4 0x142a76c00  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_SortInventoryCommand;
extern float vBS2HkScaleSC_SortInventoryCommand;
extern float vBS2HkScaleSC_m128_f32_1_SortInventoryCommand;
extern float vBS2HkScaleSC_m128_f32_2_SortInventoryCommand;

void init_bhkConvert_vBS2HkScaleSC_SortInventoryCommand()
{
	vBS2HkScaleSC_SortInventoryCommand = fBS2HkScaleSC_SortInventoryCommand;
	vBS2HkScaleSC_m128_f32_1_SortInventoryCommand = fBS2HkScaleSC_SortInventoryCommand;
	vBS2HkScaleSC_m128_f32_2_SortInventoryCommand = fBS2HkScaleSC_SortInventoryCommand;
}

// @f4 0x142a76c30  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_SortInventoryCommand {
extern float fHk2BSScaleSC_SortInventoryCommand;
extern float vHk2BSScaleSC_SortInventoryCommand;
extern float vHk2BSScaleSC_m128_f32_1_SortInventoryCommand;
extern float vHk2BSScaleSC_m128_f32_2_SortInventoryCommand;

void init_bhkConvert_vHk2BSScaleSC_SortInventoryCommand()
{
	vHk2BSScaleSC_SortInventoryCommand = fHk2BSScaleSC_SortInventoryCommand;
	vHk2BSScaleSC_m128_f32_1_SortInventoryCommand = fHk2BSScaleSC_SortInventoryCommand;
	vHk2BSScaleSC_m128_f32_2_SortInventoryCommand = fHk2BSScaleSC_SortInventoryCommand;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_SortInventoryCommand

// @f4 0x142bc76d0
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

// @f4 0x142bc7730
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SortInventoryCommand {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SortInventoryCommand()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SortInventoryCommand

// @f4 0x142bc7740
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SortInventoryCommand {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SortInventoryCommand()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SortInventoryCommand

// @f4 0x142bc7750
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SortInventoryCommand {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SortInventoryCommand()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SortInventoryCommand
