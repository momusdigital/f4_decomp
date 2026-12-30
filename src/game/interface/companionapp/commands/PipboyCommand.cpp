// Functions of game/interface/companionapp/commands/PipboyCommand in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "types/PipboyCommandResult.h"
#include "types/PipboyCommand.h"

// @f4 0x1409f9470  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyCommand_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool PipboyCommand_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_PipboyCommand_lambda_3917b636_operator_call

// @f4 0x1409f94c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyCommand_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyCommand_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyCommand_lambda_4b841932_operator_call

// @f4 0x1409f9510  game/interface/companionapp/commands/PipboyCommand.cpp:32
namespace ns_PipboyCommand_ctor {
struct PipboyCommand;

struct PipboyCommand
{
	void** pVtable;
	unsigned int uiId;
	char pad0c[0x4];
	unsigned __int64 pValidationResult;
	unsigned __int64 pExecutionResult;
	unsigned char IsReadOnly;
};

extern void* PipboyCommand_vftable[];

PipboyCommand* PipboyCommand_ctor(PipboyCommand* apThis, unsigned int auiId)
{
	apThis->uiId = (unsigned int)auiId;
	apThis->pVtable = PipboyCommand_vftable;
	apThis->pValidationResult = 0;
	apThis->pExecutionResult = 0;
	apThis->IsReadOnly = 0;
	return apThis;
}
}   // namespace ns_PipboyCommand_ctor

// @f4 0x1409f9540  game/interface/companionapp/commands/PipboyCommand.cpp:38
namespace ns_PipboyCommand_dtor {
extern "C" void* PipboyCommand_vftable;

struct PipboyCommand {
    void* vtable;
    uint64_t unk08;
    PipboyCommandResult* pValidationResult;
    PipboyCommandResult* pExecutionResult;
};

extern "C" void PipboyCommand_dtor(PipboyCommand* self)
{
    self->vtable = &PipboyCommand_vftable;
    void* p10 = self->pValidationResult;
    if (p10 != nullptr) {
        void** vt = *reinterpret_cast<void***>(p10);
        delete reinterpret_cast<PipboyCommandResult*>(p10);
    }
    void* p18 = self->pExecutionResult;
    if (p18 != nullptr) {
        void** vt = *reinterpret_cast<void***>(p18);
        delete reinterpret_cast<PipboyCommandResult*>(p18);
    }
}
}   // namespace ns_PipboyCommand_dtor

// @f4 0x1409f9590  game/interface/companionapp/commands/PipboyCommand.cpp:46
namespace ns_PipboyCommand_Validate {
// src: reasoned name unknown; kept as the placeholder.

extern void* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

bool PipboyDataManager_IsReadOnly(void* obj);
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, bool aligned);
void* PipboyCommandResult_ctor(void* mem, uint32_t count, uint64_t a, uint64_t b);

class PipboyCommandResult;
struct PipboyCommand {
    virtual void unk00();
    virtual void Init();
    virtual void* DoValidate();
    uint32_t uiId;
    uint32_t pad0c;
    void* pValidationResult;
    uint64_t pExecutionResult;
    uint8_t IsReadOnly;

    void PipboyCommand_Validate();
};

// Creates the backing object: a fresh heap object when allowed, otherwise the virtual default.
void PipboyCommand::PipboyCommand_Validate()
{
    if (!IsReadOnly && PipboyDataManager_IsReadOnly(BSTSingletonSDMBase_pinstanceS_PipboyDataManager)) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, false);
        pValidationResult = mem ? PipboyCommandResult_ctor(mem, uiId, 0, 0) : mem;
    } else {
        pValidationResult = DoValidate();
    }
}
}   // namespace ns_PipboyCommand_Validate

// @f4 0x1409f9630  game/interface/companionapp/commands/PipboyCommand.cpp:66
// src: reasoned name. An object that caches the answer of its virtual slot 3 at +0x18.
class CachesSlot3 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void* Compute();  // 03 (reasoned name)

    char unk08[0x10];  // 08
    void* cached;      // 18
};

// src: reasoned name. Asks virtual slot 3 and keeps the answer.
void PipboyCommand_Execute(CachesSlot3* object)
{
    object->cached = object->Compute();
}

// @f4 0x1409f9650  game/interface/companionapp/commands/PipboyCommand.cpp:77
namespace ns_PipboyCommand_DoValidate {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t a, uint32_t b, uint32_t c);
extern "C" void PipboyCommandResult_ctor(void* self, uint32_t a, bool b, uint32_t c);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;


extern "C" void PipboyCommand_DoValidate(const PipboyCommand* self)
{
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10U, 0U, 0U);
    if (result != nullptr) {
        PipboyCommandResult_ctor(result, self->uiId, true, 0U);
    }
}
}   // namespace ns_PipboyCommand_DoValidate

// @f4 0x1409f96d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyCommand_lambda_c231b5c0_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool PipboyCommand_lambda_c231b5c0_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_PipboyCommand_lambda_c231b5c0_operator_call

// @f4 0x1409f9750  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyCommand_lambda_eea52224_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool PipboyCommand_lambda_eea52224_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_PipboyCommand_lambda_eea52224_operator_call

// @f4 0x1409f97e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyCommand_lambda_4b6a5454_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PipboyCommand_lambda_4b6a5454_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboyCommand_lambda_4b6a5454_operator_call

// @f4 0x1409f9800  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyCommand_lambda_4b6a5454_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PipboyCommand_lambda_4b6a5454_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboyCommand_lambda_4b6a5454_helper_func_cdecl

