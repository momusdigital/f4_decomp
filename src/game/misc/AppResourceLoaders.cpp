// Functions of game/misc/AppResourceLoaders in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "shared/EntryManager.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"

// @f4 0x140d111e0  game/misc/AppResourceLoaders.cpp:38
namespace ns_AppResourceLoaders_InitSDM {
struct ResourceDatabase {
    unsigned char databaseState[0x108];
    unsigned group;
};

namespace BSTextureDB { struct DBTraits; }
namespace BSMaterialDB { struct DBTraits; }
namespace BSPrecomputedVisibility { namespace BSVisDB { struct DBTraits; }}
namespace BSStaticTriShapeDB { struct DBTraits; }
namespace BGSCombinedCellGeometryDB { namespace ModelDB { struct DBTraits; }}
namespace BSModelDB { struct DBTraits; }
namespace BGSBtrDB { struct DBTraits; }
namespace BGSBtoDB { struct DBTraits; }
namespace BGSBttDB { struct DBTraits; }
namespace BGSTerrainVisibilityDataDB { struct DBTraits; }
namespace BSFaceGenDB { namespace TRI { struct DBTraits; }}
namespace BSFaceGenDB { namespace FG { struct DBTraits; }}
namespace BShkbHkxDB { struct DBTraits; }
namespace LipSynchAnimDB { struct DBTraits; }

namespace BSResource {
template<class Traits> struct EntryDB : ResourceDatabase {};
}

struct ResourceManager;
extern ResourceManager* pIOManager_2;
extern __declspec(thread) unsigned etMemContextS;
extern void IOManager_RegisterResourceDB(ResourceManager*, ResourceDatabase*, unsigned capacity, unsigned category);
extern BSResource::EntryDB<BSTextureDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern BSResource::EntryDB<BSMaterialDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSVisDB;
extern BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_ModelDB;
extern BSResource::EntryDB<BSModelDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSModelDB;
extern BSResource::EntryDB<BGSBtrDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
extern BSResource::EntryDB<BGSBtoDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BGSBtoDB;
extern BSResource::EntryDB<BGSBttDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BGSBttDB;
extern BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB;
extern BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>* BSTSingletonSDMBase_pinstanceS_TRI;
extern BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG;
extern BSResource::EntryDB<BShkbHkxDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
extern BSResource::EntryDB<LipSynchAnimDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;

template<class Traits>
inline void RegisterDatabase(BSResource::EntryDB<Traits>* database, unsigned capacity, unsigned category, unsigned group)
{
    IOManager_RegisterResourceDB(pIOManager_2, database, capacity, category);
    database->group = group;
}

struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned current) : previous(etMemContextS) { etMemContextS = current; }
    void restore() const { etMemContextS = previous; }
};

void AppResourceLoaders_InitSDM()
{
    MemoryContext context(9);

    RegisterDatabase(BSTSingletonSDMBase_pinstanceS_BSTextureDB, 1024, 1, 1);
    RegisterDatabase(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, 8192, 1, 2);
    RegisterDatabase(BSTSingletonSDMBase_pinstanceS_BSVisDB, 64, 2, 3);
    RegisterDatabase(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, 16384, 2, 3);
    RegisterDatabase(BSTSingletonSDMBase_pinstanceS_ModelDB, 4096, 2, 3);
    RegisterDatabase(BSTSingletonSDMBase_pinstanceS_BSModelDB, 4096, 2, 4);
    RegisterDatabase(BSTSingletonSDMBase_pinstanceS_BGSBtrDB, 512, 2, 4);
    RegisterDatabase(BSTSingletonSDMBase_pinstanceS_BGSBtoDB, 512, 2, 4);
    RegisterDatabase(BSTSingletonSDMBase_pinstanceS_BGSBttDB, 1024, 2, 4);
    RegisterDatabase(BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB, 64, 4, 4);
    RegisterDatabase(BSTSingletonSDMBase_pinstanceS_TRI, 512, 4, 5);
    RegisterDatabase(BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG, 512, 4, 5);
    RegisterDatabase(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB, 1024, 4, 5);
    RegisterDatabase(BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB, 2147483647, 3, 6);

    context.restore();
}
}   // namespace ns_AppResourceLoaders_InitSDM

// @f4 0x140d114b0  game/misc/AppResourceLoaders.cpp:70
// Does nothing (an empty override or callback).
void AppResourceLoaders_KillSDM()
{
}

// @f4 0x140d114c0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* AppResourceLoaders_lambda_bbf72c11_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140d114d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AppResourceLoaders_lambda_bbf72c11_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool AppResourceLoaders_lambda_bbf72c11_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_AppResourceLoaders_lambda_bbf72c11_operator_call

