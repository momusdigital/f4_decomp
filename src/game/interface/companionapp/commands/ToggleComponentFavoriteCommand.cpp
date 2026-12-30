// Functions of game/interface/companionapp/commands/ToggleComponentFavoriteCommand in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"

// @f4 0x1409fb1c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ToggleComponentFavoriteCommand_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool ToggleComponentFavoriteCommand_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_ToggleComponentFavoriteCommand_lambda_3917b636_operator_call

// @f4 0x1409fb210  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ToggleComponentFavoriteCommand_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ToggleComponentFavoriteCommand_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_ToggleComponentFavoriteCommand_lambda_4b841932_operator_call

// @f4 0x1409fb260  game/interface/companionapp/commands/ToggleComponentFavoriteCommand.cpp:31
class PipboyCommand
{
public:
    PipboyCommand(unsigned int auiId) throw();
    virtual ~PipboyCommand();
    char pad08[0x20];
};

// src: PC_PDB_2019 0x1409fb260
class ToggleComponentFavoriteCommand : public PipboyCommand
{
public:
    ToggleComponentFavoriteCommand(unsigned int auiId) throw();
    virtual ~ToggleComponentFavoriteCommand();

    unsigned int uiInventoryVersion;    // 0x28
    unsigned int uiComponentID;         // 0x2c
};

ToggleComponentFavoriteCommand::ToggleComponentFavoriteCommand(unsigned int auiId) throw()
    : PipboyCommand(auiId), uiInventoryVersion(0), uiComponentID(0)
{
}

// @f4 0x1409fb290  game/interface/companionapp/commands/ToggleComponentFavoriteCommand.cpp:37
namespace ns_ToggleComponentFavoriteCommand_Init {
struct ToggleComponentFavoriteCommand;

struct ToggleComponentFavoriteCommand
{
	char pad00[0x28];
	unsigned int uiInventoryVersion;
	unsigned int uiComponentID;
};

unsigned __int64 Json_Value_operator_index_uint_jsoncpp(unsigned __int64, unsigned int);
unsigned int Json_Value_asUInt(unsigned __int64);

void ToggleComponentFavoriteCommand_Init(ToggleComponentFavoriteCommand* apThis, unsigned __int64 arParams)
{
	unsigned __int64 jsoncpp = Json_Value_operator_index_uint_jsoncpp(arParams, 0);
	unsigned __int64 v0 = jsoncpp;
	unsigned int asUInt = Json_Value_asUInt(v0);
	apThis->uiComponentID = (unsigned int)asUInt;
	unsigned __int64 v1 = asUInt;
	unsigned __int64 jsoncpp2 = Json_Value_operator_index_uint_jsoncpp(arParams, 1);
	unsigned __int64 v2 = jsoncpp2;
	unsigned int asUInt2 = Json_Value_asUInt(v2);
	unsigned __int64 v3 = asUInt2;
	apThis->uiInventoryVersion = (unsigned int)v3;
}
}   // namespace ns_ToggleComponentFavoriteCommand_Init

