#include "f4_common.h"
#include "Setting.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableBase.h"
#include "types/ScrapHeap.h"

// Files the thread's allocations under a memory context for its scope.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

extern const char BSTScatterTableKernel_deadbeef_SimpleValue[];   // the scatter tables' end-of-chain sentinel

template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize> struct BSTScatterTableTraits;

// src: PC_PDB_2019 (BSTScatterTableScrapAllocator<Entry>: the thread's scrap heap, then the entries)
template <class Entry>
class BSTScatterTableScrapAllocator
{
public:
    BSTScatterTableScrapAllocator() : pHeap(MemoryManager::Instance().GetThreadScrapHeap()), pEntries(0) {}

    ScrapHeap* pHeap;   // 0x00
    Entry* pEntries;    // 0x08
};


template <class Key, class Value> class BSTScrapHashMap;

// src: PC_PDB_2019 (BSTScatterTableBase over its traits)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
class BSTScatterTableBase<BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, MinSize> >
{
    template <class K, class V> friend class BSTScrapHashMap;

protected:
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;

    BSTScatterTableBase() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(reinterpret_cast<const entry_type*>(BSTScatterTableKernel_deadbeef_SimpleValue)) {}
    ~BSTScatterTableBase();

    unsigned int uiPad00;          // 0x00
    unsigned int uiCapacity;       // 0x04
    unsigned int uiFree;           // 0x08
    unsigned int uiGood;           // 0x0c
    const entry_type* pSentinel;   // 0x10
    Allocator kAllocator;          // 0x18
};

// src: PC_PDB_2019 (BSTScrapHashMap<Key, Value>: a hash map on the thread's scrap heap)
template <class Key, class Value>
class BSTScrapHashMap
{
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
                                                      BSTScatterTableScrapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
        table_type;

    uint64_t uiPad00;     // 0x00
    table_type kTable;    // 0x08
};

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::BoundScript, 24 bytes: its script type at 0x08, the diff type in the low 3 bits at 0x10 and
    // the property count above it)
    class BoundScript
    {
    public:
        enum DiffType
        {
        };

        class SimpleValue;

        static void Create(BSTSmartPointer<BoundScript>& aspBoundScript, const BSFixedString& asName, DiffType aeDiffType,
                           const BSTScrapHashMap<BSFixedString, SimpleValue>& akValues);
        static void MergeWithParent(BSTSmartPointer<BoundScript>& arOutMerged, const BoundScript& arChild, const BoundScript& arParent);

        unsigned int uiRefCount;   // 0x00
        unsigned int uiPad04;
        BSFixedString sType;                // 0x08
        int eDiffType : 3;                  // 0x10
        unsigned int uiPropertyCount : 29;
    };

    // (anonymous namespace)::MergeScripts
    void MergeScripts(const BoundScript* apScript, const BoundScript* apParent, BSTScrapHashMap<BSFixedString, BoundScript::SimpleValue>& akValues);

    // Makes a bound script with the child's type and diff type and the values of the child merged over its parent's.
    // src: PC_PDB_2019 0x1426fed80
    void BoundScript::MergeWithParent(BSTSmartPointer<BoundScript>& arOutMerged, const BoundScript& arChild, const BoundScript& arParent)
    {
        ScopedMemoryContext kContext(0x16);
        BSTScrapHashMap<BSFixedString, SimpleValue> kmergeMap;
        MergeScripts(&arChild, &arParent, kmergeMap);
        Create(arOutMerged, arChild.sType, static_cast<DiffType>(arChild.eDiffType), kmergeMap);
    }
}
