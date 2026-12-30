// Functions of game/ai/combat/CombatObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include "NiRefObject.h"
#include <stdint.h>
#include <float.h>
#include "BSTArray.h"
#include "Setting.h"
#include "shared/BGSLoadFormData.h"
#include "shared/BGSSaveLoadBuffer.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/FactoryCreator.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashNode.h"
#include "shared/HashTable.h"
#include "shared/KeyReference.h"
#include "shared/OwnedRef.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterEntry.h"
#include "MemoryManager.h"
#include "shared/NiRefObj.h"
#include "NiPointer.h"
#include "shared/CombatObjectBase.h"
#include "BSTSingletonImplicit.h"
#include "shared/BGSSaveGameBuffer.h"
#include "BSTSingletonSDM.h"
#include "types/BGSLoadGameBuffer.h"

// @f4 0x14108a530  game/ai/combat/CombatObject.cpp:19
namespace ns_CombatObjectBase_dtor {
struct CombatObjectBase {
    void* m_vt;
};
extern "C" char NiRefObject_vftable;
extern "C" long NiRefObject_ms_uiObjects;
extern "C" long __cdecl _InterlockedDecrement(long volatile*);
void CombatObjectBase_dtor(CombatObjectBase* self) { self->m_vt = &NiRefObject_vftable; _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
}   // namespace ns_CombatObjectBase_dtor

// @f4 0x14108a550  game/ai/combat/CombatObject.cpp:30
uint32_t* BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

// src: reasoned name (one instance of a lookup template). Looks the name up and returns the id it gives (0 when
// there is none).
uint32_t CombatObjectBase_GenerateClassType(const char* name)
{
    uint32_t id = 0;
    BSCRC32_GenerateCRC_char_ForceCaseMode(&id, name, 0, 0);
    return id;
}

// @f4 0x14108a580  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_CombatObject {
struct HashEntry
{
    uint32_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t count;
    uint32_t capacity;
    HashEntry* entries;
    HashEntry* end;