// @f4 0x140d11550  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AppResourceLoaders_lambda_74846edb_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_ModelDB;
void BSResource_Streamer_RescheduleEntry_BGSCombinedCellGeometryDB(void* apList, void* apObject, unsigned int auiValue);

bool AppResourceLoaders_lambda_74846edb_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BGSCombinedCellGeometryDB(BSTSingletonSDMBase_pinstanceS_ModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_AppResourceLoaders_lambda_74846edb_operator_call

// @f4 0x140d115d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AppResourceLoaders_lambda_fc443c5c_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_TRI;
void BSResource_Streamer_RescheduleEntry_BSTSmartPointer(void* apList, void* apObject, unsigned int auiValue);

bool AppResourceLoaders_lambda_fc443c5c_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSTSmartPointer(BSTSingletonSDMBase_pinstanceS_TRI + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_AppResourceLoaders_lambda_fc443c5c_operator_call

// @f4 0x140d11650  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AppResourceLoaders_lambda_09b1da62_operator_call {
struct Manager
{
    char pad000[0x200];
    char registry[0x8];         // 0x200
};

extern Manager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* registry, void* object, uint32_t id);

// Registers the object under the id with the manager's registry; always returns false.
bool AppResourceLoaders_lambda_09b1da62_operator_call(const uint32_t* id, void** aHandle)
{
    if (*aHandle)
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->registry, *aHandle, *id);
    return false;
}
}   // namespace ns_AppResourceLoaders_lambda_09b1da62_operator_call

// @f4 0x140d11760  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AppResourceLoaders_lambda_53500569_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool AppResourceLoaders_lambda_53500569_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_AppResourceLoaders_lambda_53500569_operator_call

// @f4 0x140d11780  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AppResourceLoaders_lambda_53500569_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool AppResourceLoaders_lambda_53500569_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_AppResourceLoaders_lambda_53500569_helper_func_cdecl

// @f4 0x140d117d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AppResourceLoaders_lambda_efbcd4c0_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_ModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AppResourceLoaders_lambda_efbcd4c0_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_ModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_AppResourceLoaders_lambda_efbcd4c0_operator_call

// @f4 0x140d11820  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AppResourceLoaders_lambda_efbcd4c0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_ModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AppResourceLoaders_lambda_efbcd4c0_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_ModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_AppResourceLoaders_lambda_efbcd4c0_helper_func_cdecl

// @f4 0x140d118c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AppResourceLoaders_lambda_68a45d6a_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_TRI;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool AppResourceLoaders_lambda_68a45d6a_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_TRI;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_AppResourceLoaders_lambda_68a45d6a_operator_call

// @f4 0x140d11910  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AppResourceLoaders_lambda_68a45d6a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_TRI;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AppResourceLoaders_lambda_68a45d6a_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_TRI);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_AppResourceLoaders_lambda_68a45d6a_helper_func_cdecl

// @f4 0x140d119d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AppResourceLoaders_lambda_80639a3c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AppResourceLoaders_lambda_80639a3c_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_AppResourceLoaders_lambda_80639a3c_operator_call

// @f4 0x140d11a20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AppResourceLoaders_lambda_80639a3c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AppResourceLoaders_lambda_80639a3c_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_AppResourceLoaders_lambda_80639a3c_helper_func_cdecl

// @f4 0x140d11aa0  game/misc/AppResourceLoaders.cpp:32
namespace ns_AppResourceLoaders_Register_BSResource_EntryDB_BGSBtoDB_DBTraits {
struct Object
{
    uint8_t unknown000[0x108];
    uint32_t unknown108;
};

extern void* pIOManager_2;

void IOManager_RegisterResourceDB(void* context, Object* object);

void AppResourceLoaders_Register_BSResource_EntryDB_BGSBtoDB_DBTraits(Object* apInstance, uint32_t aPrio)
{
    IOManager_RegisterResourceDB(pIOManager_2, apInstance);
    apInstance->unknown108 = aPrio;
}
}   // namespace ns_AppResourceLoaders_Register_BSResource_EntryDB_BGSBtoDB_DBTraits

