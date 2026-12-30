// Functions of game/interface/companionapp/commands/SetQuickkeyCommand in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "shared/Subject.h"
#include "types/PipboyCommand.h"

// @f4 0x1409fa4f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_SetQuickkeyCommand_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool SetQuickkeyCommand_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_SetQuickkeyCommand_lambda_3917b636_operator_call

// @f4 0x1409fa540  bsmain/BSQueuedResourceCollection.h:251
// SetQuickkeyCommand_lambda_4b841932_operator_call: the real name of this routine is not known from the available symbols.
// The argument is a handle to an object whose 32-bit state word starts at offset 0x0c.

struct FlagsObject {
    uint8_t unknown[12];
    volatile uint32_t flags;
};

extern "C" {
extern void *BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void *manager, FlagsObject *object);
}

bool SetQuickkeyCommand_lambda_4b841932_operator_call(void *self, FlagsObject **objectHandle)
{
    FlagsObject *object = *objectHandle;
    void *manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t group = object->flags & 0x70000000u;
    if (group == 0x10000000u || group == 0x20000000u) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB((uint8_t *)manager + 0x100, object);
        (void)object->flags;
    }
    return true;
}

// @f4 0x1409fa590  game/interface/companionapp/commands/SetQuickkeyCommand.cpp:32
namespace ns_SetQuickkeyCommand_ctor {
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

class SetQuickkeyCommand : public CommandBase_PipboyCommand_ctor
{
public:
    SetQuickkeyCommand();
    virtual void Dummy0();
    void* target;                   // 0x28
    uint32_t slot;                  // 0x30
    LocalBSTArray<void*> a;    // 0x38
};

SetQuickkeyCommand::SetQuickkeyCommand() : target(0), slot(0)
{
}
}   // namespace ns_SetQuickkeyCommand_ctor

// @f4 0x1409fa5e0  game/interface/companionapp/commands/SetQuickkeyCommand.cpp:38
namespace ns_SetQuickkeyCommand_Init {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

namespace Json {
// A JSON value.  src: symbol map (Json::Value)
class Value {
public:
    Value& operator[](unsigned int index);
    unsigned int asUInt() const;
    int asInt() const;
    unsigned int size() const;
};
}

// A BSTArray of 32-bit ids on the heap allocator.  src: PC_PDB_2019 BSTArray<unsigned int,BSTArrayHeapAllocator>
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


// The Pip-Boy app's command that assigns an item to a quick key.  src: PC_PDB_2019 SetQuickkeyCommand
class SetQuickkeyCommand : public PipboyCommand {
public:
    virtual void Init(Json::Value& arParams);

    uint32_t uiItemHandleId;
    uint32_t uiInventoryVersion;
    uint32_t iQuickkeySlot;
    Unknown_Array StackIds;
};

// src: PC_PDB_2019 0x1409fa5e0
// Reads the item handle, its stack ids, the quick key slot and the inventory version from the parameters.
void SetQuickkeyCommand::Init(Json::Value& arParams)
{
    uiItemHandleId = arParams[0u].asUInt();
    for (uint32_t i = 0; i < arParams[1u].size(); ++i) {
        StackIds.Add(arParams[1u][i].asUInt());
    }
    iQuickkeySlot = arParams[2u].asInt();
    uiInventoryVersion = arParams[3u].asUInt();
}
}   // namespace ns_SetQuickkeyCommand_Init

