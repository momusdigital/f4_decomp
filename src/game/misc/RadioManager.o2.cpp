// Functions of game/misc/RadioManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include <string.h>
#include <stdlib.h>
#include "MemoryManager.h"
#include "shared/HashMap.h"
#include "shared/SetEntry.h"
#include "shared/SetTable.h"
#include "shared/ScatterEntry.h"
#include "shared/NoOpFunctor.h"
#include "Setting.h"

// @f4 0x140cd52e0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_float_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_float_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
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
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_float_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x140cd5470  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_RadioManager_6 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_RangeInfo(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_RadioManager_6(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_RangeInfo(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_RadioManager_6

// @f4 0x140cd55c0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_RadioManager_7 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_ReceiverData(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_RadioManager_7(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_ReceiverData(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_RadioManager_7

// @f4 0x140cd5710  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_RadioManager_8 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSPointerHandle_RepeaterData(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_RadioManager_8(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSPointerHandle_RepeaterData(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_RadioManager_8

// @f4 0x140cd5860  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_RadioManager_9 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_TransmitterData(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_RadioManager_9(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TransmitterData(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_RadioManager_9

// @f4 0x140cd59b0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_RadioManager_10 {
struct SetEntry
{
    uint32_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_RadioManager_10(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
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
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_RadioManager_10

// @f4 0x140cd5b40  bscore/BSTScatterTable.h:1120
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_float_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
// src: PC_PDB_2019 0x140cd5b40

extern "C" void BSCRC32_GenerateCRC_2(uint32_t& crc, uint32_t key, uint32_t seed);
extern "C" int BSTScatterTableKernel_SetAtIfNotPresent_float(void* self, void* table, uint32_t crc, const float& key, const float& value, void* functor);
extern "C" void BSTScatterTableBase_Rehash_float_BSTSetKeyValuePolicy(void* self);

struct Table { uint8_t pad[0x20]; void* entries; };

bool SetAtIfNotPresent(Table* self, const float& aKey, const float& aValue)
{
    uint32_t crcRaw;
    BSCRC32_GenerateCRC_2(crcRaw, *(const uint32_t*)&aKey, 0);
    uint32_t crc = crcRaw;
    NoOpFunctor functor;
    int result = BSTScatterTableKernel_SetAtIfNotPresent_float(self, self->entries, crc, aKey, aValue, &functor);
    while (result == 0) {
        BSTScatterTableBase_Rehash_float_BSTSetKeyValuePolicy(self);
        result = BSTScatterTableKernel_SetAtIfNotPresent_float(self, self->entries, crc, aKey, aValue, &functor);
    }
    return result == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_float_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x140cd5be0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_SceneChannel_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_SceneChannel_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_uint_SceneChannel(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_SceneChannel_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_SceneChannel_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_uint_SceneChannel(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_SceneChannel_BSTScatterTableHeapAllocator

// @f4 0x140cd5c70  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_float_int_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_float_int_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_float_int(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_float_int_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_float_int_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_float_int(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_float_int_BSTScatterTableHeapAllocator

// @f4 0x140cd5d00  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_float_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_float_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_float_BSTSetKeyValuePolicy(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_float_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_float_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_float_BSTSetKeyValuePolicy(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_float_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x140cd5d90  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_6 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_RadioManager(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_RangeInfo(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_RadioManager_6(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_RadioManager(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_RangeInfo(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_6

// @f4 0x140cd5e20  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_7 {
// Callee declarations
unsigned int __fastcall BSCRC32_GenerateCRC_2(unsigned int* crcOut, unsigned int data, unsigned int seed);
bool __fastcall BSTScatterTableKernel_SetAt_RadioManager_2(void* thisPtr, void* pTable, unsigned int crc, const void* aKey, void* aValue, void* pFunctor);
void __fastcall BSTScatterTableBase_Rehash_ReceiverData(void* thisPtr);

// Minimal struct for the scatter table base (pTable at offset 0x20)
struct ScatterTableBase {
    char pad[0x20];
    void* pTable;
};


bool __fastcall BSTScatterTableBase_SetAtImpl_RadioManager_7(ScatterTableBase* thisPtr, const void* aKey, void* aValue)
{
    NoOpFunctor functor;
    unsigned int aiCRC;
    BSCRC32_GenerateCRC_2(&aiCRC, *(unsigned int*)aKey, 0);
    unsigned int v6 = aiCRC;
    bool result = BSTScatterTableKernel_SetAt_RadioManager_2(thisPtr, thisPtr->pTable, aiCRC, aKey, aValue, &functor);
    for (; !result; result = BSTScatterTableKernel_SetAt_RadioManager_2(thisPtr, thisPtr->pTable, v6, aKey, aValue, &functor)) {
        BSTScatterTableBase_Rehash_ReceiverData(thisPtr);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_7

// @f4 0x140cd5eb0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_8 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_RadioManager_3(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BSPointerHandle_RepeaterData(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_RadioManager_8(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_RadioManager_3(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_BSPointerHandle_RepeaterData(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_8

// @f4 0x140cd5f40  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_9 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_RadioManager_4(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_TransmitterData(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_RadioManager_9(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_RadioManager_4(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_TransmitterData(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_9

// @f4 0x140cd5fd0  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_RadioManager_5(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_Handles(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_RadioManager_10(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_RadioManager_5(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_Handles(map);
    }
}

// @f4 0x140cd6340  bscore/bstevent.h:166
namespace ns_BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PipboyFrequencyDetectionEvent(void* array, uint32_t index, uint32_t count);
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
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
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
            BSTArray_RemoveFast_PipboyFrequencyDetectionEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_UnregisterSink

// @f4 0x140cd64e0  bscore/bstevent.h:166
namespace ns_BSTEventSource_RadioManager_PipboyRadioTuningEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PipboyRadioTuningEvent(void* array, uint32_t index, uint32_t count);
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
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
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
            BSTArray_RemoveFast_PipboyRadioTuningEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_RadioManager_PipboyRadioTuningEvent_UnregisterSink

// @f4 0x140cd6680  bscore/bstevent.h:166
namespace ns_BSTEventSource_UnregisterSink_RadioManager {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PipboyTransmitterDetectionEvent(void* array, uint32_t index, uint32_t count);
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
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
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
            BSTArray_RemoveFast_PipboyTransmitterDetectionEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_UnregisterSink_RadioManager

// @f4 0x142a9b8c0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_RadioManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_RadioManager();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_RadioManager() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_RadioManager);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_RadioManager

// @f4 0x142a9b8f0  bsmain/bspointerhandlemanager.h:614
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_RadioManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_RadioManager()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_RadioManager

// @f4 0x142a9b900  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_RadioManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_RadioManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_RadioManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_RadioManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_RadioManager

// @f4 0x142a9b910  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_RadioManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_RadioManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_RadioManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_RadioManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_RadioManager

// @f4 0x142a9b920  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_RadioManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_RadioManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_RadioManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_RadioManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_RadioManager

// @f4 0x142a9b930  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_RadioManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_RadioManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_RadioManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_RadioManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_RadioManager

// @f4 0x142a9b940  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_RadioManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_RadioManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_RadioManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_RadioManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_RadioManager

// @f4 0x142a9b950  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_RadioManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_RadioManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_RadioManager);
}

// @f4 0x142a9b960  bscore/bscoremath.h:47
namespace ns_init_DEG_15_RadioManager {
extern float DEG_1_RadioManager;
extern float real_41700000;
extern float DEG_15_RadioManager;

void init_DEG_15_RadioManager()
{
	DEG_15_RadioManager = real_41700000 * DEG_1_RadioManager;
}
}   // namespace ns_init_DEG_15_RadioManager

// @f4 0x142a9b980  bscore/bscoremath.h:44
namespace ns_init_DEG_1_RadioManager {
extern float DEG_TO_RAD_RadioManager;
extern float DEG_1_RadioManager;

void init_DEG_1_RadioManager()
{
    DEG_1_RadioManager = DEG_TO_RAD_RadioManager;
}
}   // namespace ns_init_DEG_1_RadioManager

// @f4 0x142a9b9a0  game/misc/RadioManager.cpp:358
namespace ns_init_DiscoveredFreqs {
void atexit_DiscoveredFreqs();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_DiscoveredFreqs()
{
    atexit_atonexit(atexit_DiscoveredFreqs);
}
}   // namespace ns_init_DiscoveredFreqs

// @f4 0x142a9b9b0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_RadioManager[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_RadioManager()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_RadioManager, 0);
}

// @f4 0x142a9b9c0  game/misc/RadioManager.cpp:364
namespace ns_init_PipboyFrequencyDetectionEventSource {
extern void *volatile PipboyFrequencyDetectionEventSource;
extern volatile uint32_t PipboyFrequencyDetectionEventSource_mLock_uiLockCount;
extern char PipboyFrequencyDetectionEventSource_pSinksA_pBuffer;
extern char PipboyFrequencyDetectionEventSource_pSinksA_iSize;
extern char PipboyFrequencyDetectionEventSource_pPendingRegistersA_pBuffer;
extern char PipboyFrequencyDetectionEventSource_pPendingRegistersA_iSize;
extern char PipboyFrequencyDetectionEventSource_pPendingUnregistersA_pBuffer;
extern char PipboyFrequencyDetectionEventSource_pPendingUnregistersA_iSize;
extern bool PipboyFrequencyDetectionEventSource_cNotifying;
extern char atexit_PipboyFrequencyDetectionEventSource;

void BSTArrayHeapAllocator_ctor(void *object);
void BSTArrayBase_ctor(void *object);
void atexit_atonexit(void *object);

// src: reasoned name: initializes a group of global engine objects.
void InitializeGlobalObjects() {
  PipboyFrequencyDetectionEventSource_mLock_uiLockCount = 0;
  (void)PipboyFrequencyDetectionEventSource;
  BSTArrayHeapAllocator_ctor(&PipboyFrequencyDetectionEventSource_pSinksA_pBuffer);
  BSTArrayBase_ctor(&PipboyFrequencyDetectionEventSource_pSinksA_iSize);
  BSTArrayHeapAllocator_ctor(&PipboyFrequencyDetectionEventSource_pPendingRegistersA_pBuffer);
  BSTArrayBase_ctor(&PipboyFrequencyDetectionEventSource_pPendingRegistersA_iSize);
  BSTArrayHeapAllocator_ctor(&PipboyFrequencyDetectionEventSource_pPendingUnregistersA_pBuffer);
  BSTArrayBase_ctor(&PipboyFrequencyDetectionEventSource_pPendingUnregistersA_iSize);
  PipboyFrequencyDetectionEventSource_cNotifying = false;
  atexit_atonexit(&atexit_PipboyFrequencyDetectionEventSource);
}
}   // namespace ns_init_PipboyFrequencyDetectionEventSource

// @f4 0x142a9ba40  game/misc/RadioManager.cpp:366
namespace ns_init_PipboyRadioTuningEventSource {
extern void *volatile PipboyRadioTuningEventSource;
extern volatile uint32_t PipboyRadioTuningEventSource_mLock_uiLockCount;
extern char PipboyRadioTuningEventSource_pSinksA_pBuffer;
extern char PipboyRadioTuningEventSource_pSinksA_iSize;
extern char PipboyRadioTuningEventSource_pPendingRegistersA_pBuffer;
extern char PipboyRadioTuningEventSource_pPendingRegistersA_iSize;
extern char PipboyRadioTuningEventSource_pPendingUnregistersA_pBuffer;
extern char PipboyRadioTuningEventSource_pPendingUnregistersA_iSize;
extern bool PipboyRadioTuningEventSource_cNotifying;
extern char atexit_PipboyRadioTuningEventSource;

void BSTArrayHeapAllocator_ctor(void *object);
void BSTArrayBase_ctor(void *object);
void atexit_atonexit(void *object);

// src: reasoned name: initializes a group of global engine objects.
void init_PipboyRadioTuningEventSource() {
  PipboyRadioTuningEventSource_mLock_uiLockCount = 0;
  (void)PipboyRadioTuningEventSource;
  BSTArrayHeapAllocator_ctor(&PipboyRadioTuningEventSource_pSinksA_pBuffer);
  BSTArrayBase_ctor(&PipboyRadioTuningEventSource_pSinksA_iSize);
  BSTArrayHeapAllocator_ctor(&PipboyRadioTuningEventSource_pPendingRegistersA_pBuffer);
  BSTArrayBase_ctor(&PipboyRadioTuningEventSource_pPendingRegistersA_iSize);
  BSTArrayHeapAllocator_ctor(&PipboyRadioTuningEventSource_pPendingUnregistersA_pBuffer);
  BSTArrayBase_ctor(&PipboyRadioTuningEventSource_pPendingUnregistersA_iSize);
  PipboyRadioTuningEventSource_cNotifying = false;
  atexit_atonexit(&atexit_PipboyRadioTuningEventSource);
}
}   // namespace ns_init_PipboyRadioTuningEventSource

// @f4 0x142a9bac0  game/misc/RadioManager.cpp:365
namespace ns_init_PipboyTransmitterDetectionEventSource {
class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

struct ArrayPair
{
    BSTArrayHeapAllocator_ctor_ allocator;
    BSTArrayBase_ctor_ base;
};

struct Container
{
    union {
        volatile uint64_t word;
        BSSpinLock lock;        // 0x00
    };
    ArrayPair a;      // 0x08
    ArrayPair b;      // 0x20
    ArrayPair c;      // 0x38
    bool flag;                  // 0x50
};

extern Container PipboyTransmitterDetectionEventSource;
void atexit_PipboyTransmitterDetectionEventSource();
int atexit_atonexit(void (*function)());

void init_PipboyTransmitterDetectionEventSource()
{
    Container* p = &PipboyTransmitterDetectionEventSource;
    p->lock.lockCount = 0;
    (void)p->word;
    new (&p->a) ArrayPair();
    new (&p->b) ArrayPair();
    new (&p->c) ArrayPair();
    p->flag = false;
    atexit_atonexit(atexit_PipboyTransmitterDetectionEventSource);
}
}   // namespace ns_init_PipboyTransmitterDetectionEventSource

// @f4 0x142a9bb40  game/misc/RadioManager.cpp:356
namespace ns_init_PlayerFreqsMap {
void atexit_PlayerFreqsMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_PlayerFreqsMap()
{
    atexit_atonexit(atexit_PlayerFreqsMap);
}
}   // namespace ns_init_PlayerFreqsMap

// @f4 0x142a9bb50  game/misc/RadioManager.cpp:353
extern unsigned char RadioStateLock[];
void BSReadWriteLock_ctor(void*);

void init_RadioStateLock()
{
    BSReadWriteLock_ctor(RadioStateLock);
}

// @f4 0x142a9bb60  game/misc/RadioManager.cpp:349
namespace ns_init_RangeInfoCache {
extern unsigned char RangeInfoCache_2[];
void StaticObjectCache_RangeInfo_256_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_RangeInfoCache();

void init_RangeInfoCache()
{
    StaticObjectCache_RangeInfo_256_ctor(RangeInfoCache_2);
    atexit_atonexit(atexit_RangeInfoCache);
}
}   // namespace ns_init_RangeInfoCache

// @f4 0x142a9bb80  game/misc/RadioManager.cpp:350
namespace ns_init_ReceiverDataCache {
// src: PC_PDB_2019 0x142a9bb80
// `anonymous namespace'::`dynamic initializer for 'ReceiverDataCache'' (RadioManager.cpp)

extern const unsigned int BSTScatterTableKernel_deadbeef_RangeInfo;   // deadbeef
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;   // the player's reference handle
extern "C" int atexit(void (*)(void));
extern void atexit_ReceiverDataCache();   // `dynamic atexit destructor for 'ReceiverDataCache''

namespace
{
    // A handle that is copy-constructed from another handle
    struct RefHandle
    {
        unsigned int iBits;

        RefHandle(unsigned int a_bits) : iBits(a_bits) {}
        RefHandle(const RefHandle& a_other) : iBits(a_other.iBits) {}
        RefHandle& operator=(const RefHandle& a_other)
        {
            iBits = a_other.iBits;
            return *this;
        }
    };

    // The table of sound handles that belong to an object (layout only)
    struct HandleTable
    {
        unsigned int field000;               // 0x08
        unsigned int uiSize;                 // 0x0c
        unsigned int uiPadPow2;              // 0x10
        unsigned int uiGarbageLength;        // 0x14
        const unsigned int* pDeadBeef;       // 0x18 (points at BSTScatterTableKernel_deadbeef_RangeInfo, "deadbeef")
        unsigned char unused020[0x8];
        void** ppEntries;                    // 0x28
    };

    // A radio receiver of the radio system
    struct ReceiverData
    {
        RefHandle handle;                    // 0x00
        unsigned int unused004;
        HandleTable table;                   // 0x08
        int unk030;                          // 0x30 (-1)
        unsigned short unk034;               // 0x34
        RefHandle playerHandle;              // 0x38
        void* unk040;                        // 0x40
        void* unk048;                        // 0x48
        float unk050;                        // 0x50 (1.0)
        float unk054;                        // 0x54 (1.0)
        float unk058;                        // 0x58 (1.0)
        bool unk05c;                         // 0x5c
        unsigned char unused05d[0x3];
    };

    // Fixed pool of radio objects
    template <class T, unsigned int N>
    class StaticObjectCache
    {
    public:
        ~StaticObjectCache()
        {
        }

        T m_entries[N];
        unsigned char m_byInUse[N / 8];      // one bit per entry
        unsigned int m_uiOverflowCount;      // entries allocated beyond the pool
    };
}

extern StaticObjectCache<ReceiverData, 64> ReceiverDataCache;

// Q14: compiler-generated initialization written by hand
void init_ReceiverDataCache()
{
    ReceiverData* pData = ReceiverDataCache.m_entries;
    for (int iIndex = 0x3f; iIndex-- >= 0; )
    {
        pData->table.uiSize = 0;
        pData->table.uiPadPow2 = 0;
        pData->table.uiGarbageLength = 0;
        pData->table.pDeadBeef = &BSTScatterTableKernel_deadbeef_RangeInfo;
        pData->table.ppEntries = nullptr;
        pData->unk030 = -1;
        pData->unk034 = 0;
        pData->playerHandle = RefHandle(BSUntypedPointerHandle_21_5_hNull.iBits);
        pData->unk040 = nullptr;
        pData->unk048 = nullptr;
        pData->unk050 = 1.0f;
        pData->unk054 = 1.0f;
        pData->unk058 = 1.0f;
        pData->unk05c = false;
        ++pData;
    }
    memset(ReceiverDataCache.m_byInUse, 0, sizeof(ReceiverDataCache.m_byInUse));
    ReceiverDataCache.m_uiOverflowCount = 0;
    atexit(&atexit_ReceiverDataCache);
}
}   // namespace ns_init_ReceiverDataCache

// @f4 0x142a9bc10  game/misc/RadioManager.cpp:355
namespace ns_init_ReceiverMap {
void atexit_ReceiverMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_ReceiverMap()
{
    atexit_atonexit(atexit_ReceiverMap);
}
}   // namespace ns_init_ReceiverMap

// @f4 0x142a9bc20  game/misc/RadioManager.cpp:351
namespace ns_init_RepeaterDataCache {
struct RepeaterDataCacheEntry {
    uint32_t field00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    const char* field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
};

extern RepeaterDataCacheEntry RepeaterDataCache_at_8[16];
extern const char BSTScatterTableKernel_deadbeef_5[];
struct RepeaterFlags {
    uint8_t first;
    uint8_t second;
};
extern RepeaterFlags RepeaterDataCache_ObjectStatus_0;
extern uint32_t RepeaterDataCache_iOverflowCount;
extern void atexit_RepeaterDataCache();

// src: PC_PDB_2019 0x142a9bc20
int InitializeRepeaterDataCache()
{
    RepeaterDataCacheEntry* entry = RepeaterDataCache_at_8;
    int count = 15;
    do {
        --count;
        entry->field04 = 0;
        entry->field08 = 0;
        entry->field0c = 0;
        entry->field10 = BSTScatterTableKernel_deadbeef_5;
        entry->field20 = 0;
        ++entry;
    } while (count >= 0);
    RepeaterDataCache_iOverflowCount = 0;
    RepeaterDataCache_ObjectStatus_0 = RepeaterFlags();
    return atexit(atexit_RepeaterDataCache);
}
}   // namespace ns_init_RepeaterDataCache

// @f4 0x142a9bc80  game/misc/RadioManager.cpp:357
namespace ns_init_RepeaterMap {
void atexit_RepeaterMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_RepeaterMap()
{
    atexit_atonexit(atexit_RepeaterMap);
}
}   // namespace ns_init_RepeaterMap

// @f4 0x142a9bc90  game/misc/RadioManager.cpp:348
namespace ns_init_SceneChannelCache {
// src: PC_PDB_2019 0x142a9bc90
// `anonymous namespace'::`dynamic initializer for 'SceneChannelCache'' (RadioManager.cpp)

extern const unsigned int BSTScatterTableKernel_deadbeef_Handles;   // deadbeef
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;   // the player's reference handle
extern "C" int atexit(void (*)(void));
extern void atexit_SceneChannelCache();   // `dynamic atexit destructor for 'SceneChannelCache''

namespace
{
    // A handle that is copy-constructed from another handle
    struct RefHandle
    {
        unsigned int iBits;

        RefHandle(unsigned int a_bits) : iBits(a_bits) {}
        RefHandle(const RefHandle& a_other) : iBits(a_other.iBits) {}
        RefHandle& operator=(const RefHandle& a_other)
        {
            iBits = a_other.iBits;
            return *this;
        }
    };

    // The table of sound handles that belong to a channel (layout only)
    struct HandleTable
    {
        unsigned int field000;               // 0x08
        unsigned int uiSize;                 // 0x0c
        unsigned int uiPadPow2;              // 0x10
        unsigned int uiGarbageLength;        // 0x14
        const unsigned int* pDeadBeef;       // 0x18 (points at BSTScatterTableKernel_deadbeef_Handles, "deadbeef")
        unsigned char unused020[0x8];
        void** ppEntries;                    // 0x28
    };

    // A scene channel of the radio system
    struct SceneChannel
    {
        RefHandle handle;                    // 0x00
        unsigned int unused004;
        HandleTable table;                   // 0x08
        RefHandle playerHandle;              // 0x30
        int iLastIndex;                      // 0x34
        unsigned int uiState;                // 0x38
        bool bActive;                        // 0x3c
        unsigned char unused03d[0x3];
    };

    // Fixed pool of radio objects
    template <class T, unsigned int N>
    class StaticObjectCache
    {
    public:
        ~StaticObjectCache()
        {
        }

        T m_entries[N];
        unsigned __int64 m_uiInUseMask;
    };
}

extern StaticObjectCache<SceneChannel, 32> SceneChannelCache_2;

// Q14: compiler-generated initialization written by hand
void init_SceneChannelCache()
{
    SceneChannel* pChannel = SceneChannelCache_2.m_entries;
    for (int iIndex = 0x1f; iIndex-- >= 0; )
    {
        pChannel->table.uiSize = 0;
        pChannel->table.uiPadPow2 = 0;
        pChannel->table.uiGarbageLength = 0;
        pChannel->table.pDeadBeef = &BSTScatterTableKernel_deadbeef_Handles;
        pChannel->table.ppEntries = nullptr;
        pChannel->playerHandle = RefHandle(BSUntypedPointerHandle_21_5_hNull.iBits);
        pChannel->iLastIndex = -1;
        pChannel->uiState = 0;
        pChannel->bActive = false;
        ++pChannel;
    }
    SceneChannelCache_2.m_uiInUseMask = 0;
    atexit(&atexit_SceneChannelCache);
}
}   // namespace ns_init_SceneChannelCache

// @f4 0x142a9bcf0  game/misc/RadioManager.cpp:736
namespace ns_init_TheInitialLoadListener {
void atexit_TheInitialLoadListener();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object TheInitialLoadListener is statically initialised with the `anonymous namespace'::InitialLoadListener vtable)
// Registers the exit-time destructor of that `anonymous namespace'::InitialLoadListener object.
int RegisterExitDestructor_InitialLoadListener()
{
    return atexit_atonexit(atexit_TheInitialLoadListener);
}
}   // namespace ns_init_TheInitialLoadListener

// @f4 0x142a9bd00  game/misc/RadioManager.cpp:699
namespace ns_init_TheLoadGameListener {
void atexit_TheLoadGameListener();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object TheLoadGameListener is statically initialised with the `anonymous namespace'::LoadGameListener vtable)
// Registers the exit-time destructor of that `anonymous namespace'::LoadGameListener object.
int RegisterExitDestructor_LoadGameListener()
{
    return atexit_atonexit(atexit_TheLoadGameListener);
}
}   // namespace ns_init_TheLoadGameListener

// @f4 0x142a9bd10  game/misc/RadioManager.cpp:659
namespace ns_init_ThePlayerCellListener {
void atexit_ThePlayerCellListener();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object ThePlayerCellListener is statically initialised with the `anonymous namespace'::PlayerCellListener vtable)
// Registers the exit-time destructor of that `anonymous namespace'::PlayerCellListener object.
int RegisterExitDestructor_PlayerCellListener()
{
    return atexit_atonexit(atexit_ThePlayerCellListener);
}
}   // namespace ns_init_ThePlayerCellListener

// @f4 0x142a9bd20  game/misc/RadioManager.cpp:712
namespace ns_init_TheWorkshopListener {
void atexit_TheWorkshopListener();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object TheWorkshopListener is statically initialised with the `anonymous namespace'::WorkshopListener vtable)
// Registers the exit-time destructor of that `anonymous namespace'::WorkshopListener object.
int RegisterExitDestructor_WorkshopListener()
{
    return atexit_atonexit(atexit_TheWorkshopListener);
}
}   // namespace ns_init_TheWorkshopListener

// @f4 0x142a9bd30  game/misc/RadioManager.cpp:347
namespace ns_init_TransmitterDataCache {
// src: PC_PDB_2019 0x142a9bd30
// `anonymous namespace'::`dynamic initializer for 'TransmitterDataCache'' (RadioManager.cpp)

extern const unsigned int BSTScatterTableKernel_deadbeef_uint_SceneChannel;   // deadbeef
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;   // the player's reference handle
extern "C" int atexit(void (*)(void));
extern void atexit_TransmitterDataCache();   // `dynamic atexit destructor for 'TransmitterDataCache''

namespace
{
    // A handle that is copy-constructed from another handle
    struct RefHandle
    {
        unsigned int iBits;

        RefHandle(unsigned int a_bits) : iBits(a_bits) {}
        RefHandle(const RefHandle& a_other) : iBits(a_other.iBits) {}
        RefHandle& operator=(const RefHandle& a_other)
        {
            iBits = a_other.iBits;
            return *this;
        }
    };

    // The table of sound handles that belong to an object (layout only)
    struct HandleTable
    {
        unsigned int field000;               // 0x08
        unsigned int uiSize;                 // 0x0c
        unsigned int uiPadPow2;              // 0x10
        unsigned int uiGarbageLength;        // 0x14
        const unsigned int* pDeadBeef;       // 0x18 (points at BSTScatterTableKernel_deadbeef_uint_SceneChannel, "deadbeef")
        unsigned char unused020[0x8];
        void** ppEntries;                    // 0x28
    };

    // A radio transmitter of the radio system
    struct TransmitterData
    {
        RefHandle handle;                    // 0x00
        unsigned int unused004;
        HandleTable table;                   // 0x08
        RefHandle transmitterHandle;         // 0x30
        RefHandle listenerHandle;            // 0x34
        unsigned int uiFlags;                // 0x38
        unsigned short usFlags;              // 0x3c
        bool bActive;                        // 0x3e
        unsigned char unused03f;
    };

    // Fixed pool of radio objects
    template <class T, unsigned int N>
    class StaticObjectCache
    {
    public:
        ~StaticObjectCache()
        {
        }

        T m_entries[N];
        unsigned char m_byInUse[N / 8];      // one bit per entry
        unsigned int m_uiOverflowCount;      // entries allocated beyond the pool
    };
}

extern StaticObjectCache<TransmitterData, 64> TransmitterDataCache;

// Q14: compiler-generated initialization written by hand
void init_TransmitterDataCache()
{
    TransmitterData* pData = TransmitterDataCache.m_entries;
    for (int iIndex = 0x3f; iIndex-- >= 0; )
    {
        pData->table.uiSize = 0;
        pData->table.uiPadPow2 = 0;
        pData->table.uiGarbageLength = 0;
        pData->table.pDeadBeef = &BSTScatterTableKernel_deadbeef_uint_SceneChannel;
        pData->table.ppEntries = nullptr;
        pData->transmitterHandle = RefHandle(BSUntypedPointerHandle_21_5_hNull.iBits);
        pData->listenerHandle = RefHandle(BSUntypedPointerHandle_21_5_hNull.iBits);
        pData->uiFlags = 0;
        pData->usFlags = 0;
        pData->bActive = false;
        ++pData;
    }
    memset(TransmitterDataCache.m_byInUse, 0, sizeof(TransmitterDataCache.m_byInUse));
    TransmitterDataCache.m_uiOverflowCount = 0;
    atexit(&atexit_TransmitterDataCache);
}
}   // namespace ns_init_TransmitterDataCache

// @f4 0x142a9bda0  game/misc/RadioManager.cpp:354
void atexit_TransmitterMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_TransmitterMap()
{
    atexit_atonexit(atexit_TransmitterMap);
}

// @f4 0x142a9bdb0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_RadioManager {
extern float fHk2BSScaleSC_RadioManager;
extern float fBS2HkScaleSC_RadioManager;

float init_bhkConvert_fBS2HkScaleSC_RadioManager()
{
    fBS2HkScaleSC_RadioManager = 1.0f / fHk2BSScaleSC_RadioManager;
    return 1.0f / fHk2BSScaleSC_RadioManager;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_RadioManager

// @f4 0x142a9bdd0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_RadioManager {
extern float DEG_15_RadioManager;
extern float fMaxAngleToConsiderForwardC_RadioManager;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_RadioManager()
{
    fMaxAngleToConsiderForwardC_RadioManager = DEG_15_RadioManager;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_RadioManager

// @f4 0x142a9c020  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_RadioManager {
extern float DEG_1_RadioManager;
extern float fSmallAngleS_RadioManager;

void init_Movement_Constants_fSmallAngleS_RadioManager()
{
    fSmallAngleS_RadioManager = DEG_1_RadioManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_RadioManager

// @f4 0x142a9c040  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_RadioManager {
extern float DEG_1_RadioManager;
extern float fSmallAngleSpeedS_RadioManager;

void init_Movement_Constants_fSmallAngleSpeedS_RadioManager()
{
    fSmallAngleSpeedS_RadioManager = DEG_1_RadioManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_RadioManager

// @f4 0x142a9c060  game/misc/RadioManager.cpp:343
namespace ns_init_uMaxRadioPathSearchesPerFrame {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting uMaxRadioPathSearchesPerFrame;   // INISetting "uMaxRadioPathSearchesPerFrame:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_uMaxRadioPathSearchesPerFrame();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uMaxRadioPathSearchesPerFrame:General": registers it with the INISettingCollection.
// src: STRING "uMaxRadioPathSearchesPerFrame:General" (the key of the setting at uMaxRadioPathSearchesPerFrame)
void InitINISetting_uMaxRadioPathSearchesPerFrame_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&uMaxRadioPathSearchesPerFrame);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_uMaxRadioPathSearchesPerFrame);
}
}   // namespace ns_init_uMaxRadioPathSearchesPerFrame

// @f4 0x142a9c0c0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_RadioManager {
extern float fBS2HkScaleSC_RadioManager;
extern float vBS2HkScaleSC_RadioManager;
extern float vBS2HkScaleSC_m128_f32_1_RadioManager;
extern float vBS2HkScaleSC_m128_f32_2_RadioManager;

void init_bhkConvert_vBS2HkScaleSC_RadioManager()
{
	vBS2HkScaleSC_RadioManager = fBS2HkScaleSC_RadioManager;
	vBS2HkScaleSC_m128_f32_1_RadioManager = fBS2HkScaleSC_RadioManager;
	vBS2HkScaleSC_m128_f32_2_RadioManager = fBS2HkScaleSC_RadioManager;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_RadioManager

// @f4 0x142a9c0f0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_RadioManager {
extern float fHk2BSScaleSC_RadioManager;
extern float vHk2BSScaleSC_RadioManager;
extern float vHk2BSScaleSC_m128_f32_1_RadioManager;
extern float vHk2BSScaleSC_m128_f32_2_RadioManager;

void init_bhkConvert_vHk2BSScaleSC_RadioManager()
{
	vHk2BSScaleSC_RadioManager = fHk2BSScaleSC_RadioManager;
	vHk2BSScaleSC_m128_f32_1_RadioManager = fHk2BSScaleSC_RadioManager;
	vHk2BSScaleSC_m128_f32_2_RadioManager = fHk2BSScaleSC_RadioManager;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_RadioManager

// @f4 0x142bd7a00
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_RadioManager {
// dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries'  // src: PDB 1.10.155

// One past the end of the 2^21-entry handle table cleared here.  // src: PDB 1.10.155
extern unsigned char BSTSingletonSDMBase_pinstanceS_Pathing[];

// Handle table object with the reference count and the release slot.  // src: PDB 1.10.155
struct BSHandleRefObject  // src: PDB 1.10.155
{
    virtual void slot0();
    virtual void DeleteThis();  // src: F4SE
    volatile long m_uiRefCount;  // src: PDB 1.10.155
};

struct HandleEntry  // src: PDB 1.10.155
{
    BSHandleRefObject* pObject;  // src: PDB 1.10.155
    unsigned __int64 uiUnused;
};

// Drops the table's reference to every live handle, newest entry first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_RadioManager()
{
    int index = 0x1FFFFF;
    HandleEntry* pEntry = reinterpret_cast<HandleEntry*>(BSTSingletonSDMBase_pinstanceS_Pathing);
    do
    {
        --pEntry;
        BSHandleRefObject* pObject = pEntry->pObject;
        if (pObject != nullptr && (_InterlockedDecrement(&pObject->m_uiRefCount) & 0x3FF) == 0)
            pObject->DeleteThis();
    } while (--index >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_RadioManager

// @f4 0x142bd7a60
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_RadioManager()
{
}

// @f4 0x142bd7a70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_RadioManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_RadioManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_RadioManager

// @f4 0x142bd7a80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_RadioManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_RadioManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_RadioManager

// @f4 0x142bd7a90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_RadioManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_RadioManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_RadioManager

// @f4 0x142bd7aa0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_RadioManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_RadioManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_RadioManager

// @f4 0x142bd7ab0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_RadioManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_RadioManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_RadioManager

// @f4 0x142bd7ac0
namespace ns_atexit_DiscoveredFreqs {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DiscoveredFreqs_at_8;
void BSTScatterTableBase_dtor_float_BSTSetKeyValuePolicy(void *object);

void atexit_DiscoveredFreqs() { BSTScatterTableBase_dtor_float_BSTSetKeyValuePolicy(&DiscoveredFreqs_at_8); }
}   // namespace ns_atexit_DiscoveredFreqs

// @f4 0x142bd7ad0
namespace ns_atexit_PipboyFrequencyDetectionEventSource {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyFrequencyDetectionEventSource;
void BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_dtor(void *object);

void atexit_PipboyFrequencyDetectionEventSource() { BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_dtor(&PipboyFrequencyDetectionEventSource); }
}   // namespace ns_atexit_PipboyFrequencyDetectionEventSource

// @f4 0x142bd7ae0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyRadioTuningEventSource;
void BSTEventSource_RadioManager_PipboyRadioTuningEvent_dtor(void *object);

void atexit_PipboyRadioTuningEventSource() { BSTEventSource_RadioManager_PipboyRadioTuningEvent_dtor(&PipboyRadioTuningEventSource); }

// @f4 0x142bd7af0
namespace ns_atexit_PipboyTransmitterDetectionEventSource {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyTransmitterDetectionEventSource;
void BSTEventSource_RadioManager_PipboyTransmitterDetectionEvent_dtor(void *object);

void atexit_PipboyTransmitterDetectionEventSource() { BSTEventSource_RadioManager_PipboyTransmitterDetectionEvent_dtor(&PipboyTransmitterDetectionEventSource); }
}   // namespace ns_atexit_PipboyTransmitterDetectionEventSource

// @f4 0x142bd7b00
namespace ns_atexit_PlayerFreqsMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayerFreqsMap_at_8;
void BSTScatterTableBase_dtor_float_int(void *object);

void atexit_PlayerFreqsMap() { BSTScatterTableBase_dtor_float_int(&PlayerFreqsMap_at_8); }
}   // namespace ns_atexit_PlayerFreqsMap

// @f4 0x142bd7b10
namespace ns_atexit_RangeInfoCache {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RangeInfoCache_2;
void StaticObjectCache_RangeInfo_256_dtor(void *object);

void atexit_RangeInfoCache() { StaticObjectCache_RangeInfo_256_dtor(&RangeInfoCache_2); }
}   // namespace ns_atexit_RangeInfoCache

// @f4 0x142bd7b20
namespace ns_atexit_ReceiverDataCache {
extern unsigned char ReceiverDataCache_ObjectStatus_0[];

void ReceiverData_ClearRangeMap(__int64);  // ReceiverData::ClearRangeMap
void BSTScatterTableBase_dtor_RangeInfo(__int64);  // ~BSTScatterTableBase

// One receiver record in the cache; the records are laid out back-to-back.
struct ReceiverData  // src: PDB 1.10.155
{
    __int64 field_0;
    __int64 rangeMap;  // RangeMap  // src: PDB 1.10.155
    char reserved[0x50];
};

void atexit_ReceiverDataCache()  // `dynamic atexit destructor for 'ReceiverDataCache'`  // src: PDB 1.10.155
{
    ReceiverData* status = (ReceiverData*)ReceiverDataCache_ObjectStatus_0;
    for (int i = 63; i >= 0; --i)
    {
        ReceiverData_ClearRangeMap((__int64)--status);
        BSTScatterTableBase_dtor_RangeInfo((__int64)&status->rangeMap);
    }
}
}   // namespace ns_atexit_ReceiverDataCache

// @f4 0x142bd7b70
namespace ns_atexit_ReceiverMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ReceiverMap_at_8;
void BSTScatterTableBase_dtor_ReceiverData(void *object);

void atexit_ReceiverMap() { BSTScatterTableBase_dtor_ReceiverData(&ReceiverMap_at_8); }
}   // namespace ns_atexit_ReceiverMap

// @f4 0x142bd7b80
namespace ns_atexit_RepeaterDataCache {
struct Entry {
    char data[0x30];
};
extern Entry atexit_RepeaterDataCache_data[];
void BSTScatterTableBase_dtor_PipboyMapData(Entry* entry);

// Destroys the 16 entries of the table ending at 0x145a731c8, last first.
void atexit_RepeaterDataCache()
{
    int count = 15;
    Entry* entry = atexit_RepeaterDataCache_data;
    do {
        --entry;
        BSTScatterTableBase_dtor_PipboyMapData(entry);
    } while (--count >= 0);
}
}   // namespace ns_atexit_RepeaterDataCache

// @f4 0x142bd7bc0
namespace ns_atexit_RepeaterMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RepeaterMap_at_8;
void BSTScatterTableBase_dtor_RepeaterData(void *object);

void atexit_RepeaterMap() { BSTScatterTableBase_dtor_RepeaterData(&RepeaterMap_at_8); }
}   // namespace ns_atexit_RepeaterMap

// @f4 0x142bd7bd0
namespace ns_atexit_SceneChannelCache {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SceneChannelCache_2;
void StaticObjectCache_SceneChannel_32_dtor(void *object);

void atexit_SceneChannelCache() { StaticObjectCache_SceneChannel_32_dtor(&SceneChannelCache_2); }
}   // namespace ns_atexit_SceneChannelCache

// @f4 0x142bd7be0
namespace ns_atexit_TheInitialLoadListener {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_MainStatus_StageEvent_vftable;
extern void* TheInitialLoadListener;

void atexit_TheInitialLoadListener()
{
    TheInitialLoadListener = &BSTEventSink_MainStatus_StageEvent_vftable;
}
}   // namespace ns_atexit_TheInitialLoadListener

// @f4 0x142bd7bf0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_TESLoadGameEvent_vftable;
extern void* TheLoadGameListener;

void atexit_TheLoadGameListener()
{
    TheLoadGameListener = &BSTEventSink_TESLoadGameEvent_vftable;
}

// @f4 0x142bd7c00
namespace ns_atexit_ThePlayerCellListener {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_BGSActorCellEvent_vftable;
extern void* ThePlayerCellListener;

void atexit_ThePlayerCellListener()
{
    ThePlayerCellListener = &BSTEventSink_BGSActorCellEvent_vftable;
}
}   // namespace ns_atexit_ThePlayerCellListener

// @f4 0x142bd7c10
namespace ns_atexit_TheWorkshopListener {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_Workshop_ItemDestroyedEvent_vftable;
extern void* TheWorkshopListener;

void atexit_TheWorkshopListener()
{
    TheWorkshopListener = &BSTEventSink_Workshop_ItemDestroyedEvent_vftable;
}
}   // namespace ns_atexit_TheWorkshopListener

// @f4 0x142bd7c20
namespace ns_atexit_TransmitterDataCache {
struct Element {
    char data[0x40];
};
extern Element TransmitterDataCache[64];
void TransmitterData_dtor(Element* element);  // destroys one element

// Destroys the 64 elements of the global array at 0x145a6be60 at exit, last first.
void atexit_TransmitterDataCache()
{
    Element* element = TransmitterDataCache + 64;
    int count = 63;
    do {
        --element;
        TransmitterData_dtor(element);
    } while (--count >= 0);
}
}   // namespace ns_atexit_TransmitterDataCache

// @f4 0x142bd7c60
namespace ns_atexit_TransmitterMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TransmitterMap_at_8;
void BSTScatterTableBase_dtor_TransmitterData(void *object);

void atexit_TransmitterMap() { BSTScatterTableBase_dtor_TransmitterData(&TransmitterMap_at_8); }
}   // namespace ns_atexit_TransmitterMap

// @f4 0x142bd7c70
namespace ns_atexit_fRadioMinSignalLevel {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fRadioMinSignalLevel:General" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fRadioMinSignalLevel;

void SettingDestructor_fRadioMinSignalLevel_General()
{
    fRadioMinSignalLevel = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fRadioMinSignalLevel);

    Setting_dtor(&fRadioMinSignalLevel);
}
}   // namespace ns_atexit_fRadioMinSignalLevel

// @f4 0x142bd7cb0
namespace ns_atexit_fRadioPathSearchFailTimeMult {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fRadioPathSearchFailTimeMult:General" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fRadioPathSearchFailTimeMult;

void SettingDestructor_fRadioPathSearchFailTimeMult_General()
{
    fRadioPathSearchFailTimeMult = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fRadioPathSearchFailTimeMult);

    Setting_dtor(&fRadioPathSearchFailTimeMult);
}
}   // namespace ns_atexit_fRadioPathSearchFailTimeMult

// @f4 0x142bd7cf0
namespace ns_atexit_fRadioPathSearchInterval {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fRadioPathSearchInterval:General" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fRadioPathSearchInterval;

void SettingDestructor_fRadioPathSearchInterval_General()
{
    fRadioPathSearchInterval = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fRadioPathSearchInterval);

    Setting_dtor(&fRadioPathSearchInterval);
}
}   // namespace ns_atexit_fRadioPathSearchInterval

// @f4 0x142bd7d30
namespace ns_atexit_fRadioRadiusCheckInterval {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fRadioRadiusCheckInterval:General" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fRadioRadiusCheckInterval;

void SettingDestructor_fRadioRadiusCheckInterval_General()
{
    fRadioRadiusCheckInterval = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fRadioRadiusCheckInterval);

    Setting_dtor(&fRadioRadiusCheckInterval);
}
}   // namespace ns_atexit_fRadioRadiusCheckInterval

// @f4 0x142bd7d70
namespace ns_atexit_fRadioStaleLocInterval {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fRadioStaleLocInterval:General" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fRadioStaleLocInterval;

void SettingDestructor_fRadioStaleLocInterval_General()
{
    fRadioStaleLocInterval = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fRadioStaleLocInterval);

    Setting_dtor(&fRadioStaleLocInterval);
}
}   // namespace ns_atexit_fRadioStaleLocInterval

// @f4 0x142bd7db0
namespace ns_atexit_uMaxRadioPathSearchesPerFrame {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "uMaxRadioPathSearchesPerFrame:General" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *uMaxRadioPathSearchesPerFrame;

void SettingDestructor_uMaxRadioPathSearchesPerFrame_General()
{
    uMaxRadioPathSearchesPerFrame = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&uMaxRadioPathSearchesPerFrame);

    Setting_dtor(&uMaxRadioPathSearchesPerFrame);
}
}   // namespace ns_atexit_uMaxRadioPathSearchesPerFrame
