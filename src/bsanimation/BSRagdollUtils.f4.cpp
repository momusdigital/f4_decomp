// Functions of bsanimation/BSRagdollUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <string.h>
#include <new>

// @f4 0x141734b50  bsanimation/BSRagdollUtils.cpp:42
namespace ns_hkbnpSerializedRagdollInterface_getSkeleton {
// src: PC_PDB_2019 0x141734b50
// hkbnpSerializedRagdollInterface::getSkeleton

class hkaSkeleton : public hkReferencedObject
{
public:
    hkaSkeleton() {}
};

class hknpRagdollData
{
private:
    unsigned char m_reserved[0x78]; // 0x00

public:
    hkRefPtr<hkaSkeleton> m_skeleton; // 0x78
};

class hkbRagdollInterface
{
public:
    virtual ~hkbRagdollInterface() {}
    virtual void slot1() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThisReferencedObject() = 0;
    virtual void isInWorld() = 0;
    virtual void clone() = 0;
    virtual void scaleBy() = 0;
    virtual void getRigidBodyOfBone() = 0;
    virtual void getConstraintOfBone() = 0;
    virtual void updateConstraints() = 0;

private:
    void* m_unused; // 0x08
};

class hkbnpSerializedRagdollInterface : public hkbRagdollInterface
{
public:
    virtual hkaSkeleton const* getSkeleton() const;

private:
    hknpRagdollData* pRagdollData; // 0x10
};

hkaSkeleton const* hkbnpSerializedRagdollInterface::getSkeleton() const
{
    return pRagdollData ? hkRefPtr<hkaSkeleton>(pRagdollData->m_skeleton) : hkRefPtr<hkaSkeleton>();
}
}   // namespace ns_hkbnpSerializedRagdollInterface_getSkeleton

// @f4 0x141734d90  bsanimation/BSRagdollUtils.cpp:64
namespace ns_hkbnpRagdollSkeletonRemapData_ctor {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;


struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, static_cast<unsigned short>(key), 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class E>
class BSTScatterTableScrapAllocator {
public:
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }
    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1417351e0
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Kernel::Entry Entry;

    struct const_iterator {
        const Entry* entry;
        const Entry* last;

        const_iterator() : entry(0), last(0) {}
        const_iterator(const Entry* e, const Entry* l) : entry(e), last(l) {}
        const_iterator(const Entry* table, uint32_t count) : entry(0), last(0)
        {
            if (table) {
                entry = table;
                last = table + count;
                while (!IsValid())
                    ++entry;
            }
        }
        bool IsValid() const { return entry >= last || entry->next != 0; }
        bool operator!=(const const_iterator& other) const { return entry != other.entry; }
        const_iterator& operator++()
        {
            do {
                ++entry;
            } while (entry < last && !entry->next);
            return *this;
        }
        const Entry* operator->() const { return entry; }
        const Entry& operator*() const { return *entry; }
    };

    const_iterator begin() const { return const_iterator(this->entries, this->size); }
    const_iterator end() const { return const_iterator(this->entries ? this->entries + this->size : (const Entry*)0, (const Entry*)0); }

    uint32_t GetSize() const { return this->size - this->freeCount; }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

protected:
    BSTScatterTableBase(unsigned int auiSize);

private:
    void Rehash();
};

template <class K, class V>
struct BSTDefaultScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > {
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > Base;
    BSTDefaultScatterTable(unsigned int auiSize) : Base(auiSize) {}
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    BSTHashMap(unsigned int auiSize) : table(auiSize) {}
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }

    uint64_t unk00;
    Table<K, V> table;
};

template <class K, class V>
class BSTScrapHashMap {
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > Table;
    typedef typename Table::const_iterator const_iterator;

    uint32_t GetSize() const { return table.GetSize(); }
    const_iterator begin() const { return table.begin(); }
    const_iterator end() const { return table.end(); }

    uint64_t unk00;
    Table table;
};

class hkbnpRagdollSkeletonRemapData : public hkReferencedObject {
public:
    hkbnpRagdollSkeletonRemapData(const BSTScrapHashMap<short, short>& arRagdollBoneMap);

    BSTHashMap<short, short, BSTDefaultScatterTable> RagdollSkeletonRemapper;
};

// src: PC_PDB_2019 0x141734d90
hkbnpRagdollSkeletonRemapData::hkbnpRagdollSkeletonRemapData(const BSTScrapHashMap<short, short>& arRagdollBoneMap)
    : RagdollSkeletonRemapper(arRagdollBoneMap.GetSize())
{
    for (BSTScrapHashMap<short, short>::const_iterator it = arRagdollBoneMap.begin(), end = arRagdollBoneMap.end(); it != end; ++it) {
        short val = it->second;
        short key = it->first;
        RagdollSkeletonRemapper.SetAt(key, val);
    }
}
}   // namespace ns_hkbnpRagdollSkeletonRemapData_ctor

// @f4 0x1417351e0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_short_NoOpPreviousValueFunctor {
struct ScatterEntry {
    int16_t key;
    int16_t value;
    ScatterEntry* next;

    ScatterEntry(const int16_t& newKey, const int16_t& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_short_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const int16_t* key, const int16_t* value);
};

// src: PC_PDB_2019 0x1417351e0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const int16_t* aKey, const int16_t* aValue) {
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
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_short_BSTScatterTableHeapAllocator(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, (uint16_t)entry->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_short_NoOpPreviousValueFunctor