// @f4 0x1409f9850  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyCommand_lambda_58035552_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyCommand_lambda_58035552_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyCommand_lambda_58035552_operator_call

// @f4 0x1409f98a0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyCommand_lambda_58035552_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x1409f9900
namespace ns_PipboyCommand_scalar_deleting_dtor {
struct PipboyCommand;
struct PipboyCommandResult;
struct Object3;

struct PipboyCommand
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    PipboyCommandResult* pValidationResult; // +0x10
    Object3* pExecutionResult; // +0x18
};

struct PipboyCommandResult
{
    virtual void* vf0(int);
};

struct Object3
{
    virtual void* vf0(int);
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char PipboyCommand_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* PipboyCommand_scalar_deleting_dtor(PipboyCommand* apArg1, int apArg2)
{
    apArg1->m0 = PipboyCommand_vftable;
    if (apArg1->pValidationResult != 0)
    {
        apArg1->pValidationResult->vf0(1);
    }
    if (apArg1->pExecutionResult != 0)
    {
        apArg1->pExecutionResult->vf0(1);
    }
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
}   // namespace ns_PipboyCommand_scalar_deleting_dtor

// @f4 0x142a76320  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyCommand {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyCommand();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyCommand() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyCommand);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyCommand

// @f4 0x142a76350  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PipboyCommand()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a76360  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyCommand {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyCommand);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyCommand

// @f4 0x142a76370  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyCommand {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyCommand);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyCommand

// @f4 0x142a76380  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyCommand {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyCommand);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyCommand

// @f4 0x142a76390  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PipboyCommand {
extern float DEG_1_PipboyCommand;
extern float real_41700000;
extern float DEG_15_PipboyCommand;

void init_DEG_15_PipboyCommand()
{
	DEG_15_PipboyCommand = real_41700000 * DEG_1_PipboyCommand;
}
}   // namespace ns_init_DEG_15_PipboyCommand

// @f4 0x142a763b0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_PipboyCommand {
extern float DEG_TO_RAD_PipboyCommand;
extern float DEG_1_PipboyCommand;

void init_DEG_1_PipboyCommand()
{
    DEG_1_PipboyCommand = DEG_TO_RAD_PipboyCommand;
}
}   // namespace ns_init_DEG_1_PipboyCommand

// @f4 0x142a763d0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PipboyCommand[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PipboyCommand()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PipboyCommand, 0);
}

// @f4 0x142a763e0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyCommand {
extern float fHk2BSScaleSC_PipboyCommand;
extern float fBS2HkScaleSC_PipboyCommand;

float init_bhkConvert_fBS2HkScaleSC_PipboyCommand()
{
    fBS2HkScaleSC_PipboyCommand = 1.0f / fHk2BSScaleSC_PipboyCommand;
    return 1.0f / fHk2BSScaleSC_PipboyCommand;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyCommand

// @f4 0x142a76400  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyCommand {
extern float DEG_15_PipboyCommand;
extern float fMaxAngleToConsiderForwardC_PipboyCommand;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyCommand()
{
    fMaxAngleToConsiderForwardC_PipboyCommand = DEG_15_PipboyCommand;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyCommand

// @f4 0x142a76420  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PipboyCommand {
extern float DEG_1_PipboyCommand;
extern float fSmallAngleS_PipboyCommand;

void init_Movement_Constants_fSmallAngleS_PipboyCommand()
{
    fSmallAngleS_PipboyCommand = DEG_1_PipboyCommand;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PipboyCommand

// @f4 0x142a76440  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyCommand {
extern float DEG_1_PipboyCommand;
extern float fSmallAngleSpeedS_PipboyCommand;

void init_Movement_Constants_fSmallAngleSpeedS_PipboyCommand()
{
    fSmallAngleSpeedS_PipboyCommand = DEG_1_PipboyCommand;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyCommand

// @f4 0x142a76460  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyCommand {
extern float fBS2HkScaleSC_PipboyCommand;
extern float vBS2HkScaleSC_PipboyCommand;
extern float vBS2HkScaleSC_m128_f32_1_PipboyCommand;
extern float vBS2HkScaleSC_m128_f32_2_PipboyCommand;

void init_bhkConvert_vBS2HkScaleSC_PipboyCommand()
{
	vBS2HkScaleSC_PipboyCommand = fBS2HkScaleSC_PipboyCommand;
	vBS2HkScaleSC_m128_f32_1_PipboyCommand = fBS2HkScaleSC_PipboyCommand;
	vBS2HkScaleSC_m128_f32_2_PipboyCommand = fBS2HkScaleSC_PipboyCommand;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyCommand

// @f4 0x142a76490  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyCommand {
extern float fHk2BSScaleSC_PipboyCommand;
extern float vHk2BSScaleSC_PipboyCommand;
extern float vHk2BSScaleSC_m128_f32_1_PipboyCommand;
extern float vHk2BSScaleSC_m128_f32_2_PipboyCommand;

void init_bhkConvert_vHk2BSScaleSC_PipboyCommand()
{
	vHk2BSScaleSC_PipboyCommand = fHk2BSScaleSC_PipboyCommand;
	vHk2BSScaleSC_m128_f32_1_PipboyCommand = fHk2BSScaleSC_PipboyCommand;
	vHk2BSScaleSC_m128_f32_2_PipboyCommand = fHk2BSScaleSC_PipboyCommand;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyCommand

// @f4 0x142bc7450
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

// @f4 0x142bc74b0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyCommand()
{
}

// @f4 0x142bc74c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyCommand {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyCommand()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyCommand

// @f4 0x142bc74d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyCommand {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyCommand()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyCommand
