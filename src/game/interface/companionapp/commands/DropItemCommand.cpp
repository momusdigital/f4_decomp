// Functions of game/interface/companionapp/commands/DropItemCommand in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/Member38_Object.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "types/PipboyCommandResult.h"
#include "types/PipboyCommand.h"

// @f4 0x1409f7e40  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DropItemCommand_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool DropItemCommand_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_DropItemCommand_lambda_3917b636_operator_call

// @f4 0x1409f7e90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DropItemCommand_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool DropItemCommand_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_DropItemCommand_lambda_4b841932_operator_call

// @f4 0x1409f7ee0  game/interface/companionapp/commands/DropItemCommand.cpp:32
namespace ns_DropItemCommand_ctor {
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

class CommandBase_PipboyCommand_ctor
{
public:
    CommandBase_PipboyCommand_ctor();
    virtual void Dummy0();
    char pad[0x20];
};

class DropItemCommand : public CommandBase_PipboyCommand_ctor
{
public:
    DropItemCommand();
    virtual void Dummy0();
    void* target;                   // 0x28
    uint32_t slot;                  // 0x30
    LocalBSTArray<void*> a;    // 0x38
};

DropItemCommand::DropItemCommand() : target(0), slot(0)
{
}
}   // namespace ns_DropItemCommand_ctor

// @f4 0x1409f7f30  game/interface/companionapp/commands/DropItemCommand.cpp:38
namespace ns_DropItemCommand_Init {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

namespace Json {
// src: f4decomp_symbols.json (Json::Value)
class Value {
public:
    Value& operator[](uint32_t index);
    uint32_t asUInt() const;
    uint32_t size() const;
};
}


// A BSTArray of 32-bit values on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const uint32_t& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(uint32_t));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        uint32_t* slot = static_cast<uint32_t*>(data) + index;
        if (slot) {
            *slot = item;
        }
    }
};


// src: PC_PDB_2019 DropItemCommand
class DropItemCommand : public PipboyCommand {
public:
    virtual void Init(Json::Value& arParams);

    uint32_t uiItemHandleId;
    uint32_t uiInventoryVersion;
    uint32_t uiCount;
    Unknown_Array StackIds;
};

// src: PC_PDB_2019 0x1409f7f30
void DropItemCommand::Init(Json::Value& arParams)
{
    uiItemHandleId = arParams[0u].asUInt();
    uiCount = arParams[1u].asUInt();
    uiInventoryVersion = arParams[2u].asUInt();
    uint32_t i = 0;
    for (; i < arParams[3u].size(); ++i) {
        Json::Value& item = arParams[3u][i];
        StackIds.Add(item.asUInt());
    }
}
}   // namespace ns_DropItemCommand_Init

// @f4 0x1409f8070  game/interface/companionapp/commands/DropItemCommand.cpp:53
namespace ns_DropItemCommand_DoValidate {
struct LocalMemoryManager;
extern LocalMemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(LocalMemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(LocalMemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct CountTable;
struct Registry;
struct Entry;

struct DropItemCommand {
    uint8_t unk00[8];
    uint32_t uiId;               // 08
    uint8_t unk0c[0x1c];
    uint32_t uiItemHandleId;           // 28
    uint32_t uiInventoryVersion;         // 2c
    uint8_t unk30[0x18];
    uint32_t StackIds_iSize;         // 48
};

extern uint8_t* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
extern CountTable* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

uint32_t PipboyInventoryData_QInventoryVersion(void* source);
bool BGSInventoryInterface_IsValidHandle(uint32_t* formId);
Entry* BGSInventoryInterface_RequestInventoryItem(CountTable* table, uint32_t* formId);
uint32_t BGSInventoryItem_GetStackCount(Entry* entry);
void* PipboyCommandResult_ctor(void* object, uint32_t id, bool satisfied, uint32_t flags);

static __forceinline bool IsSatisfied(DropItemCommand* request)
{
    if (request->uiInventoryVersion == PipboyInventoryData_QInventoryVersion(BSTSingletonSDMBase_pinstanceS_PipboyDataManager + 0x358) && BGSInventoryInterface_IsValidHandle(&request->uiItemHandleId)) {
        uint32_t required = request->StackIds_iSize;
        Entry* entry = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, &request->uiItemHandleId);
        if (BGSInventoryItem_GetStackCount(entry) >= required)
            return true;
    }
    return false;
}

void* DropItemCommand_DoValidate(DropItemCommand* request)
{
    bool satisfied = IsSatisfied(request);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, false);
    if (memory)
        return PipboyCommandResult_ctor(memory, request->uiId, satisfied, 0);
    return 0;
}
}   // namespace ns_DropItemCommand_DoValidate

