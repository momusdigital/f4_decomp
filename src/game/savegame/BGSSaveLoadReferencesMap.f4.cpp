// Functions of game/savegame/BGSSaveLoadReferencesMap in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include <cstdint>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTScatterTableEntry.h"
#include "BSTArray_inst.h"

// @f4 0x140cfc9f0  game/savegame/BGSSaveLoadReferencesMap.cpp:37
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSCellNumericIDArrayMap_AddReference {
#define BSTARRAY_SPECIAL_MEMBERS

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}

    static void* operator new(size_t, void* memory) { return memory; }
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (index != 0xffffffff)
            new (static_cast<T*>(this->data) + index) T(item);
        return index;
    }
};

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
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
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

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140cfdbd0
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

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

typedef BSTArray<unsigned int, BSTArrayHeapAllocator> NumericIDArray;

class BGSCellNumericIDArrayMap : public BSTHashMap<unsigned int, NumericIDArray*, BSTDefaultScatterTable> {
public:
    void AddReference(unsigned int aiCellID, unsigned int aiReferenceID);
};

// src: PC_PDB_2019 0x140cfc9f0
void BGSCellNumericIDArrayMap::AddReference(unsigned int aiCellID, unsigned int aiReferenceID)
{
    NumericIDArray* pnumericIDArray;
    if (!GetAt(aiCellID, pnumericIDArray)) {
        pnumericIDArray = new NumericIDArray;
        table.SetAt(aiCellID, pnumericIDArray);
    }
    pnumericIDArray->Add(aiReferenceID);
}
}   // namespace ns_BGSCellNumericIDArrayMap_AddReference
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140cfcd00  game/savegame/BGSSaveLoadReferencesMap.cpp:71
namespace ns_BGSSaveLoadReferencesMap_dtor {
template <class T>
struct BSTScatterTableDefaultHashPolicy
{
};


template <class K, class V, class KVStorage, class HashPolicy, class Allocator, int Size>
struct BSTScatterTableTraits
{
};

template <class Traits>
class BSTScatterTableBase
{
protected:
    ~BSTScatterTableBase();

public:
    unsigned char m_data[40];               // +0x00
};

template <class Traits>
class BSTScatterTable : public BSTScatterTableBase<Traits>
{
};

template <class Traits>
class BSTHashMap
{
public:
    unsigned __int64 m_uiPad;               // +0x00
    BSTScatterTable<Traits> m_table;        // +0x08
};

class BGSCellNumericIDArrayMap;


typedef BSTScatterTableTraits<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage> >,
    8> UIntUIntTraits;

typedef BSTScatterTableTraits<unsigned int, BGSCellNumericIDArrayMap*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCellNumericIDArrayMap*, BSTScatterTableDefaultKVStorage> >,
    8> UIntCellTraits;

typedef BSTScatterTableTraits<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage> >,
    8> UIntArrayTraits;

class BGSCellNumericIDArrayMap
{
public:
    void Clear();                           // 0x140cfc910
    ~BGSCellNumericIDArrayMap() { Clear(); }

    unsigned __int64 m_uiPad;               // +0x00
    BSTScatterTable<UIntArrayTraits> m_table; // +0x08
};

class BGSSaveLoadReferencesMap
{
public:
    void Clear();                           // 0x140cfcd50
    ~BGSSaveLoadReferencesMap();

    BSTHashMap<UIntUIntTraits> MovedReferencesMap;              // +0x00
    BGSCellNumericIDArrayMap InteriorReferencesMap;             // +0x30
    BSTHashMap<UIntCellTraits> WorldspaceReferencesMap;         // +0x60
    BSSpinLock Lock;                                            // +0x90
};

// src: PC_PDB_2019 0x140cfcd00
BGSSaveLoadReferencesMap::~BGSSaveLoadReferencesMap()
{
    Clear();
}
}   // namespace ns_BGSSaveLoadReferencesMap_dtor