// @f4 0x140d11ad0  game/misc/AppResourceLoaders.cpp:32
namespace ns_AppResourceLoaders_Register_BSResource_EntryDB_BGSBtrDB_DBTraits {
extern void* pIOManager_2;
void IOManager_RegisterResourceDB(void*, void*);

void AppResourceLoaders_Register_BSResource_EntryDB_BGSBtrDB_DBTraits(void* apInstance, int aPrio)
{
    IOManager_RegisterResourceDB(pIOManager_2, apInstance);
    *(int*)((uint8_t*)apInstance + 0x108) = aPrio;
}
}   // namespace ns_AppResourceLoaders_Register_BSResource_EntryDB_BGSBtrDB_DBTraits

// @f4 0x140d11b00  game/misc/AppResourceLoaders.cpp:32
namespace ns_AppResourceLoaders_Register_BSResource_EntryDB_BGSBttDB_DBTraits {
extern void* pIOManager_2;
void IOManager_RegisterResourceDB(void*, void*);

void AppResourceLoaders_Register_BSResource_EntryDB_BGSBttDB_DBTraits(void* apInstance, int aPrio)
{
    IOManager_RegisterResourceDB(pIOManager_2, apInstance);
    *(int*)((uint8_t*)apInstance + 0x108) = aPrio;
}
}   // namespace ns_AppResourceLoaders_Register_BSResource_EntryDB_BGSBttDB_DBTraits

// @f4 0x140d11b30  game/misc/AppResourceLoaders.cpp:32
namespace ns_AppResourceLoaders_Register_BGSTerrainVisibilityDataDB {
extern void* pIOManager_2;
void IOManager_RegisterResourceDB(void*, void*);

void AppResourceLoaders_Register_BGSTerrainVisibilityDataDB(void* apInstance, int aPrio)
{
    IOManager_RegisterResourceDB(pIOManager_2, apInstance);
    *(int*)((uint8_t*)apInstance + 0x108) = aPrio;
}
}   // namespace ns_AppResourceLoaders_Register_BGSTerrainVisibilityDataDB

// @f4 0x140d11b60  game/misc/AppResourceLoaders.cpp:32
extern void* pIOManager_2;
void IOManager_RegisterResourceDB(void*, void*);