// @f4 0x1409f8140  game/interface/companionapp/commands/DropItemCommand.cpp:63
namespace ns_DropItemCommand_DoExecute {
struct DropItemCommand;

struct DropItemCommand
{
	char pad00[0x8];
	unsigned int uiId;
	char pad0c[0x1c];
	unsigned int uiItemHandleId;
	char pad2c[0x4];
	unsigned int uiCount;
	char pad34[0x4];
	Member38_Object k38;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void PipboyInventoryMenu_DropItem(unsigned int, void*, unsigned int);
void MemoryManager_UpdateInitState(void*, void*);
void PipboyCommandResult_ctor(unsigned __int64, unsigned int, unsigned char, unsigned int);

void DropItemCommand_DoExecute(DropItemCommand* apThis)
{
	PipboyInventoryMenu_DropItem(apThis->uiItemHandleId, &apThis->k38, apThis->uiCount);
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
}   // namespace ns_DropItemCommand_DoExecute

// @f4 0x1409f81d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DropItemCommand_lambda_8ab60873_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool DropItemCommand_lambda_8ab60873_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_DropItemCommand_lambda_8ab60873_operator_call

// @f4 0x1409f8250  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DropItemCommand_lambda_fc25a7d9_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool DropItemCommand_lambda_fc25a7d9_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_DropItemCommand_lambda_fc25a7d9_operator_call

// @f4 0x1409f82e0  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool DropItemCommand_lambda_2a03b3ae_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x1409f8300  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DropItemCommand_lambda_2a03b3ae_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool DropItemCommand_lambda_2a03b3ae_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_DropItemCommand_lambda_2a03b3ae_helper_func_cdecl

// @f4 0x1409f8350  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DropItemCommand_lambda_686f5cde_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool DropItemCommand_lambda_686f5cde_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_DropItemCommand_lambda_686f5cde_operator_call

// @f4 0x1409f83a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DropItemCommand_lambda_686f5cde_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DropItemCommand_lambda_686f5cde_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_DropItemCommand_lambda_686f5cde_helper_func_cdecl

// @f4 0x1409f8400
namespace ns_DropItemCommand_dtor {
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray: the heap block, then the count.  src: modding community (BSTArray layout)
struct HeapArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    // Frees the block and tears both halves down.
    void Destroy()
    {
        if (heap.data) {
            heap.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&heap);
    }
};

// An object whose array sits at +0x38.  src: reasoned name
struct DropItemCommand {
    char unknown000[0x38];
    HeapArray array;

    void DropItemCommand_dtor();
};

void PipboyCommand_dtor(DropItemCommand* owner);

// Tears the array down, then runs the base teardown.
void DropItemCommand::DropItemCommand_dtor()
{
    array.Destroy();
    PipboyCommand_dtor(this);
}
}   // namespace ns_DropItemCommand_dtor

// @f4 0x1409f8450
namespace ns_DropItemCommand_scalar_deleting_dtor {
struct DropItemCommand;

struct DropItemCommand
{
    uint8_t pad0[0x38];
    void* StackIds_pBuffer; // +0x38
    uint8_t pad40[0x8];
    int StackIds_iSize; // +0x48
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* PipboyCommand_dtor(DropItemCommand*);
void* MemoryManager_Deallocate(void*, DropItemCommand*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*, int);
void* BSTArrayHeapAllocator_dtor(void*);

DropItemCommand* DropItemCommand_scalar_deleting_dtor(DropItemCommand* apArg1, int apArg2)
{
    if (apArg1->StackIds_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->StackIds_pBuffer, apArg2);
        apArg1->StackIds_iSize = 0;
    }
    BSTArrayBase_dtor(&apArg1->StackIds_iSize);
    BSTArrayHeapAllocator_dtor(&apArg1->StackIds_pBuffer);
    PipboyCommand_dtor(apArg1);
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
}   // namespace ns_DropItemCommand_scalar_deleting_dtor

// @f4 0x142a75d90  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DropItemCommand {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DropItemCommand();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DropItemCommand() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DropItemCommand);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DropItemCommand

// @f4 0x142a75dc0  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_DropItemCommand()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a75dd0  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a75e20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DropItemCommand {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DropItemCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DropItemCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DropItemCommand);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DropItemCommand

// @f4 0x142a75e30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DropItemCommand {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DropItemCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DropItemCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DropItemCommand);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DropItemCommand

// @f4 0x142a75e40  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DropItemCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DropItemCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DropItemCommand);
}

// @f4 0x142a75e50  bscore/bscoremath.h:47
namespace ns_init_DEG_15_DropItemCommand {
extern float DEG_1_DropItemCommand;
extern float real_41700000;
extern float DEG_15_DropItemCommand;

void init_DEG_15_DropItemCommand()
{
	DEG_15_DropItemCommand = real_41700000 * DEG_1_DropItemCommand;
}
}   // namespace ns_init_DEG_15_DropItemCommand

// @f4 0x142a75e70  bscore/bscoremath.h:44
namespace ns_init_DEG_1_DropItemCommand {
extern float DEG_TO_RAD_DropItemCommand;
extern float DEG_1_DropItemCommand;

void init_DEG_1_DropItemCommand()
{
    DEG_1_DropItemCommand = DEG_TO_RAD_DropItemCommand;
}
}   // namespace ns_init_DEG_1_DropItemCommand

// @f4 0x142a75e90  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_DropItemCommand[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_DropItemCommand()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_DropItemCommand, 0);
}

