// Functions of game/savegame/BGSSaveLoadChangesMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include <cstdint>
#include <string.h>
#include <stdint.h>
#include <stdarg.h>
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/HashMap.h"
#include "shared/BGSChangeFlags.h"
#include "types/BGSFormChanges.h"

// @f4 0x140cd7f70  game/savegame/BGSSaveLoadChangesMap.cpp:17
namespace ns_BGSSaveLoadChangesMap_ctor {
extern unsigned char BSTScatterTableKernel_deadbeef_uint_BGSFormChanges[];
class BSReadWriteLock {
public:
    BSReadWriteLock();
    unsigned int uiWriterThread;
    volatile unsigned int uiLock;
};
class ChangesHashTable {
public:
    unsigned int unknown0, unknown4, unknown8;
    unsigned int size, freeCount, lastFree;
    void* sentinel;
    unsigned int unknown32, unknown36;
    void* table;
    ChangesHashTable() : size(0), freeCount(0), lastFree(0), sentinel(BSTScatterTableKernel_deadbeef_uint_BGSFormChanges), table(0) {}
};
class BGSSaveLoadChangesMap : public ChangesHashTable {
public:
    BSReadWriteLock RWLock;
    BGSSaveLoadChangesMap();
};
// src: PC_PDB_2019 0x140cd7f70
BGSSaveLoadChangesMap::BGSSaveLoadChangesMap() : RWLock(BSReadWriteLock()) {}
}   // namespace ns_BGSSaveLoadChangesMap_ctor

// @f4 0x140cd7fb0  game/savegame/BGSSaveLoadChangesMap.cpp:20
namespace ns_BGSSaveLoadChangesMap_dtor {
extern "C" {
    void BGSSaveLoadChangesMap_RemoveAllChanges(void* param);
    void BSTScatterTableBase_dtor_uint_BGSFormChanges(void* param2);
}

void BGSSaveLoadChangesMap_dtor(void* param) {
    BGSSaveLoadChangesMap_RemoveAllChanges(param);
    BSTScatterTableBase_dtor_uint_BGSFormChanges((uint8_t*)param + 8);
}
}   // namespace ns_BGSSaveLoadChangesMap_dtor

// @f4 0x140cd85b0  game/savegame/BGSSaveLoadChangesMap.cpp:107
namespace ns_BGSSaveLoadChangesMap_SetChangeFlags {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint32_t auiKey, uint32_t auiSeed);
}

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

extern __declspec(thread) uint32_t etMemContextS;  // memory context (form type) of this thread

// Saves the thread's form type and sets a new one.  src: reasoned name
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};


// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};


// src: PC_PDB_2019 (layout from the code)
class BGSFormChanges
{
public:
    BGSFormChanges() : pChangeData(0) {}

    BGSChangeFlags ChangeFlags; // 00
    void* pChangeData;          // 08
};

typedef BSTScatterTableTraits<uint32_t, BGSFormChanges, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<uint32_t>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, BGSFormChanges,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    FormChangesTraits;

// src: PC_PDB_2019 (BSTHashMap<uint32_t, BGSFormChanges, BSTDefaultScatterTable>; layout from the code)
struct FormChangesHashMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<FormChangesTraits> m_table;     // 08
};

// src: PC_PDB_2019
class BGSSaveLoadChangesMap : public FormChangesHashMap
{
public:
    void SetChangeFlags(uint32_t aiFormID, BGSChangeFlags aiChangeFlags);

    BSReadWriteLock RWLock;     // 30
};

// src: PC_PDB_2019 0x140cd85b0
void BGSSaveLoadChangesMap::SetChangeFlags(uint32_t aiFormID, BGSChangeFlags aiChangeFlags)
{
    FormTypeScope scope(0x58);
    BSAutoWriteLock lock(&RWLock);
    BGSFormChanges changes;
    m_table.GetAt(aiFormID, changes);
    changes.ChangeFlags = aiChangeFlags;
    m_table.SetAt(aiFormID, changes);
    lock.Release();
    scope.Restore();
}
}   // namespace ns_BGSSaveLoadChangesMap_SetChangeFlags

// @f4 0x140cd8720  game/savegame/BGSSaveLoadChangesMap.cpp:119
namespace ns_BGSSaveLoadChangesMap_SetChanges {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint32_t auiKey, uint32_t auiSeed);
}

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

extern __declspec(thread) uint32_t etMemContextS;  // memory context (form type) of this thread

// Saves the thread's form type and sets a new one.  src: reasoned name
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};


// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};



typedef BSTScatterTableTraits<uint32_t, BGSFormChanges, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<uint32_t>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, BGSFormChanges,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    FormChangesTraits;

// src: PC_PDB_2019 (BSTHashMap<uint32_t, BGSFormChanges, BSTDefaultScatterTable>; layout from the code)
struct FormChangesHashMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<FormChangesTraits> m_table;     // 08
};

// src: PC_PDB_2019
class BGSSaveLoadChangesMap : public FormChangesHashMap
{
public:
    void SetChanges(uint32_t aiFormID, const BGSFormChanges& arChanges);

    BSReadWriteLock RWLock;     // 30
};

// src: PC_PDB_2019 0x140cd8720
void BGSSaveLoadChangesMap::SetChanges(uint32_t aiFormID, const BGSFormChanges& arChanges)
{
    FormTypeScope scope(0x58);
    BSAutoWriteLock lock(&RWLock);
    m_table.SetAt(aiFormID, arChanges);
    lock.Release();
    scope.Restore();
}
}   // namespace ns_BGSSaveLoadChangesMap_SetChanges

// @f4 0x140cd8ad0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSaveLoadChangesMap_lambda_02d4c07b_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSSaveLoadChangesMap_lambda_02d4c07b_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSSaveLoadChangesMap_lambda_02d4c07b_operator_call

// @f4 0x140cd8b60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadChangesMap_lambda_77f284c4_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSSaveLoadChangesMap_lambda_77f284c4_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSSaveLoadChangesMap_lambda_77f284c4_operator_call

// @f4 0x140cd8b80  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSSaveLoadChangesMap_lambda_77f284c4_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}

// @f4 0x140cd8bd0  bscore/BSTScatterTable.h:606
struct Pair16 { uint64_t a; uint64_t b; };

struct ScatterEntry {
    uint32_t key;
    Pair16 val;
    ScatterEntry* next;
};

struct OutFunctor {
    Pair16* outVal;
};

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterEntry* sentinel;

    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint32_t& key, OutFunctor& out);
};

// Removes a matching key from a scatter table bucket chain.
// src: PC_PDB_2019 0x140cd8bd0
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint32_t& key, OutFunctor& out) {
    bool removed = false;
    if (entries) {
        ScatterEntry* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            uint32_t k = key;
            ScatterEntry* prev = 0;
            do {
                if (cur->key == k) {
                    removed = true;
                    *out.outVal = cur->val;
                    ScatterEntry* next = cur->next;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->next = 0;
                    } else {
                        cur->next = 0;
                        memcpy_s(cur, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}

// @f4 0x140cd8d60  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_uint_BGSFormChanges {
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

void BSTScatterTableBase_KillTable_uint_BGSFormChanges(uint8_t* self, void (*aFunctor)(void*, void*), bool abFreeMemory) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 24) != nullptr) {
                aFunctor(table, table + 8);
                *reinterpret_cast<void**>(table + 24) = nullptr;
            }
            table += 32;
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
}   // namespace ns_BSTScatterTableBase_KillTable_uint_BGSFormChanges

// @f4 0x140cd8e20  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_DeleteFormChangesBufferFunctor {
// The process memory manager and its one-time-init state.  src: reasoned name
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void* pManager, int* pState);
extern "C" void MemoryManager_Deallocate(void* pManager, void* pBlock, bool bAligned);

// One slot of the block table.  src: reasoned name
struct BlockSlot
{
    uint8_t m_auUnk000[0x10];
    void* m_pBlock;       // 0x10
    uint64_t m_uiSize;    // 0x18
};

// A counted block table with cached bounds.  src: reasoned name
struct BlockTable
{
    uint32_t m_uiUnk00;   // 0x00
    uint32_t m_uiCount;   // 0x04
    uint32_t m_uiBegin;   // 0x08
    uint32_t m_uiEnd;     // 0x0c
    uint8_t m_auUnk010[0x10];
    BlockSlot* m_pSlots;  // 0x20
};

// Releases every slot's block and optionally frees the slot array.  src: reasoned name
void BSTScatterTableBase_KillTable_DeleteFormChangesBufferFunctor(BlockTable* self, void* aFunctor, bool abFreeMemory)
{
    if (self->m_pSlots != NULL)
    {
        uint32_t i = self->m_uiCount;
        BlockSlot* pSlot = self->m_pSlots;
        while (i > 0)
        {
            --i;
            if (pSlot->m_uiSize != 0)
            {
                void* pBlock = pSlot->m_pBlock;
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pBlock, false);
                pSlot->m_pBlock = NULL;
                pSlot->m_uiSize = 0;
            }
            ++pSlot;
        }

        if (abFreeMemory)
        {
            void* pSlots = self->m_pSlots;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pSlots, false);
            self->m_uiCount = 0;
            self->m_pSlots = NULL;
        }
    }
    else
    {
        self->m_uiCount = 0;
    }

    self->m_uiBegin = self->m_uiCount;
    self->m_uiEnd = self->m_uiCount;
}
}   // namespace ns_BSTScatterTableBase_KillTable_DeleteFormChangesBufferFunctor

// @f4 0x140cd90c0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSFormChanges_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSFormChanges_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_uint_BGSFormChanges(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_BGSFormChanges_BSTScatterTableKernel(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSFormChanges_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_uint_BGSFormChanges(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSFormChanges_BSTScatterTableKernel

// @f4 0x140cd9320  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_uint_BGSFormChanges {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor_uint_BGSFormChanges(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void BSTScatterTableBase_dtor_uint_BGSFormChanges(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 24)) {
                BSTScatterTableKernel_NoOpFunctor_uint_BGSFormChanges(entries, entries + 8);
                *reinterpret_cast<void**>(entries + 24) = nullptr;
            }
            entries += 32;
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
}   // namespace ns_BSTScatterTableBase_dtor_uint_BGSFormChanges

// @f4 0x140cd9450  game/savegame/BGSSaveLoadChangesMap.cpp:25
namespace ns_DeleteFormChangesBufferFunctor_operator_call {
struct MemoryManager;
struct ReleaseContext;
struct ReleaseEvent;

struct OwnedBuffer
{
    uint64_t metadata;
    void* allocation;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, uint32_t options);

inline void ReleaseAllocation(void* allocation)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocation, 0);
}

void DeleteFormChangesBufferFunctor_operator_call(ReleaseContext* context, const ReleaseEvent* event, OwnedBuffer* arChanges)
{
    ReleaseAllocation(arChanges->allocation);
    arChanges->allocation = 0;
}
}   // namespace ns_DeleteFormChangesBufferFunctor_operator_call

// @f4 0x140cd94b0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSFormChanges {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field18;
};

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSFormChanges(Object* apObject, unsigned char apArg2)
{
    apObject->field18 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apObject, 0);
    }
    return apObject;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSFormChanges

// @f4 0x140cd9500  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSFormChanges {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSFormChanges(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 32;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSFormChanges

// @f4 0x140cd9580  bscore/BSTScatterTable.h:1666
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSFormChanges(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x140cd95c0  game/savegame/buffers/BGSUnloadedFormBuffer.h:76
namespace ns_BGSUnloadedFormBuffer_DeleteBuffer {
class BGSUnloadedFormBuffer;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BGSUnloadedFormBuffer_DeleteBuffer(BGSUnloadedFormBuffer* apArg1)
{
    void* lValue = *(void**)apArg1;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, lValue, 0);
    *(void**)apArg1 = 0;
}
}   // namespace ns_BGSUnloadedFormBuffer_DeleteBuffer

// @f4 0x140cd9680  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_uint_BGSFormChanges {
// One 0x20-byte chain node: the dword key, two qword payloads and the chain
// link.  src: reasoned name
struct HashEntry {
    uint32_t m_uiKey;    // +0x00
    char pad04[4];       // +0x04
    void* m_pValue0;     // +0x08
    void* m_pValue1;     // +0x10
    HashEntry* m_pNext;  // +0x18
};

// The hash table: the mask at +0x04, the end sentinel at +0x10 and the bucket
// array at +0x20.  src: reasoned name
struct HashTable {
    uint32_t m_uiCount;      // +0x00
    uint32_t m_uiMask;       // +0x04
    char pad08[8];           // +0x08
    HashEntry* m_pSentinel;  // +0x10
    char pad18[8];           // +0x18
    HashEntry* m_pData;      // +0x20
};

// The two qwords copied out of a found node.  src: reasoned name
struct BGSFormChanges {
    void* m_pValue0;  // +0x00
    void* UnloadedFormBuffer;  // +0x08
};

// Hashes the 32-bit key.  src: reasoned name
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* puiHash, uint32_t uiKey, uint32_t uiSeed);

