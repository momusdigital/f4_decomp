#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"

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

// Only the array member is used here; its element type is not known.
class CombatTargetReservation
{
public:
    uint64_t uiUnknown00;                                     // meaning unknown
    BSTArray<uint64_t, BSTArrayHeapAllocator> UnknownArray;   // guess: element type and name unknown
};

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };   // enumerator names are guesses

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

// src: PC_PDB_2019 0x141098380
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

typedef BSTScatterTableEntry<unsigned int, CombatTargetReservation*, BSTScatterTableDefaultKVStorage> ReservationEntry;
typedef BSTScatterTableTraits<unsigned int, CombatTargetReservation*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<ReservationEntry>, 8> ReservationTraits;
template void BSTScatterTableBase<ReservationTraits>::KillTable<BSContainer::HashMapDeleter<unsigned int, CombatTargetReservation*> >(
    BSContainer::HashMapDeleter<unsigned int, CombatTargetReservation*>&, bool);