// @f4 0x1409fa720  game/interface/companionapp/commands/SetQuickkeyCommand.cpp:54
namespace ns_SetQuickkeyCommand_DoValidate {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();

struct Config
{
    char pad00[0x358];
    char key[8];                        // 0x358
};

struct Lookup;

extern Config* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
extern Lookup* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;


struct SetQuickkeyCommand
{
    char pad00[8];
    uint32_t uiId;                        // 0x08
    char pad0c[0x28 - 0x0c];
    char subject[4];                    // 0x28
    uint32_t uiInventoryVersion;                      // 0x2c
    char pad30[8];
    uint32_t* StackIds_pBuffer;               // 0x38
    char pad40[8];
    uint32_t StackIds_iSize;            // 0x48
};

uint32_t PipboyInventoryData_QInventoryVersion(void* table) throw();
bool BGSInventoryInterface_IsValidHandle(void* subject) throw();
void* BGSInventoryInterface_RequestInventoryItem(Lookup* lookup, void* subject) throw();
uint32_t BGSInventoryItem_GetStackCount(void* item) throw();
void* PipboyCommandResult_ctor(void* memory, uint32_t id, bool ok, uint32_t extra) throw();

void* SetQuickkeyCommand_DoValidate(SetQuickkeyCommand* self)
{
    bool ok = self->uiInventoryVersion == PipboyInventoryData_QInventoryVersion(BSTSingletonSDMBase_pinstanceS_PipboyDataManager->key);
    if (ok)
    {
        if (BGSInventoryInterface_IsValidHandle(self->subject))
        {
            void* item = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, self->subject);
            for (uint32_t i = 0; i < self->StackIds_iSize && ok; ++i)
            {
                uint32_t* thresholds = self->StackIds_pBuffer;
                ok = BGSInventoryItem_GetStackCount(item) > thresholds[i];
            }
        }
        else
        {
            ok = false;
        }
    }
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false);
    if (memory)
        return PipboyCommandResult_ctor(memory, self->uiId, ok, 0);
    return memory;
}
}   // namespace ns_SetQuickkeyCommand_DoValidate

// @f4 0x1409fa810  game/interface/companionapp/commands/SetQuickkeyCommand.cpp:80
namespace ns_SetQuickkeyCommand_DoExecute {
struct SetQuickkeyCommand;

struct SetQuickkeyCommand
{
    uint8_t pad0[0x8];
    int uiId; // +0x8
    uint8_t padc[0x1c];
    unsigned char m28; // +0x28
    uint8_t pad29[0x7];
    int iQuickkeySlot; // +0x30
    uint8_t pad34[0x4];
    unsigned char m38; // +0x38
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_FavoritesManager;
void* InventoryInterface_Handle_ctor_uint(void*, void*);
void* InventoryInterface_Handle_dtor(void*);
void* PipboyCommandResult_ctor(void*, int, unsigned char, int);
void* FavoritesManager_SetQuickkeyItem_BSTArray(void*, void*, void*, int);
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* SetQuickkeyCommand_DoExecute(SetQuickkeyCommand* apArg1)
{
    {
        __int64 tmp;
        InventoryInterface_Handle_ctor_uint(&tmp, &apArg1->m28);
        FavoritesManager_SetQuickkeyItem_BSTArray(BSTSingletonSDMBase_pinstanceS_FavoritesManager, &tmp, &apArg1->m38, apArg1->iQuickkeySlot);
        InventoryInterface_Handle_dtor(&tmp);
    }
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result5 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x10, 0, 0);
    if (result5 != 0)
    {
        return PipboyCommandResult_ctor(result5, apArg1->uiId, 1, 0);
    }
    return result5;
}
}   // namespace ns_SetQuickkeyCommand_DoExecute

// @f4 0x1409fa8c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_SetQuickkeyCommand_lambda_4c55a8f8_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool SetQuickkeyCommand_lambda_4c55a8f8_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_SetQuickkeyCommand_lambda_4c55a8f8_operator_call

// @f4 0x1409fa940  bsmain/BSQueuedResourceCollection.h:216
namespace ns_SetQuickkeyCommand_lambda_d135afa6_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool SetQuickkeyCommand_lambda_d135afa6_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_SetQuickkeyCommand_lambda_d135afa6_operator_call

// @f4 0x1409fa9d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SetQuickkeyCommand_lambda_80394c50_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool SetQuickkeyCommand_lambda_80394c50_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_SetQuickkeyCommand_lambda_80394c50_operator_call

// @f4 0x1409fa9f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SetQuickkeyCommand_lambda_80394c50_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// src: reasoned name (hands the object to the global manager and reports success)
bool SetQuickkeyCommand_lambda_80394c50_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_SetQuickkeyCommand_lambda_80394c50_helper_func_cdecl

