// Functions of game/interface/companionapp/commands/ToggleRadioStationCommand in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include "shared/BucketNode.h"
#include "shared/HashMapCtl.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "shared/TableEntry.h"

// @f4 0x1409fb9b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ToggleRadioStationCommand_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool ToggleRadioStationCommand_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_ToggleRadioStationCommand_lambda_3917b636_operator_call

// @f4 0x1409fba00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ToggleRadioStationCommand_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ToggleRadioStationCommand_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_ToggleRadioStationCommand_lambda_4b841932_operator_call

// @f4 0x1409fba50  game/interface/companionapp/commands/ToggleRadioStationCommand.cpp:34
// The command's vtable.  src: RTTI (??_7ToggleRadioStationCommand@@6B@)
extern "C" void* ToggleRadioStationCommand_vftable;

// PipboyCommand constructor (the command base class).  src: reasoned name
// (0x1409f9510, the base constructor that installs ??_7PipboyCommand@@6B@)
extern "C" void PipboyCommand_ctor(void* self, int32_t commandType);

// A Pipboy command that toggles the radio station.  src: RTTI
// (??_7ToggleRadioStationCommand@@6B@)
struct ToggleRadioStationCommand
{
    void* vtable;             // 0x00
    uint8_t base008[0x20];    // 0x08  the PipboyCommand part
    int32_t station;          // 0x28

    ToggleRadioStationCommand(int32_t commandType);
};

// src: RTTI (??_7ToggleRadioStationCommand@@6B@)
ToggleRadioStationCommand::ToggleRadioStationCommand(int32_t commandType)
{
    PipboyCommand_ctor(this, commandType);
    this->vtable = &ToggleRadioStationCommand_vftable;
    this->station = -1;
}

// @f4 0x1409fba80  game/interface/companionapp/commands/ToggleRadioStationCommand.cpp:41
// src: reasoned name. The record that keeps the computed value at +0x28.
struct ComputedAt28 {
    char unk00[0x28];
    uint32_t value;  // 28
};

void* Json_Value_operator_index_uint_jsoncpp(void* source, uint32_t index);  // the source's entry
uint32_t Json_Value_asUInt(void* entry);  // the entry's value

// src: reasoned name (one instance of a template). Stores the value of the source's first entry.
void ToggleRadioStationCommand_Init(ComputedAt28* record, void* source)
{
    record->value = Json_Value_asUInt(Json_Value_operator_index_uint_jsoncpp(source, 0));
}

// @f4 0x1409fbab0  game/interface/companionapp/commands/ToggleRadioStationCommand.cpp:48
namespace ns_ToggleRadioStationCommand_DoValidate {
struct ToggleRadioStationCommand;
struct Object2;

struct ToggleRadioStationCommand
{
    uint8_t pad0[0x8];
    int uiId; // +0x8
    uint8_t padc[0x1c];
    int uiRadioStationId; // +0x28
};

struct Object2
{
    uint8_t pad0[0xa28];
    unsigned char ma28; // +0xa28
};

extern Object2* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* PipboyCommandResult_ctor(void*, int, bool, int);
void* PipboyRadioData_GetRadioStation(void*, int);
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* ToggleRadioStationCommand_DoValidate(const ToggleRadioStationCommand* apArg1)
{
    void* result = PipboyRadioData_GetRadioStation(&BSTSingletonSDMBase_pinstanceS_PipboyDataManager->ma28, apArg1->uiRadioStationId);
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result3 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x10, 0, 0);
    if (result3 != 0)
    {
        return PipboyCommandResult_ctor(result3, apArg1->uiId, (result != 0), 0);
    }
    return result3;
}
}   // namespace ns_ToggleRadioStationCommand_DoValidate

// @f4 0x1409fbcf0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ToggleRadioStationCommand_lambda_4f79e47e_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool ToggleRadioStationCommand_lambda_4f79e47e_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_ToggleRadioStationCommand_lambda_4f79e47e_operator_call