void AppResourceLoaders_Register_BSResource_EntryDB_BSMaterialDB_DBTraits(void* apArg1, int aInt)
{
    IOManager_RegisterResourceDB(pIOManager_2, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}

// @f4 0x140d11b90  game/misc/AppResourceLoaders.cpp:32
namespace ns_AppResourceLoaders_Register_BSResource_EntryDB_BSModelDB_DBTraits {
extern void* pIOManager_2;
void IOManager_RegisterResourceDB(void*, void*);

void AppResourceLoaders_Register_BSResource_EntryDB_BSModelDB_DBTraits(void* apInstance, int aPrio)
{
    IOManager_RegisterResourceDB(pIOManager_2, apInstance);
    *(int*)((uint8_t*)apInstance + 0x108) = aPrio;
}
}   // namespace ns_AppResourceLoaders_Register_BSResource_EntryDB_BSModelDB_DBTraits

// @f4 0x140d11bc0  game/misc/AppResourceLoaders.cpp:32
namespace ns_AppResourceLoaders_Register_BSStaticTriShapeDB {
extern void* pIOManager_2;
void IOManager_RegisterResourceDB(void*, void*);

void AppResourceLoaders_Register_BSStaticTriShapeDB(void* apInstance, int aPrio)
{
    IOManager_RegisterResourceDB(pIOManager_2, apInstance);
    *(int*)((uint8_t*)apInstance + 0x108) = aPrio;
}
}   // namespace ns_AppResourceLoaders_Register_BSStaticTriShapeDB

// @f4 0x140d11bf0  game/misc/AppResourceLoaders.cpp:32
namespace ns_AppResourceLoaders_Register_BSResource_EntryDB_BSTextureDB_DBTraits {
extern void* pIOManager_2;
void IOManager_RegisterResourceDB(void*, void*);

void AppResourceLoaders_Register_BSResource_EntryDB_BSTextureDB_DBTraits(void* apInstance, int aPrio)
{
    IOManager_RegisterResourceDB(pIOManager_2, apInstance);
    *(int*)((uint8_t*)apInstance + 0x108) = aPrio;
}
}   // namespace ns_AppResourceLoaders_Register_BSResource_EntryDB_BSTextureDB_DBTraits

// @f4 0x140d11c20  game/misc/AppResourceLoaders.cpp:32
namespace ns_AppResourceLoaders_Register_BSPrecomputedVisibility {
extern void* pIOManager_2;
void IOManager_RegisterResourceDB(void*, void*);

void AppResourceLoaders_Register_BSPrecomputedVisibility(void* apInstance, int aPrio)
{
    IOManager_RegisterResourceDB(pIOManager_2, apInstance);
    *(int*)((uint8_t*)apInstance + 0x108) = aPrio;
}
}   // namespace ns_AppResourceLoaders_Register_BSPrecomputedVisibility

// @f4 0x140d11c50  game/misc/AppResourceLoaders.cpp:32
namespace ns_AppResourceLoaders_Register_BSResource_EntryDB_BShkbHkxDB_DBTraits {
extern void* pIOManager_2;
void IOManager_RegisterResourceDB(void*, void*);

void AppResourceLoaders_Register_BSResource_EntryDB_BShkbHkxDB_DBTraits(void* apInstance, int aPrio)
{
    IOManager_RegisterResourceDB(pIOManager_2, apInstance);
    *(int*)((uint8_t*)apInstance + 0x108) = aPrio;
}
}   // namespace ns_AppResourceLoaders_Register_BSResource_EntryDB_BShkbHkxDB_DBTraits

// @f4 0x140d11c80  game/misc/AppResourceLoaders.cpp:32
namespace ns_AppResourceLoaders_Register_BSResource_EntryDB_BSFaceGenDB_FG_DBTraits {
extern void* pIOManager_2;
void IOManager_RegisterResourceDB(void*, void*);

void AppResourceLoaders_Register_BSResource_EntryDB_BSFaceGenDB_FG_DBTraits(void* apInstance, int aPrio)
{
    IOManager_RegisterResourceDB(pIOManager_2, apInstance);
    *(int*)((uint8_t*)apInstance + 0x108) = aPrio;
}
}   // namespace ns_AppResourceLoaders_Register_BSResource_EntryDB_BSFaceGenDB_FG_DBTraits

// @f4 0x140d11cb0  game/misc/AppResourceLoaders.cpp:32
namespace ns_AppResourceLoaders_Register_BSResource_EntryDB_LipSynchAnimDB_DBTraits {
extern void* pIOManager_2;
void IOManager_RegisterResourceDB(void*, void*);

void AppResourceLoaders_Register_BSResource_EntryDB_LipSynchAnimDB_DBTraits(void* apInstance, int aPrio)
{
    IOManager_RegisterResourceDB(pIOManager_2, apInstance);
    *(int*)((uint8_t*)apInstance + 0x108) = aPrio;
}
}   // namespace ns_AppResourceLoaders_Register_BSResource_EntryDB_LipSynchAnimDB_DBTraits

// @f4 0x140d11ce0  game/misc/AppResourceLoaders.cpp:32
extern void* pIOManager_2;
void IOManager_RegisterResourceDB(void*, void*);

void AppResourceLoaders_Register_BGSCombinedCellGeometryDB(void* apArg1, int aInt)
{
    IOManager_RegisterResourceDB(pIOManager_2, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}

// @f4 0x140d11d10  game/misc/AppResourceLoaders.cpp:32
namespace ns_AppResourceLoaders_Register_BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits {
extern void* pIOManager_2;
void IOManager_RegisterResourceDB(void*, void*);

void AppResourceLoaders_Register_BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits(void* apInstance, int aPrio)
{
    IOManager_RegisterResourceDB(pIOManager_2, apInstance);
    *(int*)((uint8_t*)apInstance + 0x108) = aPrio;
}
}   // namespace ns_AppResourceLoaders_Register_BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits

// @f4 0x142a9e120  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AppResourceLoaders {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AppResourceLoaders();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AppResourceLoaders()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AppResourceLoaders);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AppResourceLoaders

// @f4 0x142a9e130  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_AppResourceLoaders {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_AppResourceLoaders();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_AppResourceLoaders()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_AppResourceLoaders);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_AppResourceLoaders

// @f4 0x142a9e140  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_AppResourceLoaders {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_AppResourceLoaders();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_AppResourceLoaders()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_AppResourceLoaders);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_AppResourceLoaders

// @f4 0x142a9e150  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_AppResourceLoaders {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_AppResourceLoaders();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_AppResourceLoaders()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_AppResourceLoaders);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_AppResourceLoaders

// @f4 0x142a9e160  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AppResourceLoaders {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AppResourceLoaders();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AppResourceLoaders()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AppResourceLoaders);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AppResourceLoaders

// @f4 0x142a9e170  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AppResourceLoaders {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AppResourceLoaders();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AppResourceLoaders()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AppResourceLoaders);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AppResourceLoaders

// @f4 0x142a9e180  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_AppResourceLoaders();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_AppResourceLoaders()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_AppResourceLoaders);
}

// @f4 0x142a9e190  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AppResourceLoaders {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AppResourceLoaders();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AppResourceLoaders()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AppResourceLoaders);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AppResourceLoaders

// @f4 0x142a9e1a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_AppResourceLoaders {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_AppResourceLoaders();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_AppResourceLoaders()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_AppResourceLoaders);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_AppResourceLoaders

// @f4 0x142a9e1b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_AppResourceLoaders {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_AppResourceLoaders();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_AppResourceLoaders()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_AppResourceLoaders);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_AppResourceLoaders

// @f4 0x142a9e1c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_AppResourceLoaders {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_AppResourceLoaders();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_AppResourceLoaders()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_AppResourceLoaders);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_AppResourceLoaders

// @f4 0x142a9e1d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_AppResourceLoaders {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_AppResourceLoaders();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_AppResourceLoaders()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_AppResourceLoaders);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_AppResourceLoaders

// @f4 0x142a9e1e0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_AppResourceLoaders[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_AppResourceLoaders()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_AppResourceLoaders, 0);
}