// @f4 0x1409faa40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SetQuickkeyCommand_lambda_add53dee_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SetQuickkeyCommand_lambda_add53dee_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_SetQuickkeyCommand_lambda_add53dee_operator_call

// @f4 0x1409faa90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SetQuickkeyCommand_lambda_add53dee_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SetQuickkeyCommand_lambda_add53dee_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_SetQuickkeyCommand_lambda_add53dee_helper_func_cdecl

// @f4 0x1409faaf0
namespace ns_SetQuickkeyCommand_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

class PipboyCommandResult;
class PipboyCommand
{
public:
    const void* const* vtable;
    void* unk08;
    PipboyCommandResult* pValidationResult;
    PipboyCommandResult* pExecutionResult;
    void* unk20;
    void* unk28;
    void* unk30;

    // Destructor body (restores the PipboyCommand vtable, releases its two handlers).
    void PipboyCommand_dtor();
};

// BSTArray of plain elements.
struct PlainArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

struct SetQuickkeyCommand : PipboyCommand
{
    PlainArray items;

    void SetQuickkeyCommand_dtor();
};

// Destructor body: frees the array storage, then runs the PipboyCommand destructor.
void SetQuickkeyCommand::SetQuickkeyCommand_dtor()
{
    items.Destroy();
    PipboyCommand_dtor();
}
}   // namespace ns_SetQuickkeyCommand_dtor

// @f4 0x1409fab40
namespace ns_SetQuickkeyCommand_scalar_deleting_dtor {
struct SetQuickkeyCommand;

struct SetQuickkeyCommand
{
    uint8_t pad0[0x38];
    void* StackIds_pBuffer; // +0x38
    uint8_t pad40[0x8];
    int StackIds_iSize; // +0x48
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* PipboyCommand_dtor(SetQuickkeyCommand*);
void* MemoryManager_Deallocate(void*, SetQuickkeyCommand*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*, int);
void* BSTArrayHeapAllocator_dtor(void*);

SetQuickkeyCommand* SetQuickkeyCommand_scalar_deleting_dtor(SetQuickkeyCommand* apArg1, int apArg2)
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
}   // namespace ns_SetQuickkeyCommand_scalar_deleting_dtor

// @f4 0x142a76880  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SetQuickkeyCommand {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SetQuickkeyCommand();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SetQuickkeyCommand() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SetQuickkeyCommand);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SetQuickkeyCommand

// @f4 0x142a768b0  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_SetQuickkeyCommand()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a768c0  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a76910  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SetQuickkeyCommand {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SetQuickkeyCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SetQuickkeyCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SetQuickkeyCommand);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SetQuickkeyCommand

// @f4 0x142a76920  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SetQuickkeyCommand {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SetQuickkeyCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SetQuickkeyCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SetQuickkeyCommand);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SetQuickkeyCommand

// @f4 0x142a76930  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SetQuickkeyCommand {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SetQuickkeyCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SetQuickkeyCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SetQuickkeyCommand);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SetQuickkeyCommand

// @f4 0x142a76940  bscore/bscoremath.h:47
extern float DEG_1_SetQuickkeyCommand;
extern float DEG_15_SetQuickkeyCommand;

void init_DEG_15_SetQuickkeyCommand()
{
    DEG_15_SetQuickkeyCommand = DEG_1_SetQuickkeyCommand * 15.0f;
}

// @f4 0x142a76960  bscore/bscoremath.h:44
namespace ns_init_DEG_1_SetQuickkeyCommand {
extern float DEG_TO_RAD_SetQuickkeyCommand;
extern float DEG_1_SetQuickkeyCommand;

void init_DEG_1_SetQuickkeyCommand()
{
    DEG_1_SetQuickkeyCommand = DEG_TO_RAD_SetQuickkeyCommand;
}
}   // namespace ns_init_DEG_1_SetQuickkeyCommand

// @f4 0x142a76980  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_SetQuickkeyCommand[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_SetQuickkeyCommand()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_SetQuickkeyCommand, 0);
}