// @f4 0x140cfce60  game/savegame/BGSSaveLoadReferencesMap.cpp:87
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSSaveLoadReferencesMap_AddReference_NiPoint3 {
#define BSTARRAY_SPECIAL_MEMBERS

extern char BSTScatterTableKernel_deadbeef_uint_BSTArray[];

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}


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
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    BSTScatterTableHeapAllocator() {}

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

    BSTScatterTableKernel(Entry* marker) : size(0), freeCount(0), lastFree(0), sentinel(marker) {}

    bool IsValid(const Entry* entry) const { return entry && entry != sentinel; }


    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140cfdd40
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

    BSTScatterTableBase() : BSTScatterTableKernel<Traits>(reinterpret_cast<typename Kernel::Entry*>(BSTScatterTableKernel_deadbeef_uint_BSTArray)) { this->entries = 0; }

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class TESWorldSpace {
public:
    static int GetKeyForWorldCoord(const NiPoint3& arLocation);
};

class BGSCellNumericIDArrayMap : public BSTHashMap<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*, BSTDefaultScatterTable> {
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    void AddReference(unsigned int aiCellID, unsigned int aiReferenceID);
};

class BGSSaveLoadReferencesMap {
public:
    void AddReference(unsigned int aiWorldSpaceID, unsigned int aiReferenceID, const NiPoint3& arReferenceLocation);

    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> MovedReferencesMap;
    BGSCellNumericIDArrayMap InteriorReferencesMap;
    BSTHashMap<unsigned int, BGSCellNumericIDArrayMap*, BSTDefaultScatterTable> WorldspaceReferencesMap;
    BSSpinLock Lock;
};

// src: PC_PDB_2019 0x140cfce60
void BGSSaveLoadReferencesMap::AddReference(unsigned int aiWorldSpaceID, unsigned int aiReferenceID, const NiPoint3& arReferenceLocation)
{
    BSAutoLock<BSSpinLock> lock(Lock);

    BGSCellNumericIDArrayMap* pcellNumericIDArrayMap;
    if (!WorldspaceReferencesMap.GetAt(aiWorldSpaceID, pcellNumericIDArrayMap)) {
        pcellNumericIDArrayMap = new BGSCellNumericIDArrayMap;
        WorldspaceReferencesMap.table.SetAt(aiWorldSpaceID, pcellNumericIDArrayMap);
    }
    pcellNumericIDArrayMap->AddReference(TESWorldSpace::GetKeyForWorldCoord(arReferenceLocation), aiReferenceID);
}
}   // namespace ns_BGSSaveLoadReferencesMap_AddReference_NiPoint3
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140cfd030  game/savegame/BGSSaveLoadReferencesMap.cpp:107
namespace ns_BGSSaveLoadReferencesMap_RemoveReference_NiPoint3 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& a_crc, uint32_t a_data, uint32_t a_seed);
}

class TESWorldSpace {
public:
    static int32_t GetKeyForWorldCoord(const NiPoint3& a_coord);
};

class BGSCellNumericIDArrayMap {
public:
    void RemoveReference(uint32_t a_key, uint32_t a_refId);
};

struct CellMapEntry {
    uint32_t key;
    uint32_t pad04;
    BGSCellNumericIDArrayMap* value;
    CellMapEntry* next;
};

struct CellMapTable {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t m_size;
    uint64_t unk10;
    CellMapEntry* m_sentinel;
    uint64_t unk20;
    CellMapEntry* m_entries;

    bool Find(uint32_t a_key, BGSCellNumericIDArrayMap*& a_out) const {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, a_key, 0);
        CellMapEntry* entries = m_entries;
        CellMapEntry* found = 0;
        if (entries) {
            CellMapEntry* entry = &entries[hash & (m_size - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == a_key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        bool ok = (found != 0);
        if (ok) {
            a_out = found->value;
        }
        return ok;
    }
};

class Target {
public:
    uint64_t unk00[12];
    CellMapTable m_table;
    BSSpinLock m_lock;

    void Remove(uint32_t a_key, uint32_t a_refId, const NiPoint3& a_coord);
};

void Target::Remove(uint32_t aiWorldSpaceID, uint32_t aiReferenceID, const NiPoint3& arReferenceLocation) {
    LockGuard guard(&m_lock);
    BGSCellNumericIDArrayMap* map;
    if (m_table.Find(aiWorldSpaceID, map)) {
        map->RemoveReference(TESWorldSpace::GetKeyForWorldCoord(arReferenceLocation), aiReferenceID);
    }
}
}   // namespace ns_BGSSaveLoadReferencesMap_RemoveReference_NiPoint3
