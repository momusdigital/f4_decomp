#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "types/ScrapHeap.h"


extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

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
    typedef V ValueType;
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

void BSTScatterTableKernel_NoOpFunctor_ushort_uint_BSTScatterTableScrapAllocator(void* apEntry, void* apValue);

template <class E>
class BSTScatterTableScrapAllocator {
public:
    ScrapHeap* scrapHeap;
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
        if (entry) {
            value = entry->second;
            return true;
        }
        return false;
    }

    Entry* GetNewEntry(Entry* table)
    {
        Entry* entry = 0;
        if (freeCount) {
            do {
                lastFree = (lastFree - 1) & (size - 1);
                Entry* candidate = table + lastFree;
                if (candidate->IsEmpty())
                    entry = candidate;
            } while (!entry);
            --freeCount;
        }
        return entry;
    }

    void InsertEntry(Entry* table, unsigned int hash, Entry* source);

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1424bcca0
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

        Entry* fresh = GetNewEntry(table);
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

template <class E>
class BSTScatterTableIterator {
public:
    BSTScatterTableIterator() : entry(0), last(0) {}
    BSTScatterTableIterator(E* apTable, uint32_t size) : entry(0), last(0)
    {
        if (apTable) {
            entry = apTable;
            last = apTable + size;
            Skip();
        }
    }
    explicit BSTScatterTableIterator(E* apEnd) : entry(apEnd), last(apEnd) {}

    bool IsValid() const { return entry >= last || !entry->IsEmpty(); }
    void Skip()
    {
        while (!IsValid())
            ++entry;
    }

    BSTScatterTableIterator& operator++()
    {
        do {
            ++entry;
        } while (entry < last && entry->IsEmpty());
        return *this;
    }
    bool operator!=(const BSTScatterTableIterator& other) const { return entry != other.entry; }
    E* operator->() const { return entry; }

    E* entry;
    E* last;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef BSTScatterTableIterator<typename Kernel::Entry> iterator;

    iterator begin() const { return iterator(this->entries, this->size); }
    iterator end() const { return iterator(this->entries ? this->entries + this->size : 0); }

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

protected:
    BSTScatterTableBase(unsigned int initialSize);
    ~BSTScatterTableBase();

private:
    void Rehash();
    static bool bFreeOnClear() { return true; }
    void DestroyEntry(typename Kernel::Entry* entry) { BSTScatterTableKernel_NoOpFunctor_ushort_uint_BSTScatterTableScrapAllocator(entry, &entry->second); }
};


template <class Traits>
void BSTScatterTableKernel<Traits>::InsertEntry(Entry* table, unsigned int hash, Entry* source)
{
    Entry* entry = GetEntry(table, hash);
    if (entry->IsEmpty()) {
        entry->Construct(source->first, source->second, sentinel);
        --freeCount;
        return;
    }
    Entry* fresh = GetNewEntry(table);
    Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
    if (entry == home) {
        fresh->Construct(source->first, source->second, entry->GetNext());
        entry->SetNext(fresh);
    } else {
        while (home->GetNext() != entry)
            home = home->GetNext();
        fresh->Relocate(*entry);
        home->SetNext(fresh);
        entry->Construct(source->first, source->second, sentinel);
    }
}

extern char BSTScatterTableKernel_deadbeef_ushort_uint_BSTScatterTableScrapAllocator;

template <class Traits>
BSTScatterTableBase<Traits>::BSTScatterTableBase(unsigned int initialSize)
{
    unsigned int newSize = 0;
    if (initialSize) {
        newSize = 1;
        unsigned int bits = 32;
        while (newSize < initialSize && bits--)
            newSize += newSize;
    }
    this->size = newSize;
    this->freeCount = newSize;
    this->sentinel = reinterpret_cast<typename Kernel::Entry*>(&BSTScatterTableKernel_deadbeef_ushort_uint_BSTScatterTableScrapAllocator);
    this->lastFree = newSize;
    this->scrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
    this->entries = initialSize ? static_cast<typename Kernel::Entry*>(this->scrapHeap->Allocate(static_cast<size_t>(this->size) << 4, 16)) : 0;
    if (initialSize && this->entries) {
        typename Kernel::Entry* entry = this->entries;
        for (unsigned int count = this->size; count; --count, ++entry)
            entry->next = 0;
    }
}

template <class Traits>
BSTScatterTableBase<Traits>::~BSTScatterTableBase()
{
    if (this->entries) {
        typename Kernel::Entry* entry = this->entries;
        for (unsigned int count = this->size; count; ++entry) {
            --count;
            if (!entry->IsEmpty()) {
                DestroyEntry(entry);
                entry->SetNext(0);
            }
        }
        if (bFreeOnClear()) {
            this->scrapHeap->Deallocate(this->entries);
            this->entries = 0;
            this->size = 0;
            this->freeCount = 0;
        } else {
            this->freeCount = this->size;
        }
    } else {
        this->size = 0;
        this->freeCount = 0;
    }
    this->lastFree = 0;
}