// @f4 0x142a9e1f0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_AppResourceLoaders {
extern float fHk2BSScaleSC_AppResourceLoaders;
extern float fBS2HkScaleSC_AppResourceLoaders;

float init_bhkConvert_fBS2HkScaleSC_AppResourceLoaders()
{
    fBS2HkScaleSC_AppResourceLoaders = 1.0f / fHk2BSScaleSC_AppResourceLoaders;
    return 1.0f / fHk2BSScaleSC_AppResourceLoaders;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_AppResourceLoaders

// @f4 0x142a9e210  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_AppResourceLoaders;
extern float vBS2HkScaleSC_AppResourceLoaders;
extern float vBS2HkScaleSC_m128_f32_1_AppResourceLoaders;
extern float vBS2HkScaleSC_m128_f32_2_AppResourceLoaders;

void init_bhkConvert_vBS2HkScaleSC_AppResourceLoaders()
{
	vBS2HkScaleSC_AppResourceLoaders = fBS2HkScaleSC_AppResourceLoaders;
	vBS2HkScaleSC_m128_f32_1_AppResourceLoaders = fBS2HkScaleSC_AppResourceLoaders;
	vBS2HkScaleSC_m128_f32_2_AppResourceLoaders = fBS2HkScaleSC_AppResourceLoaders;
}

// @f4 0x142a9e240  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_AppResourceLoaders {
extern float fHk2BSScaleSC_AppResourceLoaders;
extern float vHk2BSScaleSC_AppResourceLoaders;
extern float vHk2BSScaleSC_m128_f32_1_AppResourceLoaders;
extern float vHk2BSScaleSC_m128_f32_2_AppResourceLoaders;

void init_bhkConvert_vHk2BSScaleSC_AppResourceLoaders()
{
	vHk2BSScaleSC_AppResourceLoaders = fHk2BSScaleSC_AppResourceLoaders;
	vHk2BSScaleSC_m128_f32_1_AppResourceLoaders = fHk2BSScaleSC_AppResourceLoaders;
	vHk2BSScaleSC_m128_f32_2_AppResourceLoaders = fHk2BSScaleSC_AppResourceLoaders;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_AppResourceLoaders

// @f4 0x142bd8c50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AppResourceLoaders {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AppResourceLoaders()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AppResourceLoaders

// @f4 0x142bd8c60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_AppResourceLoaders {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_AppResourceLoaders()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_AppResourceLoaders

// @f4 0x142bd8c70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_AppResourceLoaders {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_AppResourceLoaders()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_AppResourceLoaders

// @f4 0x142bd8c80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_AppResourceLoaders {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_AppResourceLoaders()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_AppResourceLoaders

// @f4 0x142bd8c90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AppResourceLoaders {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AppResourceLoaders()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AppResourceLoaders

// @f4 0x142bd8ca0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AppResourceLoaders {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AppResourceLoaders()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AppResourceLoaders

// @f4 0x142bd8cb0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_AppResourceLoaders()
{
}

// @f4 0x142bd8cc0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AppResourceLoaders {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AppResourceLoaders()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AppResourceLoaders

// @f4 0x142bd8cd0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_AppResourceLoaders {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_AppResourceLoaders()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_AppResourceLoaders

// @f4 0x142bd8ce0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_AppResourceLoaders {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_AppResourceLoaders()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_AppResourceLoaders

// @f4 0x142bd8cf0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_AppResourceLoaders {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_AppResourceLoaders()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_AppResourceLoaders

// @f4 0x142bd8d00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_AppResourceLoaders {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_AppResourceLoaders()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_AppResourceLoaders
