// Functions of shared/misc/Workshop in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include <new>
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include <string.h>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTSetKeyValuePolicy.h"
#include "shared/SetForEachConstShimFunctor.h"

// @f4 0x140245490  shared/misc/Workshop.cpp:2302
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

// shared end-of-chain marker of the scatter tables
extern char BSTScatterTableKernel_deadbeef_PowerUtils_GridConnection[];

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return first; }
    V& GetValue() { return second; }
    void SetValue(const V& value) { second = value; }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        first = key;
        second = value;
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

// a set entry holds only the key
template <class K>
struct BSTScatterTableEntry<K, K, BSTSetKeyValuePolicy> {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return first; }
    K& GetValue() { return first; }
    void SetValue(const K&) {}
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const K&, BSTScatterTableEntry* nextEntry)
    {
        first = key;
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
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

    Entry* GetNewEntry(Entry* table)
    {
        Entry* found = 0;
        if (freeCount) {
            do {
                --lastFree;
                lastFree &= size - 1;
                Entry* entry = &table[lastFree];
                if (entry->IsEmpty())
                    found = entry;
            } while (!found);
            --freeCount;
        }
        return found;
    }

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x14022a800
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
                current->SetValue(value);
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

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    BSTScatterTableBase() : Kernel(BSTScatterTableKernel_deadbeef_PowerUtils_GridConnection) { this->entries = 0; }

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
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

template <class K, class V>
struct BSTDefaultScatterTable;

namespace PowerUtils {
struct CollectNodesLambda;
}

template <class K, template <class> class HashPolicy>
class BSTSet {
public:
    uint32_t size() const { return table.size - table.freeCount; }

    template <class F>
    void ForEach(const F& functor) const
    {
        SetForEachConstShimFunctor<F> shim(functor);
        table.BSTScatterTableBase_ForEachImpl_lambda_a291ff69(shim);
    }

    uint64_t unk00;
    struct Table : BSTScatterTableBase<BSTScatterTableTraits<K, K, BSTSetKeyValuePolicy, HashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, K, BSTSetKeyValuePolicy> >, 8> > {
        void BSTScatterTableBase_ForEachImpl_lambda_a291ff69(SetForEachConstShimFunctor<PowerUtils::CollectNodesLambda>& shim) const;
    } table;
};

template <class T>
class BSTArray<T, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray()
    {
        if (this->QBuffer()) {
            this->Deallocate();
            size = 0;
        }
    }

    uint32_t Find(const T& item) const
    {
        uint32_t count = this->size;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < count && index == 0xffffffff; ++i) {
            if (static_cast<const T*>(this->data)[i] == item)
                index = i;
        }
        return index;
    }

    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), this->QAllocSize(), sizeof(T));
        if (index != 0xffffffff)
            new (static_cast<T*>(this->data) + index) T(item);
        return index;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

namespace PowerUtils {

struct GridConnection {
    bool operator==(const GridConnection& other) const { return uiNode == other.uiNode && uiConnection == other.uiConnection; }

    unsigned int uiNode;
    unsigned int uiConnection;
};

struct GridSaveLoadData;
class PowerGrid;

// visits a node's connections and collects the nodes behind them
struct CollectNodesLambda {
    TESObjectREFR*& apNode;
    TESObjectREFR*& apEdgeNode0;
    TESObjectREFR*& apEdgeNode1;
    bool& bfoundNode1;
    const PowerGrid* pGrid;
    BSScrapArray<TESObjectREFR*>& arCollectedNodeA;
    bool& abStopOnNode1Add;
};

class PowerGrid {
public:
    typedef BSTSet<GridConnection, BSTScatterTableDefaultHashPolicy> AdjacencySet;

    bool NeedsSplitOnRemoval(TESObjectREFR* apNode, TESObjectREFR* apNode1, BSScrapArray<TESObjectREFR*>* apNodesAdjToAPostSplit) const;

private:
    bool CollectNodesExcludingEdge(TESObjectREFR* apNode, BSScrapArray<TESObjectREFR*>& arCollectedNodeA, TESObjectREFR* apEdgeNode0,
        TESObjectREFR* apEdgeNode1, bool abStopOnNode1Add) const
    {
        bool bfoundNode1 = false;
        if (arCollectedNodeA.Find(apNode) == 0xffffffff) {
            arCollectedNodeA.Add(apNode);
            bfoundNode1 = apNode == apEdgeNode1;
            if (!bfoundNode1 || !abStopOnNode1Add) {
                AdjacencySet* pset;
                const unsigned int uiID = apNode->iFormID;
                if (AdjacencyMap.GetAt(uiID, pset) && pset) {
                    CollectNodesLambda kCollect = { apNode, apEdgeNode0, apEdgeNode1, bfoundNode1, this, arCollectedNodeA, abStopOnNode1Add };
                    pset->ForEach(kCollect);
                }
            }
        }
        return bfoundNode1 && abStopOnNode1Add;
    }

public:
    BSTHashMap<unsigned int, AdjacencySet*, BSTDefaultScatterTable> AdjacencyMap;
    BSTArray<GridSaveLoadData, BSTArrayHeapAllocator> LoadGameDataA;
    unsigned int LoadElement;
    BSTArray<unsigned int, BSTArrayHeapAllocator> CurrentlyPoweredA;
    float fCapacity;
    float fLoad;
};

}

// src: PC_PDB_2019 0x140245490
// Removing the edge between two nodes splits the grid unless the far node can still be reached from the near one.
bool PowerUtils::PowerGrid::NeedsSplitOnRemoval(TESObjectREFR* apNode, TESObjectREFR* apNode1, BSScrapArray<TESObjectREFR*>* apNodesAdjToAPostSplit) const
{
    bool bResult = false;
    bool bleaf = false;
    AdjacencySet* pset0;
    AdjacencySet* pset1;
    const unsigned int uiID0 = apNode->iFormID;
    if (AdjacencyMap.GetAt(uiID0, pset0)) {
        const unsigned int uiID1 = apNode1->iFormID;
        if (AdjacencyMap.GetAt(uiID1, pset1)) {
            if ((pset0 && pset0->size() == 1) || (pset1 && pset1->size() == 1))
                bleaf = true;
        }
    }
    if (!bleaf) {
        BSScrapArray<TESObjectREFR*> checkedNodesFrom0;
        bResult = !CollectNodesExcludingEdge(apNode, apNodesAdjToAPostSplit ? *apNodesAdjToAPostSplit : checkedNodesFrom0, apNode, apNode1, true);
    }
    return bResult;
}
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