// @f4 0x142a75ea0  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_DropItemCommand;
extern float fBS2HkScaleSC_DropItemCommand;

float init_bhkConvert_fBS2HkScaleSC_DropItemCommand()
{
    fBS2HkScaleSC_DropItemCommand = 1.0f / fHk2BSScaleSC_DropItemCommand;
    return 1.0f / fHk2BSScaleSC_DropItemCommand;
}

// @f4 0x142a75ec0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_DropItemCommand {
extern float DEG_15_DropItemCommand;
extern float fMaxAngleToConsiderForwardC_DropItemCommand;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_DropItemCommand()
{
    fMaxAngleToConsiderForwardC_DropItemCommand = DEG_15_DropItemCommand;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_DropItemCommand

// @f4 0x142a75ee0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_DropItemCommand {
extern float DEG_1_DropItemCommand;
extern float fSmallAngleS_DropItemCommand;

void init_Movement_Constants_fSmallAngleS_DropItemCommand()
{
    fSmallAngleS_DropItemCommand = DEG_1_DropItemCommand;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_DropItemCommand

// @f4 0x142a75f00  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DropItemCommand {
extern float DEG_1_DropItemCommand;
extern float fSmallAngleSpeedS_DropItemCommand;

void init_Movement_Constants_fSmallAngleSpeedS_DropItemCommand()
{
    fSmallAngleSpeedS_DropItemCommand = DEG_1_DropItemCommand;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DropItemCommand

// @f4 0x142a75f20  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_DropItemCommand;
extern float vBS2HkScaleSC_DropItemCommand;
extern float vBS2HkScaleSC_m128_f32_1_DropItemCommand;
extern float vBS2HkScaleSC_m128_f32_2_DropItemCommand;

void init_bhkConvert_vBS2HkScaleSC_DropItemCommand()
{
	vBS2HkScaleSC_DropItemCommand = fBS2HkScaleSC_DropItemCommand;
	vBS2HkScaleSC_m128_f32_1_DropItemCommand = fBS2HkScaleSC_DropItemCommand;
	vBS2HkScaleSC_m128_f32_2_DropItemCommand = fBS2HkScaleSC_DropItemCommand;
}

// @f4 0x142a75f50  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_DropItemCommand {
extern float fHk2BSScaleSC_DropItemCommand;
extern float vHk2BSScaleSC_DropItemCommand;
extern float vHk2BSScaleSC_m128_f32_1_DropItemCommand;
extern float vHk2BSScaleSC_m128_f32_2_DropItemCommand;

void init_bhkConvert_vHk2BSScaleSC_DropItemCommand()
{
	vHk2BSScaleSC_DropItemCommand = fHk2BSScaleSC_DropItemCommand;
	vHk2BSScaleSC_m128_f32_1_DropItemCommand = fHk2BSScaleSC_DropItemCommand;
	vHk2BSScaleSC_m128_f32_2_DropItemCommand = fHk2BSScaleSC_DropItemCommand;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_DropItemCommand

// @f4 0x142bc7280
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

// @f4 0x142bc72e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DropItemCommand {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DropItemCommand()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DropItemCommand

// @f4 0x142bc72f0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DropItemCommand()
{
}

// @f4 0x142bc7300
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DropItemCommand {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DropItemCommand()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DropItemCommand