// @f4 0x1409fbd70  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ToggleRadioStationCommand_lambda_37f7e61a_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool ToggleRadioStationCommand_lambda_37f7e61a_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_ToggleRadioStationCommand_lambda_37f7e61a_operator_call

// @f4 0x1409fbdf0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ToggleRadioStationCommand_lambda_600eba8b_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool ToggleRadioStationCommand_lambda_600eba8b_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_ToggleRadioStationCommand_lambda_600eba8b_operator_call

// @f4 0x1409fbe70  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ToggleRadioStationCommand_lambda_b29339de_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSTextureDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiTexture(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool ToggleRadioStationCommand_lambda_b29339de_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_ToggleRadioStationCommand_lambda_b29339de_operator_call

// @f4 0x1409fbef0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ToggleRadioStationCommand_lambda_bc4e6334_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSShaderData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool ToggleRadioStationCommand_lambda_bc4e6334_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_ToggleRadioStationCommand_lambda_bc4e6334_operator_call

// @f4 0x1409fbf80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ToggleRadioStationCommand_lambda_f225283f_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ToggleRadioStationCommand_lambda_f225283f_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ToggleRadioStationCommand_lambda_f225283f_operator_call

// @f4 0x1409fbfa0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ToggleRadioStationCommand_lambda_f225283f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool ToggleRadioStationCommand_lambda_f225283f_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ToggleRadioStationCommand_lambda_f225283f_helper_func_cdecl

// @f4 0x1409fbff0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ToggleRadioStationCommand_lambda_e9a2382a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ToggleRadioStationCommand_lambda_e9a2382a_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_ToggleRadioStationCommand_lambda_e9a2382a_operator_call

// @f4 0x1409fc040  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ToggleRadioStationCommand_lambda_e9a2382a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ToggleRadioStationCommand_lambda_e9a2382a_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_ToggleRadioStationCommand_lambda_e9a2382a_helper_func_cdecl

// @f4 0x1409fc0a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ToggleRadioStationCommand_lambda_b551c527_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ToggleRadioStationCommand_lambda_b551c527_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_ToggleRadioStationCommand_lambda_b551c527_operator_call

// @f4 0x1409fc0f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ToggleRadioStationCommand_lambda_b551c527_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ToggleRadioStationCommand_lambda_b551c527_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_ToggleRadioStationCommand_lambda_b551c527_helper_func_cdecl

// @f4 0x1409fc150  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ToggleRadioStationCommand_lambda_34275022_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool ToggleRadioStationCommand_lambda_34275022_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_ToggleRadioStationCommand_lambda_34275022_operator_call

// @f4 0x1409fc170  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ToggleRadioStationCommand_lambda_34275022_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool ToggleRadioStationCommand_lambda_34275022_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_ToggleRadioStationCommand_lambda_34275022_helper_func_cdecl

// @f4 0x1409fc1a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ToggleRadioStationCommand_lambda_355c5e4f_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool ToggleRadioStationCommand_lambda_355c5e4f_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_ToggleRadioStationCommand_lambda_355c5e4f_operator_call

// @f4 0x1409fc1c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ToggleRadioStationCommand_lambda_355c5e4f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool ToggleRadioStationCommand_lambda_355c5e4f_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_ToggleRadioStationCommand_lambda_355c5e4f_helper_func_cdecl

// @f4 0x1409fc210  bscore/BSTScatterTable.h:342
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_PipboyValue_ToggleRadioStationCommand(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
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
        *outValue = hit->value;
    }
    return found;
}

