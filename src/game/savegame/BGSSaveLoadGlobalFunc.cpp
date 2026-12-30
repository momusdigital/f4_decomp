// Functions of game/savegame/BGSSaveLoadGlobalFunc in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "shared/ManagedObject.h"

// @f4 0x140ce8940  game/savegame/BGSSaveLoadGlobalFunc.cpp:19
extern "C" void BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(void* self, const char* str);
extern "C" const char* BSFixedString_QString(void* self);
extern "C" const char str_empty_33;
extern "C" const char str_empty_12;

struct Cls {
    void* data;
    uint32_t size;
};

struct Src {
    uint8_t unk00[0x128];
    void** items;
    uint8_t unk130[4];
    uint16_t count;
};

extern "C" Cls* ListChildren(Cls* self, void* arg)
{
    self->data = nullptr;
    self->size = 0;
    void** vtbl = *reinterpret_cast<void***>(arg);
    Src* src = reinterpret_cast<Src*>(
        reinterpret_cast<void*(*)(void*)>(vtbl[4])(arg));
    if (src != nullptr && 0 < src->count) {
        uint32_t i = 0;
        do {
            void* item = src->items[i];
            if (item != nullptr) {
                BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(self, &str_empty_33);
                const char* s = BSFixedString_QString(reinterpret_cast<uint8_t*>(item) + 0x10);
                BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(self, s);
                BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(self, &str_empty_12);
            }
            ++i;
        } while (i < src->count);
    }
    return self;
}

// @f4 0x140ce8a00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSaveLoadGlobalFunc_lambda_cedbb329_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSSaveLoadGlobalFunc_lambda_cedbb329_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSSaveLoadGlobalFunc_lambda_cedbb329_operator_call

// @f4 0x140ce8a80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSaveLoadGlobalFunc_lambda_bc44678c_operator_call {
// BSResource::Entry<BSStaticTriShapeDB::CpuBuffer*, ...> // src: PDB 1.10.155
struct TriShapeEntry;

// BSResource::RHandleType: a load handle whose first member is the entry it resolves to // src: PDB 1.10.155
struct TriShapeHandle {
    TriShapeEntry* pEntry;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB; // EntryDB singleton instance pointer

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* streamer, TriShapeEntry* entry, unsigned int id);

// Reschedules the entry behind aHandle with the streamer so it is retried; a null entry does nothing.
// <lambda_bc44678c4e3612a6412551aa7a76b5ca>::operator() // src: PDB 1.10.155
bool BGSSaveLoadGlobalFunc_lambda_bc44678c_operator_call(const TriShapeHandle* aHandle, TriShapeEntry** aEntry)
{
    TriShapeEntry* entry = *aEntry;
    if (entry != nullptr) {
        // The streamer lives at offset 0x200 in the EntryDB singleton instance.
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((void*)(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200), entry, (unsigned int)aHandle->pEntry);
    }
    return false;
}
}   // namespace ns_BGSSaveLoadGlobalFunc_lambda_bc44678c_operator_call

// @f4 0x140ce8b10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadGlobalFunc_lambda_f68f35c6_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSaveLoadGlobalFunc_lambda_f68f35c6_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSSaveLoadGlobalFunc_lambda_f68f35c6_operator_call

// @f4 0x140ce8b60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadGlobalFunc_lambda_f68f35c6_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSaveLoadGlobalFunc_lambda_f68f35c6_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSSaveLoadGlobalFunc_lambda_f68f35c6_helper_func_cdecl

// @f4 0x140ce8be0  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSSaveLoadGlobalFunc_lambda_f826b891_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x140ce8c00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadGlobalFunc_lambda_f826b891_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSSaveLoadGlobalFunc_lambda_f826b891_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_BGSSaveLoadGlobalFunc_lambda_f826b891_helper_func_cdecl

// @f4 0x142a9c9b0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadGlobalFunc();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadGlobalFunc()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadGlobalFunc);
}

// @f4 0x142a9c9c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadGlobalFunc {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadGlobalFunc();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadGlobalFunc()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadGlobalFunc);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadGlobalFunc

// @f4 0x142a9c9d0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSSaveLoadGlobalFunc[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSSaveLoadGlobalFunc()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSSaveLoadGlobalFunc, 0);
}

// @f4 0x142bd81b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadGlobalFunc {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadGlobalFunc()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadGlobalFunc

// @f4 0x142bd81c0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadGlobalFunc()
{
}
