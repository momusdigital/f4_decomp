#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray();
};


// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator {
    void Deallocate(Entry* block) { MemoryManager::Instance().Deallocate(block, false); }

    uint64_t unk00;
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t ChunkSize>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
};

// src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

protected:
    ~BSTScatterTableBase();

private:
    template <class Functor>
    void KillTable(Functor& functor, bool freeEntries);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    entry_type* sentinel;
    typename Traits::allocator_type allocator;
    entry_type* entries;
};

// A hash map built on BSTScatterTableBase.  src: PC_PDB_2019 (class name)
template <class Key, class Value>
class BSTHashMap : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<Key>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {
};

// Reference-count policy of BSTSmartPointer.  src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (object->DecRef() == 0) {
            delete object;
        }
    }
};

// A reference-counted pointer.  src: PC_PDB_2019
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        T* held = object;
        if (held) {
            RefCountPolicy::Release(held);
        }
    }

    T* object;
};

// An object holding its own reference count.  src: PC_PDB_2019
class BSIntrusiveRefCounted {
public:
    uint32_t DecRef() { return _InterlockedDecrement(&refCount); }

    long refCount;
};

namespace GameScript {

// A script suspended until something happens.  src: PC_PDB_2019 (class name)
struct SuspendedScript;

namespace {

// The scripts waiting on one quest stage item.  src: PC_PDB_2019 (class name)
class WaitingOnQuestStageItemScripts : public BSIntrusiveRefCounted {
public:
    void operator delete(void* block) { MemoryManager::Instance().Deallocate(block, false); }

    BSTArray<SuspendedScript, BSTArrayHeapAllocator> scripts; // src: reasoned name
    uint64_t unk20;                                           // src: reasoned name
    BSTHashMap<uint32_t, bool> unk28;                          // src: reasoned name
};

}
}

typedef BSTSmartPointer<GameScript::WaitingOnQuestStageItemScripts> ItemScriptsPointer;
typedef BSTScatterTableEntry<uint32_t, ItemScriptsPointer, BSTScatterTableDefaultKVStorage> ItemScriptsEntry;
typedef BSTScatterTableTraits<uint32_t, ItemScriptsPointer, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<uint32_t>, BSTScatterTableHeapAllocator<ItemScriptsEntry>, 8> ItemScriptsTraits;

// Hands every used entry to the functor, destroys it and optionally frees the entry block.
// src: reasoned name (KillTable as in its PC_PDB_2019 twin 0x14134e2d0)
template <class Traits>
template <class Functor>
void BSTScatterTableBase<Traits>::KillTable(Functor& aFunctor, bool abFreeMemory)
{
    if (entries) {
        entry_type* entry = entries;
        uint32_t count = capacity;
        while (count) {
            --count;
            if (entry->next) {
                aFunctor(entry->key, entry->value);
                entry->next = 0;
                entry->~entry_type();
            }
            ++entry;
        }
        if (abFreeMemory) {
            allocator.Deallocate(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    lastFree = capacity;
}

template void BSTScatterTableBase<ItemScriptsTraits>::KillTable(
    void (&functor)(const uint32_t&, const ItemScriptsPointer&), bool freeEntries);