// @f4 0x1409fc280  game/interface/PipboyObject.h:138
namespace ns_PipboyObject_GetPrimitiveMember_float_ToggleRadioStationCommand {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry { uint64_t key; void* value; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x20];
    ScatterTable table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* self, const uint64_t& arName)
{
    void* value = 0;
    ScatterEntry* e = self->table.find(arName);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_PipboyObject_GetPrimitiveMember_float_ToggleRadioStationCommand

// @f4 0x1409fc310  game/interface/PipboyObject.h:138
namespace ns_PipboyObject_GetPrimitiveMember_bool_ToggleRadioStationCommand {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry { uint64_t key; void* value; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x20];
    ScatterTable table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* self, const uint64_t& arName)
{
    void* value = 0;
    ScatterEntry* e = self->table.find(arName);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_PipboyObject_GetPrimitiveMember_bool_ToggleRadioStationCommand

// @f4 0x1409fc3d0
namespace ns_ToggleRadioStationCommand_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PipboyCommand_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ToggleRadioStationCommand_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_ToggleRadioStationCommand_scalar_deleting_dtor

// @f4 0x1409fc440  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_PipboyValue_ToggleRadioStationCommand_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_PipboyValue_ToggleRadioStationCommand_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_PipboyValue_ToggleRadioStationCommand_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_PipboyValue_ToggleRadioStationCommand_2

// @f4 0x1409fc4a0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_PipboyValue {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_PipboyValue(HashTable *table, const void **aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_PipboyValue

// @f4 0x142a76e50  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ToggleRadioStationCommand();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ToggleRadioStationCommand() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ToggleRadioStationCommand);
}

// @f4 0x142a76e80  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ToggleRadioStationCommand()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a76e90  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a76ee0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ToggleRadioStationCommand {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ToggleRadioStationCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ToggleRadioStationCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ToggleRadioStationCommand);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ToggleRadioStationCommand

// @f4 0x142a76ef0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ToggleRadioStationCommand {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ToggleRadioStationCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ToggleRadioStationCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ToggleRadioStationCommand);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ToggleRadioStationCommand

// @f4 0x142a76f00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_ToggleRadioStationCommand {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_ToggleRadioStationCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_ToggleRadioStationCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_ToggleRadioStationCommand);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_ToggleRadioStationCommand

// @f4 0x142a76f10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_ToggleRadioStationCommand {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_ToggleRadioStationCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_ToggleRadioStationCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_ToggleRadioStationCommand);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_ToggleRadioStationCommand

// @f4 0x142a76f20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_ToggleRadioStationCommand {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_ToggleRadioStationCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_ToggleRadioStationCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_ToggleRadioStationCommand);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_ToggleRadioStationCommand

// @f4 0x142a76f30  bscore/bscoremath.h:47
extern float DEG_1_ToggleRadioStationCommand;
extern float real_41700000;
extern float DEG_15_ToggleRadioStationCommand;

void init_DEG_15_ToggleRadioStationCommand()
{
	DEG_15_ToggleRadioStationCommand = real_41700000 * DEG_1_ToggleRadioStationCommand;
}

// @f4 0x142a76f50  bscore/bscoremath.h:44
namespace ns_init_DEG_1_ToggleRadioStationCommand {
extern float DEG_TO_RAD_ToggleRadioStationCommand;
extern float DEG_1_ToggleRadioStationCommand;

void init_DEG_1_ToggleRadioStationCommand()
{
    DEG_1_ToggleRadioStationCommand = DEG_TO_RAD_ToggleRadioStationCommand;
}
}   // namespace ns_init_DEG_1_ToggleRadioStationCommand

// @f4 0x142a76f70  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_ToggleRadioStationCommand[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ToggleRadioStationCommand()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ToggleRadioStationCommand, 0);
}

// @f4 0x142a76f80  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_ToggleRadioStationCommand {
extern float fHk2BSScaleSC_ToggleRadioStationCommand;
extern float fBS2HkScaleSC_ToggleRadioStationCommand;

float init_bhkConvert_fBS2HkScaleSC_ToggleRadioStationCommand()
{
    fBS2HkScaleSC_ToggleRadioStationCommand = 1.0f / fHk2BSScaleSC_ToggleRadioStationCommand;
    return 1.0f / fHk2BSScaleSC_ToggleRadioStationCommand;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ToggleRadioStationCommand

// @f4 0x142a76fa0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ToggleRadioStationCommand {
extern float DEG_15_ToggleRadioStationCommand;
extern float fMaxAngleToConsiderForwardC_ToggleRadioStationCommand;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ToggleRadioStationCommand()
{
    fMaxAngleToConsiderForwardC_ToggleRadioStationCommand = DEG_15_ToggleRadioStationCommand;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ToggleRadioStationCommand

// @f4 0x142a76fc0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_ToggleRadioStationCommand {
extern float DEG_1_ToggleRadioStationCommand;
extern float fSmallAngleS_ToggleRadioStationCommand;

void init_Movement_Constants_fSmallAngleS_ToggleRadioStationCommand()
{
    fSmallAngleS_ToggleRadioStationCommand = DEG_1_ToggleRadioStationCommand;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ToggleRadioStationCommand

// @f4 0x142a76fe0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ToggleRadioStationCommand {
extern float DEG_1_ToggleRadioStationCommand;
extern float fSmallAngleSpeedS_ToggleRadioStationCommand;

void init_Movement_Constants_fSmallAngleSpeedS_ToggleRadioStationCommand()
{
    fSmallAngleSpeedS_ToggleRadioStationCommand = DEG_1_ToggleRadioStationCommand;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ToggleRadioStationCommand

// @f4 0x142a77000  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_ToggleRadioStationCommand {
extern float fBS2HkScaleSC_ToggleRadioStationCommand;
extern float vBS2HkScaleSC_ToggleRadioStationCommand;
extern float vBS2HkScaleSC_m128_f32_1_ToggleRadioStationCommand;
extern float vBS2HkScaleSC_m128_f32_2_ToggleRadioStationCommand;

void init_bhkConvert_vBS2HkScaleSC_ToggleRadioStationCommand()
{
	vBS2HkScaleSC_ToggleRadioStationCommand = fBS2HkScaleSC_ToggleRadioStationCommand;
	vBS2HkScaleSC_m128_f32_1_ToggleRadioStationCommand = fBS2HkScaleSC_ToggleRadioStationCommand;
	vBS2HkScaleSC_m128_f32_2_ToggleRadioStationCommand = fBS2HkScaleSC_ToggleRadioStationCommand;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ToggleRadioStationCommand

// @f4 0x142a77030  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_ToggleRadioStationCommand;
extern float vHk2BSScaleSC_ToggleRadioStationCommand;
extern float vHk2BSScaleSC_m128_f32_1_ToggleRadioStationCommand;
extern float vHk2BSScaleSC_m128_f32_2_ToggleRadioStationCommand;

void init_bhkConvert_vHk2BSScaleSC_ToggleRadioStationCommand()
{
	vHk2BSScaleSC_ToggleRadioStationCommand = fHk2BSScaleSC_ToggleRadioStationCommand;
	vHk2BSScaleSC_m128_f32_1_ToggleRadioStationCommand = fHk2BSScaleSC_ToggleRadioStationCommand;
	vHk2BSScaleSC_m128_f32_2_ToggleRadioStationCommand = fHk2BSScaleSC_ToggleRadioStationCommand;
}

// @f4 0x142bc77f0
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

// @f4 0x142bc7850
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ToggleRadioStationCommand {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ToggleRadioStationCommand()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ToggleRadioStationCommand

// @f4 0x142bc7860
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ToggleRadioStationCommand {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ToggleRadioStationCommand()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ToggleRadioStationCommand

// @f4 0x142bc7870
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_ToggleRadioStationCommand {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_ToggleRadioStationCommand()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_ToggleRadioStationCommand

// @f4 0x142bc7880
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_ToggleRadioStationCommand {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_ToggleRadioStationCommand()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_ToggleRadioStationCommand

// @f4 0x142bc7890
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_ToggleRadioStationCommand {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_ToggleRadioStationCommand()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_ToggleRadioStationCommand
