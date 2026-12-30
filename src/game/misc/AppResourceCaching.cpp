// Functions of game/misc/AppResourceCaching in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <new>
#include "BSTArray.h"
#include <cstdint>
#include "BSTEventSink.h"
#include <ctype.h>
#include <windows.h>
#include "BSSpinLock.h"
#include "shared/BSFixedStringIBSTCreatorIProcedureEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/ConstructedObject.h"
#include "shared/Member8_Object.h"
#include "shared/RefCounted.h"
#include "shared/RefObject.h"
#include "shared/ScatterEntry.h"
#include "shared/BSIntToType.h"
#include "shared/FixedString.h"
#include "shared/HashEntry.h"
#include "shared/RefCountedObject.h"
#include "BSTEventSource.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x140d0cbb0  game/misc/AppResourceCaching.cpp:478
// Does nothing (an empty override or callback).
void AppResourceCaching_CacheESMOp_NotifyCached()
{
}

// @f4 0x140d0cbc0  game/misc/AppResourceCaching.cpp:575
namespace ns_AppResourceCaching_InitSDM {
extern unsigned char BSTSingletonSDMOpStaticBuffer_AppResourceCaching_Manager_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_AppResourceCaching;
void* AppResourceCaching_Manager_ctor(void*);
void BSResource_Update();

void AppResourceCaching_InitSDM()
{
    BSResource_Update();
    if (BSTSingletonSDMBase_pinstanceS_AppResourceCaching == 0)
    {
        BSTSingletonSDMBase_pinstanceS_AppResourceCaching = AppResourceCaching_Manager_ctor(BSTSingletonSDMOpStaticBuffer_AppResourceCaching_Manager_QBuffer_cBuffer);
    }
}
}   // namespace ns_AppResourceCaching_InitSDM

// @f4 0x140d0cc00  game/misc/AppResourceCaching.cpp:591
namespace ns_AppResourceCaching_Enable {
struct Type;

struct Member8_Type
{
	char data[0x8];
};

struct Member10_Type
{
	char data[0x11d];
};

struct Type
{
	char pad00[0x8];
	Member8_Type k8;
	Member10_Type k10;
	unsigned char u12d;
};

extern Type* BSTSingletonSDMBase_pinstanceS_AppResourceCaching;
extern unsigned __int64 BSTSingletonExplicit_pInstanceS_TESDataHandlerPostBuildFileListSource;
void BSResource_RegisterNameFoundEventSink(Type*);
void BSResource_RegisterArchiveRegisteredEventSink(void*);
void BSTEventSource_TESDataHandlerPostBuildFileListEvent_RegisterSink(unsigned __int64, void*);
void BSResource_UnregisterNameFoundEventSink(Type*);
void BSResource_UnregisterArchiveRegisteredEventSink(void*);
void BSTEventSource_TESDataHandlerPostBuildFileListEvent_UnregisterSink(unsigned __int64, void*);

void AppResourceCaching_Enable(bool abEnableState)
{
	Type* v0 = BSTSingletonSDMBase_pinstanceS_AppResourceCaching;
	if ((unsigned char)abEnableState != v0->u12d)
	{
	v0->u12d = (unsigned char)abEnableState;
	if ((unsigned char)abEnableState)
	{
	BSResource_RegisterNameFoundEventSink(v0);
	BSResource_RegisterArchiveRegisteredEventSink(&v0->k8);
	BSTEventSource_TESDataHandlerPostBuildFileListEvent_RegisterSink(BSTSingletonExplicit_pInstanceS_TESDataHandlerPostBuildFileListSource, &v0->k10);
	return;
	}
	BSResource_UnregisterNameFoundEventSink(v0);
	BSResource_UnregisterArchiveRegisteredEventSink(&v0->k8);
	BSTEventSource_TESDataHandlerPostBuildFileListEvent_UnregisterSink(BSTSingletonExplicit_pInstanceS_TESDataHandlerPostBuildFileListSource, &v0->k10);
	return;
	}
}
}   // namespace ns_AppResourceCaching_Enable

// @f4 0x140d0cc80  game/misc/AppResourceCaching.cpp:605
namespace ns_AppResourceCaching_RegisterFileList {
// src: reasoned name - comma-separated token splitter feeding a registry callback
extern void* BSTSingletonSDMBase_pinstanceS_AppResourceCaching;
extern "C" void AppResourceCaching_Manager_RegisterName(void* registry, const char* token);

void AppResourceCaching_RegisterFileList(const char* apNameTextList)
{
    char token[272];
    char* out = nullptr;
    int c = 0;
    const char* p = apNameTextList;
    int state = 0;

    for (;;)
    {
        switch (state)
        {
        case 0:
            c = *p++;
            if (c == 0) return;
            if (c == '\t' || c == ' ') break;
            state = 1;
            out = token;
            break;
        case 1:
            if (c == 0) { *out = 0; AppResourceCaching_Manager_RegisterName(BSTSingletonSDMBase_pinstanceS_AppResourceCaching, token); return; }
            if (c != ',')
            {
                *out++ = c;
                c = *p++;
                break;
            }
            *out = 0;
            AppResourceCaching_Manager_RegisterName(BSTSingletonSDMBase_pinstanceS_AppResourceCaching, token);
            state = 0;
            break;
        }
        if (state == 2) return;
    }
}
}   // namespace ns_AppResourceCaching_RegisterFileList

// @f4 0x140d0cdc0  game/misc/AppResourceCaching.cpp:625
namespace ns_AppResourceCaching_Pause {
struct Handle;
void BSResource_GetCacheDrive(Handle** out);
void BSResource_CacheDrive_Pause(Handle* handle, uint32_t value);

// Fetches the current handle and resets it.
void AppResourceCaching_Pause()
{
    Handle* pcache;
    BSResource_GetCacheDrive(&pcache);
    BSResource_CacheDrive_Pause(pcache, 0);
}
}   // namespace ns_AppResourceCaching_Pause

// @f4 0x140d0cdf0  game/misc/AppResourceCaching.cpp:632
namespace ns_AppResourceCaching_Resume {
void BSResource_GetCacheDrive(uint64_t*);
void BSResource_CacheDrive_Resume(uint64_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void AppResourceCaching_Resume()
{
    uint64_t pcache;
    BSResource_GetCacheDrive(&pcache);
    uint64_t value2 = pcache;
    BSResource_CacheDrive_Resume(value2);
}
}   // namespace ns_AppResourceCaching_Resume

// @f4 0x140d0ce20  game/misc/AppResourceCaching.cpp:639
namespace ns_AppResourceCaching_Exit {
void BSResource_GetCacheDrive(uint64_t*);
void BSResource_CacheDrive_Exit(uint64_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void AppResourceCaching_Exit()
{
    uint64_t pcache;
    BSResource_GetCacheDrive(&pcache);
    uint64_t value2 = pcache;
    BSResource_CacheDrive_Exit(value2);
}
}   // namespace ns_AppResourceCaching_Exit

// @f4 0x140d0ce50  game/misc/AppResourceCaching.cpp:646
namespace ns_AppResourceCaching_KillSDM {
class Manager {
public:
    virtual void Destroy(bool releaseStorage);
};
extern Manager* BSTSingletonSDMBase_pinstanceS_AppResourceCaching;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void AppResourceCaching_KillSDM() {
    if (BSTSingletonSDMBase_pinstanceS_AppResourceCaching) {
        BSTSingletonSDMBase_pinstanceS_AppResourceCaching->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_AppResourceCaching = nullptr;
    }
}
}   // namespace ns_AppResourceCaching_KillSDM

// @f4 0x140d0ce90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AppResourceCaching_lambda_489a3598_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool AppResourceCaching_lambda_489a3598_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_AppResourceCaching_lambda_489a3598_operator_call

// @f4 0x140d0cf20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AppResourceCaching_lambda_73578b3f_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool AppResourceCaching_lambda_73578b3f_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_AppResourceCaching_lambda_73578b3f_operator_call

// @f4 0x140d0cf40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AppResourceCaching_lambda_73578b3f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool AppResourceCaching_lambda_73578b3f_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_AppResourceCaching_lambda_73578b3f_helper_func_cdecl

// @f4 0x140d0cf90  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_BSResource_ID {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

struct Object;
void BSCRC32_GenerateCRC(Handle* handle, Object* object, int kind, uint32_t value);

// The kind-12 handle for the object and value.
uint32_t BSCRC32_CRC_BSResource_ID(Object* aData, uint32_t aInitialValue)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, aData, 12, aInitialValue);
    return handle.value;
}
}   // namespace ns_BSCRC32_CRC_BSResource_ID

// @f4 0x140d0cfc0  bscore/BSCRC32.h:71
namespace ns_BSCRC32_CRC_BSResource_ID_BSIntToType_12 {

namespace BSResource {
// class key unknown (no RTTI)
class ID;
}

// CRC-32 checksums of objects.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, void*, uint, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC(uint32_t& result, void* data, uint32_t size, uint32_t seed);

    template <class T, uint32_t N>
    static uint32_t CRC(T& data, uint32_t seed, BSIntToType<N>);
};

// The checksum of the 12 bytes of data, continuing from seed.  src: modding community (Buffout 4 PDB)
template <>
uint32_t BSCRC32::CRC<BSResource::ID, 12>(BSResource::ID& data, uint32_t seed, BSIntToType<12>)
{
    uint32_t result;
    BSCRC32_GenerateCRC(result, &data, 12, seed);
    return result;
}
}   // namespace ns_BSCRC32_CRC_BSResource_ID_BSIntToType_12

// @f4 0x140d0d050  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSResource_ID_AppResourceCaching {
struct BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSResource_ID_AppResourceCaching_Data
{
    uint8_t  unk00[0xc];
    uint32_t value; // 0x0c
};

BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSResource_ID_AppResourceCaching_Data* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSResource_ID_AppResourceCaching_2(void* a, void* b, void* c, void* d);

// Reasoned: looks the data up; writes its value and returns whether it was found.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSResource_ID_AppResourceCaching(void* a, void* apTable, void* auiHashValue, void* aKey, uint32_t* aValue)
{
    BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSResource_ID_AppResourceCaching_Data* data = BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSResource_ID_AppResourceCaching_2(a, apTable, auiHashValue, aKey);
    bool found = data != NULL;
    if (found)
        *aValue = data->value;
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSResource_ID_AppResourceCaching

// @f4 0x140d0d080  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSResource_ID_AppResourceCaching_2 {
namespace BSResource {
struct ID {
    unsigned file;
    unsigned extension;
    unsigned directory;
};
}

struct BSTSetKeyValuePolicy;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Policy> struct BSTScatterTableEntry;
template <class Entry> struct BSTScatterTableHeapAllocator;

template <class Key, class Value, class Policy, class Hash, class Allocator, int BucketSize>
struct BSTScatterTableTraits;

template <class Traits>
class BSTScatterTableKernel;

template <class Key, class Value, class Policy, class Hash, class Allocator, int BucketSize>
class BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, Policy, Hash, Allocator, BucketSize> > {
    typedef BSTScatterTableEntry<Key, Value, Policy> Entry;

public:
    const Entry* GetAt(const Entry* entries, unsigned capacity, const Key& key) const;

    template <class Out>
    bool GetAt(const Entry* entries, unsigned capacity, const Key& key, Out& value) const;
};

template <>
struct BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy> {
    BSResource::ID value;
};

typedef BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy> ResourceEntry;
typedef BSTScatterTableTraits<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy,
    BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<ResourceEntry>, 8> ResourceTraits;

// src: PC_PDB_2019 0x140d0d080
template <>
template <>
bool BSTScatterTableKernel<ResourceTraits>::GetAt<BSResource::ID>(
    const ResourceEntry* entries, unsigned capacity, const BSResource::ID& key, BSResource::ID& value) const
{
    const ResourceEntry* entry = GetAt(entries, capacity, key);
    const bool found = entry != nullptr;
    if (found) {
        value.directory = entry->value.directory;
        const uint64_t file = (static_cast<uint64_t>(entry->value.extension) << 32) | entry->value.file;
        value.file = static_cast<unsigned>(file);
        value.extension = static_cast<unsigned>(file >> 32);
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSResource_ID_AppResourceCaching_2

// @f4 0x140d0d0d0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_AppResourceCaching_HPol {
extern "C" void MemoryManager_UpdateInitState(void *pool, int *state);
extern "C" void MemoryManager_Deallocate(void *pool, void *block, unsigned int mode);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" unsigned char MemoryManager_Instance_cbuffer[8];

struct NodeStub
{
    unsigned int unk00;
    unsigned int field4;
    void *field8;
};

struct OwnerStub
{
    unsigned int unk00;
    unsigned int count;
    unsigned int field8;
    unsigned int fieldC;
    void *unk10;
    void *unk18;
    NodeStub *list;

    void BSTScatterTableBase_KillTable_AppResourceCaching_HPol(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag);
};

// src: reasoned name - runs a callback over each list node, optionally frees the block, and resets the counts.
void OwnerStub::BSTScatterTableBase_KillTable_AppResourceCaching_HPol(void (*aFunctor)(NodeStub *, unsigned int *), unsigned char abFreeMemory)
{
    NodeStub *node = this->list;

    if (node != 0) {
        unsigned int count = this->count;
        while (count != 0) {
            --count;
            if (node->field8 != 0) {
                aFunctor(node, &node->field4);
                node->field8 = 0;
            }
            ++node;
        }

        if (abFreeMemory) {
            void *block = this->list;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            this->count = 0;
            this->list = 0;
        }
    } else {
        this->count = 0;
    }

    unsigned int c = this->count;
    this->field8 = c;
    this->fieldC = c;
}
}   // namespace ns_BSTScatterTableBase_KillTable_AppResourceCaching_HPol

// @f4 0x140d0d190  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSResource_ID {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

// A 0x18-byte entry holding a pointer cleared during reset.  src: reasoned name
struct Entry {
    uint64_t unk00;  // +0x00
    uint64_t unk08;  // +0x08
    void* ptr10;     // +0x10
};

// A container of Entry items with a heap-backed buffer.  src: reasoned name
struct EntryContainer {
    uint32_t unk00;   // +0x00
    uint32_t count;   // +0x04
    uint32_t unk08;   // +0x08
    uint32_t unk0c;   // +0x0c
    uint64_t unk10;   // +0x10
    uint64_t unk18;   // +0x18
    Entry* entries;   // +0x20
};

// Clears entries, optionally freeing the backing buffer.  src: reasoned name
void BSTScatterTableBase_KillTable_BSResource_ID(EntryContainer* container, void (*aFunctor)(Entry*, Entry*), bool abFreeMemory)
{
    Entry* entry = container->entries;
    if (entry != 0) {
        uint32_t count = container->count;
        if (count != 0) {
            do {
                --count;
                if (entry->ptr10 != 0) {
                    aFunctor(entry, entry);
                    entry->ptr10 = 0;
                }
                ++entry;
            } while (count != 0);
        }

        if (abFreeMemory) {
            Entry* buffer = container->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(buffer, false);
            container->count = 0;
            container->entries = 0;
        }
    } else {
        container->count = 0;
    }

    uint32_t count = container->count;
    container->unk08 = count;
    container->unk0c = count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSResource_ID

// @f4 0x140d0d250  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_ID_AppResourceCaching {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSTScatterTableBase_KillTable_ID_AppResourceCaching(uint8_t* self, void (*aFunctor)(void*, void*), bool abFreeMemory) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 16) != nullptr) {
                aFunctor(table, table + 12);
                *reinterpret_cast<void**>(table + 16) = nullptr;
            }
            table += 24;
        }
        if (abFreeMemory) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace ns_BSTScatterTableBase_KillTable_ID_AppResourceCaching

// @f4 0x140d0d630  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSResource_ID_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor {
struct ID {
    uint32_t file;
    uint32_t ext;
    uint32_t dir;
    __forceinline ID(const ID& o) : file(o.file), ext(o.ext), dir(o.dir) {}
};
typedef ID ScatterVal;
struct ScatterEntry {
    ID key;
    uint32_t pad0c;
    ScatterEntry* next;
    __forceinline ScatterEntry(const ID& k, ScatterEntry* n) : key(k), next(n) {}
};

extern "C" {
ScatterEntry* __fastcall BSTScatterTableKernel_GetNewEntry_BSResource_ID(void* table, ScatterEntry* entries);
void __fastcall BSCRC32_GenerateCRC(uint32_t* outHash, const void* buf, uint32_t len, uint32_t seed);
}

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // src: PC_PDB_2019 0x140d0d630
    bool SetAt(ScatterEntry* entries, uint32_t hash, const ID& key, const ScatterVal& val, void* functor);
};

bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const ID& aKey, const ScatterVal& aValue, void* arPreviousValueHandler) {
    (void)arPreviousValueHandler;
    (void)aValue;
    bool result = false;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & auiHashValue];
        if (!slot->next) {
            new (slot) ScatterEntry(aKey, sentinel);
            --freeCount;
            result = true;
        } else {
            uint64_t k01 = (static_cast<uint64_t>(aKey.ext) << 32) | aKey.file;
            uint32_t k2 = aKey.dir;
            ScatterEntry* cur = slot;
            bool found = false;
            do {
                if ((static_cast<uint8_t>(((static_cast<uint64_t>(cur->key.ext) << 32) | cur->key.file) == k01) & static_cast<uint8_t>(cur->key.dir == k2))) {
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                result = true;
            } else {
                ScatterEntry* spare = BSTScatterTableKernel_GetNewEntry_BSResource_ID(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC(&homeHash, &slot->key, 12, 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        new (spare) ScatterEntry(aKey, slot->next);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        new (slot) ScatterEntry(aKey, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSResource_ID_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor

// @f4 0x140d0d7b0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_AppResourceCaching {
struct Object
{
    char pad[0x20];
    void* table;    // 0x20
};

bool BSTScatterTableKernel_SetAt_AppResourceCaching_Internal_HPol_NoOpPreviousValueFunctor(Object* self, void* table, uint32_t key, const uint32_t* keyPtr, void* a, void* b) throw();
void BSTScatterTableBase_Rehash_AppResourceCaching_HPol(Object* self) throw();

void BSTScatterTableBase_SetAtImpl_AppResourceCaching(Object* self, const uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    uint32_t key = *aKey;
    while (!BSTScatterTableKernel_SetAt_AppResourceCaching_Internal_HPol_NoOpPreviousValueFunctor(self, self->table, key, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_AppResourceCaching_HPol(self);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_AppResourceCaching

// @f4 0x140d0d840  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSResource_ID_AppResourceCaching {
struct Table
{
    uint8_t pad[0x20];
    void* data;
};

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSResource_ID_AppResourceCaching(Table* table, void* data, uint32_t hash, uint32_t* key, void* a, void* b);
void BSTScatterTableBase_Rehash_ID_AppResourceCaching(Table* table);

bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSResource_ID_AppResourceCaching(Table* table, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    uint32_t hash = *aKey;
    bool inserted = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSResource_ID_AppResourceCaching(table, table->data, hash, aKey, aValue, arPreviousValue);
    while (!inserted)
    {
        BSTScatterTableBase_Rehash_ID_AppResourceCaching(table);
        inserted = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSResource_ID_AppResourceCaching(table, table->data, hash, aKey, aValue, arPreviousValue);
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSResource_ID_AppResourceCaching

// @f4 0x140d0d8d0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSResource_ID_BSTSetKeyValuePolicy_BSTScatterTableKernel {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

unsigned char BSTScatterTableKernel_SetAt_BSResource_ID_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(void*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash_BSResource_ID(void*);
void BSCRC32_GenerateCRC(void*, void*, int, int);

void BSTScatterTableBase_SetAtImpl_BSResource_ID_BSTSetKeyValuePolicy_BSTScatterTableKernel(Object* apArg1, void* aKey, void* aValue, void* arPreviousValue)
{
    int tmp;
    BSCRC32_GenerateCRC(&tmp, aKey, 0 + 0xc, 0);
    int value = tmp;
    if ((BSTScatterTableKernel_SetAt_BSResource_ID_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(apArg1, apArg1->m20, tmp, aKey, aValue, arPreviousValue)) == 0)
    {
        do
        {
            BSTScatterTableBase_Rehash_BSResource_ID(apArg1);
        } while ((BSTScatterTableKernel_SetAt_BSResource_ID_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(apArg1, apArg1->m20, value, aKey, aValue, arPreviousValue)) == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSResource_ID_BSTSetKeyValuePolicy_BSTScatterTableKernel

// @f4 0x140d0d960  bsresource/bsresourceutil.h:156
namespace ns_BSResource_TraverseNameTextList_lambda_37352df0 {
// The function's original name is not established, so the placeholder is retained.
// Splits a comma-delimited string into tokens: spaces and tabs before a token are
// skipped, and each completed token is handed to the token consumer.

extern void* BSTSingletonSDMBase_pinstanceS_AppResourceCaching;
void AppResourceCaching_Manager_RegisterName(void* context, const char* token);

void BSResource_TraverseNameTextList_lambda_37352df0(const char* apNameTextList)
{
    char name[0x110];
    char* out = 0;
    const char* in = apNameTextList;
    int ch = 0;
    int state = 0;

    for (;;) {
        switch (state) {
        case 0:
            ch = *in++;
            if (ch == 0)
                return;
            if (ch == '\t' || ch == ' ')
                continue;
            state = 1;
            out = name;
            break;
        case 1:
            if (ch == 0) {
                *out = 0;
                AppResourceCaching_Manager_RegisterName(BSTSingletonSDMBase_pinstanceS_AppResourceCaching, name);
                return;
            }
            if (ch != ',') {
                *out++ = ch;
                ch = *in++;
                break;
            }
            *out = 0;
            AppResourceCaching_Manager_RegisterName(BSTSingletonSDMBase_pinstanceS_AppResourceCaching, name);
            state = 0;
            continue;
        case 2:
            break;
        }
        if (state == 2)
            return;
    }
}
}   // namespace ns_BSResource_TraverseNameTextList_lambda_37352df0

// @f4 0x140d0da10  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_LooseFileLocation {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_LooseFileLocation(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x48);
    return apArg1;
}
}   // namespace ns_BSTArray_ctor_LooseFileLocation

// @f4 0x140d0dd70  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_BSTTuple_BSFixedString_BSResource_LooseFileLocation_4_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_BSTTuple_BSFixedString_BSResource_LooseFileLocation_4_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x48);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_BSTTuple_BSFixedString_BSResource_LooseFileLocation_4_ctor

// @f4 0x140d0de40  game/misc/AppResourceCaching.cpp:104
namespace ns_AppResourceCaching_CacheESMOp_ctor {
// Base constructor of the object.
void BSResource_CacheDrive_Op_ctor(ConstructedObject* object);

extern const char AppResourceCaching_CacheESMOp_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* AppResourceCaching_CacheESMOp_ctor(ConstructedObject* object)
{
    BSResource_CacheDrive_Op_ctor(object);
    object->vtable = &AppResourceCaching_CacheESMOp_vftable;
    return object;
}
}   // namespace ns_AppResourceCaching_CacheESMOp_ctor

// @f4 0x140d0de70  game/misc/AppResourceCaching.cpp:259
namespace ns_AppResourceCaching_Manager_ctor {
extern const void *BSTEventSink_BSResource_NameFoundEvent_vftable[], *BSTEventSink_BSResource_ArchiveRegisteredEvent_vftable[], *BSTEventSink_TESDataHandlerPostBuildFileListEvent_vftable[];
extern const void *AppResourceCaching_Manager_vftable_NameFoundEvent[], *AppResourceCaching_Manager_vftable_ArchiveRegisteredEvent[], *AppResourceCaching_Manager_vftable_TESDataHandlerPostBuildFileListEvent[];
extern const unsigned BSTScatterTableKernel_deadbeef_AppResourceCaching_HPol, BSTScatterTableKernel_deadbeef_ID_AppResourceCaching, BSTScatterTableKernel_deadbeef_BSResource_ID;
extern void *BSTSingletonSDMBase_pinstanceS_AppResourceCaching;
extern void BSTArrayBase_ctor(BSTArrayBase *self);
namespace BSResource {
    class CacheDrive { public: class Task; };
    struct FileID {
        unsigned uiFile, uiExt;
        void Clear() { uiFile = 0; uiExt = 0; }
    };
    struct ID : FileID {
        unsigned uiDir;
        void Clear() { FileID::Clear(); uiDir = 0; }
    };
    struct NameFoundEvent;
    struct ArchiveRegisteredEvent;
}
struct TESDataHandlerPostBuildFileListEvent;

template<class Event> struct BSTEventSink {
    const void **vtable;
    explicit BSTEventSink(const void **table) : vtable(table) {}
};
template<class T> class BSTSingletonSDM {
protected:
    BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_AppResourceCaching = static_cast<T *>(this); }
};
template<class T> struct BSTSmartPointer {
    T *pPtr;
    void Initialize() { pPtr = 0; }
};
struct CacheScatterTable {
    unsigned char policies[12];
    unsigned uiSize, uiFree, uiLastFree;
    const unsigned *pTerminator;
    void *allocatorState;
    void *pEntries;
    void Initialize(const unsigned &terminator) {
        uiSize = 0;
        uiFree = 0;
        uiLastFree = 0;
        pEntries = 0;
        pTerminator = &terminator;
    }
};

namespace AppResourceCaching {
namespace {
class Manager : public BSTEventSink<BSResource::NameFoundEvent>,
                public BSTEventSink<BSResource::ArchiveRegisteredEvent>,
                public BSTEventSink<TESDataHandlerPostBuildFileListEvent>,
                public BSTSingletonSDM<Manager> {
    char cacheState[7];
    CacheScatterTable names, operations, archives;
    unsigned smallArrayCapacity;
    char inlineStorage[68];
    BSTArrayBase count;
    char arrayAlignment[4];
    BSResource::ID resourceID;
    BSTSmartPointer<BSResource::CacheDrive::Task> activeTask;
    BSResource::FileID lastFile;
    unsigned priority;
    unsigned queued, completed;
    bool hasName, enabled, flushing;
public:
    Manager();
};

// src: PC_PDB_2019 0x140d0de70
Manager::Manager()
    : BSTEventSink<BSResource::NameFoundEvent>(BSTEventSink_BSResource_NameFoundEvent_vftable),
      BSTEventSink<BSResource::ArchiveRegisteredEvent>(BSTEventSink_BSResource_ArchiveRegisteredEvent_vftable),
      BSTEventSink<TESDataHandlerPostBuildFileListEvent>(BSTEventSink_TESDataHandlerPostBuildFileListEvent_vftable) {
    BSTEventSink<BSResource::NameFoundEvent>::vtable = AppResourceCaching_Manager_vftable_NameFoundEvent;
    BSTEventSink<BSResource::ArchiveRegisteredEvent>::vtable = AppResourceCaching_Manager_vftable_ArchiveRegisteredEvent;
    BSTEventSink<TESDataHandlerPostBuildFileListEvent>::vtable = AppResourceCaching_Manager_vftable_TESDataHandlerPostBuildFileListEvent;
    names.Initialize(BSTScatterTableKernel_deadbeef_AppResourceCaching_HPol);
    operations.Initialize(BSTScatterTableKernel_deadbeef_ID_AppResourceCaching);
    archives.Initialize(BSTScatterTableKernel_deadbeef_BSResource_ID);
    smallArrayCapacity = 0x80000000;
    BSTArrayBase_ctor(&count);
    resourceID.Clear();
    activeTask.Initialize();
    lastFile.Clear();
    priority = ~0u;
    queued = 0;
    completed = 0;
    hasName = false;
    enabled = false;
    flushing = false;
}
}
}
}   // namespace ns_AppResourceCaching_Manager_ctor

// @f4 0x140d0dfa0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_LooseFileLocation {

struct NamedRecord
{
    FixedString name;
    uint64_t state;
};

struct NamedRecordArray;
void BSFixedString_dtor(FixedString* name);
void BSTSmallArrayHeapAllocatorCore_Deallocate(NamedRecordArray* storage);
void BSTArrayBase_dtor(uint32_t* count);

struct NamedRecordArray
{
    uint32_t capacityAndFlags;
    union
    {
        NamedRecord entries[4];
        NamedRecord* allocation;
    };
    uint32_t count;

    NamedRecord* Data()
    {
        return (capacityAndFlags >> 31) ? entries : allocation;
    }

    void BSTArray_dtor_LooseFileLocation();
};

void NamedRecordArray::BSTArray_dtor_LooseFileLocation()
{
    if (Data())
    {
        uint32_t size = count;
        NamedRecord* record = Data();
        if (size)
        {
            size_t remaining = size;
            do
            {
                BSFixedString_dtor(&record->name);
                ++record;
            } while (--remaining);
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        count = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_LooseFileLocation

// @f4 0x140d0e0b0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_AppResourceCaching_HPol {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSTScatterTableKernel_NoOpFunctor_AppResourceCaching_HPol(void* key, void* val);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSTScatterTableBase_dtor_AppResourceCaching_HPol(uint8_t* self) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                BSTScatterTableKernel_NoOpFunctor_AppResourceCaching_HPol(table, table + 4);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 0x10;
        }
        HeapFree(*reinterpret_cast<void**>(self + 0x20));
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 4) = 0;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_AppResourceCaching_HPol

// @f4 0x140d0e170  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_ID_AppResourceCaching {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor_ID_AppResourceCaching(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void BSTScatterTableBase_dtor_ID_AppResourceCaching(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 16)) {
                BSTScatterTableKernel_NoOpFunctor_ID_AppResourceCaching(entries, entries + 12);
                *reinterpret_cast<void**>(entries + 16) = nullptr;
            }
            entries += 24;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_ID_AppResourceCaching

// @f4 0x140d0e230  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSResource_ID {

// The table: bucket array at 0x20.
struct HashTable
{
    int unk00;
    uint32_t count;    // 04
    uint32_t limit;    // 08
    uint32_t unk0C;    // 0C
    void* end;         // 10
    int m_version;
    int m_mask;
    HashEntry* buckets;  // 20
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSTScatterTableKernel_NoOpFunctor_BSResource_ID(HashEntry* entry, HashEntry* value);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Releases every node of the table and frees its bucket array.
void BSTScatterTableBase_dtor_BSResource_ID(HashTable* table)
{
    HashEntry* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (entry->next != 0)
            {
                BSTScatterTableKernel_NoOpFunctor_BSResource_ID(entry, entry);
                entry->next = 0;
            }
            ++entry;
        }
        void* block = table->buckets;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
        table->count = 0;
        table->limit = 0;
        table->buckets = 0;
        table->unk0C = 0;
    }
    else
    {
        table->count = 0;
        table->limit = 0;
        table->unk0C = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSResource_ID

// @f4 0x140d0e4e0  game/misc/AppResourceCaching.cpp:263
namespace ns_AppResourceCaching_Manager_dtor {
extern "C" void BSResource_UnregisterNameFoundEventSink(void* self);
extern "C" void BSResource_UnregisterArchiveRegisteredEventSink(void* self);
extern "C" void BSTEventSource_TESDataHandlerPostBuildFileListEvent_UnregisterSink(void* a, void* b);
extern "C" void BSTArray_dtor_LooseFileLocation(void* self);
extern "C" void BSTScatterTableBase_dtor_BSResource_ID(void* self);
extern "C" void BSTScatterTableBase_dtor_ID_AppResourceCaching(void* self);
extern "C" void BSTScatterTableBase_dtor_AppResourceCaching_HPol(void* self);
extern "C" void* BSTSingletonExplicit_pInstanceS_TESDataHandlerPostBuildFileListSource;
extern "C" void* BSTSingletonSDMBase_pinstanceS_AppResourceCaching;
extern "C" uint8_t AppResourceCaching_Manager_vftable_NameFoundEvent[];
extern "C" uint8_t AppResourceCaching_Manager_vftable_ArchiveRegisteredEvent[];
extern "C" uint8_t AppResourceCaching_Manager_vftable_TESDataHandlerPostBuildFileListEvent[];
extern "C" uint8_t BSTEventSink_TESDataHandlerPostBuildFileListEvent_vftable[];
extern "C" uint8_t BSTEventSink_BSResource_ArchiveRegisteredEvent_vftable[];
extern "C" uint8_t BSTEventSink_BSResource_NameFoundEvent_vftable[];

struct Manager {
    void* vtbl00;
    void* vtbl08;
    void* vtbl10;
    uint8_t unk18[0x10];
    uint8_t unk28[0x30];
    uint8_t unk58[0x30];
    uint8_t unk88[0x28];
    uint8_t unk_b0[0x60];
    void* unk_110;
    uint8_t unk_118[0x15];
    uint8_t unk_12d;
};

extern "C" void AppResourceCaching_Manager_dtor(Manager* self)
{
    self->vtbl00 = AppResourceCaching_Manager_vftable_NameFoundEvent;
    self->vtbl08 = AppResourceCaching_Manager_vftable_ArchiveRegisteredEvent;
    self->vtbl10 = AppResourceCaching_Manager_vftable_TESDataHandlerPostBuildFileListEvent;
    if (self->unk_12d != 0) {
        BSResource_UnregisterNameFoundEventSink(self);
        BSResource_UnregisterArchiveRegisteredEventSink(&self->vtbl08);
        BSTEventSource_TESDataHandlerPostBuildFileListEvent_UnregisterSink(BSTSingletonExplicit_pInstanceS_TESDataHandlerPostBuildFileListSource, &self->vtbl10);
    }
    void* rc = self->unk_110;
    if (rc != nullptr) {
        RefCounted* r = reinterpret_cast<RefCounted*>(rc);
        if (_InterlockedDecrement(&r->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
        }
    }
    BSTArray_dtor_LooseFileLocation(&self->unk_b0);
    BSTScatterTableBase_dtor_BSResource_ID(&self->unk88);
    BSTScatterTableBase_dtor_ID_AppResourceCaching(&self->unk58);
    BSTScatterTableBase_dtor_AppResourceCaching_HPol(&self->unk28);
    BSTSingletonSDMBase_pinstanceS_AppResourceCaching = nullptr;
    self->vtbl10 = BSTEventSink_TESDataHandlerPostBuildFileListEvent_vftable;
    self->vtbl08 = BSTEventSink_BSResource_ArchiveRegisteredEvent_vftable;
    self->vtbl00 = BSTEventSink_BSResource_NameFoundEvent_vftable;
}
}   // namespace ns_AppResourceCaching_Manager_dtor

// @f4 0x140d0e5c0  bsresource/BSResourceCacheDrive.h:132
namespace ns_BSResource_CacheDrive_Op_dtor {
class BSFixedString
{
public:
    ~BSFixedString() throw();
    const char* data;
};

struct RefObject
{
    virtual void Destroy(uint32_t flags) throw();
    char pad08[4];
    volatile long refs;     // 0x0c
};

struct SmartPtr
{
    ~SmartPtr() throw()
    {
        RefObject* s = ptr;
        if (s)
        {
            long old = s->refs;
            long expected, desired;
            do
            {
                expected = old;
                desired = expected - 0x1000;
                old = _InterlockedCompareExchange(&s->refs, desired, expected);
            } while (old != expected);
            if ((desired & 0xfffff000) == 0)
                s->Destroy(1);
        }
    }
    RefObject* ptr;
};

namespace BSResource
{

class ICacheDriveOp
{
public:
    virtual ~ICacheDriveOp() throw();
    uint64_t pad08;
};

namespace CacheDrive
{

class Op : public ICacheDriveOp
{
public:
    virtual ~Op() throw();

    uint64_t uiFileSize;                // 0x10
    BSFixedString Path;                 // 0x18
    SmartPtr spAsyncSource;   // 0x20
    SmartPtr spSource;        // 0x28
    void* pSourceLocation;              // 0x30
    void* pDestLocation;                // 0x38
    uint32_t uiPriority;                // 0x40
};

// src: PC_PDB_2019 0x140d0e5c0
Op::~Op() throw()
{
}

}
}
}   // namespace ns_BSResource_CacheDrive_Op_dtor

// @f4 0x140d0e660  bssystem/BSTSmartPointer.h:175
// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_operator_assign_Task(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_Task(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}

// @f4 0x140d0e704
namespace ns_AppResourceCaching_Manager_vector_deleting_dtor {
namespace BSResource {
    struct NameFoundEvent;
    struct ArchiveRegisteredEvent;
}

namespace AppResourceCaching {
namespace {
    // src: PC_PDB_2019 0x140d0e704
    // src: RTTI, Manager's first two event sinks
    class Manager : public BSTEventSink<BSResource::NameFoundEvent>,
                    public BSTEventSink<BSResource::ArchiveRegisteredEvent>
    {
    public:
        virtual ~Manager();
    };

    // src: reasoned name for the resource caching singleton
    Manager manager;
}
}
}   // namespace ns_AppResourceCaching_Manager_vector_deleting_dtor

// @f4 0x140d0e710
namespace ns_AppResourceCaching_Manager_vector_deleting_dtor_2 {
struct PrimaryBase {
    virtual ~PrimaryBase();
    char pad[0x8];
};

struct SecondaryBase {
    virtual ~SecondaryBase();
};

namespace AppResourceCaching {
namespace {
class Manager : public PrimaryBase, public SecondaryBase {
public:
    // src: RTTI 0x140d0e710
    virtual ~Manager();
};
}
}

template <int>
void InstantiateVtable() {
    AppResourceCaching::Manager obj;
    (void)&obj;
}

template void InstantiateVtable<0>();
}   // namespace ns_AppResourceCaching_Manager_vector_deleting_dtor_2

// @f4 0x140d0e720
namespace ns_BSTEventSink_BSResource_ArchiveRegisteredEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace BSResource {
    struct ArchiveRegisteredEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UArchiveRegisteredEvent@BSResource@@@@)
template <>
class BSTEventSink<BSResource::ArchiveRegisteredEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSResource::ArchiveRegisteredEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSResource::ArchiveRegisteredEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BSResource::ArchiveRegisteredEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_BSResource_ArchiveRegisteredEvent_scalar_deleting_dtor

// @f4 0x140d0e770
namespace ns_BSTEventSink_TESDataHandlerPostBuildFileListEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESDataHandlerPostBuildFileListEvent;

// src: RTTI (BSTEventSink<TESDataHandlerPostBuildFileListEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESDataHandlerPostBuildFileListEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESDataHandlerPostBuildFileListEvent>::BSTEventSink_TESDataHandlerPostBuildFileListEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESDataHandlerPostBuildFileListEvent_scalar_deleting_dtor

// @f4 0x140d0e7c0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSResource_ID_BSTScatterTableDefaultKVStorage {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BSResource_ID_BSTScatterTableDefaultKVStorage(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSResource_ID_BSTScatterTableDefaultKVStorage

// @f4 0x140d0e810
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSResource_ID_BSTSetKeyValuePolicy {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BSResource_ID_BSTSetKeyValuePolicy(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSResource_ID_BSTSetKeyValuePolicy

// @f4 0x140d0e860
namespace ns_BSTTuple_BSFixedString_BSResource_LooseFileLocation_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTTuple_BSFixedString_BSResource_LooseFileLocation_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTTuple_BSFixedString_BSResource_LooseFileLocation_scalar_deleting_dtor

// @f4 0x140d0e8c0
namespace ns_AppResourceCaching_CacheESMOp_scalar_deleting_dtor {
extern const void* const AppResourceCaching_CacheESMOp_vftable[];
void BSResource_CacheDrive_Op_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI AppResourceCachingCacheESMOp; REASONED destroys the object and conditionally releases its storage.
void* DeleteAppResourceCachingCacheESMOp(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = AppResourceCaching_CacheESMOp_vftable;
    BSResource_CacheDrive_Op_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_AppResourceCaching_CacheESMOp_scalar_deleting_dtor

// @f4 0x140d0e920
namespace ns_AppResourceCaching_Manager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void AppResourceCaching_Manager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AppResourceCaching_Manager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    AppResourceCaching_Manager_dtor(apArg1, apArg2);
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
}   // namespace ns_AppResourceCaching_Manager_scalar_deleting_dtor

// @f4 0x140d0e980
namespace ns_BSResource_CacheDrive_Op_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSResource_CacheDrive_Op_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSResource_CacheDrive_Op_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSResource_CacheDrive_Op_dtor(apArg1, apArg2);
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
}   // namespace ns_BSResource_CacheDrive_Op_scalar_deleting_dtor

// @f4 0x140d0ee80  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSResource_ID_BSTScatterTableDefaultKVStorage {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSResource_ID_BSTScatterTableDefaultKVStorage(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSResource_ID_BSTScatterTableDefaultKVStorage

// @f4 0x140d0eed0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSResource_ID_BSTSetKeyValuePolicy {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSResource_ID_BSTSetKeyValuePolicy(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSResource_ID_BSTSetKeyValuePolicy

// @f4 0x140d0ef20  bscore/BSTArray.inl:1188
extern "C" {
void BSFixedString_dtor(void* elem);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* arr);
}

struct Elem {
    uint8_t raw[0x10];
    ~Elem() { BSFixedString_dtor(this); }
};

struct SmallArr {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* heapPtr;
        uint8_t inlineBuf[0x40];
    };
    uint32_t size;

    Elem* Data() {
        return local ? (Elem*)inlineBuf : (Elem*)heapPtr;
    }

    static __forceinline void DestroyItems(Elem* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~Elem();
            ++p;
        }
    }

    void ClearElements(bool freeMem);
};

// Destroys elements in inline-or-heap small array storage and optionally frees buffer.
// src: reasoned name
void SmallArr::ClearElements(bool freeMem) {
    if (Data()) {
        uint32_t n = size;
        Elem* p = Data();
        if (n) {
            DestroyItems(p, n);
        }
        if (freeMem) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        }
        size = 0;
    }
}

// @f4 0x140d0f090  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSResource_ID_uint {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSResource_ID_uint(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSResource_ID_uint

// @f4 0x140d0f0d0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSResource_ID_BSTSetKeyValuePolicy {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSResource_ID_BSTSetKeyValuePolicy(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSResource_ID_BSTSetKeyValuePolicy

// @f4 0x140d0f150  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_LooseFileLocation {
struct BSFixedString
{
    ~BSFixedString();
    uint8_t unknown000[0x10];
};

struct StringArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    BSFixedString* strings;
};

void BSTArray_DestructItems_LooseFileLocation(StringArray* object, uint32_t aiStartIndex, uint32_t aiCount)
{
    BSFixedString* base;
    if (object->flags & 0x80000000)
        base = (BSFixedString*)&object->strings;
    else
        base = object->strings;
    BSFixedString* current = base + aiStartIndex;
    if (aiCount != 0)
    {
        uint64_t remaining = aiCount;
        do
        {
            current->BSFixedString::~BSFixedString();
            ++current;
            --remaining;
        } while (remaining != 0);
    }
}
}   // namespace ns_BSTArray_DestructItems_LooseFileLocation

// @f4 0x140d0f1a0  game/misc/AppResourceCaching.cpp:277
namespace ns_AppResourceCaching_Manager_Enable {
struct Manager;

struct Member10_Object
{
	char data[0x11d];
};

struct Manager
{
	char pad00[0x8];
	Member8_Object k8;
	Member10_Object k10;
	unsigned char u12d;
    void Enable(bool auiArg1);
};

extern unsigned __int64 BSTSingletonExplicit_pInstanceS_TESDataHandlerPostBuildFileListSource;
void BSResource_RegisterNameFoundEventSink();
void BSResource_RegisterArchiveRegisteredEventSink(void*);
void BSTEventSource_TESDataHandlerPostBuildFileListEvent_RegisterSink(unsigned __int64, void*);
void BSResource_UnregisterNameFoundEventSink();
unsigned __int64 BSResource_UnregisterArchiveRegisteredEventSink(void*);
void BSTEventSource_TESDataHandlerPostBuildFileListEvent_UnregisterSink(unsigned __int64, void*);

void Manager::Enable(bool abEnableState)
{
	if ((unsigned char)abEnableState != u12d)
	{
	u12d = (unsigned char)abEnableState;
	if ((unsigned char)abEnableState)
	{
	BSResource_RegisterNameFoundEventSink();
	BSResource_RegisterArchiveRegisteredEventSink(&k8);
	unsigned __int64 v0 = BSTSingletonExplicit_pInstanceS_TESDataHandlerPostBuildFileListSource;
	BSTEventSource_TESDataHandlerPostBuildFileListEvent_RegisterSink(v0, &k10);
	return;
	}
	BSResource_UnregisterNameFoundEventSink();
	unsigned __int64 r4 = BSResource_UnregisterArchiveRegisteredEventSink(&k8);
	unsigned __int64 v1 = r4;
	BSTEventSource_TESDataHandlerPostBuildFileListEvent_UnregisterSink(BSTSingletonExplicit_pInstanceS_TESDataHandlerPostBuildFileListSource, &k10);
	return;
	}
}
}   // namespace ns_AppResourceCaching_Manager_Enable

// @f4 0x140d0f210  game/misc/AppResourceCaching.cpp:330
namespace ns_AppResourceCaching_Manager_FlushTask {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* manager, void* state);

struct SmallEntry {
    uint32_t key;
    uint32_t value;
    SmallEntry* next;

    void Destroy();
};

struct LargeEntry {
    uint8_t key[0xc];
    uint32_t value;
    LargeEntry* next;

    void Destroy();
};

void BSTScatterTableKernel_NoOpFunctor_AppResourceCaching_HPol(SmallEntry* entry, uint32_t* value);
void BSTScatterTableKernel_NoOpFunctor_ID_AppResourceCaching(LargeEntry* entry, uint32_t* value);

inline void SmallEntry::Destroy()
{
    BSTScatterTableKernel_NoOpFunctor_AppResourceCaching_HPol(this, &value);
}

inline void LargeEntry::Destroy()
{
    BSTScatterTableKernel_NoOpFunctor_ID_AppResourceCaching(this, &value);
}

template <class Entry> struct HashTable {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint64_t freeCount;
    Entry* sentinel;
    uint64_t unk20;
    Entry* entries;

    __forceinline void Clear()
    {
        Entry* entry = entries;
        if (entry) {
            for (uint32_t count = capacity; count != 0;) {
                --count;
                if (entry->next) {
                    entry->Destroy();
                    entry->next = 0;
                }
                ++entry;
            }
            void* memory = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(memory, false);
            entries = 0;
        }
        capacity = 0;
        freeCount = 0;
    }
};


class Manager {
public:
    void BSResource_CacheDrive_RegisterTask(RefCountedObject** object, uint32_t reason);
};

void BSResource_GetCacheDrive(Manager** manager);

struct Owner {
    uint8_t unk00[0x20];
    HashTable<SmallEntry> smallTable;
    HashTable<LargeEntry> largeTable;
    uint8_t unk80[0x110 - 0x80];
    RefCountedObject* object;
    uint8_t unk118[0x12d - 0x118];
    bool registered;
};

void AppResourceCaching_Manager_FlushTask(Owner* owner, uint32_t auiPriority)
{
    if (owner->registered && owner->object) {
        Manager* manager = 0;
        BSResource_GetCacheDrive(&manager);
        manager->BSResource_CacheDrive_RegisterTask(&owner->object, auiPriority);

        RefCountedObject* object = owner->object;
        if (object) {
            owner->object = 0;
            if (_InterlockedDecrement(&object->refCount) == 0) {
                delete object;
            }
        }

        owner->smallTable.Clear();
        owner->largeTable.Clear();
    }
}
}   // namespace ns_AppResourceCaching_Manager_FlushTask

// @f4 0x140d0f3e0  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_AppResourceCaching {
// BSTHashMapBase_GetAt_AppResourceCaching: scatter table lookup, copies the found value out.
struct Entry {
    char pad[0xc];
    uint32_t value;
};

struct Table {
    char pad[0x20];
    void* entries;
};

struct Owner {
    char pad[8];
    Table table;
};

Entry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSResource_ID_AppResourceCaching_2(Table* table, void* entries, uint32_t hash, const uint32_t* key);

static inline bool Contains(Entry* e)
{
    return e ? true : false;
}

bool BSTHashMapBase_GetAt_AppResourceCaching(Owner* self, const uint32_t* aKey, uint32_t* aValue)
{
    Table* table = &self->table;
    Entry* e = BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSResource_ID_AppResourceCaching_2(table, table->entries, *aKey, aKey);
    bool found = Contains(e);
    if (found) {
        *aValue = e->value;
    }
    return found;
}
}   // namespace ns_BSTHashMapBase_GetAt_AppResourceCaching

// @f4 0x140d0f470  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSResource_ID_AppResourceCaching_3 {
struct Key {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

struct Entry {
    Key key;
    uint32_t pad;
    Entry* next;
};

class Table {
public:
    Entry* Find(Entry* entries, uint32_t hash, const Key* key);

    uint32_t unused;
    uint32_t mask;
    uint64_t unused2;
    Entry* sentinel;
};

Entry* Table::Find(Entry* apTable, uint32_t aHashValue, const Key* aKey)
{
    Entry* result = 0;
    if (apTable) {
        Entry* e = apTable + (uint64_t)((mask - 1) & aHashValue);
        if (e && e->next) {
            uint64_t rhs = ((uint64_t)aKey->b << 32) | aKey->a;
            uint32_t rc = aKey->c;
            do {
                uint64_t lhs = ((uint64_t)e->key.b << 32) | e->key.a;
                bool x = lhs == rhs;
                bool y = e->key.c == rc;
                if (x & y) {
                    result = e;
                    break;
                }
                e = e->next;
            } while (e && e != sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSResource_ID_AppResourceCaching_3

// @f4 0x140d0f510  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSResource_ID_AppResourceCaching_4 {
struct Key {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

struct Node {
    Key key;
    Node* next;
};

static inline bool KeyEq(const Key& x, const Key& y)
{
    uint64_t xl = ((uint64_t)x.b << 32) | x.a;
    uint64_t yl = ((uint64_t)y.b << 32) | y.a;
    bool lo = xl == yl;
    bool hi = x.c == y.c;
    return (lo & hi) != 0;
}

class NodeTable {
public:
    Node* Find(Node* table, uint32_t hash, const Key* key);

    uint32_t pad0;
    uint32_t mask;
    uint8_t pad8[0x8];
    Node* sentinel;
};

Node* NodeTable::Find(Node* apTable, uint32_t aHashValue, const Key* aKey)
{
    Node* result = 0;
    if (apTable) {
        Node* n = apTable + (uint64_t)((mask - 1) & aHashValue);
        if (n && n->next != result) {
            do {
                if (KeyEq(n->key, *aKey)) {
                    result = n;
                    break;
                }
                n = n->next;
            } while (n && n != sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSResource_ID_AppResourceCaching_4

// @f4 0x140d0f600  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_AppResourceCaching {
char* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSResource_ID_AppResourceCaching_2(char*, char*, uint32_t, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool BSTScatterTableBase_GetAtImpl_AppResourceCaching(char* self, char* aKey, char* aValue)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>(aKey);
    char* value2 = *reinterpret_cast<char**>((self + 0x20));
    char* result3 = BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSResource_ID_AppResourceCaching_2(self, value2, value1, aKey);
    bool value4 = result3 != 0;
    if (value4 != 0) {
        uint32_t value5 = *reinterpret_cast<uint32_t*>((result3 + 0xC));
        *reinterpret_cast<uint32_t*>(aValue) = value5;
    }
    return value4;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_AppResourceCaching

// @f4 0x140d0f630  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSResource_ID {
struct ID
{
    float x, y, z;
    ID& operator=(const ID& o) { z = o.z; uint64_t xy = ((uint64_t)*(const uint32_t*)&o.y << 32) | *(const uint32_t*)&o.x; *(uint32_t*)&x = (uint32_t)xy; *(uint32_t*)&y = (uint32_t)(xy >> 32); return *this; }
};

struct Table
{
    char pad[0x20];
    void* entries;          // 0x20
};

void BSCRC32_GenerateCRC(uint32_t* outHash, const void* key, uint32_t seed, uint32_t size);
ID* BSTScatterTableKernel_GetAt_ID_BSTSetKeyValuePolicy(Table* self, void* entries, uint32_t hash, const void* key);

bool BSTScatterTableBase_GetAtImpl_BSResource_ID(Table* self, const void* aKey, ID* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, aKey, 12, 0);
    ID* found = BSTScatterTableKernel_GetAt_ID_BSTSetKeyValuePolicy(self, self->entries, hash, aKey);
    bool ok = found != 0;
    if (ok)
        *aValue = *found;
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSResource_ID

// @f4 0x140d0f6b0  bscore/bstset.h:68
namespace ns_BSTSetBase_GetIsElement_BSResource {
// The hash function.  src: traced callee
extern "C" void BSCRC32_GenerateCRC(void* dst, void* src, uint32_t a3, uint32_t a4);

// The table lookup.  src: traced callee
extern "C" void* BSTScatterTableKernel_GetAt_ID_BSTSetKeyValuePolicy(void* table, void* p, uint32_t hash, void* key);

// The hash table.  src: reasoned name
struct HashTable {
    uint32_t m_uField0;      // +0x00
    uint32_t m_uField4;      // +0x04
    uint8_t m_pad008[0x18];
    void* m_pField20;        // +0x20
};

// The owner.  src: reasoned name
struct Owner {
    uint8_t m_pad000[8];
    HashTable m_table;       // +0x08
};

// Looks the key up in the owner's table.  src: reasoned name
bool BSTSetBase_GetIsElement_BSResource(Owner* self, void* arElem)
{
    HashTable* table = (HashTable*)((char*)self + 8);

    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, arElem, 0xc, 0);

    void* r = BSTScatterTableKernel_GetAt_ID_BSTSetKeyValuePolicy(table, table->m_pField20, hash, arElem);
    return r != 0;
}
}   // namespace ns_BSTSetBase_GetIsElement_BSResource

// @f4 0x140d0f700  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_AppResourceCaching_HPol {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_AppResourceCaching_HPol(HashTable* table, HashEntry* apTable)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &apTable[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_AppResourceCaching_HPol

// @f4 0x140d0f750  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_ID_AppResourceCaching {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_ID_AppResourceCaching(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_ID_AppResourceCaching(BSFixedStringIBSTCreatorIProcedureEntry* apTable)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_ID_AppResourceCaching

// @f4 0x140d0f7b0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSResource_ID {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_BSResource_ID(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_BSResource_ID(BSFixedStringIBSTCreatorIProcedureEntry* apTable)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSResource_ID

// @f4 0x140d0f820  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_BSResource_ID_Hash {
void BSCRC32_GenerateCRC(void* buffer, void* context, uint32_t count, uint32_t flags);

uint32_t BSTScatterTableDefaultHashPolicy_BSResource_ID_Hash(void* object, void* aKey)
{
    uint32_t result;
    BSCRC32_GenerateCRC(&result, aKey, 12, 0);
    return result;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BSResource_ID_Hash

// @f4 0x140d0f950  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_AppResourceCaching {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_AppResourceCaching;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_AppResourceCaching_Manager_QBuffer_cBuffer;
Singleton* AppResourceCaching_Manager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_AppResourceCaching()
{
    if (!BSTSingletonSDMBase_pinstanceS_AppResourceCaching)
        BSTSingletonSDMBase_pinstanceS_AppResourceCaching = AppResourceCaching_Manager_ctor(&BSTSingletonSDMOpStaticBuffer_AppResourceCaching_Manager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_AppResourceCaching

// @f4 0x140d0f980  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_AppResourceCaching {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_AppResourceCaching;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_AppResourceCaching_Manager_QBuffer_cBuffer;
Singleton* AppResourceCaching_Manager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_AppResourceCaching()
{
    if (!BSTSingletonSDMBase_pinstanceS_AppResourceCaching)
        BSTSingletonSDMBase_pinstanceS_AppResourceCaching = AppResourceCaching_Manager_ctor(&BSTSingletonSDMOpStaticBuffer_AppResourceCaching_Manager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_AppResourceCaching

// @f4 0x140d0fa10  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_AppResourceCaching {
class Manager {
public:
    virtual void Destroy(bool releaseStorage);
};
extern Manager* BSTSingletonSDMBase_pinstanceS_AppResourceCaching;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM_AppResourceCaching() {
    if (BSTSingletonSDMBase_pinstanceS_AppResourceCaching) {
        BSTSingletonSDMBase_pinstanceS_AppResourceCaching->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_AppResourceCaching = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_AppResourceCaching

// @f4 0x140d0fa40  bscore/bstsingleton.h:128
// AppResourceCaching::`anonymous_namespace'::Manager: the singleton object (destroyed through its virtual destructor).
class AppResourceCaching_Anonymous_namespace_Manager {
public:
    virtual ~AppResourceCaching_Anonymous_namespace_Manager();
};

extern AppResourceCaching_Anonymous_namespace_Manager* BSTSingletonSDMBase_pinstanceS_AppResourceCaching_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<AppResourceCaching::`anonymous_namespace'::Manager,BSTSingletonSDMOpStaticBuffer<AppResourceCaching::`anonymous_namespace'::Manager>>>
struct AppResourceCaching_Anonymous_namespace_ManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void AppResourceCaching_Anonymous_namespace_ManagerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_AppResourceCaching_global) {
        BSTSingletonSDMBase_pinstanceS_AppResourceCaching_global->~AppResourceCaching_Anonymous_namespace_Manager();
        BSTSingletonSDMBase_pinstanceS_AppResourceCaching_global = nullptr;
    }
}

// @f4 0x140d0fa70  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_AppResourceCaching_HPol {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_AppResourceCaching_HPol()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_AppResourceCaching_HPol

// @f4 0x140d0fa80  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_ID_AppResourceCaching()
{
}

// @f4 0x140d0fa90  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSResource_ID {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSResource_ID()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSResource_ID

// @f4 0x140d0faa0  game/misc/AppResourceCaching.cpp:115
// Does nothing (an empty override or callback).
void AppResourceCaching_CacheESMOp_OnComplete()
{
}

// @f4 0x140d0fab0  bsresource/BSResourceCacheDrive.h:144
// Does nothing (an empty override or callback).
void BSResource_CacheDrive_Op_OnComplete()
{
}

// @f4 0x140d0fac0  bsresource/BSResourceCacheDrive.h:145
// Does nothing (an empty override or callback).
void BSResource_CacheDrive_Op_OnError()
{
}

// @f4 0x140d0fad0  bsresource/BSResourceCacheDrive.h:142
// Does nothing (an empty override or callback).
void BSResource_CacheDrive_Op_OnInit()
{
}

// @f4 0x140d0fae0  bsresource/BSResourceCacheDrive.h:143
// Does nothing (an empty override or callback).
void BSResource_CacheDrive_Op_OnPacketWrite()
{
}

// @f4 0x140d0faf0  game/misc/AppResourceCaching.cpp:112
// Does nothing (an empty override or callback).
void AppResourceCaching_CacheESMOp_OnValid()
{
}

// @f4 0x140d0fb00  bsresource/BSResourceCacheDrive.h:141
// Does nothing (an empty override or callback).
void BSResource_CacheDrive_Op_OnValid()
{
}

// @f4 0x140d0fe70  game/misc/AppResourceCaching.cpp:359
namespace ns_AppResourceCaching_Manager_ProcessEvent_NameFoundEvent {
enum BSEventNotifyControl
{
    BSEVENT_CONTINUE = 0,
    BSEVENT_STOP = 1
};



namespace BSResource
{
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    struct ID : FileID
    {
        unsigned int uiDir;
    };

    class Location;

    struct NameFoundEvent
    {
        const char* pNameText;
        const ID& rID;
        Location& rLocation;
    };

    struct ArchiveRegisteredEvent;

    unsigned int QPathSeparator();
}

struct TESDataHandlerPostBuildFileListEvent;

// Empty singleton base (static-buffer policy), declared only for the layout.
template <class T>
struct BSTSingletonSDM
{
};

// Scatter table entry and table field names are guesses; offsets are the real ones.
template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    const Entry* Find(const Key& arKey) const
    {
        const Entry* pFound = 0;
        if (pTable)
        {
            const Entry* pEntry = &pTable[arKey & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool GetAt(const Key& arKey, Value& arValue) const
    {
        const Entry* pEntry = Find(arKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    uint64_t uiUnknown00;   // meaning unknown
    unsigned int uiUnknown08; // meaning unknown
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pSentinel;
    uint64_t uiAllocator;   // meaning unknown (allocator state)
    Entry* pTable;
};

namespace AppResourceCaching
{
    namespace
    {
        class Manager;
    }
}

// Manager::AddOp (not bound in the symbol map).
void AppResourceCaching_Manager_AddOp(AppResourceCaching::Manager* apManager, const char* apPath,
                   BSResource::Location& arLocation, unsigned int auiValue);

namespace AppResourceCaching
{
    namespace
    {
        // Bases from the Manager vtable symbols (one vtable per event sink) and its RTTI.
        class Manager : public BSTSingletonSDM<Manager>,
                        public BSTEventSink<BSResource::NameFoundEvent>,
                        public BSTEventSink<BSResource::ArchiveRegisteredEvent>,
                        public BSTEventSink<TESDataHandlerPostBuildFileListEvent>
        {
        public:
            virtual BSEventNotifyControl ProcessEvent(const BSResource::NameFoundEvent& arEvent,
                                                      BSTEventSource<BSResource::NameFoundEvent>*);

            uint64_t uiUnknown18;   // meaning unknown (the constructor treats this+0x18 as the singleton base)
            BSTHashMap<unsigned int, unsigned int> kDirMap;   // name is a guess
            BSTHashMap<BSResource::ID, unsigned int> kFileMap;   // name is a guess; type from the SetAt symbols
            BSTHashMap<BSResource::ID, BSResource::ID> kFileSet;  // a BSTSet<ID> in the destructor; name is a guess
            uint64_t uiUnknownB0;   // meaning unknown
            uint64_t uiUnknownB8;   // meaning unknown
            uint64_t uiUnknownC0;   // meaning unknown
            uint64_t uiUnknownC8;   // meaning unknown
            uint64_t uiUnknownD0;   // meaning unknown
            uint64_t uiUnknownD8;   // meaning unknown
            uint64_t uiUnknownE0;   // meaning unknown
            uint64_t uiUnknownE8;   // meaning unknown
            uint64_t uiUnknownF0;   // meaning unknown
            uint64_t uiUnknownF8;   // meaning unknown
            uint64_t uiUnknown100;   // meaning unknown
            uint64_t uiUnknown108;   // meaning unknown
            void* pTask;            // BSTSmartPointer<BSResource::CacheDrive::Task> in AddOp
            unsigned int uiUnknown118;     // meaning unknown
            unsigned int uiLastDir;        // name is a guess
            unsigned int uiLastValue;      // name is a guess
            unsigned int uiUnknown124;     // meaning unknown
            unsigned int uiUnknown128;     // meaning unknown
            bool bLastDirFound;            // name is a guess
        };

        // src: PC_PDB_2019 0x140d0fe70
        BSEventNotifyControl Manager::ProcessEvent(const BSResource::NameFoundEvent& arEvent,
                                                   BSTEventSource<BSResource::NameFoundEvent>*)
        {
            unsigned int uiDir = arEvent.rID.uiDir;
            if (uiDir != uiLastDir)
            {
                uiLastDir = uiDir;
                bLastDirFound = kDirMap.GetAt(uiDir, uiLastValue);
            }
            if (bLastDirFound)
            {
                char path[MAX_PATH];
                const char* pSrc = arEvent.pNameText;
                char* pDst = path;
                bool bMore = true;
                do
                {
                    int c = *pSrc++;
                    if (c != 0 && (c == '/' || c == '\\'))
                        *pDst = (char)BSResource::QPathSeparator();
                    else if (c != 0 && c >= 'a' && c <= 'z')
                        *pDst = (char)toupper(c);
                    else
                    {
                        if (c == 0)
                            bMore = false;
                        *pDst = (char)c;
                    }
                    ++pDst;
                } while (bMore);
                AppResourceCaching_Manager_AddOp(this, path, arEvent.rLocation, uiLastValue);
            }
            return BSEVENT_CONTINUE;
        }
    }
}
}   // namespace ns_AppResourceCaching_Manager_ProcessEvent_NameFoundEvent

// @f4 0x140d0ffb0  game/misc/AppResourceCaching.cpp:422
namespace ns_AppResourceCaching_Manager_ProcessEvent_TESDataHandlerPostBuildFileListEvent {
namespace AppResourceCaching {
namespace {
class Manager {
public:
    virtual int ProcessEvent() const;
};

int Manager::ProcessEvent() const
{
    return Continue;
}
}
}
}   // namespace ns_AppResourceCaching_Manager_ProcessEvent_TESDataHandlerPostBuildFileListEvent

// @f4 0x140d0ffc0  bscore/bstsingleton.h:212
namespace ns_BSTSingletonSDMOpStaticBuffer_AppResourceCaching_Manager_QBuffer {
extern char BSTSingletonSDMOpStaticBuffer_AppResourceCaching_Manager_QBuffer_cBuffer;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_AppResourceCaching_Manager_QBuffer() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_AppResourceCaching_Manager_QBuffer() const
{
    return &BSTSingletonSDMOpStaticBuffer_AppResourceCaching_Manager_QBuffer_cBuffer;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_AppResourceCaching_Manager_QBuffer

// @f4 0x140d0ffd0  bscore/bstsingleton.h:200
namespace ns_BSTSingletonSDM_QInstance_AppResourceCaching {
extern void* BSTSingletonSDMBase_pinstanceS_AppResourceCaching;

void* BSTSingletonSDM_QInstance_AppResourceCaching()
{
    return BSTSingletonSDMBase_pinstanceS_AppResourceCaching;
}
}   // namespace ns_BSTSingletonSDM_QInstance_AppResourceCaching

// @f4 0x140d0ffe0  bscore/bstsingleton.h:138
namespace ns_BSTSingletonSDMBase_QInstance_AppResourceCaching {
extern void* BSTSingletonSDMBase_pinstanceS_AppResourceCaching;

void* BSTSingletonSDMBase_QInstance_AppResourceCaching()
{
    return BSTSingletonSDMBase_pinstanceS_AppResourceCaching;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_AppResourceCaching

// @f4 0x140d0fff0  bscore/bstsingleton.h:81
namespace ns_BSTSingletonSDMBase_QInstancePtr_AppResourceCaching {
extern char BSTSingletonSDMBase_pinstanceS_AppResourceCaching;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr_AppResourceCaching() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr_AppResourceCaching() const
{
    return &BSTSingletonSDMBase_pinstanceS_AppResourceCaching;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_AppResourceCaching

// @f4 0x140d10000  bscore/BSTScatterTable.h:1615
namespace ns_BSTScatterTableDefaultKVStorage_BSResource_ID_unsigned_int_QKey {
struct UnkObject;

// Returns the object it was given (identity accessor).
UnkObject* BSTScatterTableDefaultKVStorage_BSResource_ID_unsigned_int_QKey(UnkObject* self)
{
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSResource_ID_unsigned_int_QKey

// @f4 0x140d10010  bscore/BSTScatterTable.h:77
namespace ns_BSTScatterTableEntry_QKey_BSResource_ID_uint {
struct UnkObject;

// Returns the object it was given (identity accessor).
UnkObject* BSTScatterTableEntry_QKey_BSResource_ID_uint(UnkObject* self)
{
    return self;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BSResource_ID_uint

// @f4 0x140d10020  bscore/BSTScatterTable.h:77
namespace ns_BSTScatterTableEntry_QKey_BSResource_ID_BSTSetKeyValuePolicy {
struct UnkObject;

// Returns the object it was given (identity accessor).
UnkObject* BSTScatterTableEntry_QKey_BSResource_ID_BSTSetKeyValuePolicy(UnkObject* self)
{
    return self;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BSResource_ID_BSTSetKeyValuePolicy

// @f4 0x140d10030  bscore/bstset.h:32
namespace ns_BSTSetKeyValuePolicy_BSResource_ID_BSResource_ID_QKey {
struct UnkObject;

// Returns the object it was given (identity accessor).
UnkObject* BSTSetKeyValuePolicy_BSResource_ID_BSResource_ID_QKey(UnkObject* self)
{
    return self;
}
}   // namespace ns_BSTSetKeyValuePolicy_BSResource_ID_BSResource_ID_QKey

// @f4 0x140d10040  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_AppResourceCaching_HPol {
extern char BSTScatterTableKernel_deadbeef_AppResourceCaching_HPol;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_AppResourceCaching_HPol() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_AppResourceCaching_HPol() const
{
    return &BSTScatterTableKernel_deadbeef_AppResourceCaching_HPol;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_AppResourceCaching_HPol

// @f4 0x140d10050  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_ID_AppResourceCaching {
extern char BSTScatterTableKernel_deadbeef_ID_AppResourceCaching;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_ID_AppResourceCaching() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_ID_AppResourceCaching() const
{
    return &BSTScatterTableKernel_deadbeef_ID_AppResourceCaching;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_ID_AppResourceCaching

// @f4 0x140d10060  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSResource_ID {
extern char BSTScatterTableKernel_deadbeef_BSResource_ID;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BSResource_ID() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BSResource_ID() const
{
    return &BSTScatterTableKernel_deadbeef_BSResource_ID;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSResource_ID

// @f4 0x140d10070  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_BSResource_ID_unsigned_int_QValue {
struct UnkObject {
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0C;
};

void* BSTScatterTableDefaultKVStorage_BSResource_ID_unsigned_int_QValue(UnkObject* self) {
    return &self->unk0C;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSResource_ID_unsigned_int_QValue

// @f4 0x140d10080  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BSResource_ID_uint {
struct UnkObject {
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0C;
};

void* BSTScatterTableEntry_QValue_BSResource_ID_uint(UnkObject* self) {
    return &self->unk0C;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSResource_ID_uint

// @f4 0x140d10090  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BSResource_ID_BSTSetKeyValuePolicy {
struct UnkObject;

// Returns the object it was given (identity accessor).
UnkObject* BSTScatterTableEntry_QValue_BSResource_ID_BSTSetKeyValuePolicy(UnkObject* self)
{
    return self;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSResource_ID_BSTSetKeyValuePolicy

// @f4 0x140d100a0  bscore/bstset.h:33
namespace ns_BSTSetKeyValuePolicy_BSResource_ID_BSResource_ID_QValue {
struct UnkObject;

// Returns the object it was given (identity accessor).
UnkObject* BSTSetKeyValuePolicy_BSResource_ID_BSResource_ID_QValue(UnkObject* self)
{
    return self;
}
}   // namespace ns_BSTSetKeyValuePolicy_BSResource_ID_BSResource_ID_QValue

// @f4 0x140d100b0  game/misc/AppResourceCaching.cpp:233
namespace ns_AppResourceCaching_Manager_RegisterForEvents {
extern "C" void BSResource_RegisterNameFoundEventSink(void* self);
extern "C" void BSResource_RegisterArchiveRegisteredEventSink(void* self);
extern "C" void BSTEventSource_TESDataHandlerPostBuildFileListEvent_RegisterSink(void* self, void* arg);
extern "C" void* BSTSingletonExplicit_pInstanceS_TESDataHandlerPostBuildFileListSource;

extern "C" void AppResourceCaching_Manager_RegisterForEvents(void* self)
{
    void* obj = self;
    BSResource_RegisterNameFoundEventSink(obj);
    void* arg = nullptr;
    void* p = (obj != nullptr) ? (reinterpret_cast<uint8_t*>(obj) + 8) : nullptr;
    BSResource_RegisterArchiveRegisteredEventSink(p);
    if (obj != nullptr) {
        arg = reinterpret_cast<uint8_t*>(obj) + 0x10;
    }
    BSTEventSource_TESDataHandlerPostBuildFileListEvent_RegisterSink(BSTSingletonExplicit_pInstanceS_TESDataHandlerPostBuildFileListSource, arg);
}
}   // namespace ns_AppResourceCaching_Manager_RegisterForEvents

// @f4 0x140d10100  game/misc/AppResourceCaching.cpp:294
namespace ns_AppResourceCaching_Manager_RegisterName {
enum BSEventNotifyControl
{
    BSEVENT_CONTINUE = 0,
    BSEVENT_STOP = 1
};



namespace BSResource
{
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    struct ID : FileID
    {
        ID(const char* apPath);
        bool operator==(const ID& aOther) const
        {
            return uiFile == aOther.uiFile && uiExt == aOther.uiExt && uiDir == aOther.uiDir;
        }

        unsigned int uiDir;
    };

    class Location;
    struct NameFoundEvent;
    struct ArchiveRegisteredEvent;

    const char* SkipPrefix(const char* apPath, const char* apPrefix);
    void GetLocationRoot(Location*& arpLocation, bool abCreate);
}

struct TESDataHandlerPostBuildFileListEvent;

// Empty singleton base (static-buffer policy), declared only for the layout.
template <class T>
struct BSTSingletonSDM
{
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key   key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key                                       key_type;
    typedef Value                                     value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy                                hash_policy_type;
    typedef Allocator                                 allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::key_type   key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const value_type&) {}
    };

    static void ConstructEntry(entry_type* apEntry, entry_type* apNext, const key_type& aKey,
                               const value_type& aValue)
    {
        apEntry->key = aKey;
        apEntry->value = aValue;
        apEntry->pNext = apNext;
    }

    entry_type* GetNewEntry(entry_type* apTable)
    {
        entry_type* pNewEntry = 0;
        if (uiFree)
        {
            do
            {
                uiLastFree = (uiLastFree - 1) & (uiSize - 1);
                entry_type* pEntry = &apTable[uiLastFree];
                if (!pEntry->pNext)
                    pNewEntry = pEntry;
            } while (!pNewEntry);
            --uiFree;
        }
        return pNewEntry;
    }

    template <class PreviousValueFunctor>
    bool SetAt(entry_type* apTable, unsigned int auiHashValue, const key_type& aKey, const value_type& aValue,
               PreviousValueFunctor& arPreviousValueHandler)
    {
        if (apTable)
        {
            entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, pTerminator, aKey, aValue);
                --uiFree;
                return true;
            }

            entry_type* pIter = pEntry;
            do
            {
                if (pIter->key == aKey)
                {
                    arPreviousValueHandler(pIter->value);
                    pIter->value = aValue;
                    return true;
                }
                pIter = pIter->pNext;
            } while (pIter != pTerminator);

            entry_type* pNewEntry = GetNewEntry(apTable);
            if (pNewEntry)
            {
                entry_type* pHome = &apTable[(*this)(pEntry->key) & (uiSize - 1)];
                if (pEntry == pHome)
                {
                    ConstructEntry(pNewEntry, pEntry->pNext, aKey, aValue);
                    pEntry->pNext = pNewEntry;
                }
                else
                {
                    entry_type* pPrev = pHome;
                    while (pPrev->pNext != pEntry)
                        pPrev = pPrev->pNext;
                    memcpy_s(pNewEntry, sizeof(entry_type), pEntry, sizeof(entry_type));
                    pPrev->pNext = pNewEntry;
                    ConstructEntry(pEntry, pTerminator, aKey, aValue);
                }
                return true;
            }
        }
        return false;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type*  pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
protected:
    __forceinline bool SetAtImpl(const typename Traits::key_type& aKey, const typename Traits::value_type& aValue)
    {
        const unsigned int uiHash = (*this)(aKey);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kPrevious;
        while (!this->SetAt(pTable, uiHash, aKey, aValue, kPrevious))
            Rehash();
        return true;
    }

    typename Traits::entry_type* pTable;

private:
    void Rehash();
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key   key_type;
    typedef Value value_type;
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
public:
    __forceinline bool SetAt(const typename Traits::key_type& aKey, const typename Traits::value_type& aValue)
    {
        return this->SetAtImpl(aKey, aValue);
    }
};

namespace AppResourceCaching
{
    namespace Internal
    {
        template <class Key>
        struct HPol
        {
            unsigned int operator()(const Key& aKey) const { return aKey; }
        };

        template <>
        struct HPol<BSResource::ID>
        {
            unsigned int operator()(const BSResource::ID& aKey) const { return aKey.uiFile; }
        };
    }

    // Scatter table of a key type with the AppResourceCaching hash policy (type name is a guess).
    template <class Key, class Value>
    struct ScatterTable
        : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
              Internal::HPol<Key>,
              BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
    {
    };

    template <class Key, class Value>
    class HashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, ScatterTable<Key, Value> > >
    {
    };

    namespace
    {
        // Bases from the Manager vtable symbols (one vtable per event sink) and its RTTI.
        class Manager : public BSTSingletonSDM<Manager>,
                        public BSTEventSink<BSResource::NameFoundEvent>,
                        public BSTEventSink<BSResource::ArchiveRegisteredEvent>,
                        public BSTEventSink<TESDataHandlerPostBuildFileListEvent>
        {
        public:
            void RegisterName(const char* apNameText);

        private:
            void AddESMOp(const char* apName, BSResource::Location& arLocation, unsigned int auiIndex);
            void AddOp(const char* apName, BSResource::Location& arLocation, unsigned int auiIndex);

        public:
            uint64_t uiUnknown18;   // meaning unknown
            HashMap<unsigned int, unsigned int> kDirMap;      // name is a guess
            HashMap<BSResource::ID, unsigned int> kFileMap;   // name is a guess
            HashMap<BSResource::ID, BSResource::ID> kFileSet; // name is a guess
            uint64_t uiUnknownB0;   // meaning unknown
            uint64_t uiUnknownB8;   // meaning unknown
            uint64_t uiUnknownC0;   // meaning unknown
            uint64_t uiUnknownC8;   // meaning unknown
            uint64_t uiUnknownD0;   // meaning unknown
            uint64_t uiUnknownD8;   // meaning unknown
            uint64_t uiUnknownE0;   // meaning unknown
            uint64_t uiUnknownE8;   // meaning unknown
            uint64_t uiUnknownF0;   // meaning unknown
            uint64_t uiUnknownF8;   // meaning unknown
            uint64_t uiUnknown100;  // meaning unknown
            uint64_t uiUnknown108;  // meaning unknown
            void* pTask;            // BSTSmartPointer<BSResource::CacheDrive::Task>
            unsigned int uiUnknown118;  // meaning unknown
            unsigned int uiLastDir;     // name is a guess
            unsigned int uiLastValue;   // name is a guess
            unsigned int uiNextIndex;   // name is a guess
            unsigned int uiUnknown128;  // meaning unknown
            bool bLastDirFound;         // name is a guess
            bool bEnabled;              // name is a guess
        };
    }
}

extern BSResource::ID FullDir;   // FullDir
extern BSResource::ID ArchiveExt;
extern BSResource::ID ESMExt;

namespace AppResourceCaching
{
    namespace
    {
        // src: PC_PDB_2019 0x140d10100
        void Manager::RegisterName(const char* apNameText)
        {
            if (bEnabled && apNameText && *apNameText)
            {
                BSResource::ID id(BSResource::SkipPrefix(apNameText, "data\\"));
                if (id.uiFile == FullDir.uiFile)
                {
                    // the key goes in as a value copy of the directory hash
                    kDirMap.SetAt(+id.uiDir, uiNextIndex);
                }
                else if (id.uiExt == ArchiveExt.uiExt)
                {
                    kFileMap.SetAt(id, uiNextIndex);
                }
                else
                {
                    BSResource::Location* ploc = 0;
                    BSResource::GetLocationRoot(ploc, false);
                    if (id.uiExt == ESMExt.uiExt)
                        AddESMOp(apNameText, *ploc, uiNextIndex);
                    else
                        AddOp(apNameText, *ploc, uiNextIndex);
                }
                ++uiNextIndex;
            }
        }
    }
}
}   // namespace ns_AppResourceCaching_Manager_RegisterName

// @f4 0x140d10390  bscore/bstevent.h:131
namespace ns_BSTEventSource_TESDataHandlerPostBuildFileListEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_TESDataHandlerPostBuildFileListEvent_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_TESDataHandlerPostBuildFileListEvent_RegisterSink

// @f4 0x140d10540  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_AppResourceCaching_HPol {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

struct Entry_BSTScatterTableBase_Rehash_AppResourceCaching_HPol
{
    unsigned int key;
    unsigned int pad04;
    Entry_BSTScatterTableBase_Rehash_AppResourceCaching_HPol* next;
};

struct Table_BSTScatterTableBase_Rehash_AppResourceCaching_HPol
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_AppResourceCaching_HPol* entries;
};

void BSTScatterTableKernel_SetAt_AppResourceCaching_Internal_HPol_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_AppResourceCaching_HPol* table, Entry_BSTScatterTableBase_Rehash_AppResourceCaching_HPol* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_AppResourceCaching_HPol* source);

void BSTScatterTableBase_Rehash_AppResourceCaching_HPol(Table_BSTScatterTableBase_Rehash_AppResourceCaching_HPol* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_AppResourceCaching_HPol* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_AppResourceCaching_HPol* entries = (Entry_BSTScatterTableBase_Rehash_AppResourceCaching_HPol*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_AppResourceCaching_HPol), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_AppResourceCaching_HPol* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                BSTScatterTableKernel_SetAt_AppResourceCaching_Internal_HPol_BSTScatterTableHeapAllocator(table, table->entries, e->key, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_AppResourceCaching_HPol

// @f4 0x140d10640  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_ID_AppResourceCaching {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

struct Entry_BSTScatterTableBase_Rehash_ID_AppResourceCaching
{
    unsigned int key;
    unsigned int pad04;
    void* value[1];
    Entry_BSTScatterTableBase_Rehash_ID_AppResourceCaching* next;
};

struct Table_BSTScatterTableBase_Rehash_ID_AppResourceCaching
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_ID_AppResourceCaching* entries;
};

void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSResource_ID_AppResourceCaching_2(Table_BSTScatterTableBase_Rehash_ID_AppResourceCaching* table, Entry_BSTScatterTableBase_Rehash_ID_AppResourceCaching* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_ID_AppResourceCaching* source);

void BSTScatterTableBase_Rehash_ID_AppResourceCaching(Table_BSTScatterTableBase_Rehash_ID_AppResourceCaching* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_ID_AppResourceCaching* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_ID_AppResourceCaching* entries = (Entry_BSTScatterTableBase_Rehash_ID_AppResourceCaching*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_ID_AppResourceCaching), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_ID_AppResourceCaching* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSResource_ID_AppResourceCaching_2(table, table->entries, e->key, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_ID_AppResourceCaching

// @f4 0x140d10740  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSResource_ID {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, const void* data, unsigned int size, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_BSResource_ID
{
    unsigned int key[3];
    unsigned int padkey[1];
    Entry_BSTScatterTableBase_Rehash_BSResource_ID* next;
};

struct Table_BSTScatterTableBase_Rehash_BSResource_ID
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_BSResource_ID* entries;
};

void BSTScatterTableKernel_SetAt_BSResource_ID_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_BSResource_ID* table, Entry_BSTScatterTableBase_Rehash_BSResource_ID* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_BSResource_ID* source);

void BSTScatterTableBase_Rehash_BSResource_ID(Table_BSTScatterTableBase_Rehash_BSResource_ID* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_BSResource_ID* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_BSResource_ID* entries = (Entry_BSTScatterTableBase_Rehash_BSResource_ID*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BSResource_ID), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_BSResource_ID* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, sizeof(e->key), 0);
                BSTScatterTableKernel_SetAt_BSResource_ID_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSResource_ID

// @f4 0x140d10920  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_AppResourceCaching_Internal_HPol_BSTScatterTableHeapAllocator {
struct ScatterEntry {
    uint32_t key;
    uint8_t val[4];
    ScatterEntry* next;
};

struct ScatterTable;

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    __forceinline ScatterEntry* GetNewEntry(ScatterEntry* entries) {
        ScatterEntry* freeEntry = 0;
        if (freeCount) {
            uint32_t mask = capacity - 1;
            do {
                lastFreeIndex = (lastFreeIndex - 1) & mask;
                ScatterEntry* cand = &entries[lastFreeIndex];
                if (!cand->next) {
                    freeEntry = cand;
                }
            } while (!freeEntry);
            --freeCount;
        }
        return freeEntry;
    }
    bool SetAt(ScatterEntry* entries, uint32_t hash, ScatterEntry* srcEntry);
};

// src: PC_PDB_2019 0x140d10920
bool ScatterTable::SetAt(ScatterEntry* apTable, uint32_t auiHashValue, ScatterEntry* apEntry) {
    bool result = false;
    if (apTable) {
        ScatterEntry* entry = &apTable[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
            entry->next = sentinel;
            --freeCount;
            result = true;
        } else {
            ScatterEntry* freeEntry = GetNewEntry(apTable);
            uint32_t existingHash = entry->key;
            ScatterEntry* home = &apTable[existingHash & (capacity - 1)];
            if (entry == home) {
                memcpy_s(freeEntry, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
                freeEntry->next = entry->next;
                entry->next = freeEntry;
            } else {
                while (home->next != entry) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                home->next = freeEntry;
                memcpy_s(entry, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
                entry->next = sentinel;
            }
            result = true;
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_AppResourceCaching_Internal_HPol_BSTScatterTableHeapAllocator

// @f4 0x140d10aa0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSResource_ID_AppResourceCaching_2 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_ID_AppResourceCaching(HashTable* table);

// Inserts an entry into a chained scatter table using the supplied hash.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSResource_ID_AppResourceCaching_2(HashTable* table, HashEntry* apTable, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (apTable) {
        HashEntry* bucket = &apTable[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_ID_AppResourceCaching(table);
            HashEntry* home = &apTable[size_t(bucket->key) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSResource_ID_AppResourceCaching_2

// @f4 0x140d10bf0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSResource_ID_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSResource_ID(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, const void* key, uint32_t keySize, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert pre-packed scatter table entry without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const ScatterEntry* entry);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry* bucket = &entries[auiHashValue & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            ScatterEntry* freeSlot = BSTScatterTableKernel_GetNewEntry_BSResource_ID(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC(&existingHash, bucket, 0xc, 0);
            ScatterEntry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(ScatterEntry), bucket, sizeof(ScatterEntry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSResource_ID_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x140d10d50  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_AppResourceCaching_2 {
uint64_t BSTScatterTableKernel_SetAt_AppResourceCaching_Internal_HPol_NoOpPreviousValueFunctor(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t, uint64_t);
void BSTScatterTableBase_Rehash_AppResourceCaching_HPol(uint64_t);

void BSTScatterTableBase_SetAtImpl_AppResourceCaching_2(int64_t self,uint32_t *aKey,uint64_t aValue)

{
  uint32_t value1;
  char noOpPreviousValueFunctor;
  uint8_t auStackX_8 [8];

  value1 = *aKey;
  noOpPreviousValueFunctor = (char)(BSTScatterTableKernel_SetAt_AppResourceCaching_Internal_HPol_NoOpPreviousValueFunctor((uint64_t)(self),(uint64_t)(*(uint64_t *)(self + 0x20)),(uint32_t)(value1),(uint64_t)(aKey),(uint64_t)(aValue),(uint64_t)(auStackX_8)));
  while (noOpPreviousValueFunctor == '\0') {
    BSTScatterTableBase_Rehash_AppResourceCaching_HPol((uint64_t)(self));
    noOpPreviousValueFunctor = (char)(BSTScatterTableKernel_SetAt_AppResourceCaching_Internal_HPol_NoOpPreviousValueFunctor((uint64_t)(self),(uint64_t)(*(uint64_t *)(self + 0x20)),(uint32_t)(value1),(uint64_t)(aKey),(uint64_t)(aValue),(uint64_t)(auStackX_8)));
  }
  return;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_AppResourceCaching_2

// @f4 0x140d10de0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSResource_ID_AppResourceCaching_2 {
uint64_t BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSResource_ID_AppResourceCaching(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t, uint64_t);
void BSTScatterTableBase_Rehash_ID_AppResourceCaching(uint64_t);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSResource_ID_AppResourceCaching_2(int64_t self,uint32_t *aKey,uint64_t aValue)

{
  uint32_t value1;
  char appResourceCaching;
  uint8_t auStackX_8 [8];

  value1 = *aKey;
  appResourceCaching = (char)(BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSResource_ID_AppResourceCaching((uint64_t)(self),(uint64_t)(*(uint64_t *)(self + 0x20)),(uint32_t)(value1),(uint64_t)(aKey),(uint64_t)(aValue),(uint64_t)(auStackX_8)));
  while (appResourceCaching == '\0') {
    BSTScatterTableBase_Rehash_ID_AppResourceCaching((uint64_t)(self));
    appResourceCaching = (char)(BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSResource_ID_AppResourceCaching((uint64_t)(self),(uint64_t)(*(uint64_t *)(self + 0x20)),(uint32_t)(value1),(uint64_t)(aKey),(uint64_t)(aValue),(uint64_t)(auStackX_8)));
  }
  return;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSResource_ID_AppResourceCaching_2

// @f4 0x140d10e70  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSResource_ID_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
// Object layout as used here: a pointer at +0x20 is passed on to the helper.
struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    void* field_20;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, void* key, uint32_t size, void* extra);
extern void BSTScatterTableBase_Rehash_BSResource_ID(Owner* owner);
extern bool BSTScatterTableKernel_SetAt_BSResource_ID_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(Owner* owner, void* link, uint32_t checksum, void* key, void* buffer, void* out);

// Retries the keyed lookup until it succeeds, resetting the owner between attempts.
bool BSTScatterTableBase_SetAtImpl_BSResource_ID_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(Owner* owner, void* aKey, void* aValue) {
    uint32_t checksum;
    BSCRC32_GenerateCRC(&checksum, aKey, 12, 0);
    uint32_t value = checksum;
    uint8_t result;
    bool done = BSTScatterTableKernel_SetAt_BSResource_ID_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(owner, owner->field_20, value, aKey, aValue, &result);
    while (!done) {
        BSTScatterTableBase_Rehash_BSResource_ID(owner);
        done = BSTScatterTableKernel_SetAt_BSResource_ID_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(owner, owner->field_20, value, aKey, aValue, &result);
    }
    return done;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSResource_ID_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x140d10f70  game/misc/AppResourceCaching.cpp:240
namespace ns_AppResourceCaching_Manager_UnregisterForEvents {
extern "C" void BSResource_UnregisterNameFoundEventSink(void* self);
extern "C" void BSResource_UnregisterArchiveRegisteredEventSink(void* self);
extern "C" void BSTEventSource_TESDataHandlerPostBuildFileListEvent_UnregisterSink(void* self, void* arg);
extern "C" void* BSTSingletonExplicit_pInstanceS_TESDataHandlerPostBuildFileListSource;

extern "C" void AppResourceCaching_Manager_UnregisterForEvents(void* self)
{
    void* obj = self;
    BSResource_UnregisterNameFoundEventSink(obj);
    void* arg = nullptr;
    void* p = (obj != nullptr) ? (reinterpret_cast<uint8_t*>(obj) + 8) : nullptr;
    BSResource_UnregisterArchiveRegisteredEventSink(p);
    if (obj != nullptr) {
        arg = reinterpret_cast<uint8_t*>(obj) + 0x10;
    }
    BSTEventSource_TESDataHandlerPostBuildFileListEvent_UnregisterSink(BSTSingletonExplicit_pInstanceS_TESDataHandlerPostBuildFileListSource, arg);
}
}   // namespace ns_AppResourceCaching_Manager_UnregisterForEvents

// @f4 0x140d10fc0  bscore/bstevent.h:166
namespace ns_BSTEventSource_TESDataHandlerPostBuildFileListEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_TESDataHandlerPostBuildFileListEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_TESDataHandlerPostBuildFileListEvent_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_TESDataHandlerPostBuildFileListEvent_UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_TESDataHandlerPostBuildFileListEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_TESDataHandlerPostBuildFileListEvent_UnregisterSink

// @f4 0x140d11160  game/misc/AppResourceCaching.cpp:169
extern unsigned char imp_toupper[];
unsigned char BSResource_QPathSeparator(int);

inline void Help_1(__int64 v1007, unsigned int v1009)
{
    ;
    *(unsigned char*)((char*)(v1007)) = (unsigned char)((unsigned char)(v1009));
}

static inline void Help_2(unsigned char& v1015, unsigned int v1009)
{
    v1015 = (unsigned char)((unsigned char (*)(int))((__int64)((*(__int64*)imp_toupper))))((int)((int)(v1009)));
}

static __forceinline void Help_3(unsigned int& v1009, __int64& v1005)
{
    v1009 = (unsigned int)(*(signed char*)((char*)(v1005)));
}

__int64 AppResourceCaching_Manager_UpcasePath(__int64 self, __int64 apDest, __int64 apSource)
{
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned char v1008;


    unsigned char v1015;
    unsigned char pathSeparator;
    __int64 v1039;
    unsigned int v1010;
    v1006 = (__int64)((__int64)(apDest));
    v1005 = (__int64)((__int64)(apSource));
    v1007 = (__int64)((__int64)(apDest));

    v1008 = (unsigned char)((unsigned char)1);
    unsigned int v1009;
    do {
        {
            unsigned int& v1009_in1 = v1009;
            __int64& v1005_in1 = v1005;
            v1009_in1 = (unsigned int)(*(signed char*)((char*)(v1005_in1)));
        }
        v1005 = (__int64)(v1005 + (__int64)1);
        if (v1009 != (unsigned int)0) {
            if (v1009 != (unsigned int)47) {
                if (v1009 != (unsigned int)92) {
                    v1010 = (unsigned int)(v1009 + (int)(-97));
                    if (v1010 > (unsigned int)25) goto LocalL;
                    Help_2(v1015, v1009);
                    *(unsigned char*)((char*)(v1007)) = (unsigned char)(v1015);
                    goto LCopy;
                }
            }
            pathSeparator = (unsigned char)BSResource_QPathSeparator((int)((int)(v1009)));
            *(unsigned char*)((char*)(v1007)) = (unsigned char)(pathSeparator);
            goto LCopy;
        }
        v1008 = (unsigned char)((unsigned char)0);
        LocalL:Help_1(v1007, v1009);
        LCopy:;
        v1007 = (__int64)(v1007 + (__int64)1);
    } while (v1008 != (unsigned char)0);
    v1039 = (__int64)(v1006);
    return (__int64)(v1039);
}

// @f4 0x142a9e0b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppResourceCaching {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceCaching();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AppResourceCaching()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceCaching);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppResourceCaching

// @f4 0x142a9e0c0  game/misc/AppResourceCaching.cpp:79
namespace ns_init_AppResourceCaching_ArchiveExt {
extern unsigned char ArchiveExt[];
void BSResource_ID_ctor_char_BSResourceID(void*, const char*);

void init_AppResourceCaching_ArchiveExt()
{
    BSResource_ID_ctor_char_BSResourceID(ArchiveExt, ".bsa");
}
}   // namespace ns_init_AppResourceCaching_ArchiveExt

// @f4 0x142a9e0e0  game/misc/AppResourceCaching.cpp:80
namespace ns_init_AppResourceCaching_ESMExt {
extern unsigned char ESMExt[];
void BSResource_ID_ctor_char_BSResourceID(void*, const char*);

void init_AppResourceCaching_ESMExt()
{
    BSResource_ID_ctor_char_BSResourceID(ESMExt, ".esm");
}
}   // namespace ns_init_AppResourceCaching_ESMExt

// @f4 0x142a9e100  game/misc/AppResourceCaching.cpp:78
namespace ns_init_AppResourceCaching_FullDir {
extern unsigned char FullDir[];
void BSResource_ID_ctor_char_BSResourceID(void*, const char*);

void init_AppResourceCaching_FullDir()
{
    BSResource_ID_ctor_char_BSResourceID(FullDir, "*");
}
}   // namespace ns_init_AppResourceCaching_FullDir

// @f4 0x142bd8c40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceCaching {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceCaching()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceCaching
