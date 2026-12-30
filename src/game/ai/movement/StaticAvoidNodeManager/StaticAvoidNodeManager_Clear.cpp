#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "types/StaticAvoidNode.h"

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140f4dd70 (function name and the locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and layout names of the stand-in types; untouched ranges
// are gaps named by their offset)

class BSNavmeshInfo;


// src: PDB 1.10.155 (class template over the kit's allocator and base: the constructor, the destructor and Clear
// with its parameter)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}

    ~BSTArray() { Clear(true); }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }
};

// src: PDB 1.10.155 (members, the size, 0x20)
struct StaticAvoidNodeArray
{
    BSTArray<StaticAvoidNode, BSTArrayHeapAllocator> AvoidNodes;
    const BSNavmeshInfo& rNavmeshInfo;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the key, the value, QKey and QValue)
template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage
{
    const TLookup& QKey() const { return Key; }
    const TStored& QValue() const { return Value; }

    TLookup Key;
    TStored Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the storage policy base, the link, the destructor, QKey
// and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    ~BSTScatterTableEntry() { pNext = 0; }

    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator: Deallocate with its parameter)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
    void Deallocate(TEntry* apBlock) const { MemoryManager::Instance().Deallocate(apBlock, false); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator,
          unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members, GetOccupied and the static
// NoOpFunctor)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType EntryType;

    static void NoOpFunctor(const typename TTraits::LookupType&, const typename TTraits::StoredType&);

    static EntryType* GetOccupied(EntryType* aTable, const EntryType* aEndTable);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the iterators, the table, BeginImpl, EndImpl,
// GetValueImpl with its parameters, ClearImpl with its parameter and the member template KillTable with its
// parameters)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::EntryType EntryType;

    struct ConstIterator
    {
        ConstIterator() : pCurr(0), pEnd(0) {}
        ConstIterator(EntryType* apTable, unsigned int auiSize) : pCurr(0), pEnd(0)
        {
            if (apTable)
            {
                pEnd = apTable + auiSize;
                pCurr = apTable;
                while (IsEmptySlot())
                    ++pCurr;
            }
        }
        ConstIterator(EntryType* apCurr, const EntryType* apEnd) : pCurr(apCurr), pEnd(apEnd) {}
        ConstIterator(const ConstIterator& aRhs) : pCurr(aRhs.pCurr), pEnd(aRhs.pEnd) {}

        ~ConstIterator() {}

        ConstIterator& operator=(const ConstIterator& aRhs)
        {
            pCurr = aRhs.pCurr;
            pEnd = aRhs.pEnd;
            return *this;
        }

        bool IsEmptySlot() const { return pCurr < pEnd && pCurr->pNext == 0; }
        bool operator==(const ConstIterator& aRhs) const { return pCurr == aRhs.pCurr; }
        bool operator!=(const ConstIterator& aRhs) const { return pCurr != aRhs.pCurr; }
        const ConstIterator& operator++();

        EntryType* pCurr;
        const EntryType* pEnd;
    };

    struct Iterator : ConstIterator
    {
        Iterator() : ConstIterator() {}
        Iterator(EntryType* apTable, unsigned int auiSize) : ConstIterator(apTable, auiSize) {}
        Iterator(EntryType* apCurr, const EntryType* apEnd) : ConstIterator(apCurr, apEnd) {}

        Iterator(const Iterator& aRhs) : ConstIterator(aRhs) {}

        Iterator& operator=(const Iterator& aRhs)
        {
            pCurr = aRhs.pCurr;
            pEnd = aRhs.pEnd;
            return *this;
        }

        const Iterator& operator++()
        {
            do
            {
                ++this->pCurr;
            } while (this->pCurr < this->pEnd && this->pCurr->pNext == 0);
            return *this;
        }
    };

protected:
    Iterator BeginImpl()
    {
        ConstIterator it(pTable, this->uiSize);
        return Iterator(it.pCurr, it.pEnd);
    }

    Iterator EndImpl()
    {
        EntryType* pEnd = pTable ? pTable + this->uiSize : 0;
        return Iterator(pEnd, pEnd);
    }

    void GetValueImpl(const ConstIterator& aWhere, typename TTraits::StoredType& aValue) const
    {
        if (aWhere.pCurr)
            aValue = aWhere.pCurr->QValue();
    }

    void ClearImpl(bool abFreeMemory) { KillTable(BSTScatterTableKernel<TTraits>::NoOpFunctor, abFreeMemory); }

private:
    template <class TFunctor>
    void KillTable(TFunctor aFunctor, bool abFreeMemory)
    {
        EntryType* pEntry = pTable;
        if (pEntry)
        {
            unsigned int uiCount = this->uiSize;
            while (uiCount--)
            {
                if (pEntry->pNext)
                {
                    aFunctor(pEntry->QKey(), pEntry->QValue());
                    pEntry->~EntryType();
                }
                ++pEntry;
            }
            if (abFreeMemory)
            {
                this->Deallocate(pTable);
                this->uiSize = 0;
                pTable = 0;
            }
        }
        else
        {
            this->uiSize = 0;
        }
        this->uiFree = this->uiSize;
        this->uiLastFree = this->uiSize;
    }

    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: the base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy,
          template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<
                            TLookup, TStored, TStorage, THashPolicy<TLookup>,
                            TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: the base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable
    : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy,
                             BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases, Begin, End, GetValue with its parameters and Clear
// with its parameter)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::TableType::Iterator Iterator;

    Iterator Begin() { return this->BeginImpl(); }
    Iterator End() { return this->EndImpl(); }

    void GetValue(const typename TTraits::TableType::ConstIterator& aWhere,
                  typename TTraits::ValueType& aValue) const
    {
        this->GetValueImpl(aWhere, aValue);
    }

    void Clear(bool abFreeMemory) { this->ClearImpl(abFreeMemory); }
};

// src: PDB 1.10.155 (class template BSTHashMap: the base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (class, the members; the bases at 0, 8 and 0x10 are one gap, the size, 0x50)
class StaticAvoidNodeManager
{
public:
    void Clear();

    uint8_t unknown000[0x18];
    BSTHashMap<const BSNavmeshInfo*, StaticAvoidNodeArray*, BSTDefaultScatterTable> AvoidNodeMap; // 18
    BSSpinLock Lock;                                                                                 // 48
};

// src: PC_PDB_2019 0x140f4dd70
void StaticAvoidNodeManager::Clear()
{
    BSAutoLock<BSSpinLock> scopedLock(Lock);

    StaticAvoidNodeArray* parray;
    BSTHashMapBase<BSTHashMapTraits<const BSNavmeshInfo*, StaticAvoidNodeArray*,
                                    BSTDefaultScatterTable<const BSNavmeshInfo*, StaticAvoidNodeArray*> > >::Iterator it;
    it = AvoidNodeMap.Begin();
    while (it != AvoidNodeMap.End())
    {
        AvoidNodeMap.GetValue(it, parray);
        delete parray;
        ++it;
    }
    AvoidNodeMap.Clear(true);
}