// Looks the key up and copies its two payload pointers out.  src: reasoned name
bool BSTScatterTableBase_GetAtImpl_uint_BGSFormChanges(HashTable* pTable, uint32_t* aKey, BGSFormChanges* aValue)
{
    uint32_t uiHash;
    BSCRC32_GenerateCRC_2(&uiHash, *aKey, 0);

    HashEntry* pFound = NULL;
    HashEntry* pData = pTable->m_pData;
    if (pData != NULL)
    {
        HashEntry* pEntry = &pData[((size_t)(pTable->m_uiMask - 1)) & (size_t)uiHash];
        if (pEntry != NULL && pEntry->m_pNext != NULL)
        {
            while (pEntry != NULL)
            {
                if (pEntry->m_uiKey == *aKey)
                {
                    pFound = pEntry;
                    break;
                }

                pEntry = pEntry->m_pNext;
                if (pEntry == NULL)
                    break;
                if (pEntry == pTable->m_pSentinel)
                    break;
            }
        }
    }

    bool bFound = pFound != NULL;
    if (bFound)
    {
        aValue->m_pValue0 = pFound->m_pValue0;
        aValue->UnloadedFormBuffer = pFound->m_pValue1;
    }
    return bFound;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_uint_BGSFormChanges

// @f4 0x140cd9720  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_uint_BGSFormChanges {
struct Entry {
    uint64_t u0, u8, u10;
    Entry* next;
};
struct Table {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
};
Entry* BSTScatterTableKernel_GetNewEntry_uint_BGSFormChanges(Table* t, Entry* apTable) {
    Entry* found = 0;
    if (t->freeCount) {
        uint32_t mask = t->cap - 1;
        do {
            t->cursor = (t->cursor - 1) & mask;
            Entry* e = &apTable[t->cursor];
            if (!e->next) {
                found = e;
            }
        } while (!found);
        t->freeCount--;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_uint_BGSFormChanges

// @f4 0x140cd9770  bscore/BSTScatterTable.h:217
namespace ns_BSTScatterTableKernel_HashToEntry_BGSSaveLoadChangesMap {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSSaveLoadChangesMap(TargetStruct* self, uint64_t apTable, uint32_t auiHashValue)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & auiHashValue);
    result <<= 5;
    result += apTable;

    return result;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BGSSaveLoadChangesMap

// @f4 0x140cd9790  bscore/BSTScatterTable.h:215
namespace ns_BSTScatterTableKernel_HashToEntry_BGSSaveLoadChangesMap_2 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSSaveLoadChangesMap_2(TargetStruct* self, uint64_t apTable, uint32_t auiHashValue)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & auiHashValue);
    result <<= 5;
    result += apTable;

    return result;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BGSSaveLoadChangesMap_2

// @f4 0x140cd97b0  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BGSFormChanges(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x140cd97c0  bscore/BSTScatterTable.h:701
namespace ns_BSTScatterTableKernel_InitializeTable_BGSFormChanges {
struct Entry20
{
	void* pA;
	void* pB;
	void* pC;
	void* pD;
};

void BSTScatterTableKernel_InitializeTable_BGSFormChanges(char* apThis, Entry20* apTable)
{
	if (!apTable)
		return;
	for (int i = *reinterpret_cast<int*>(apThis + 4); i; --i, ++apTable)
		apTable->pD = 0;
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_BGSFormChanges

// @f4 0x140cd97e0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_BGSFormChanges {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_uint_BGSFormChanges()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_BGSFormChanges

// @f4 0x140cd97f0  bscore/bsthashmap.h:216
namespace ns_BSTHashMapBase_QContainsKey_BGSFormChanges {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_BGSFormChanges(void*);

void BSTHashMapBase_QContainsKey_BGSFormChanges(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_BGSFormChanges(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_BGSFormChanges

// @f4 0x140cd9800  bscore/BSTScatterTable.h:360
namespace ns_BSTScatterTableKernel_QContainsKey_BGSFormChanges {


template <class T>
struct BSTScatterTableDefaultHashPolicy {};

struct BSTScatterTableEntry {
    uint32_t key;
    uint8_t pad04[0x14];
    BSTScatterTableEntry* next;
};


template <class Traits>
struct BSTScatterTableKernel {
    uint8_t pad00[0x4];
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry* pTerminator;

    bool QContainsKey(BSTScatterTableEntry const* apTable, uint32_t auiHashValue, uint32_t const& aKey) const;
};

// src: PC_PDB_2019 0x140cd9800
bool BSTScatterTableKernel<int>::QContainsKey(BSTScatterTableEntry const* apTable, uint32_t auiHashValue, uint32_t const& aKey) const
{
    BSTScatterTableEntry const* found = 0;
    if (apTable) {
        BSTScatterTableEntry const* entry = &apTable[auiHashValue & (uiSize - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != pTerminator);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_BGSFormChanges

// @f4 0x140cd9850  bscore/BSTScatterTable.h:1138
namespace ns_BSTScatterTableBase_QContainsKeyImpl_BGSFormChanges {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);


struct BSTScatterTableEntry
{
	uint32_t key;
	uint8_t pad04[0x14];
	BSTScatterTableEntry* next;
};

struct BSTScatterTableBase
{
	uint8_t pad0[0x4];
	uint32_t capacity;
	uint8_t pad08[0x8];
	BSTScatterTableEntry* sentinel;
	uint8_t pad18[0x8];
	BSTScatterTableEntry* pTable;

	bool QContainsKeyImpl(const uint32_t& aKey) const;
};

// src: PC_PDB_2019 0x140cd9850
bool BSTScatterTableBase::QContainsKeyImpl(const uint32_t& aKey) const
{
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	BSTScatterTableEntry* result = 0;
	if (pTable) {
		BSTScatterTableEntry* entry = &pTable[hash & (capacity - 1)];
		if (entry && entry->next) {
			do {
				if (entry->key == aKey) { result = entry; break; }
				entry = entry->next;
			} while (entry && entry != sentinel);
		}
	}
	return result ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_BGSFormChanges

// @f4 0x140cd9920  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_uint_BGSFormChanges {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_uint_BGSFormChanges
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    void* value2;
    Entry_BSTScatterTableBase_Rehash_uint_BGSFormChanges* next;
};

struct Table_BSTScatterTableBase_Rehash_uint_BGSFormChanges
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_uint_BGSFormChanges* entries;
};

void BSTScatterTableKernel_SetAt_BGSFormChanges_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_uint_BGSFormChanges* table, Entry_BSTScatterTableBase_Rehash_uint_BGSFormChanges* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_uint_BGSFormChanges* source);

void BSTScatterTableBase_Rehash_uint_BGSFormChanges(Table_BSTScatterTableBase_Rehash_uint_BGSFormChanges* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_uint_BGSFormChanges* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_uint_BGSFormChanges* entries = (Entry_BSTScatterTableBase_Rehash_uint_BGSFormChanges*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_uint_BGSFormChanges), 0, false);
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
        Entry_BSTScatterTableBase_Rehash_uint_BGSFormChanges* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_BGSFormChanges_BSTScatterTableHeapAllocator(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_uint_BGSFormChanges

// @f4 0x140cd9a30  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_BGSFormChanges {
// BSTHashMapBase_RemoveAt_BGSFormChanges: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_BGSFormChanges_AlwaysMatchExtractValueFunctor(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_BGSFormChanges(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_BGSFormChanges(const uint32_t& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_BGSFormChanges_AlwaysMatchExtractValueFunctor(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_BGSFormChanges

// @f4 0x140cd9a90  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_BGSFormChanges {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_BGSFormChanges_AlwaysMatchExtractValueFunctor(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_BGSFormChanges(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_BGSFormChanges_AlwaysMatchExtractValueFunctor(a, apTable, auiHashValue, aKey, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_BGSFormChanges

// @f4 0x140cd9ac0  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSFormChanges {
// BSTScatterTableBase_RemoveAtImpl_BGSFormChanges: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_BGSFormChanges_AlwaysMatchExtractValueFunctor(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_BGSFormChanges(const uint32_t& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_BGSFormChanges(const uint32_t& aKey, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_BGSFormChanges_AlwaysMatchExtractValueFunctor(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSFormChanges

// @f4 0x140cd9b30  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSFormChanges_BSTScatterTableHeapAllocator {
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
bool BSTScatterTableKernel_SetAt_BGSFormChanges_BSTScatterTableHeapAllocator(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSFormChanges_BSTScatterTableHeapAllocator

// @f4 0x140cd9cc0  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSFormChanges_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_uint_BGSFormChanges(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_BGSFormChanges_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BGSFormChanges_NoOpPreviousValueFunctor(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_uint_BGSFormChanges(map);
    }
}

// @f4 0x142a9c310  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadChangesMap {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadChangesMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadChangesMap()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadChangesMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadChangesMap

// @f4 0x142bd7ec0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadChangesMap {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadChangesMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadChangesMap
