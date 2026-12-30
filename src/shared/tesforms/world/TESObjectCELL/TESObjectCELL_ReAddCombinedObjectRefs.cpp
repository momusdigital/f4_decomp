#include "f4_common.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "BSExtraData.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/BaseExtraList.h"

// src: PC_PDB_2019 0x1403b3600 (function name, the local's name)
// src: PDB 1.10.155 (class, struct, member and template names of the stand-in types; template parameter names are
// ours; layouts follow the game's offsets)

// BSReadWriteLock::LockForRead / UnlockRead
void BSReadWriteLock_LockForRead(BSReadWriteLock* apLock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* apLock);


typedef BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> BSAutoReadLock;


// src: PDB 1.10.155 (class ExtraDataList: the reference count, the list and its lock; GetByType)
class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aeType) const
    {
        BSAutoReadLock kLocker(kExtraRWLock);
        return kExtraData.GetExtraData(aeType);
    }

    unsigned int uiRefCount;
    BaseExtraList kExtraData;
    mutable BSReadWriteLock kExtraRWLock;
};

template <class T>
__forceinline void SwapValue(T& a, T& b)
{
    T tmp = a;
    a = b;
    b = tmp;
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the key and the value)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTSetKeyValuePolicy: the key)
template <class TLookupKey, class TMappedValue>
struct BSTSetKeyValuePolicy
{
    TLookupKey Key;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the key-value storage base and pNext)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : public TStorage<TLookup, TStored>
{
    BSTScatterTableEntry* pNext;
};


// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator,
    unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// The unsigned-int map's shared empty terminator entry
extern unsigned int BSTScatterTableKernel_deadbeef;

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the hash-policy base, NoOpFunctor, the members)
template <class TTraits>
class BSTScatterTableKernel : public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    static void NoOpFunctor(const KeyType& aKey, const ValueType& aValue);

    unsigned int unknown000;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the sized constructor, the destructor, the table)
template <class TTraits>
class BSTScatterTableBase : public BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::EntryType EntryType;

    unsigned int QSizeImpl() const { return this->uiSize - this->uiFree; }

    __forceinline void MoveFrom(BSTScatterTableBase* apOther)
    {
        SwapValue(apOther->uiSize, this->uiSize);
        SwapValue(apOther->uiFree, this->uiFree);
        SwapValue(apOther->uiLastFree, this->uiLastFree);
        SwapValue(apOther->pTerminator, this->pTerminator);
        SwapValue(apOther->pTable, pTable);
    }

    void Swap(BSTScatterTableBase& arOther)
    {
        unsigned int uiT = this->uiSize; this->uiSize = arOther.uiSize; arOther.uiSize = uiT;
        uiT = this->uiFree; this->uiFree = arOther.uiFree; arOther.uiFree = uiT;
        uiT = this->uiLastFree; this->uiLastFree = arOther.uiLastFree; arOther.uiLastFree = uiT;
        EntryType* pT = this->pTerminator; this->pTerminator = arOther.pTerminator; arOther.pTerminator = pT;
        pT = pTable; pTable = arOther.pTable; arOther.pTable = pT;
    }

    void SwapR(BSTScatterTableBase& arOther)
    {
        unsigned int uiT = arOther.uiSize; arOther.uiSize = this->uiSize; this->uiSize = uiT;
        uiT = arOther.uiFree; arOther.uiFree = this->uiFree; this->uiFree = uiT;
        uiT = arOther.uiLastFree; arOther.uiLastFree = this->uiLastFree; this->uiLastFree = uiT;
        EntryType* pT = arOther.pTerminator; arOther.pTerminator = this->pTerminator; this->pTerminator = pT;
        pT = arOther.pTable; arOther.pTable = pTable; pTable = pT;
    }

protected:
    BSTScatterTableBase(unsigned int auiSize);
    ~BSTScatterTableBase();

public:
    EntryType* pTable;
};

// @f4-second-body 0x1400a8400
template <class TTraits>
BSTScatterTableBase<TTraits>::BSTScatterTableBase(unsigned int auiSize)
{
    unsigned int uiSize = 0;
    if (auiSize)
    {
        uiSize = 1;
        unsigned int uiTries = 32;
        while (uiSize < auiSize)
        {
            unsigned int uiOld = uiTries--;
            if (!uiOld)
                break;
            uiSize += uiSize;
        }
    }
    this->uiSize = uiSize;
    this->uiFree = uiSize;
    this->uiLastFree = uiSize;
    this->pTerminator = reinterpret_cast<EntryType*>(&BSTScatterTableKernel_deadbeef);
    EntryType* pNew = 0;
    if (auiSize)
        pNew = static_cast<EntryType*>(MemoryManager::Instance().Allocate(uiSize * sizeof(EntryType), 0, false));
    pTable = pNew;
    if (auiSize && pNew)
    {
        for (unsigned int i = this->uiSize; i; --i, ++pNew)
            pNew->pNext = 0;
    }
}