// @f4 0x1409fb2e0  game/interface/companionapp/commands/ToggleComponentFavoriteCommand.cpp:46
namespace ns_ToggleComponentFavoriteCommand_DoValidate {
struct LocalMemoryManager;

struct MemoryManagerCopy;
extern LocalMemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(LocalMemoryManager*,int32_t*);
void* MemoryManager_Allocate(LocalMemoryManager*,size_t,uint32_t,bool);

struct ToggleComponentFavoriteCommand {
    uint8_t unk00[8];
    uint32_t uiId;
    uint8_t unk0c[0x1c];
    uint32_t uiInventoryVersion;
};

extern uint8_t* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;

uint32_t PipboyInventoryData_QInventoryVersion(void* source);
void* PipboyCommandResult_ctor(void* object, uint32_t id, bool satisfied, uint32_t flags);

void* ToggleComponentFavoriteCommand_DoValidate(const ToggleComponentFavoriteCommand* request)
{
    bool satisfied = request->uiInventoryVersion == PipboyInventoryData_QInventoryVersion(BSTSingletonSDMBase_pinstanceS_PipboyDataManager + 0x358);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState((LocalMemoryManager*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate((LocalMemoryManager*)&MemoryManager_Instance_cbuffer, 0x10, 0, false);
    if (memory)
        return PipboyCommandResult_ctor(memory, request->uiId, satisfied, 0);
    return 0;
}
}   // namespace ns_ToggleComponentFavoriteCommand_DoValidate

// @f4 0x1409fb370  game/interface/companionapp/commands/ToggleComponentFavoriteCommand.cpp:54
namespace ns_ToggleComponentFavoriteCommand_DoExecute {
struct ToggleComponentFavoriteCommand;

struct ToggleComponentFavoriteCommand
{
	char pad00[0x8];
	unsigned int uiId;
	char pad0c[0x20];
	unsigned int uiComponentID;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void PipboyInventoryMenu_ToggleComponentFavorite(unsigned int);
void MemoryManager_UpdateInitState(void*, void*);
void PipboyCommandResult_ctor(unsigned __int64, unsigned int, unsigned char, unsigned int);

void ToggleComponentFavoriteCommand_DoExecute(ToggleComponentFavoriteCommand* apThis)
{
	PipboyInventoryMenu_ToggleComponentFavorite(apThis->uiComponentID);
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r2 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false);
	if (r2)
	{
	PipboyCommandResult_ctor(r2, apThis->uiId, 1, 0);
	return;
	}
}
}   // namespace ns_ToggleComponentFavoriteCommand_DoExecute

// @f4 0x1409fb3f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ToggleComponentFavoriteCommand_lambda_ae548c16_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool ToggleComponentFavoriteCommand_lambda_ae548c16_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_ToggleComponentFavoriteCommand_lambda_ae548c16_operator_call

// @f4 0x1409fb470  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ToggleComponentFavoriteCommand_lambda_9acd2f15_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool ToggleComponentFavoriteCommand_lambda_9acd2f15_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_ToggleComponentFavoriteCommand_lambda_9acd2f15_operator_call

// @f4 0x1409fb500  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ToggleComponentFavoriteCommand_lambda_ac8b09ed_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ToggleComponentFavoriteCommand_lambda_ac8b09ed_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ToggleComponentFavoriteCommand_lambda_ac8b09ed_operator_call

// @f4 0x1409fb520  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ToggleComponentFavoriteCommand_lambda_ac8b09ed_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool ToggleComponentFavoriteCommand_lambda_ac8b09ed_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ToggleComponentFavoriteCommand_lambda_ac8b09ed_helper_func_cdecl

// @f4 0x1409fb570  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ToggleComponentFavoriteCommand_lambda_349e365c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ToggleComponentFavoriteCommand_lambda_349e365c_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_ToggleComponentFavoriteCommand_lambda_349e365c_operator_call

// @f4 0x1409fb5c0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ToggleComponentFavoriteCommand_lambda_349e365c_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1409fb630
namespace ns_ToggleComponentFavoriteCommand_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PipboyCommand_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ToggleComponentFavoriteCommand_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_ToggleComponentFavoriteCommand_scalar_deleting_dtor

// @f4 0x142a76c60  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ToggleComponentFavoriteCommand {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ToggleComponentFavoriteCommand();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ToggleComponentFavoriteCommand() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ToggleComponentFavoriteCommand);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ToggleComponentFavoriteCommand

// @f4 0x142a76c90  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ToggleComponentFavoriteCommand()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a76ca0  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a76cf0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ToggleComponentFavoriteCommand {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ToggleComponentFavoriteCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ToggleComponentFavoriteCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ToggleComponentFavoriteCommand);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ToggleComponentFavoriteCommand

// @f4 0x142a76d00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ToggleComponentFavoriteCommand {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ToggleComponentFavoriteCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ToggleComponentFavoriteCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ToggleComponentFavoriteCommand);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ToggleComponentFavoriteCommand

// @f4 0x142a76d10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ToggleComponentFavoriteCommand {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ToggleComponentFavoriteCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ToggleComponentFavoriteCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ToggleComponentFavoriteCommand);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ToggleComponentFavoriteCommand

// @f4 0x142a76d20  bscore/bscoremath.h:47
extern float DEG_1_ToggleComponentFavoriteCommand;
extern float real_41700000;
extern float DEG_15_ToggleComponentFavoriteCommand;

void init_DEG_15_ToggleComponentFavoriteCommand()
{
	DEG_15_ToggleComponentFavoriteCommand = real_41700000 * DEG_1_ToggleComponentFavoriteCommand;
}

// @f4 0x142a76d40  bscore/bscoremath.h:44
namespace ns_init_DEG_1_ToggleComponentFavoriteCommand {
extern float DEG_TO_RAD_ToggleComponentFavoriteCommand;
extern float DEG_1_ToggleComponentFavoriteCommand;

void init_DEG_1_ToggleComponentFavoriteCommand()
{
    DEG_1_ToggleComponentFavoriteCommand = DEG_TO_RAD_ToggleComponentFavoriteCommand;
}
}   // namespace ns_init_DEG_1_ToggleComponentFavoriteCommand

// @f4 0x142a76d60  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_ToggleComponentFavoriteCommand[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ToggleComponentFavoriteCommand()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ToggleComponentFavoriteCommand, 0);
}

// @f4 0x142a76d70  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_ToggleComponentFavoriteCommand {
extern float fHk2BSScaleSC_ToggleComponentFavoriteCommand;
extern float fBS2HkScaleSC_ToggleComponentFavoriteCommand;

float init_bhkConvert_fBS2HkScaleSC_ToggleComponentFavoriteCommand()
{
    fBS2HkScaleSC_ToggleComponentFavoriteCommand = 1.0f / fHk2BSScaleSC_ToggleComponentFavoriteCommand;
    return 1.0f / fHk2BSScaleSC_ToggleComponentFavoriteCommand;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ToggleComponentFavoriteCommand

// @f4 0x142a76d90  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ToggleComponentFavoriteCommand {
extern float DEG_15_ToggleComponentFavoriteCommand;
extern float fMaxAngleToConsiderForwardC_ToggleComponentFavoriteCommand;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ToggleComponentFavoriteCommand()
{
    fMaxAngleToConsiderForwardC_ToggleComponentFavoriteCommand = DEG_15_ToggleComponentFavoriteCommand;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ToggleComponentFavoriteCommand

// @f4 0x142a76db0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_ToggleComponentFavoriteCommand {
extern float DEG_1_ToggleComponentFavoriteCommand;
extern float fSmallAngleS_ToggleComponentFavoriteCommand;

void init_Movement_Constants_fSmallAngleS_ToggleComponentFavoriteCommand()
{
    fSmallAngleS_ToggleComponentFavoriteCommand = DEG_1_ToggleComponentFavoriteCommand;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ToggleComponentFavoriteCommand

// @f4 0x142a76dd0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ToggleComponentFavoriteCommand {
extern float DEG_1_ToggleComponentFavoriteCommand;
extern float fSmallAngleSpeedS_ToggleComponentFavoriteCommand;

void init_Movement_Constants_fSmallAngleSpeedS_ToggleComponentFavoriteCommand()
{
    fSmallAngleSpeedS_ToggleComponentFavoriteCommand = DEG_1_ToggleComponentFavoriteCommand;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ToggleComponentFavoriteCommand

// @f4 0x142a76df0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_ToggleComponentFavoriteCommand {
extern float fBS2HkScaleSC_ToggleComponentFavoriteCommand;
extern float vBS2HkScaleSC_ToggleComponentFavoriteCommand;
extern float vBS2HkScaleSC_m128_f32_1_ToggleComponentFavoriteCommand;
extern float vBS2HkScaleSC_m128_f32_2_ToggleComponentFavoriteCommand;

void init_bhkConvert_vBS2HkScaleSC_ToggleComponentFavoriteCommand()
{
	vBS2HkScaleSC_ToggleComponentFavoriteCommand = fBS2HkScaleSC_ToggleComponentFavoriteCommand;
	vBS2HkScaleSC_m128_f32_1_ToggleComponentFavoriteCommand = fBS2HkScaleSC_ToggleComponentFavoriteCommand;
	vBS2HkScaleSC_m128_f32_2_ToggleComponentFavoriteCommand = fBS2HkScaleSC_ToggleComponentFavoriteCommand;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ToggleComponentFavoriteCommand

// @f4 0x142a76e20  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_ToggleComponentFavoriteCommand;
extern float vHk2BSScaleSC_ToggleComponentFavoriteCommand;
extern float vHk2BSScaleSC_m128_f32_1_ToggleComponentFavoriteCommand;
extern float vHk2BSScaleSC_m128_f32_2_ToggleComponentFavoriteCommand;

void init_bhkConvert_vHk2BSScaleSC_ToggleComponentFavoriteCommand()
{
	vHk2BSScaleSC_ToggleComponentFavoriteCommand = fHk2BSScaleSC_ToggleComponentFavoriteCommand;
	vHk2BSScaleSC_m128_f32_1_ToggleComponentFavoriteCommand = fHk2BSScaleSC_ToggleComponentFavoriteCommand;
	vHk2BSScaleSC_m128_f32_2_ToggleComponentFavoriteCommand = fHk2BSScaleSC_ToggleComponentFavoriteCommand;
}

// @f4 0x142bc7760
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

// @f4 0x142bc77c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ToggleComponentFavoriteCommand {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ToggleComponentFavoriteCommand()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ToggleComponentFavoriteCommand

// @f4 0x142bc77d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ToggleComponentFavoriteCommand {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ToggleComponentFavoriteCommand()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ToggleComponentFavoriteCommand

// @f4 0x142bc77e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ToggleComponentFavoriteCommand {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ToggleComponentFavoriteCommand()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ToggleComponentFavoriteCommand
