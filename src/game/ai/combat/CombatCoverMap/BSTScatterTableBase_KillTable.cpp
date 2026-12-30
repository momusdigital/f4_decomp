#include "f4_common.h"
#include "NiPoint3.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "types/BSNavmeshEdgeHandle.h"
#include "types/CombatCoverEdge.h"

extern char MemoryManager_Instance_cbuffer[];          // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

inline void __cdecl operator delete(void* apMemory)
{
    MemoryManager::GetSingleton().Deallocate(apMemory, false);
}

// The engine's array template, cut down to what this function uses.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->data)
        {
            this->Deallocate();
            size = 0;
        }
    }
};




class CombatCoverLocation;

class CombatCoverSegment
{
public:
    CombatCoverLocation* pCoverLocation;
    float fStart;
    float fEnd;
};

class CombatCoverReservation
{
public:
    CombatCoverEdge CoverEdge;
    BSTArray<CombatCoverSegment, BSTArrayHeapAllocator> SegmentArray;
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop,       // guess: the names are not known; the deleter's own copy returns 1
        kContinue
    };

    template <class K, class V>
    class HashMapDeleter
    {
    public:
        ForEachResult operator()(const K&, V aValue)
        {
            delete aValue;
            return kContinue;
        }
    };
}


template <class K, class V, class S>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class K> struct BSTScatterTableDefaultHashPolicy {};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    void Deallocate(Entry* apMemory) const
    {
        MemoryManager::GetSingleton().Deallocate(apMemory, false);
    }
};

template <class K, class V, class S, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    unsigned int uiSize;                       // +04
    unsigned int uiFree;                       // +08
    unsigned int uiLastFree;                   // +0C
    typename Traits::entry_type* pTerminator;  // +10
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
    typename Traits::entry_type* pTable;      // +20

    template <class Functor> void KillTable(Functor& aFunctor, bool abFreeMemory);
};

// src: PC_PDB_2019 0x1410062a0
template <class Traits>
template <class Functor>
void BSTScatterTableBase<Traits>::KillTable(Functor& aFunctor, bool abFreeMemory)
{
    typename Traits::entry_type* entry = pTable;
    if (entry)
    {
        unsigned int remaining = this->uiSize;
        while (remaining--)
        {
            if (entry->pNext)
            {
                aFunctor(entry->key, entry->value);
                entry->pNext = 0;
            }
            ++entry;
        }
        if (abFreeMemory)
        {
            this->Deallocate(pTable);
            this->uiSize = 0;
            pTable = 0;
        }
    }
    else
        this->uiSize = 0;
    this->uiFree = this->uiSize;
    this->uiLastFree = this->uiSize;
}

typedef BSTScatterTableEntry<unsigned int, CombatCoverReservation*, BSTScatterTableDefaultKVStorage> CoverEntry;
typedef BSTScatterTableTraits<unsigned int, CombatCoverReservation*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<CoverEntry>, 8> CoverTraits;
template void BSTScatterTableBase<CoverTraits>::KillTable<BSContainer::HashMapDeleter<unsigned int, CombatCoverReservation*> >(
    BSContainer::HashMapDeleter<unsigned int, CombatCoverReservation*>&, bool);
