// Functions of game/interface/PipboyThrottleManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include <type_traits>
#include <stdint.h>
#include "shared/OwnedObject.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/ScatterEntry.h"
#include "fields/PipboyThrottleManager.h"

// @f4 0x140c46a80  game/interface/PipboyThrottleManager.cpp:17
namespace ns_PipboyThrottleManager_ctor {
class PipboyThrottleManager;
extern char BSTScatterTableKernel_deadbeef_IPipboyThrottledValue;

void* PipboyThrottleManager_ctor(PipboyThrottleManager* rcx)
{
    *(uint64_t*)((uint8_t*)rcx + 0x0c) = 0;
    ((fields::PipboyThrottleManager *)rcx)->ValueMap_uiLastFree = 0;
    *(void* *)&((fields::PipboyThrottleManager *)rcx)->ValueMap_pTerminator = (void*)&BSTScatterTableKernel_deadbeef_IPipboyThrottledValue;
    *(uint64_t *)&((fields::PipboyThrottleManager *)rcx)->ValueMap_pTable = 0;
    return rcx;
}
}   // namespace ns_PipboyThrottleManager_ctor

// @f4 0x140c46ab0  game/interface/PipboyThrottleManager.cpp:22
namespace ns_PipboyThrottleManager_dtor {
struct PipboyThrottleManager;

struct PipboyThrottleManager
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_IPipboyThrottledValue(void*);

void PipboyThrottleManager_dtor(PipboyThrottleManager* apArg1)
{
    BSTScatterTableBase_dtor_IPipboyThrottledValue(&apArg1->m8);
}
}   // namespace ns_PipboyThrottleManager_dtor

// @f4 0x140c46ac0  game/interface/PipboyThrottleManager.cpp:29
namespace ns_PipboyThrottleManager_Register {
unsigned char BSTScatterTableKernel_SetAt_IPipboyThrottledValue_NoOpPreviousValueFunctor(__int64, __int64, int, __int64, __int64, __int64);
void BSTScatterTableBase_Rehash_IPipboyThrottledValue(__int64);
void BSCRC32_GenerateCRC_2(__int64, int, int);

void PipboyThrottleManager_Register(__int64 self, __int64 apValue, unsigned int aId)
{
    __int64 v1003;
    unsigned int v1004;
    __int64 v1005;
    unsigned int v1006;
    unsigned int v1020;
    int v_lh3;
    __int64 v1021;
    __int64 v1022;
    __int64 v1023;
    unsigned int v1024;
    __int64 v1025;
    __int64 v1026;
    unsigned char noOpPreviousValueFunctor;
    __int64 v1040;
    __int64 v1054;
    __int64 v1055;
    __int64 v1056;
    __int64 v1057;
    unsigned int v1058;
    __int64 v1059;
    unsigned char noOpPreviousValueFunctor2;
    char v_lh0;
    v1003 = (__int64)((__int64)(self) + (__int64)8);
    v1004 = (unsigned int)((unsigned int)(aId));
    v1005 = (__int64)((__int64)&v_lh3);
    v1006 = (unsigned int)((unsigned int)0);
    BSCRC32_GenerateCRC_2((__int64)(v1005), (int)((int)(v1004)), (int)((int)(v1006)));
    v1020 = (unsigned int)(v_lh3);
    v1021 = (__int64)(*(__int64*)((char*)(v1003) + 32));
    v1022 = (__int64)((__int64)&v_lh0);
    v1023 = (__int64)((__int64)&aId);
    v1024 = (unsigned int)(v1020);
    v1025 = (__int64)((__int64)&apValue);
    v1026 = (__int64)(v1003);
    noOpPreviousValueFunctor = (unsigned char)BSTScatterTableKernel_SetAt_IPipboyThrottledValue_NoOpPreviousValueFunctor((__int64)(v1026), (__int64)(v1021), (int)((int)(v1024)), (__int64)(v1023), (__int64)(v1025), (__int64)(v1022));
    if (noOpPreviousValueFunctor == (unsigned char)0) {
        do {
            v1040 = (__int64)(v1003);
            BSTScatterTableBase_Rehash_IPipboyThrottledValue((__int64)(v1040));
            v1054 = (__int64)(*(__int64*)((char*)(v1003) + 32));
            v1055 = (__int64)((__int64)&v_lh0);
            v1056 = (__int64)((__int64)&apValue);
            v1057 = (__int64)((__int64)&aId);
            v1058 = (unsigned int)(v1020);
            v1059 = (__int64)(v1003);
            noOpPreviousValueFunctor2 = (unsigned char)BSTScatterTableKernel_SetAt_IPipboyThrottledValue_NoOpPreviousValueFunctor((__int64)(v1059), (__int64)(v1054), (int)((int)(v1058)), (__int64)(v1057), (__int64)(v1056), (__int64)(v1055));
        } while (noOpPreviousValueFunctor2 == (unsigned char)0);
    }
    return;
}
}   // namespace ns_PipboyThrottleManager_Register