// @f4 0x142a76990  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_SetQuickkeyCommand {
extern float fHk2BSScaleSC_SetQuickkeyCommand;
extern float fBS2HkScaleSC_SetQuickkeyCommand;

float init_bhkConvert_fBS2HkScaleSC_SetQuickkeyCommand()
{
    fBS2HkScaleSC_SetQuickkeyCommand = 1.0f / fHk2BSScaleSC_SetQuickkeyCommand;
    return 1.0f / fHk2BSScaleSC_SetQuickkeyCommand;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_SetQuickkeyCommand

// @f4 0x142a769b0  bspathfinding/MovementDefines.h:247
extern float DEG_15_SetQuickkeyCommand;
extern float fMaxAngleToConsiderForwardC_SetQuickkeyCommand;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_SetQuickkeyCommand()
{
    fMaxAngleToConsiderForwardC_SetQuickkeyCommand = DEG_15_SetQuickkeyCommand;
}

// @f4 0x142a769d0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_SetQuickkeyCommand {
extern float DEG_1_SetQuickkeyCommand;
extern float fSmallAngleS_SetQuickkeyCommand;

void init_Movement_Constants_fSmallAngleS_SetQuickkeyCommand()
{
    fSmallAngleS_SetQuickkeyCommand = DEG_1_SetQuickkeyCommand;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_SetQuickkeyCommand

// @f4 0x142a769f0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_SetQuickkeyCommand {
extern float DEG_1_SetQuickkeyCommand;
extern float fSmallAngleSpeedS_SetQuickkeyCommand;

void init_Movement_Constants_fSmallAngleSpeedS_SetQuickkeyCommand()
{
    fSmallAngleSpeedS_SetQuickkeyCommand = DEG_1_SetQuickkeyCommand;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_SetQuickkeyCommand

// @f4 0x142a76a10  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_SetQuickkeyCommand {
extern float fBS2HkScaleSC_SetQuickkeyCommand;
extern float vBS2HkScaleSC_SetQuickkeyCommand;
extern float vBS2HkScaleSC_m128_f32_1_SetQuickkeyCommand;
extern float vBS2HkScaleSC_m128_f32_2_SetQuickkeyCommand;

void init_bhkConvert_vBS2HkScaleSC_SetQuickkeyCommand()
{
	vBS2HkScaleSC_SetQuickkeyCommand = fBS2HkScaleSC_SetQuickkeyCommand;
	vBS2HkScaleSC_m128_f32_1_SetQuickkeyCommand = fBS2HkScaleSC_SetQuickkeyCommand;
	vBS2HkScaleSC_m128_f32_2_SetQuickkeyCommand = fBS2HkScaleSC_SetQuickkeyCommand;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_SetQuickkeyCommand

// @f4 0x142a76a40  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_SetQuickkeyCommand;
extern float vHk2BSScaleSC_SetQuickkeyCommand;
extern float vHk2BSScaleSC_m128_f32_1_SetQuickkeyCommand;
extern float vHk2BSScaleSC_m128_f32_2_SetQuickkeyCommand;

void init_bhkConvert_vHk2BSScaleSC_SetQuickkeyCommand()
{
	vHk2BSScaleSC_SetQuickkeyCommand = fHk2BSScaleSC_SetQuickkeyCommand;
	vHk2BSScaleSC_m128_f32_1_SetQuickkeyCommand = fHk2BSScaleSC_SetQuickkeyCommand;
	vHk2BSScaleSC_m128_f32_2_SetQuickkeyCommand = fHk2BSScaleSC_SetQuickkeyCommand;
}

// @f4 0x142bc7640
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SetQuickkeyCommand {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SetQuickkeyCommand()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SetQuickkeyCommand

// @f4 0x142bc76a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SetQuickkeyCommand {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SetQuickkeyCommand()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SetQuickkeyCommand

// @f4 0x142bc76b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SetQuickkeyCommand {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SetQuickkeyCommand()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SetQuickkeyCommand

// @f4 0x142bc76c0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SetQuickkeyCommand()
{
}