template <class Traits>
void BSTScatterTableBase<Traits>::Rehash()
{
    unsigned int oldSize = this->size;
    typename Kernel::Entry* oldEntries = this->entries;
    unsigned int newSize = oldSize ? oldSize + oldSize : 8;
    typename Kernel::Entry* newEntries = static_cast<typename Kernel::Entry*>(this->scrapHeap->Allocate(static_cast<size_t>(newSize) << 4, 16));
    this->size = newSize;
    this->freeCount = newSize;
    this->entries = newEntries;
    this->lastFree = newSize;
    if (newEntries) {
        for (unsigned int count = newSize; count; --count, ++newEntries)
            newEntries->next = 0;
    }
    if (oldEntries) {
        typename Kernel::Entry* entry = oldEntries;
        for (unsigned int count = oldSize; count; ++entry) {
            --count;
            if (entry->next)
                this->InsertEntry(this->entries, Traits::Hasher::Hash(entry->first), entry);
        }
        this->scrapHeap->Deallocate(oldEntries);
    }
}

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<K, V, Storage, HashPolicy, Allocator, MinSize> > {
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, Storage, HashPolicy, Allocator, MinSize> > Base;
    BSTScatterTable(unsigned int initialSize) : Base(initialSize) {}
    ~BSTScatterTable() {}
};

template <class K, class V>
struct BSTScrapScatterTable {
    typedef BSTScatterTable<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> Type;
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    typedef typename Table<K, V>::Type TableType;
    typedef typename TableType::iterator iterator;

    BSTHashMap(unsigned int initialSize) : table(initialSize) {}
    ~BSTHashMap() {}

    iterator begin() const { return table.begin(); }
    iterator end() const { return table.end(); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }

    uint64_t unk00;
    TableType table;
};

class BSIntrusiveRefCounted {
public:
    long IncRef() { return _InterlockedIncrement(&refCount); }
    long DecRef() { return _InterlockedDecrement(&refCount); }

    volatile long refCount;
};

class BSPathingDoor : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingDoor() {}
    virtual void GetType() = 0;
    virtual unsigned int GetDoorID() const = 0;
};

template <class T>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object && object->DecRef() == 0)
            delete object;
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

struct BSNavmeshClosedDoorInfo {
    BSTSmartPointer<BSPathingDoor> spDoor;
    uint16_t usTriangleIndex;
    uint16_t unk0A;
    uint32_t unk0C;
};

struct BSNavmeshTriangle {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t TriangleFlags;
    uint8_t flags;
    uint8_t unk15;
    uint16_t unk16;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
    const T& operator[](uint32_t index) const { return this->data[index]; }

    void RemoveFast(uint32_t index, uint32_t count = 1)
    {
        uint32_t moveCount = count;
        uint32_t remaining = size - index - count;
        if (remaining < moveCount)
            moveCount = remaining;
        for (uint32_t i = 0; i < count; ++i)
            static_cast<T*>(this->data)[index + i].~T();
        MoveItems(this->data, index, size - moveCount, moveCount, sizeof(T));
        size -= count;
    }
};

class BSNavmesh {
public:
    bool RemoveClosedDoor(unsigned int aiDoorID);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t Vertices_pBuffer;
    uint64_t unk18;
    uint64_t unk20;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
    uint64_t ExtraEdgeInfo_pBuffer;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t DoorPortals_pBuffer;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator> ClosedDoors;
};

// src: PC_PDB_2019 0x1424b68f0
bool BSNavmesh::RemoveClosedDoor(unsigned int aiDoorID)
{
    AutoMemContext memContext(0x48);
    BSTHashMap<unsigned short, unsigned int, BSTScrapScatterTable> triangleDoorCountM(ClosedDoors.size);

    for (uint32_t i = 0; i < ClosedDoors.size; ++i) {
        uint16_t ustriangleIndex = ClosedDoors[i].usTriangleIndex;
        uint32_t idoorCount = 0;
        triangleDoorCountM.GetAt(ustriangleIndex, idoorCount);
        if (ClosedDoors[i].spDoor->GetDoorID() != aiDoorID) {
            ++idoorCount;
        } else {
            ClosedDoors.RemoveFast(i);
            --i;
        }
        triangleDoorCountM.SetAt(ustriangleIndex, idoorCount);
    }

    for (BSTHashMap<unsigned short, unsigned int, BSTScrapScatterTable>::iterator it = triangleDoorCountM.begin();
         it != triangleDoorCountM.end(); ++it) {
        uint16_t ustriangleIndex = 0xFFFF;
        uint32_t idoorCount = 0;
        if (it.entry) {
            ustriangleIndex = it->first;
            idoorCount = it->second;
        }
        if (idoorCount == 0 && ustriangleIndex < Triangles.size) {
            Triangles[ustriangleIndex].flags &= ~8;
        }
    }

    return true;
}