// @f4 0x140c46b60  game/interface/PipboyThrottleManager.cpp:37
namespace ns_PipboyThrottleManager_Unregister {
// src: PC_PDB_2019 0x140c46b60 (declaration types; members are read and written at byte offsets)

extern uint8_t* imp_memcpy_s;
void BSCRC32_GenerateCRC_2(uint8_t*, uint32_t, uint32_t);

void PipboyThrottleManager_Unregister(uint8_t* self, uint8_t* apValue, uint32_t aId)
{
    uint32_t h8;
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    BSCRC32_GenerateCRC_2((uint8_t*)&h8, aId, 0);
    if ((*(uint64_t *)&((fields::PipboyThrottleManager *)self)->ValueMap_pTable != (uint64_t)0)) {
        if ((*(uint64_t*)(((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::PipboyThrottleManager *)self)->ValueMap_pTable + (((uint64_t)(((fields::PipboyThrottleManager *)self)->ValueMap_uiSize - 1) & (uint64_t)h8) + (((uint64_t)(((fields::PipboyThrottleManager *)self)->ValueMap_uiSize - 1) & (uint64_t)h8) * (uint64_t)2)) * 8) + 0x10) != (uint64_t)0)) {
            v0 = 0;
            v1 = (*(uint64_t *)&((fields::PipboyThrottleManager *)self)->ValueMap_pTable + ((((uint64_t)(((fields::PipboyThrottleManager *)self)->ValueMap_uiSize - 1) & (uint64_t)h8) + (((uint64_t)(((fields::PipboyThrottleManager *)self)->ValueMap_uiSize - 1) & (uint64_t)h8) * (uint64_t)2)) * (uint64_t)8));
            do {
                t0 = *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10);
                if ((*(uint32_t*)((uint8_t*)(uint8_t*)v1) == aId)) {
                    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10);
                    if ((t1 == *(uint64_t *)&((fields::PipboyThrottleManager *)self)->ValueMap_pTerminator)) {
                        if ((v0 != (uint64_t)0)) {
                            *(uint64_t*)((uint8_t*)(uint8_t*)v0 + 0x10) = *(uint64_t *)&((fields::PipboyThrottleManager *)self)->ValueMap_pTerminator;
                            v2 = v0;
                        } else {
                            v2 = (uint64_t)0;
                        }
                        *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10) = (uint64_t)0;
                        ((fields::PipboyThrottleManager *)self)->ValueMap_uiFree = (((fields::PipboyThrottleManager *)self)->ValueMap_uiFree + 1);
                        return;
                    } else {
                        *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10) = (uint64_t)0;
                        ((void (*)(uint64_t, uint32_t, uint64_t, uint32_t))imp_memcpy_s)(v1, 0x18, t1, 0x18);
                        *(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x10) = (uint64_t)0;
                        ((fields::PipboyThrottleManager *)self)->ValueMap_uiFree = (((fields::PipboyThrottleManager *)self)->ValueMap_uiFree + 1);
                        return;
                    }
                }
                v0 = v1;
                v1 = t0;
            } while ((v1 != *(uint64_t *)&((fields::PipboyThrottleManager *)self)->ValueMap_pTerminator));
            t2 = *(uint64_t *)&((fields::PipboyThrottleManager *)self)->ValueMap_pTerminator;
            return;
        } else {
            return;
        }
    } else {
        return;
    }
}
}   // namespace ns_PipboyThrottleManager_Unregister