// @f4-second-body 0x140034fd0
template <class TTraits>
BSTScatterTableBase<TTraits>::~BSTScatterTableBase()
{
    EntryType* pEntry = pTable;
    if (pEntry)
    {
        unsigned int i = this->uiSize;
        if (this->uiFree)
        {
            for (; i; --i, ++pEntry)
            {
                if (pEntry->pNext)
                {
                    this->NoOpFunctor(pEntry->Key, pEntry->Value);
                    pEntry->pNext = 0;
                }
            }
        }
        else
        {
            for (; i; --i, ++pEntry)
            {
                this->NoOpFunctor(pEntry->Key, pEntry->Value);
                pEntry->pNext = 0;
            }
        }
        MemoryManager::Instance().Deallocate(pTable, false);
        this->uiSize = 0;
        this->uiFree = 0;
        pTable = 0;
    }
    else
    {
        this->uiSize = 0;
        this->uiFree = 0;
    }
    this->uiLastFree = 0;
}

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy,
    template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage,
    THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage,
        THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> > BaseType;

    BSTScatterTable(unsigned int auiSize) : BaseType(auiSize) {}
    ~BSTScatterTable() {}
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
    template <class TOther>
    __forceinline BSTDefaultScatterTable& operator=(TOther* apOther)
    {
        this->MoveFrom(apOther);
        return *this;
    }

    BSTDefaultScatterTable(unsigned int auiSize)
        : BSTScatterTable<TLookup, TStored, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy,
            ::BSTScatterTableHeapAllocator, 8>(auiSize)
    {
    }
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases, QSize; the table accessor is ours)
template <class TTraits>
class BSTHashMapBase : public TTraits, public TTraits::TableType
{
public:
    BSTHashMapBase(unsigned int auiSize) : TTraits::TableType(auiSize) {}

    unsigned int QSize() const { return TTraits::TableType::QSizeImpl(); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
public:
    BSTHashMap(unsigned int auiSize) : BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >(auiSize) {}

    template <class TOther>
    __forceinline BSTHashMap& operator=(TOther* apOther)
    {
        this->MoveFrom(apOther);
        return *this;
    }
};

// src: PDB 1.10.155 (struct template BSTSetTraits)
template <class TLookup, class TTable>
struct BSTSetTraits
{
    typedef TLookup KeyType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTSetBase: the bases; iteration and Clear are ours, over the members)
template <class TTraits>
class BSTSetBase : public TTraits, public TTraits::TableType
{
public:
    typedef typename TTraits::TableType::EntryType EntryType;
    typedef typename TTraits::KeyType KeyType;

    class iterator
    {
    public:
        iterator(EntryType* apEntry, EntryType* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        KeyType& operator*() const { return pEntry->Key; }
        iterator& operator++()
        {
            do
                ++pEntry;
            while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }

        EntryType* pEntry;
        EntryType* pEnd;
    };

    static bool IsValid(EntryType* apEntry, EntryType* apEnd) { return apEntry >= apEnd || apEntry->pNext; }

    iterator begin()
    {
        EntryType* pEntry = 0;
        EntryType* pEnd = 0;
        if (this->pTable)
        {
            pEntry = this->pTable;
            pEnd = this->pTable + this->uiSize;
            while (!IsValid(pEntry, pEnd))
                ++pEntry;
        }
        return iterator(pEntry, pEnd);
    }

    iterator end()
    {
        EntryType* pTable = this->pTable;
        if (pTable)
            return iterator(pTable + this->uiSize, pTable + this->uiSize);
        return iterator(0, 0);
    }

    void Clear()
    {
        EntryType* pEntry = this->pTable;
        if (pEntry)
        {
            unsigned int i = this->uiSize;
            while (i)
            {
                --i;
                if (pEntry->pNext)
                {
                    this->NoOpFunctor(pEntry->Key, pEntry->Key);
                    pEntry->pNext = 0;
                }
                ++pEntry;
            }
        }
        else
            this->uiSize = 0;
        this->uiFree = this->uiSize;
        this->uiLastFree = this->uiSize;
    }
};

// src: PDB 1.10.155 (class template BSTSet: base)
template <class TLookup, template <class> class THashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<TLookup, BSTScatterTable<TLookup, TLookup, BSTSetKeyValuePolicy,
    THashPolicy, BSTScatterTableHeapAllocator, 8> > >
{
};

// The combined-references extra data (type 0xc5): the map of combined form IDs and the set of references
class ExtraCombinedRefs : public BSExtraData
{
public:
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> kCombinedMap;   // 0x18
    unsigned char unknown048[0x18];
    BSTSet<TESObjectREFR*, BSTScatterTableDefaultHashPolicy> kRefSet;   // 0x60
};

// src: PDB 1.10.155 (class TESObjectCELL: base, methods AddReference and ReAddCombinedObjectRefs, the extra list)
class TESObjectCELL : public TESForm
{
public:
    void AddReference(TESObjectREFR* apRef, bool abFlag);
    void ReAddCombinedObjectRefs();

    unsigned char unknown020[0x28];
    BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtraList;   // 0x48
};

// src: PC_PDB_2019 0x1403b3600
void TESObjectCELL::ReAddCombinedObjectRefs()
{
    ExtraCombinedRefs* pExtra = static_cast<ExtraCombinedRefs*>(spExtraList.pPtr->GetByType(0xc5));
    if (pExtra)
    {
        BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> localset(pExtra->kCombinedMap.QSize());
        localset = &pExtra->kCombinedMap;
        BSTSet<TESObjectREFR*, BSTScatterTableDefaultHashPolicy>& rSet = pExtra->kRefSet;
        for (BSTSet<TESObjectREFR*, BSTScatterTableDefaultHashPolicy>::iterator it = rSet.begin(), e = rSet.end();
             it != e; ++it)
        {
            TESObjectREFR* pRef = *it;
            if (pRef && pRef->pParentCell)
                pRef->pParentCell->AddReference(pRef, false);
        }
        rSet.Clear();
        pExtra->kCombinedMap.MoveFrom(&localset);
    }
}