    void Find(HashEntry*& found, HashEntry* buckets, uint32_t hash, const uint32_t& key) const
    {
        found = 0;
        if (buckets)
        {
            HashEntry* entry = buckets + (size_t(capacity - 1) & size_t(hash));
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
    }

    bool BSTScatterTableKernel_GetAt_CombatObject(HashEntry* buckets, uint32_t hash, const uint32_t& key, void*& value) const;
};

bool HashTable::BSTScatterTableKernel_GetAt_CombatObject(HashEntry* apTable, uint32_t auiHashValue, const uint32_t& aKey, void*& aValue) const
{
    HashEntry* entry;
    Find(entry, apTable, auiHashValue, aKey);
    bool found = entry != 0;
    if (found)
        aValue = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_CombatObject

// @f4 0x14108a5f0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_CombatObjectBase_NoOpPreviousValueFunctor {

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt_CombatObjectBase_NoOpPreviousValueFunctor(HashTableHeader* table, HashEntry* apTable, unsigned int auiHashValue, const unsigned long long* aKey)
{
    HashEntry* found = 0;
    if (apTable) {
        HashEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_CombatObjectBase_NoOpPreviousValueFunctor

// @f4 0x14108a660  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_NiPointer_CombatObject {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

struct RefPtr
{
    NiRefObject* object;

    RefPtr& operator=(NiRefObject* rhs)
    {
        NiRefObject* old = object;
        if (old != rhs)
        {
            if (rhs)
                _InterlockedIncrement(&rhs->refCount);
            object = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
};

struct HashEntry
{
    unsigned __int64 key;
    NiRefObject* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad0;
    unsigned int capacity;
    unsigned __int64 free;
    HashEntry* eol;

    bool Get(HashEntry* entries, unsigned int hash, const unsigned __int64* key, RefPtr& out);
};

bool HashTable::Get(HashEntry* apTable, unsigned int auiHashValue, const unsigned __int64* aKey, RefPtr& aValue)
{
    HashEntry* found = 0;
    if (apTable)
    {
        HashEntry* entry = &apTable[auiHashValue & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *aKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != eol);
        }
    }
    bool result = found != 0;
    if (result)
        aValue = found->value;
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_NiPointer_CombatObject

// @f4 0x14108a700  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_uint64_NiPointer_CombatObjectBase_NoOpPreviousValueFunctor {

struct NiPtr {
    NiRefObj* ptr;

    __forceinline NiPtr& operator=(const NiPtr& other) {
        NiRefObj* old = ptr;
        NiRefObj* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiPtr(const NiPtr& other) : ptr(other.ptr) {
        NiRefObj* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry {
    uint64_t key;
    NiPtr value;
    ScatterEntry* next;

    ScatterEntry(const uint64_t& newKey, const NiPtr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_uint64_CombatObjectBase(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool BSTScatterTableKernel_SetAt_uint64_NiPointer_CombatObjectBase_NoOpPreviousValueFunctor(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const NiPtr* value);
};

// src: PC_PDB_2019 0x1402645c0
bool ScatterTable::BSTScatterTableKernel_SetAt_uint64_NiPointer_CombatObjectBase_NoOpPreviousValueFunctor(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const NiPtr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint64_CombatObjectBase(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_uint64_NiPointer_CombatObjectBase_NoOpPreviousValueFunctor

// @f4 0x14108a8d0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint64_NiPointer_CombatObjectBase_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_uint64_CombatObjectBase(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_uint64_NiPointer_CombatObjectBase_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_uint64_NiPointer_CombatObjectBase_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_uint64_NiPointer_CombatObjectBase_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_uint64_CombatObjectBase(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint64_NiPointer_CombatObjectBase_BSTScatterTableKernel

// @f4 0x14108aa00  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_CombatObjectBase_operator_assign(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x14108aa70  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_CombatObjectBase {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_CombatObjectBase(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_CombatObjectBase

// @f4 0x14108aaf0  bssystem/bstcreatefactory.h:79
class BSFixedString;
class FactoryManager;

FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
FactoryCreator* BSTFactoryManager_GetFactory_CombatObjectBase(FactoryManager* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator* creator = BSTFactoryManager_GetFactory_CombatObjectBase(BSTSingletonImplicit_QInstance_CombatObjectBase(), name);
    if (creator)
        result = creator->Create();
    return result;
}

// @f4 0x14108ab40  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_CombatObjectBase {
struct HashTable;

void BSCRC32_GenerateCRC_uint64(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_NiPointer_CombatObject(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(hash, key, 0);
        return BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_NiPointer_CombatObject(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_CombatObjectBase(TableOwner* owner, void* const& aKey, void*& aValue)
{
    return owner->table.Lookup(aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_CombatObjectBase

// @f4 0x14108aba0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_CombatObject_2 {
// One entry of the hash map: key, value, chain link.
struct Entry {
    uint32_t key;            // 00
    void* value;             // 08
    Entry* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry* sentinel;   // 10 (end of chain)

    Entry* BSTScatterTableKernel_GetAt_CombatObject_2(Entry* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry* ScatterTable::BSTScatterTableKernel_GetAt_CombatObject_2(Entry* apTable, uint32_t aHashValue, const uint32_t& aKey)
{
    Entry* result = NULL;
    if (apTable != NULL)
    {
        Entry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_CombatObject_2

// @f4 0x14108ac00  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_NiPointer_CombatObject_2 {
struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

HashNode* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_NiPointer_CombatObject_2(HashTable* table, HashNode* apTable, uint32_t aHashValue, KeyReference* aKey)
{
    HashNode* found = NULL;
    if (apTable != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & aHashValue;
        HashNode* node = &apTable[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = aKey->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_NiPointer_CombatObject_2

// @f4 0x14108ac60  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_CombatObjectBase_512 {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry { uint32_t key; void* value; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0x3000];
    Entry* entries;

    __forceinline Entry* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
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

// src: reasoned name (hash-table get: copies the mapped value out when the key is present)
bool ScatterTableGet(Table* table, const uint32_t& aKey, void*& aValue)
{
    Entry* entry = table->find(aKey);
    bool found = entry != 0;
    if (found)
        aValue = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_CombatObjectBase_512

// @f4 0x14108ad00  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_NiPointer_CombatObjectBase {
struct MapEntry;
struct MapValue;

// Hash map keyed by pointer; entries at 0x20.
struct PointerMap
{
    uint8_t headerData[0x20];
    MapEntry* entries;  // 0x20

    bool BSTScatterTableBase_GetAtImpl_CombatObjectBase(void* const* key, MapValue** value);
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_NiPointer_CombatObject(PointerMap* map, MapEntry* entries, uint32_t hash, void* const* key, MapValue** value);

// Looks the key up and copies its value out when present.
bool PointerMap::BSTScatterTableBase_GetAtImpl_CombatObjectBase(void* const* aKey, MapValue** aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_NiPointer_CombatObject(this, entries, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_NiPointer_CombatObjectBase

// @f4 0x14108ad60  bssystem/bstfactory.h:124
namespace ns_BSTFactoryManager_GetFactory_CombatObjectBase {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry { uint32_t key; void* value; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0x3000];
    Entry* entries;

    __forceinline Entry* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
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
    uint8_t pad0[0x8];
    Table table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* table, const uint32_t& arName)
{
    void* value = 0;
    Entry* e = table->table.find(arName);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_BSTFactoryManager_GetFactory_CombatObjectBase

// @f4 0x14108adf0  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<unsigned___int64, NiPointer<CombatObjectBase>>: one slot of the hash table.
struct UInt64NiPointerCombatObjectBaseEntry {
    uint64_t key;
    void* value;
    UInt64NiPointerCombatObjectBaseEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values NiPointer<CombatObjectBase>: the counts of a hash table.
struct UInt64NiPointerCombatObjectBaseEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UInt64NiPointerCombatObjectBaseEntry* GetNewEntry(UInt64NiPointerCombatObjectBaseEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UInt64NiPointerCombatObjectBaseEntry* UInt64NiPointerCombatObjectBaseEntryKernel::GetNewEntry(UInt64NiPointerCombatObjectBaseEntry* entries)
{
    UInt64NiPointerCombatObjectBaseEntry* entry = nullptr;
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

// @f4 0x14108ae50  game/ai/combat/CombatObject.h:80
namespace ns_CombatObjectSaveLoadManager_GetObjectA {
// Game/AI/Combat/CombatObject.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed) throw();
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const throw()
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

protected:
    bool QContainsKeyImpl(const key_type& kKey) const;

    entry_type* FindImpl(const key_type& kKey) const throw();
    template <class V>
    bool GetValueImpl(const key_type& kKey, V& rValue) const throw();

public:
    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const throw() { return GetValueImpl(kKey, rValue); }

protected:

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Traits>
inline typename BSTScatterTableBase<Traits>::entry_type* BSTScatterTableBase<Traits>::FindImpl(const key_type& kKey) const throw()
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound;
}

template <class Traits>
template <class V>
inline bool BSTScatterTableBase<Traits>::GetValueImpl(const key_type& kKey, V& rValue) const throw()
{
    entry_type* pEntry = FindImpl(kKey);
    if (pEntry)
    {
        rValue = pEntry->kValue;
        return true;
    }
    return false;
}


class CombatObjectBase : public NiRefObject
{
};
struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage, public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                     BSTScatterTableDefaultHashPolicy<Key>,
                                                                     BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                     8> >
{
};

class CombatObjectSaveLoadManager
{
public:
    CombatObjectBase* GetObjectA(unsigned __int64 auiCombatObjectID) const;

    BSTHashMap<unsigned __int64, NiPointer<CombatObjectBase>, BSTDefaultScatterTable> Map;
};

// src: PC_PDB_2019 0x14108ae50
CombatObjectBase* CombatObjectSaveLoadManager::GetObjectA(unsigned __int64 auiCombatObjectID) const
{
    NiPointer<CombatObjectBase> spObject;
    Map.GetValue(auiCombatObjectID, spObject);
    return spObject;
}
}   // namespace ns_CombatObjectSaveLoadManager_GetObjectA

// @f4 0x14108af00  game/ai/combat/CombatObject.h:81
namespace ns_CombatObjectSaveLoadManager_HasObject {
// src: PC_PDB_2019 0x14108af00
// Game/AI/Combat/CombatObject.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

protected:
    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }

protected:

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}


struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage, public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                     BSTScatterTableDefaultHashPolicy<Key>,
                                                                     BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                     8> >
{
};

class CombatObjectSaveLoadManager
{
public:
    bool HasObject(unsigned __int64 auiCombatObjectID) const;

    BSTHashMap<unsigned __int64, NiPointer<CombatObjectBase>, BSTDefaultScatterTable> Map;
};

bool CombatObjectSaveLoadManager::HasObject(unsigned __int64 auiCombatObjectID) const
{
    return Map.QContainsKey(auiCombatObjectID);
}
}   // namespace ns_CombatObjectSaveLoadManager_HasObject

// @f4 0x14108b010  game/ai/combat/CombatObject.cpp:64
namespace ns_CombatObjectT_Load_CombatFormObject_BGSSaveFormBuffer {
namespace BSCRC32 {
void GenerateCRC(unsigned int &uiCRC, unsigned int uiData, unsigned int uiSeed);
}

class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
class BGSSaveFormBuffer;

class CombatObjectBase {
public:
  virtual ~CombatObjectBase();
  virtual void FUN_vslot1();
  virtual void FUN_vslot2();
  virtual void FUN_vslot3();
  virtual void LoadGame(BGSLoadGameBuffer *apBuffer);
};

class CombatObjectSaveLoadManager {
public:
  bool HasObject(unsigned __int64 auiID) const;
  CombatObjectBase *GetObjectA(unsigned __int64 auiID) const;
  void SetObject(unsigned __int64 auiID, CombatObjectBase *apObject);
};
// The thread's save/load manager (thread-local, .tls + 0x8e8).
extern __declspec(thread) CombatObjectSaveLoadManager *CombatObjectSaveLoadManager_pInstance;
inline CombatObjectSaveLoadManager &QManager() { return *CombatObjectSaveLoadManager_pInstance; }

template <class T> struct IBSTCreator {
  typedef T object_type;
  virtual ~IBSTCreator();
  virtual T *Create() const;
};


// BSTFactoryManager: a scatter table of creators by type id with inline storage for N entries.
template <class Key, class Creator, unsigned int N, template <class> class Singleton>
class BSTFactoryManager : public Singleton<BSTFactoryManager<Key, Creator, N, Singleton> > {
public:
  struct Entry {
    Key kKey;
    Creator *pCreator;
    Entry *pNext;
  };
  Entry *Find(const Key &kKey) const {
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, kKey, 0);
    Entry *pFound = 0;
    if (pEntries) {
      Entry *pEntry = &pEntries[uiHash & (uiCapacity - 1)];
      if (pEntry && pEntry->pNext) {
        do {
          if (pEntry->kKey == kKey) {
            pFound = pEntry;
            break;
          }
          pEntry = pEntry->pNext;
          if (!pEntry)
            break;
        } while (pEntry != pSentinel);
      }
    }
    return pFound;
  }
  typename Creator::object_type *Create(const Key &kKey) const {
    typename Creator::object_type *pObject = 0;
    Entry *pEntry = Find(kKey);
    if (pEntry && pEntry->pCreator)
      pObject = pEntry->pCreator->Create();
    return pObject;
  }

  void *pVTable;
  unsigned int uiPad08;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiGood;
  Entry *pSentinel;
  Entry kStorage[N];
  Entry *pEntries;
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<CombatObjectBase>, 512, BSTSingletonImplicit> CombatObjectFactory;

template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase {
public:
  static T *Load(LoadBuffer *apLoadGameBuffer);
};
class CombatFormObject : public CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer> {};

// src: PC_PDB_2019 0x14108b010
template <>
CombatFormObject *CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer,
                                BGSLoadFormBuffer>::Load(BGSLoadFormBuffer *apLoadGameBuffer) {
  CombatObjectBase *pObject = 0;
  unsigned __int64 uicombatObjectID = 0;
  apLoadGameBuffer->LoadDataEndian(&uicombatObjectID, 8, 8);
  if (uicombatObjectID) {
    if (uicombatObjectID & 1) {
      uicombatObjectID &= ~1ull;
      unsigned int uiobjectType = 0;
      apLoadGameBuffer->LoadDataEndian(&uiobjectType, 4, 4);
      if (QManager().HasObject(uicombatObjectID))
        pObject = QManager().GetObjectA(uicombatObjectID);
      else
        pObject = CombatObjectFactory::QInstance().Create(uiobjectType);
      QManager().SetObject(uicombatObjectID, pObject);
      pObject->LoadGame(apLoadGameBuffer);
    } else {
      return static_cast<CombatFormObject *>(QManager().GetObjectA(uicombatObjectID));
    }
  }
  return static_cast<CombatFormObject *>(pObject);
}
}   // namespace ns_CombatObjectT_Load_CombatFormObject_BGSSaveFormBuffer

// @f4 0x14108b190  game/ai/combat/CombatObject.cpp:64
namespace ns_CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager {
namespace BSCRC32 {
void GenerateCRC(unsigned int &uiCRC, unsigned int uiData, unsigned int uiSeed);
}

class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
class BGSSaveFormBuffer;

class CombatObjectBase {
public:
  virtual ~CombatObjectBase();
  virtual void FUN_vslot1();
  virtual void FUN_vslot2();
  virtual void FUN_vslot3();
  virtual void LoadGame(BGSLoadGameBuffer *apBuffer);
};

class CombatObjectSaveLoadManager {
public:
  bool HasObject(unsigned __int64 auiID) const;
  CombatObjectBase *GetObjectA(unsigned __int64 auiID) const;
  void SetObject(unsigned __int64 auiID, CombatObjectBase *apObject);
};
// The thread's save/load manager (thread-local, .tls + 0x8e8).
extern __declspec(thread) CombatObjectSaveLoadManager *CombatObjectSaveLoadManager_pInstance;
inline CombatObjectSaveLoadManager &QManager() { return *CombatObjectSaveLoadManager_pInstance; }

template <class T> struct IBSTCreator {
  typedef T object_type;
  virtual ~IBSTCreator();
  virtual T *Create() const;
};


// BSTFactoryManager: a scatter table of creators by type id with inline storage for N entries.
template <class Key, class Creator, unsigned int N, template <class> class Singleton>
class BSTFactoryManager : public Singleton<BSTFactoryManager<Key, Creator, N, Singleton> > {
public:
  struct Entry {
    Key kKey;
    Creator *pCreator;
    Entry *pNext;
  };
  Entry *Find(const Key &kKey) const {
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, kKey, 0);
    Entry *pFound = 0;
    if (pEntries) {
      Entry *pEntry = &pEntries[uiHash & (uiCapacity - 1)];
      if (pEntry && pEntry->pNext) {
        do {
          if (pEntry->kKey == kKey) {
            pFound = pEntry;
            break;
          }
          pEntry = pEntry->pNext;
          if (!pEntry)
            break;
        } while (pEntry != pSentinel);
      }
    }
    return pFound;
  }
  typename Creator::object_type *Create(const Key &kKey) const {
    typename Creator::object_type *pObject = 0;
    Entry *pEntry = Find(kKey);
    if (pEntry && pEntry->pCreator)
      pObject = pEntry->pCreator->Create();
    return pObject;
  }

  void *pVTable;
  unsigned int uiPad08;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiGood;
  Entry *pSentinel;
  Entry kStorage[N];
  Entry *pEntries;
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<CombatObjectBase>, 512, BSTSingletonImplicit> CombatObjectFactory;

template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase {
public:
  static T *Load(LoadBuffer *apLoadGameBuffer);
};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

// src: PC_PDB_2019 0x14108b190
template <>
CombatObject *CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer,
                            BGSLoadGameBuffer>::Load(BGSLoadGameBuffer *apLoadGameBuffer) {
  CombatObjectBase *pObject = 0;
  unsigned __int64 uicombatObjectID = 0;
  apLoadGameBuffer->LoadDataEndian(&uicombatObjectID, 8, 8);
  if (uicombatObjectID) {
    if (uicombatObjectID & 1) {
      uicombatObjectID &= ~1ull;
      unsigned int uiobjectType = 0;
      apLoadGameBuffer->LoadDataEndian(&uiobjectType, 4, 4);
      if (QManager().HasObject(uicombatObjectID))
        pObject = QManager().GetObjectA(uicombatObjectID);
      else
        pObject = CombatObjectFactory::QInstance().Create(uiobjectType);
      QManager().SetObject(uicombatObjectID, pObject);
      pObject->LoadGame(apLoadGameBuffer);
    } else {
      return static_cast<CombatObject *>(QManager().GetObjectA(uicombatObjectID));
    }
  }
  return static_cast<CombatObject *>(pObject);
}
}   // namespace ns_CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager

// @f4 0x14108b310  game/ai/combat/CombatObject.cpp:64
namespace ns_CombatObjectT_Load_CombatSharedObject_CombatObjectSharedSaveLoadManager {
namespace BSCRC32 {
void GenerateCRC(unsigned int &uiCRC, unsigned int uiData, unsigned int uiSeed);
void GenerateCRC(unsigned int &uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};


class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
class BGSSaveFormBuffer;

class CombatObjectBase {
public:
  virtual ~CombatObjectBase();
  virtual void FUN_vslot1();
  virtual void FUN_vslot2();
  virtual void FUN_vslot3();
  virtual void LoadGame(BGSLoadGameBuffer *apBuffer);
};

class CombatObjectSaveLoadManager {
public:
  bool HasObject(unsigned __int64 auiID) const;
  CombatObjectBase *GetObjectA(unsigned __int64 auiID) const;
  void SetObject(unsigned __int64 auiID, CombatObjectBase *apObject);

  BSTHashMap<unsigned __int64, NiPointer<CombatObjectBase>, BSTDefaultScatterTable> kObjects;
};
// The thread's save/load manager (thread-local, .tls + 0x8e8).
extern __declspec(thread) CombatObjectSaveLoadManager *CombatObjectSaveLoadManager_pInstance;
template <class T> struct BSTSingletonSDM {};
class CombatObjectSharedSaveLoadManager : public BSTSingletonSDM<CombatObjectSharedSaveLoadManager>,
                                          public BSTSingletonSDMOpStaticBuffer<CombatObjectSharedSaveLoadManager>,
                                          public CombatObjectSaveLoadManager {};
// CombatObjectSharedSaveLoadManager::pInstanceS
extern CombatObjectSharedSaveLoadManager *BSTSingletonSDMBase_pinstanceS_CombatObjectSharedSaveLoadManager;
inline CombatObjectSaveLoadManager *QManager() { return BSTSingletonSDMBase_pinstanceS_CombatObjectSharedSaveLoadManager; }

template <class T> struct IBSTCreator {
  typedef T object_type;
  virtual ~IBSTCreator();
  virtual T *Create() const;
};


// BSTFactoryManager: a scatter table of creators by type id with inline storage for N entries.
template <class Key, class Creator, unsigned int N, template <class> class Singleton>
class BSTFactoryManager : public Singleton<BSTFactoryManager<Key, Creator, N, Singleton> > {
public:
  struct Entry {
    Key kKey;
    Creator *pCreator;
    Entry *pNext;
  };
  Entry *Find(const Key &kKey) const {
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, kKey, 0);
    Entry *pFound = 0;
    if (pEntries) {
      Entry *pEntry = &pEntries[uiHash & (uiCapacity - 1)];
      if (pEntry && pEntry->pNext) {
        do {
          if (pEntry->kKey == kKey) {
            pFound = pEntry;
            break;
          }
          pEntry = pEntry->pNext;
          if (!pEntry)
            break;
        } while (pEntry != pSentinel);
      }
    }
    return pFound;
  }
  static typename Creator::object_type *CreateObject(const Key &kKey) {
    typename Creator::object_type *pObject = 0;
    Entry *pEntry = BSTFactoryManager::QInstance().Find(kKey);
    if (pEntry && pEntry->pCreator)
      pObject = pEntry->pCreator->Create();
    return pObject;
  }

  void *pVTable;
  unsigned int uiPad08;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiGood;
  Entry *pSentinel;
  Entry kStorage[N];
  Entry *pEntries;
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<CombatObjectBase>, 512, BSTSingletonImplicit> CombatObjectFactory;

template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase {
public:
  static T *Load(LoadBuffer *apLoadGameBuffer);
};
class CombatSharedObject
    : public CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

// src: PC_PDB_2019 0x14108b310
template <>
CombatSharedObject *CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer,
                                  BGSLoadGameBuffer>::Load(BGSLoadGameBuffer *apLoadGameBuffer) {
  CombatObjectBase *pObject = 0;
  unsigned __int64 uicombatObjectID = 0;
  apLoadGameBuffer->LoadDataEndian(&uicombatObjectID, 8, 8);
  if (uicombatObjectID) {
    if (uicombatObjectID & 1) {
      uicombatObjectID &= ~1ull;
      unsigned int uiobjectType = 0;
      apLoadGameBuffer->LoadDataEndian(&uiobjectType, 4, 4);
      if (QManager()->HasObject(uicombatObjectID))
        pObject = QManager()->GetObjectA(uicombatObjectID);
      else
        pObject = CombatObjectFactory::CreateObject(uiobjectType);
      QManager()->SetObject(uicombatObjectID, pObject);
      pObject->LoadGame(apLoadGameBuffer);
    } else {
      pObject = QManager()->GetObjectA(uicombatObjectID);
    }
  }
  return static_cast<CombatSharedObject *>(pObject);
}
}   // namespace ns_CombatObjectT_Load_CombatSharedObject_CombatObjectSharedSaveLoadManager

// @f4 0x14108b4b0  game/ai/combat/CombatObject.cpp:21
// Does nothing (an empty override or callback).
void CombatObjectT_LoadGame_CombatFormObject()
{
}

// @f4 0x14108b4c0  game/ai/combat/CombatObject.cpp:21
// Does nothing (an empty override or callback).
void CombatObjectT_LoadGame_CombatObject()
{
}

// @f4 0x14108b4d0  game/ai/combat/CombatObject.cpp:21
// Does nothing (an empty override or callback).
void CombatObjectT_LoadGame_CombatSharedObject()
{
}

// @f4 0x14108b4e0  game/ai/combat/CombatObject.cpp:111
namespace ns_CombatObjectT_LoadPointer_CombatFormObject {
namespace BSCRC32 {
void GenerateCRC(unsigned int &uiCRC, unsigned int uiData, unsigned int uiSeed);
}

class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
class BGSSaveFormBuffer;


class CombatObjectSaveLoadManager {
public:
  bool HasObject(unsigned __int64 auiID) const;
  CombatObjectBase *GetObjectA(unsigned __int64 auiID) const;
  void SetObject(unsigned __int64 auiID, CombatObjectBase *apObject);
};
// The thread's save/load manager (thread-local, .tls + 0x8e8).
extern __declspec(thread) CombatObjectSaveLoadManager *CombatObjectSaveLoadManager_pInstance;
inline CombatObjectSaveLoadManager &QManager() { return *CombatObjectSaveLoadManager_pInstance; }

template <class T> struct IBSTCreator {
  typedef T object_type;
  virtual ~IBSTCreator();
  virtual T *Create() const;
};


// BSTFactoryManager: a scatter table of creators by type id with inline storage for N entries.
template <class Key, class Creator, unsigned int N, template <class> class Singleton>
class BSTFactoryManager : public Singleton<BSTFactoryManager<Key, Creator, N, Singleton> > {
public:
  struct Entry {
    Key kKey;
    Creator *pCreator;
    Entry *pNext;
  };
  Entry *Find(const Key &kKey) const {
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, kKey, 0);
    Entry *pFound = 0;
    if (pEntries) {
      Entry *pEntry = &pEntries[uiHash & (uiCapacity - 1)];
      if (pEntry && pEntry->pNext) {
        do {
          if (pEntry->kKey == kKey) {
            pFound = pEntry;
            break;
          }
          pEntry = pEntry->pNext;
          if (!pEntry)
            break;
        } while (pEntry != pSentinel);
      }
    }
    return pFound;
  }
  static typename Creator::object_type *CreateObject(const Key &kKey) {
    typename Creator::object_type *pObject = 0;
    Entry *pEntry = BSTFactoryManager::QInstance().Find(kKey);
    if (pEntry && pEntry->pCreator)
      pObject = pEntry->pCreator->Create();
    return pObject;
  }

  void *pVTable;
  unsigned int uiPad08;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiGood;
  Entry *pSentinel;
  Entry kStorage[N];
  Entry *pEntries;
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<CombatObjectBase>, 512, BSTSingletonImplicit> CombatObjectFactory;

template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase {
public:
  static T *Load(LoadBuffer *apLoadGameBuffer);
  static T *LoadPointer(LoadBuffer *apLoadGameBuffer);
};
class CombatFormObject : public CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer> {};

// src: PC_PDB_2019 0x14108b4e0
template <>
CombatFormObject *CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer,
                                BGSLoadFormBuffer>::LoadPointer(BGSLoadFormBuffer *apLoadGameBuffer) {
  CombatObjectBase *pObject = 0;
  unsigned __int64 uicombatObjectID = 0;
  apLoadGameBuffer->LoadDataEndian(&uicombatObjectID, 8, 8);
  if (uicombatObjectID) {
    unsigned int uiobjectType = 0;
    apLoadGameBuffer->LoadDataEndian(&uiobjectType, 4, 4);
    pObject = QManager().GetObjectA(uicombatObjectID);
    if (!pObject) {
      pObject = CombatObjectFactory::CreateObject(uiobjectType);
      QManager().SetObject(uicombatObjectID, pObject);
    }
  }
  return static_cast<CombatFormObject *>(pObject);
}
}   // namespace ns_CombatObjectT_LoadPointer_CombatFormObject

// @f4 0x14108b600  game/ai/combat/CombatObject.cpp:111
namespace ns_CombatObjectT_LoadPointer_CombatObject {
namespace BSCRC32 {
void GenerateCRC(unsigned int &uiCRC, unsigned int uiData, unsigned int uiSeed);
}

class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
class BGSSaveFormBuffer;


class CombatObjectSaveLoadManager {
public:
  bool HasObject(unsigned __int64 auiID) const;
  CombatObjectBase *GetObjectA(unsigned __int64 auiID) const;
  void SetObject(unsigned __int64 auiID, CombatObjectBase *apObject);
};
// The thread's save/load manager (thread-local, .tls + 0x8e8).
extern __declspec(thread) CombatObjectSaveLoadManager *CombatObjectSaveLoadManager_pInstance;
inline CombatObjectSaveLoadManager &QManager() { return *CombatObjectSaveLoadManager_pInstance; }

template <class T> struct IBSTCreator {
  typedef T object_type;
  virtual ~IBSTCreator();
  virtual T *Create() const;
};


// BSTFactoryManager: a scatter table of creators by type id with inline storage for N entries.
template <class Key, class Creator, unsigned int N, template <class> class Singleton>
class BSTFactoryManager : public Singleton<BSTFactoryManager<Key, Creator, N, Singleton> > {
public:
  struct Entry {
    Key kKey;
    Creator *pCreator;
    Entry *pNext;
  };
  Entry *Find(const Key &kKey) const {
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, kKey, 0);
    Entry *pFound = 0;
    if (pEntries) {
      Entry *pEntry = &pEntries[uiHash & (uiCapacity - 1)];
      if (pEntry && pEntry->pNext) {
        do {
          if (pEntry->kKey == kKey) {
            pFound = pEntry;
            break;
          }
          pEntry = pEntry->pNext;
          if (!pEntry)
            break;
        } while (pEntry != pSentinel);
      }
    }
    return pFound;
  }
  static typename Creator::object_type *CreateObject(const Key &kKey) {
    typename Creator::object_type *pObject = 0;
    Entry *pEntry = BSTFactoryManager::QInstance().Find(kKey);
    if (pEntry && pEntry->pCreator)
      pObject = pEntry->pCreator->Create();
    return pObject;
  }

  void *pVTable;
  unsigned int uiPad08;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiGood;
  Entry *pSentinel;
  Entry kStorage[N];
  Entry *pEntries;
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<CombatObjectBase>, 512, BSTSingletonImplicit> CombatObjectFactory;

template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase {
public:
  static T *Load(LoadBuffer *apLoadGameBuffer);
  static T *LoadPointer(LoadBuffer *apLoadGameBuffer);
};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

// src: PC_PDB_2019 0x14108b600
template <>
CombatObject *CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer,
                                BGSLoadGameBuffer>::LoadPointer(BGSLoadGameBuffer *apLoadGameBuffer) {
  CombatObjectBase *pObject = 0;
  unsigned __int64 uicombatObjectID = 0;
  apLoadGameBuffer->LoadDataEndian(&uicombatObjectID, 8, 8);
  if (uicombatObjectID) {
    unsigned int uiobjectType = 0;
    apLoadGameBuffer->LoadDataEndian(&uiobjectType, 4, 4);
    pObject = QManager().GetObjectA(uicombatObjectID);
    if (!pObject) {
      pObject = CombatObjectFactory::CreateObject(uiobjectType);
      QManager().SetObject(uicombatObjectID, pObject);
    }
  }
  return static_cast<CombatObject *>(pObject);
}
}   // namespace ns_CombatObjectT_LoadPointer_CombatObject

// @f4 0x14108b720  game/ai/combat/CombatObject.cpp:111
namespace ns_CombatObjectT_LoadPointer_CombatSharedObject_CombatObjectSharedSaveLoadManager {
namespace BSCRC32 {
void GenerateCRC(unsigned int &uiCRC, unsigned int uiData, unsigned int uiSeed);
void GenerateCRC(unsigned int &uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};


class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
class BGSSaveFormBuffer;


class CombatObjectSaveLoadManager {
public:
  bool HasObject(unsigned __int64 auiID) const;
  CombatObjectBase *GetObjectA(unsigned __int64 auiID) const;
  void SetObject(unsigned __int64 auiID, CombatObjectBase *apObject);

  BSTHashMap<unsigned __int64, NiPointer<CombatObjectBase>, BSTDefaultScatterTable> kObjects;
};
// The thread's save/load manager (thread-local, .tls + 0x8e8).
extern __declspec(thread) CombatObjectSaveLoadManager *CombatObjectSaveLoadManager_pInstance;
template <class T> struct BSTSingletonSDM {};
class CombatObjectSharedSaveLoadManager : public BSTSingletonSDM<CombatObjectSharedSaveLoadManager>,
                                          public BSTSingletonSDMOpStaticBuffer<CombatObjectSharedSaveLoadManager>,
                                          public CombatObjectSaveLoadManager {};
// CombatObjectSharedSaveLoadManager::pInstanceS
extern CombatObjectSharedSaveLoadManager *BSTSingletonSDMBase_pinstanceS_CombatObjectSharedSaveLoadManager;
inline CombatObjectSaveLoadManager *QManager() { return BSTSingletonSDMBase_pinstanceS_CombatObjectSharedSaveLoadManager; }

template <class T> struct IBSTCreator {
  typedef T object_type;
  virtual ~IBSTCreator();
  virtual T *Create() const;
};


// BSTFactoryManager: a scatter table of creators by type id with inline storage for N entries.
template <class Key, class Creator, unsigned int N, template <class> class Singleton>
class BSTFactoryManager : public Singleton<BSTFactoryManager<Key, Creator, N, Singleton> > {
public:
  struct Entry {
    Key kKey;
    Creator *pCreator;
    Entry *pNext;
  };
  Entry *Find(const Key &kKey) const {
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, kKey, 0);
    Entry *pFound = 0;
    if (pEntries) {
      Entry *pEntry = &pEntries[uiHash & (uiCapacity - 1)];
      if (pEntry && pEntry->pNext) {
        do {
          if (pEntry->kKey == kKey) {
            pFound = pEntry;
            break;
          }
          pEntry = pEntry->pNext;
          if (!pEntry)
            break;
        } while (pEntry != pSentinel);
      }
    }
    return pFound;
  }
  static typename Creator::object_type *CreateObject(const Key &kKey) {
    typename Creator::object_type *pObject = 0;
    Entry *pEntry = BSTFactoryManager::QInstance().Find(kKey);
    if (pEntry && pEntry->pCreator)
      pObject = pEntry->pCreator->Create();
    return pObject;
  }

  void *pVTable;
  unsigned int uiPad08;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiGood;
  Entry *pSentinel;
  Entry kStorage[N];
  Entry *pEntries;
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<CombatObjectBase>, 512, BSTSingletonImplicit> CombatObjectFactory;

template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase {
public:
  static T *Load(LoadBuffer *apLoadGameBuffer);
  static T *LoadPointer(LoadBuffer *apLoadGameBuffer);
};
class CombatSharedObject
    : public CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

// src: PC_PDB_2019 0x14108b720
template <>
CombatSharedObject *CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer,
                                BGSLoadGameBuffer>::LoadPointer(BGSLoadGameBuffer *apLoadGameBuffer) {
  CombatObjectBase *pObject = 0;
  unsigned __int64 uicombatObjectID = 0;
  apLoadGameBuffer->LoadDataEndian(&uicombatObjectID, 8, 8);
  if (uicombatObjectID) {
    unsigned int uiobjectType = 0;
    apLoadGameBuffer->LoadDataEndian(&uiobjectType, 4, 4);
    pObject = QManager()->GetObjectA(uicombatObjectID);
    if (!pObject) {
      pObject = CombatObjectFactory::CreateObject(uiobjectType);
      QManager()->SetObject(uicombatObjectID, pObject);
    }
  }
  return static_cast<CombatSharedObject *>(pObject);
}
}   // namespace ns_CombatObjectT_LoadPointer_CombatSharedObject_CombatObjectSharedSaveLoadManager

// @f4 0x14108b860  bscore/BSTScatterTable.h:360
namespace ns_BSTScatterTableKernel_QContainsKey_CombatObjectBase {

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_QContainsKey_CombatObjectBase(HashTableHeader* table, HashEntry* apTable, unsigned int auiHashValue, const unsigned long long* aKey)
{
    HashEntry* found = 0;
    if (apTable) {
        HashEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_CombatObjectBase

// @f4 0x14108b8d0  bscore/BSTScatterTable.h:1138
namespace ns_BSTScatterTableBase_QContainsKeyImpl_CombatObjectBase {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);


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

// src: reasoned name (hash-table membership test)
bool ScatterTableContains(ScatterTable* table, const uint64_t& aKey)
{
    return table->find(aKey) ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_CombatObjectBase

// @f4 0x14108b9c0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_uint64_CombatObjectBase {

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_uint64_NiPointer_CombatObjectBase_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_uint64_CombatObjectBase(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_uint64_NiPointer_CombatObjectBase_BSTScatterTableHeapAllocator(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_uint64_CombatObjectBase

// @f4 0x14108bad0  game/ai/combat/CombatObject.cpp:40
namespace ns_CombatObjectT_Save_CombatFormObject {
class BGSSaveGameBuffer;

class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
    virtual void DeleteThis();
    virtual unsigned int GetObjectType();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

class CombatObjectSaveLoadManager {
public:
    CombatObjectBase* GetObjectA(unsigned __int64 auiObjectID) const;
    void SetObject(unsigned __int64 auiObjectID, CombatObjectBase* apObject);
};


class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    char* Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiAlignment, unsigned int auiUnk);

    template <class T>
    void SaveData(const T* apData, unsigned int auiSize, unsigned int auiUnk = 1) {
        if (auiSize == sizeof(T)) {
            T val = *apData;
            unsigned int newPos = iBufferPosition + auiSize;
            if (newPos > iBufferSize)
                ExpandBuffer(newPos);
            *(T*)(Buffer + iBufferPosition) = val;
            iBufferPosition = newPos;
        } else {
            SaveDataEndian(apData, auiSize, sizeof(T), auiUnk);
        }
    }

protected:
    void ExpandBuffer(unsigned int auiSize);
};

class BGSLoadFormBuffer;

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    char pad18[0x18];
};

template <class T1, class T2, class T3, class T4>
class CombatObjectT : public CombatObjectBase {
public:
    static void Save(T3* apSaveGameBuffer, T1* apCombatObject);
};

class CombatFormObject : public CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer> {
};

extern "C" {
    extern __declspec(thread) CombatObjectSaveLoadManager* CombatObjectSaveLoadManager_pInstance;
}

// src: PC_PDB_2019 0x14108bad0
template <>
void CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>::Save(
    BGSSaveFormBuffer* apSaveGameBuffer, CombatFormObject* apCombatObject)
{
    unsigned __int64 uicombatObjectID = (unsigned __int64)apCombatObject;
    if (apCombatObject != 0) {
        if (!CombatObjectSaveLoadManager_pInstance->GetObjectA(uicombatObjectID)) {
            uicombatObjectID |= 1;
            apSaveGameBuffer->SaveData(&uicombatObjectID, 8);
            unsigned int uiobjectType = apCombatObject->GetObjectType();
            apSaveGameBuffer->SaveData(&uiobjectType, 4);
            CombatObjectSaveLoadManager_pInstance->SetObject(uicombatObjectID & ~1ULL, apCombatObject);
            apCombatObject->SaveGame(apSaveGameBuffer);
            return;
        }
    }
    apSaveGameBuffer->SaveData(&uicombatObjectID, 8);
}
}   // namespace ns_CombatObjectT_Save_CombatFormObject

// @f4 0x14108bbf0  game/ai/combat/CombatObject.cpp:40
namespace ns_CombatObjectT_Save_CombatObject {
class BGSSaveGameBuffer;

class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
    virtual void DeleteThis();
    virtual unsigned int GetObjectType();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

class CombatObjectSaveLoadManager {
public:
    CombatObjectBase* GetObjectA(unsigned __int64 auiObjectID) const;
    void SetObject(unsigned __int64 auiObjectID, CombatObjectBase* apObject);
};


class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    char* Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiAlignment, unsigned int auiUnk);

    template <class T>
    void SaveData(const T* apData, unsigned int auiSize, unsigned int auiUnk = 1) {
        if (auiSize == sizeof(T)) {
            T val = *apData;
            unsigned int newPos = iBufferPosition + auiSize;
            if (newPos > iBufferSize)
                ExpandBuffer(newPos);
            *(T*)(Buffer + iBufferPosition) = val;
            iBufferPosition = newPos;
        } else {
            SaveDataEndian(apData, auiSize, sizeof(T), auiUnk);
        }
    }

protected:
    void ExpandBuffer(unsigned int auiSize);
};

class BGSLoadFormBuffer;

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    char pad18[0x18];
};

template <class T1, class T2, class T3, class T4>
class CombatObjectT : public CombatObjectBase {
public:
    static void Save(T3* apSaveGameBuffer, T1* apCombatObject);
};

class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
};

extern "C" {
    extern __declspec(thread) CombatObjectSaveLoadManager* CombatObjectSaveLoadManager_pInstance;
}

// src: PC_PDB_2019 0x14108bbf0
template <>
void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(
    BGSSaveGameBuffer* apSaveGameBuffer, CombatObject* apCombatObject)
{
    unsigned __int64 uicombatObjectID = (unsigned __int64)apCombatObject;
    if (apCombatObject != 0) {
        if (!CombatObjectSaveLoadManager_pInstance->GetObjectA(uicombatObjectID)) {
            uicombatObjectID |= 1;
            apSaveGameBuffer->SaveData(&uicombatObjectID, 8);
            unsigned int uiobjectType = apCombatObject->GetObjectType();
            apSaveGameBuffer->SaveData(&uiobjectType, 4);
            CombatObjectSaveLoadManager_pInstance->SetObject(uicombatObjectID & ~1ULL, apCombatObject);
            apCombatObject->SaveGame(apSaveGameBuffer);
            return;
        }
    }
    apSaveGameBuffer->SaveData(&uicombatObjectID, 8);
}
}   // namespace ns_CombatObjectT_Save_CombatObject

// @f4 0x14108bd10  game/ai/combat/CombatObject.cpp:40
namespace ns_CombatObjectT_Save_CombatSharedObject {
// src: PC_PDB_2019 (BGSSaveGameBuffer: the buffer at 0x08, its size at 0x10, the write position at 0x14)
class BGSSaveGameBuffer
{
public:
    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiCount, unsigned int auiElementSize);

    template <class T>
    void SaveData(const T& arValue)
    {
        if (sizeof(T) > 8)
        {
            SaveDataEndian(&arValue, sizeof(T), 1, sizeof(T));
            return;
        }
        const T kValue = arValue;
        const unsigned int uiNewPosition = iBufferPosition + sizeof(T);
        if (uiNewPosition > iBufferSize)
            ExpandBuffer(uiNewPosition);
        *reinterpret_cast<T*>(&Buffer[iBufferPosition]) = kValue;
        iBufferPosition = uiNewPosition;
    }

protected:
    void ExpandBuffer(unsigned int auiMinSize);

    void* pVTable;               // 0x00
    char* Buffer;                    // 0x08 (the save/load buffer)
    unsigned int iBufferSize;        // 0x10
    unsigned int iBufferPosition;    // 0x14
};

class BGSLoadGameBuffer;
class CombatObjectSharedSaveLoadManager;

// src: PC_PDB_2019 (CombatObjectBase: slot 2 gives the object's type, slot 3 saves it; names assumed)
class CombatObjectBase : public NiRefObject
{
public:
    virtual unsigned int GetObjectType() const = 0;
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) = 0;
};

class CombatSharedObject;

// src: PC_PDB_2019 (CombatObjectSaveLoadManager: saved objects by their id)
class CombatObjectSaveLoadManager
{
public:
    CombatObjectBase* GetObjectA(unsigned __int64 auiID) const;
    void SetObject(unsigned __int64 auiID, CombatObjectBase* apObject);

    char cData[0x40];
};

extern CombatObjectSharedSaveLoadManager* BSTSingletonSDMBase_pinstanceS_CombatObjectSharedSaveLoadManager;

// src: PC_PDB_2019 (the manager's first base: a polymorphic singleton; name assumed)
class CombatObjectSharedSingleton
{
public:
    virtual ~CombatObjectSharedSingleton();
};

// src: PC_PDB_2019 (CombatObjectSharedSaveLoadManager: the save/load manager after a singleton base)
class CombatObjectSharedSaveLoadManager : public CombatObjectSharedSingleton, public CombatObjectSaveLoadManager
{
public:
    static CombatObjectSharedSaveLoadManager* QInstance() { return BSTSingletonSDMBase_pinstanceS_CombatObjectSharedSaveLoadManager; }
};

// src: PC_PDB_2019 (CombatObjectT<Object, Manager, SaveBuffer, LoadBuffer>: a combat object saved through its manager)
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase
{
public:
    static void Save(SaveBuffer* apSaveGameBuffer, Object* apCombatObject);
};

// src: PC_PDB_2019 (CombatSharedObject)
class CombatSharedObject : public CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
};

// Saves an object's id; the first time it is seen, also its type and data (the id then carries bit 0).
// src: PC_PDB_2019 0x14108bd10
template <>
void CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(BGSSaveGameBuffer* apSaveGameBuffer, CombatSharedObject* apCombatObject)
{
    unsigned __int64 uicombatObjectID = reinterpret_cast<unsigned __int64>(apCombatObject);
    if (apCombatObject && !static_cast<CombatObjectSaveLoadManager*>(CombatObjectSharedSaveLoadManager::QInstance())->GetObjectA(uicombatObjectID))
    {
        uicombatObjectID |= 1;
        apSaveGameBuffer->SaveData(uicombatObjectID);
        const unsigned int uiobjectType = apCombatObject->GetObjectType();
        apSaveGameBuffer->SaveData(uiobjectType);
        static_cast<CombatObjectSaveLoadManager*>(CombatObjectSharedSaveLoadManager::QInstance())->SetObject(uicombatObjectID & ~1ull, apCombatObject);
        apCombatObject->SaveGame(apSaveGameBuffer);
    }
    else
    {
        apSaveGameBuffer->SaveData(uicombatObjectID);
    }
}
}   // namespace ns_CombatObjectT_Save_CombatSharedObject

// @f4 0x14108be40  game/ai/combat/CombatObject.cpp:20
// Does nothing (an empty override or callback).
void CombatObjectT_SaveGame_CombatFormObject()
{
}

// @f4 0x14108be50  game/ai/combat/CombatObject.cpp:20
// Does nothing (an empty override or callback).
void CombatObjectT_SaveGame_CombatObject()
{
}

// @f4 0x14108be60  game/ai/combat/CombatObject.cpp:20
// Does nothing (an empty override or callback).
void CombatObjectT_SaveGame_CombatSharedObject()
{
}

// @f4 0x14108be70  game/ai/combat/CombatObject.cpp:97
namespace ns_CombatObjectT_SavePointer_CombatFormObject {
// src: PC_PDB_2019 0x14108be70 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, template arguments, bases, slots, layouts, the save
// helpers' layering)

class BGSLoadFormBuffer;

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overloads used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for unsigned __int64 0x1400dc720 and for unsigned int 0x140043fe0, SaveSimpleData<unsigned __int64>
// 0x1400d0030 and <unsigned int> 0x140041a70)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned __int64* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned __int64))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned __int64), aiUnusuedMetaDataArg);
    }
    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 (the virtual destructor, DeleteThis, GetObjectType, SaveGame and LoadGame in slots 0 to 4; the
// size, 0x10)
class CombatObjectBase
{
public:
    virtual ~CombatObjectBase();
    virtual void DeleteThis();
    virtual unsigned int GetObjectType() const = 0;

private:
    uint8_t unknown008[0x8];
};

class CombatFormObject;
class CombatObjectSaveLoadManager;

template <class Object, class SaveLoadManager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

// src: PDB 1.10.155 (base, SaveGame and LoadGame, SavePointer)
template <>
class CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>
    : public CombatObjectBase
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const = 0;
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer) = 0;

    static void SavePointer(BGSSaveFormBuffer* apSaveGameBuffer, CombatFormObject* apCombatObject);
};

// src: PDB 1.10.155 (base)
class CombatFormObject
    : public CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>
{
};

// Saves the object as its id (its address), then, for an object, its type, so a load can find or build it. The
// metadata argument is unused by these writes and the game's code shows no value for it: written 0.
void CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>::SavePointer(
    BGSSaveFormBuffer* apSaveGameBuffer, CombatFormObject* apCombatObject)
{
    unsigned __int64 uicombatObjectID = reinterpret_cast<unsigned __int64>(apCombatObject);
    apSaveGameBuffer->SaveData(&uicombatObjectID, sizeof(uicombatObjectID), 0);
    if (uicombatObjectID != 0)
    {
        unsigned int uiobjectType = apCombatObject->GetObjectType();
        apSaveGameBuffer->SaveData(&uiobjectType, sizeof(uiobjectType), 0);
    }
}
}   // namespace ns_CombatObjectT_SavePointer_CombatFormObject

// @f4 0x14108bf00  game/ai/combat/CombatObject.cpp:97
namespace ns_CombatObjectT_SavePointer_CombatObject {
// src: PC_PDB_2019 0x14108bf00 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, template arguments, bases, slots, layouts, the save
// helpers' layering)

class BGSLoadGameBuffer;

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overloads used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for unsigned __int64 0x1400dc720 and for unsigned int 0x140043fe0, SaveSimpleData<unsigned __int64>
// 0x1400d0030 and <unsigned int> 0x140041a70)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned __int64* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned __int64))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned __int64), aiUnusuedMetaDataArg);
    }
    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (the virtual destructor, DeleteThis, GetObjectType, SaveGame and LoadGame in slots 0 to 4; the
// size, 0x10)
class CombatObjectBase
{
public:
    virtual ~CombatObjectBase();
    virtual void DeleteThis();
    virtual unsigned int GetObjectType() const = 0;

private:
    uint8_t unknown008[0x8];
};

class CombatObject;
class CombatObjectSaveLoadManager;

template <class Object, class SaveLoadManager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

// src: PDB 1.10.155 (base, SaveGame and LoadGame, SavePointer)
template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
    : public CombatObjectBase
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const = 0;
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) = 0;

    static void SavePointer(BGSSaveGameBuffer* apSaveGameBuffer, CombatObject* apCombatObject);
};

// src: PDB 1.10.155 (base)
class CombatObject
    : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
};

// Saves the object as its id (its address), then, for an object, its type, so a load can find or build it. The
// metadata argument is unused by these writes and the game's code shows no value for it: written 0.
void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::SavePointer(
    BGSSaveGameBuffer* apSaveGameBuffer, CombatObject* apCombatObject)
{
    unsigned __int64 uicombatObjectID = reinterpret_cast<unsigned __int64>(apCombatObject);
    apSaveGameBuffer->SaveData(&uicombatObjectID, sizeof(uicombatObjectID), 0);
    if (uicombatObjectID != 0)
    {
        unsigned int uiobjectType = apCombatObject->GetObjectType();
        apSaveGameBuffer->SaveData(&uiobjectType, sizeof(uiobjectType), 0);
    }
}
}   // namespace ns_CombatObjectT_SavePointer_CombatObject

// @f4 0x14108bf90  game/ai/combat/CombatObject.cpp:97
namespace ns_CombatObjectT_SavePointer_CombatSharedObject {
// src: PC_PDB_2019 0x14108bf90 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, template arguments, bases, slots, layouts, the save
// helpers' layering)

class BGSLoadGameBuffer;

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overloads used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for unsigned __int64 0x1400dc720 and for unsigned int 0x140043fe0, SaveSimpleData<unsigned __int64>
// 0x1400d0030 and <unsigned int> 0x140041a70)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned __int64* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned __int64))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned __int64), aiUnusuedMetaDataArg);
    }
    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (the virtual destructor, DeleteThis, GetObjectType, SaveGame and LoadGame in slots 0 to 4; the
// size, 0x10)
class CombatObjectBase
{
public:
    virtual ~CombatObjectBase();
    virtual void DeleteThis();
    virtual unsigned int GetObjectType() const = 0;

private:
    uint8_t unknown008[0x8];
};

class CombatSharedObject;
class CombatObjectSharedSaveLoadManager;

template <class Object, class SaveLoadManager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

// src: PDB 1.10.155 (base, SaveGame and LoadGame, SavePointer)
template <>
class CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
    : public CombatObjectBase
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const = 0;
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) = 0;

    static void SavePointer(BGSSaveGameBuffer* apSaveGameBuffer, CombatSharedObject* apCombatObject);
};

// src: PDB 1.10.155 (base)
class CombatSharedObject
    : public CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
};

// Saves the object as its id (its address), then, for an object, its type, so a load can find or build it. The
// metadata argument is unused by these writes and the game's code shows no value for it: written 0.
void CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::SavePointer(
    BGSSaveGameBuffer* apSaveGameBuffer, CombatSharedObject* apCombatObject)
{
    unsigned __int64 uicombatObjectID = reinterpret_cast<unsigned __int64>(apCombatObject);
    apSaveGameBuffer->SaveData(&uicombatObjectID, sizeof(uicombatObjectID), 0);
    if (uicombatObjectID != 0)
    {
        unsigned int uiobjectType = apCombatObject->GetObjectType();
        apSaveGameBuffer->SaveData(&uiobjectType, sizeof(uiobjectType), 0);
    }
}
}   // namespace ns_CombatObjectT_SavePointer_CombatSharedObject

// @f4 0x14108c030  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_uint64_NiPointer_CombatObjectBase_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_uint64_CombatObjectBase(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_uint64_NiPointer_CombatObjectBase_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint64_CombatObjectBase(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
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
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_uint64_NiPointer_CombatObjectBase_BSTScatterTableHeapAllocator

// @f4 0x14108c180  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint64_NiPointer_CombatObjectBase_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_uint64_NiPointer_CombatObjectBase_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_uint64_CombatObjectBase(HashMap* map);

void BSTScatterTableBase_SetAtImpl_uint64_NiPointer_CombatObjectBase_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_uint64_NiPointer_CombatObjectBase_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_uint64_CombatObjectBase(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint64_NiPointer_CombatObjectBase_BSTScatterTableHeapAllocator

// @f4 0x14108c210  game/ai/combat/CombatObject.h:79
namespace ns_CombatObjectSaveLoadManager_SetObject {
struct CombatObjectBase;
struct CombatObjectSaveLoadManager;
struct Object3;

struct CombatObjectBase
{
    virtual void vf0() throw();
    virtual void DeleteThis();
    int m_uiRefCount;
};

struct CombatObjectSaveLoadManager
{
    uint8_t pad0[0x8];
    unsigned char m8;
    void SetObject(void* apArg2, CombatObjectBase* apArg3);
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20;
};

unsigned char BSTScatterTableKernel_SetAt_uint64_NiPointer_CombatObjectBase_NoOpPreviousValueFunctor(Object3*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash_uint64_CombatObjectBase(Object3*);
void BSCRC32_GenerateCRC_uint64(void*, void*, int);

void CombatObjectSaveLoadManager::SetObject(void* auiCombatObjectID, CombatObjectBase* apArg3)
{
    void* tmp;
    int tmp2;
    int8_t tmp3;
    tmp = apArg3;
    if (0 != apArg3)
    {
        _InterlockedIncrement((long*)&apArg3->m_uiRefCount);
    }
    Object3* sub = (Object3*)&m8;
    BSCRC32_GenerateCRC_uint64(&tmp2, auiCombatObjectID, 0);
    int value2 = tmp2;
    if ((BSTScatterTableKernel_SetAt_uint64_NiPointer_CombatObjectBase_NoOpPreviousValueFunctor(sub, (&sub->m20)[0], tmp2, &auiCombatObjectID, &tmp, &tmp3)) == 0)
    {
        do
        {
            BSTScatterTableBase_Rehash_uint64_CombatObjectBase(sub);
        } while ((BSTScatterTableKernel_SetAt_uint64_NiPointer_CombatObjectBase_NoOpPreviousValueFunctor(sub, sub->m20, value2, &auiCombatObjectID, &tmp, &tmp3)) == 0);
    }
    if (0 != apArg3)
    {
        if (_InterlockedDecrement((long*)&apArg3->m_uiRefCount) == 0)
        {
            apArg3->DeleteThis();
        }
    }
}
}   // namespace ns_CombatObjectSaveLoadManager_SetObject