// @f4 0x140c46c30  game/interface/PipboyThrottleManager.cpp:43
namespace ns_PipboyThrottleManager_Update {
// addr: 0x140c46c30
// src: reasoned from PC_PDB_2019 0x140c46c30

struct IPipboyThrottledValue  // src: PDB 1.10.155
{
    virtual void Update() = 0;
};

struct BSTScatterTableEntry  // src: PDB 1.10.155
{
    unsigned int Key;                  // 0x00
    IPipboyThrottledValue* Value;      // 0x08
    BSTScatterTableEntry* pNext;       // 0x10
};  // size 0x18

struct BSTHashMap  // src: PDB 1.10.155
{
    char pad0[0x0c];                   // 0x00
    unsigned int uiSize;               // 0x0c
    char pad1[0x18];                   // 0x10
    BSTScatterTableEntry* pTable;      // 0x28
};  // size 0x30

struct PipboyThrottleManager  // src: PC_PDB_2019 0x140c46c30
{
    BSTHashMap ValueMap;               // 0x00
    void Update();
};

static inline bool IsSlotUnused(const BSTScatterTableEntry* cur, const BSTScatterTableEntry* end)
{
    return cur < end && cur->pNext == nullptr;
}

void PipboyThrottleManager::Update()  // src: PC_PDB_2019 0x140c46c30
{
    BSTScatterTableEntry* end = nullptr;
    BSTScatterTableEntry* current = nullptr;
    BSTScatterTableEntry* bound = nullptr;
    if (ValueMap.pTable != nullptr)
    {
        bound = &ValueMap.pTable[ValueMap.uiSize];
        current = ValueMap.pTable;
        while (IsSlotUnused(current, bound))
            ++current;
    }
    if (ValueMap.pTable != nullptr)
        end = &ValueMap.pTable[ValueMap.uiSize];
    while (current != end)
    {
        current->Value->Update();
        do
            ++current;
        while (current < bound && current->pNext == nullptr);
    }
}
}   // namespace ns_PipboyThrottleManager_Update

// @f4 0x140c46cc0  game/interface/PipboyThrottleManager.cpp:45
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyThrottleManager_lambda_e0892cdc_operator_call(void* self, void* parameter0, char* registeredValue)
{
    char* value1 = *reinterpret_cast<char**>(registeredValue);
    (*reinterpret_cast<void (***)(char*)>(registeredValue))[0](registeredValue);
    return 1;
}

// @f4 0x140c46ce0  game/interface/PipboyThrottleManager.cpp:48
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyThrottleManager_lambda_e0892cdc_helper_func_cdecl(void* parameter0, char* registeredValue)
{
    char* value1 = *reinterpret_cast<char**>(registeredValue);
    (*reinterpret_cast<void (***)(char*)>(registeredValue))[0](registeredValue);
    return 1;
}

// @f4 0x140c46d10  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_IPipboyThrottledValue {
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey, uint64_t** arFunctor)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    **arFunctor = entry->value;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_IPipboyThrottledValue

// @f4 0x140c46df0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_IPipboyThrottledValue {
struct Obj {
    void (**vtbl)(...);
    void Call0() {
        reinterpret_cast<void (*)(Obj*)>(vtbl[0])(this);
    }
};
struct Entry {
    uint64_t key;
    Obj* val;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x140c46df0
void TraverseEntries(Table* table) {
    Iter it = table->Begin();
    Entry* end = table->End();
    while (it.cur != end) {
        it.cur->val->Call0();
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_IPipboyThrottledValue

// @f4 0x140c46e80  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_IPipboyThrottledValue {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_IPipboyThrottledValue(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_IPipboyThrottledValue

// @f4 0x140c46f40  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_IPipboyThrottledValue_NoOpPreviousValueFunctor {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_IPipboyThrottledValue(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_IPipboyThrottledValue_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_IPipboyThrottledValue(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_IPipboyThrottledValue_NoOpPreviousValueFunctor

// @f4 0x140c470b0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_IPipboyThrottledValue_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_IPipboyThrottledValue_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_IPipboyThrottledValue(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_IPipboyThrottledValue_BSTScatterTableKernel(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_IPipboyThrottledValue_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_IPipboyThrottledValue(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_IPipboyThrottledValue_BSTScatterTableKernel

// @f4 0x140c472a0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_IPipboyThrottledValue {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_IPipboyThrottledValue(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_IPipboyThrottledValue(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_IPipboyThrottledValue(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_IPipboyThrottledValue

// @f4 0x140c473f0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_IPipboyThrottledValue {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_IPipboyThrottledValue(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_IPipboyThrottledValue

// @f4 0x140c47440  bscore/BSTScatterTable.h:1665
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_IPipboyThrottledValue(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}

// @f4 0x140c474f0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_IPipboyThrottledValue {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_IPipboyThrottledValue(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_IPipboyThrottledValue

// @f4 0x140c47570  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<uint, IPipboyThrottledValue*>: one slot of the hash table.
struct UintIPipboyThrottledValueEntry {
    uint32_t key;
    void* value;
    UintIPipboyThrottledValueEntry* next;
};

// BSTScatterTableKernel for keys uint and values IPipboyThrottledValue*: the counts of a hash table.
struct UintIPipboyThrottledValueEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintIPipboyThrottledValueEntry* GetNewEntry(UintIPipboyThrottledValueEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintIPipboyThrottledValueEntry* UintIPipboyThrottledValueEntryKernel::GetNewEntry(UintIPipboyThrottledValueEntry* entries)
{
    UintIPipboyThrottledValueEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}

// @f4 0x140c47640  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_IPipboyThrottledValue {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_IPipboyThrottledValue()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_IPipboyThrottledValue

// @f4 0x140c47650  bscore/BSTScatterTable.h:1615
// Returns the object itself so callers can use the instance as the result.
void *BSTScatterTableDefaultKVStorage_unsigned_int_IPipboyThrottledValue_QKey(void *object)
{
    return object;
}

// @f4 0x140c47660  bscore/BSTScatterTable.h:77
// Returns its argument unchanged.
void *BSTScatterTableEntry_QKey_IPipboyThrottledValue(void *value)
{
    return value;
}

// @f4 0x140c47670  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_IPipboyThrottledValue {
extern char BSTScatterTableKernel_deadbeef_IPipboyThrottledValue;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_IPipboyThrottledValue() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_IPipboyThrottledValue() const
{
    return &BSTScatterTableKernel_deadbeef_IPipboyThrottledValue;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_IPipboyThrottledValue

// @f4 0x140c47680  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_IPipboyThrottledValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_IPipboyThrottledValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_IPipboyThrottledValue

// @f4 0x140c47690  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_IPipboyThrottledValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_IPipboyThrottledValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_IPipboyThrottledValue

// @f4 0x140c476a0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_IPipboyThrottledValue {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_IPipboyThrottledValue
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_BSTScatterTableBase_Rehash_IPipboyThrottledValue* next;
};

struct Table_BSTScatterTableBase_Rehash_IPipboyThrottledValue
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_IPipboyThrottledValue* entries;
};

void BSTScatterTableKernel_SetAt_IPipboyThrottledValue_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_IPipboyThrottledValue* table, Entry_BSTScatterTableBase_Rehash_IPipboyThrottledValue* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_IPipboyThrottledValue* source);

void BSTScatterTableBase_Rehash_IPipboyThrottledValue(Table_BSTScatterTableBase_Rehash_IPipboyThrottledValue* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_IPipboyThrottledValue* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_IPipboyThrottledValue* entries = (Entry_BSTScatterTableBase_Rehash_IPipboyThrottledValue*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_IPipboyThrottledValue), 0, false);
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
        Entry_BSTScatterTableBase_Rehash_IPipboyThrottledValue* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_IPipboyThrottledValue_BSTScatterTableHeapAllocator(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_IPipboyThrottledValue

// @f4 0x140c477b0  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_IPipboyThrottledValue {
// BSTHashMapBase_RemoveAt_IPipboyThrottledValue: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_IPipboyThrottledValue(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_IPipboyThrottledValue(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_IPipboyThrottledValue(const uint32_t& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_IPipboyThrottledValue(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_IPipboyThrottledValue

// @f4 0x140c47810  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_IPipboyThrottledValue {
struct Registry;
struct RegistryEntry;
struct RegistryValue;

struct RemovedValue
{
    RegistryValue** output;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_IPipboyThrottledValue(Registry* registry, RegistryEntry* entries, uint32_t hash,
                   const uint32_t& key, const RemovedValue& callback);

bool BSTScatterTableKernel_RemoveAt_IPipboyThrottledValue(Registry* registry, RegistryEntry* apTable, uint32_t auiHashValue,
                   const uint32_t& aKey, RegistryValue** output)
{
    RemovedValue callback = {output};
    return BSTScatterTableKernel_ConditionalRemoveAt_IPipboyThrottledValue(registry, apTable, auiHashValue, aKey, callback);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_IPipboyThrottledValue

// @f4 0x140c47840  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_IPipboyThrottledValue {
// BSTScatterTableBase_RemoveAtImpl_IPipboyThrottledValue: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_IPipboyThrottledValue(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_IPipboyThrottledValue(const uint32_t& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_IPipboyThrottledValue(const uint32_t& aKey, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_IPipboyThrottledValue(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_IPipboyThrottledValue

// @f4 0x140c478b0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_IPipboyThrottledValue_BSTScatterTableHeapAllocator {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_IPipboyThrottledValue(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_IPipboyThrottledValue_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_IPipboyThrottledValue(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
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
}   // namespace ns_BSTScatterTableKernel_SetAt_IPipboyThrottledValue_BSTScatterTableHeapAllocator

// @f4 0x140c47a00  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_IPipboyThrottledValue_BSTScatterTableHeapAllocator {
uint32_t BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t value, uint32_t seed);
bool BSTScatterTableKernel_SetAt_IPipboyThrottledValue_NoOpPreviousValueFunctor(void* table, void* nodes, uint32_t hash, uint32_t* key, void** value, void* slot);
void BSTScatterTableBase_Rehash_IPipboyThrottledValue(void* table);

// Open-addressed class map owned by the pathing factory manager.  src: RTTI
struct ClassMapTable
{
    uint32_t unk00;
    uint32_t bucketCount;
    uint32_t freeCount;
    uint32_t unk0C;
    void* unk10;
    void* unk18;
    void* nodes;
};

__forceinline void InsertWithGrow(ClassMapTable* table, uint32_t hash, uint32_t* key, void** value)
{
    bool slot;
    while (!BSTScatterTableKernel_SetAt_IPipboyThrottledValue_NoOpPreviousValueFunctor(table, table->nodes, hash, key, value, &slot))
    {
        BSTScatterTableBase_Rehash_IPipboyThrottledValue(table);
    }
}

void BSTScatterTableBase_SetAtImpl_uint_IPipboyThrottledValue_BSTScatterTableHeapAllocator(ClassMapTable* table, uint32_t* aKey, void** aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    InsertWithGrow(table, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_IPipboyThrottledValue_BSTScatterTableHeapAllocator
