#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <string.h>
#include "types/ScrapHeap.h"

// src: PC_PDB_2019 0x1426e6420 (function name, parameter and the locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names and the typedef names in
// BSTScatterTableTraits and BSTHashMapTraits are ours; untouched ranges are gaps named by their offset)


// src: PDB 1.10.155 (struct template, the members, QKey and QValue)
template <class TStoredKey, class TStoredValue>
struct BSTScatterTableDefaultKVStorage
{
    const TStoredKey& QKey() const { return Key; }
    const TStoredValue& QValue() const { return Value; }

    TStoredKey Key;
    TStoredValue Value;
};

// src: PDB 1.10.155 (struct template)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PDB 1.10.155 (struct template, the entry link, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (class template, the member, the constructor, the static member)
template <class TEntry>
class BSTScatterTableScrapAllocator
{
public:
    BSTScatterTableScrapAllocator()
        : pThreadScrapHeap(MemoryManager::Instance().GetThreadScrapHeap())
    {
    }

    static const bool bAllocatorFreeMemoryOnClearC;

    ScrapHeap* pThreadScrapHeap;
};

// src: PDB 1.10.155 (struct template, the static member; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;

    static const bool bFreeMemoryOnClearC;
};

// src: PDB 1.10.155 (class template, the bases, the members, the constructor, GetOccupied and QTerminatorAddr)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType EntryType;

    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(QTerminatorAddr()) {}

    static bool IsUnoccupied(const EntryType* apEntry, const EntryType* apEnd) { return apEntry < apEnd && apEntry->pNext == 0; }

    static EntryType* GetOccupied(EntryType* apStart, const EntryType* apEnd)
    {
        while (IsUnoccupied(apStart, apEnd)) ++apStart;
        return apStart;
    }

    static EntryType* QTerminatorAddr()
    {
        // The terminator entry of this table type (src: PDB 1.10.155), read through its placeholder: the shared map has no name for it.
        extern EntryType BSTScatterTableKernel_deadbeef_SimpleValue;
        return &BSTScatterTableKernel_deadbeef_SimpleValue;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template, the bases, the nested ConstIterator, the constructor and destructor, BeginImpl,
// EndImpl and the table)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::EntryType EntryType;

    BSTScatterTableBase() : pTable(0) {}

    struct ConstIterator
    {
        ConstIterator(EntryType* apCurr, const EntryType* apEnd) : pCurr(apCurr), pEnd(apEnd) {}
        ConstIterator() : pCurr(0), pEnd(0) {}

        bool operator==(const ConstIterator& arOther) const { return pCurr == arOther.pCurr; }
        bool operator!=(const ConstIterator& arOther) const { return pCurr != arOther.pCurr; }

        ConstIterator& operator++()
        {
            do
            {
                ++pCurr;
            } while (pCurr < pEnd && pCurr->pNext == 0);
            return *this;
        }

        EntryType* pCurr;
        const EntryType* pEnd;
    };

protected:
    ~BSTScatterTableBase();

    ConstIterator BeginImpl() const
    {
        EntryType* pEntry = 0;
        EntryType* pEnd = 0;
        if (pTable)
        {
            pEntry = pTable;
            pEnd = pTable + this->uiSize;
            pEntry = BSTScatterTableKernel<TTraits>::GetOccupied(pEntry, pEnd);
        }
        return ConstIterator(pEntry, pEnd);
    }

    ConstIterator EndImpl() const
    {
        EntryType* pEnd = pTable ? pTable + this->uiSize : 0;
        return ConstIterator(pEnd, pEnd);
    }

public:
    EntryType* pTable;
};

// src: PDB 1.10.155 (class template, the base)
template <class TMapKey, class TMapValue>
class BSTDefaultScrapScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<TMapKey, TMapValue, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TMapKey>,
                                                      BSTScatterTableScrapAllocator<BSTScatterTableEntry<TMapKey, TMapValue, BSTScatterTableDefaultKVStorage> >, 8> >
{
public:
    BSTDefaultScrapScatterTable() {}
    ~BSTDefaultScrapScatterTable() {}
};

template <class TMapKey, class TMapValue>
class BSTScrapHashMap;

// src: PDB 1.10.155 (struct template, the typedef name is ours)
template <class TMapKey, class TMapValue, template <class, class> class TTable>
struct BSTHashMapTraits
{
    typedef TTable<TMapKey, TMapValue> TableType;
};

// src: PDB 1.10.155 (class template, the bases, the destructor, begin and end)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::TableType::EntryType EntryType;
    typedef typename TTraits::TableType::ConstIterator ConstIterator;

    BSTHashMapBase() {}
    ~BSTHashMapBase() {}

    ConstIterator begin() const { return this->BeginImpl(); }
    ConstIterator end() const { return this->EndImpl(); }

};

// src: PDB 1.10.155 (class template, the base)
template <class TMapKey, class TMapValue>
class BSTScrapHashMap : public BSTHashMapBase<BSTHashMapTraits<TMapKey, TMapValue, BSTDefaultScrapScatterTable> >
{
public:
    BSTScrapHashMap() {}
};

namespace BSScript
{
    // src: PDB 1.10.155 (class, enumeration, the enumerators the code passes)
    class TypeInfo
    {
    public:
        enum RawType
        {
            NONE = 0,
            OBJECT = 1,
            STRING = 2,
            INT = 3,
            FLOAT = 4,
            BOOL = 5,
            VAR = 6,
            STRUCT = 7
        };
    };

    // src: PDB 1.10.155 (class BoundScript: its nested enumeration DiffType and its nested class SimpleValue)
    class BoundScript
    {
    public:
        // src: PDB 1.10.155 (enumeration, the enumerators)
        enum DiffType
        {
            DIFF_ADD = 0,
            DIFF_EDIT = 1,
            DIFF_INHERITED = 2,
            DIFF_DELETE = 3
        };

        // src: PC_PDB_2019 0x1426fdc90, 0x1426fdf70; src: PDB 1.10.155 (class, the members, QType, AsString and AsStruct)
        class SimpleValue
        {
        public:
            TypeInfo::RawType QType() const { return static_cast<TypeInfo::RawType>(eType); }

            void AsString(BSFixedString& arsValue) const;
            void AsStruct(BSTScrapHashMap<BSFixedString, SimpleValue>& arValue) const;

            unsigned int eType : 16;
            DiffType eDiffType : 16;
            __int64 data[2];
        };
    };

    namespace ObjBindPolicyInternal
    {
        // src: PDB 1.10.155 (class, the member, CalculatePropertySize and CalculateSingleValueSize with their parameters)
        class CalculatePropertySizeFunctor
        {
        private:
            unsigned int CalculatePropertySize(const BSFixedString& asKey, const BoundScript::SimpleValue& akValue) const;
            unsigned int CalculateSingleValueSize(const BoundScript::SimpleValue& akValue) const;

            unsigned int uiSize;
        };
    }
}

// src: PC_PDB_2019 0x1426e6420
unsigned int BSScript::ObjBindPolicyInternal::CalculatePropertySizeFunctor::CalculateSingleValueSize(
    const BoundScript::SimpleValue& akValue) const
{
    unsigned int uiTotalSize = 0;

    switch (akValue.QType())
    {
    case TypeInfo::INT:
    case TypeInfo::FLOAT:
        uiTotalSize = 4;
        break;

    case TypeInfo::OBJECT:
        uiTotalSize = 8;
        break;

    case TypeInfo::STRING:
    {
        BSFixedString sval;
        akValue.AsString(sval);
        uiTotalSize = static_cast<unsigned int>(strlen(sval.QString())) + 2;
        break;
    }

    case TypeInfo::BOOL:
        uiTotalSize = 1;
        break;

    case TypeInfo::STRUCT:
    {
        uiTotalSize = 4;
        BSTScrapHashMap<BSFixedString, BoundScript::SimpleValue> structVals;
        akValue.AsStruct(structVals);
        BSTScrapHashMap<BSFixedString, BoundScript::SimpleValue>::ConstIterator iter = structVals.begin();
        const BSTScrapHashMap<BSFixedString, BoundScript::SimpleValue>::ConstIterator iterEnd = structVals.end();
        while (iter != iterEnd)
        {
            uiTotalSize += CalculatePropertySize(iter.pCurr->QKey(), iter.pCurr->QValue());
            ++iter;
        }
        break;
    }

    case TypeInfo::VAR:
    default:
        break;
    }

    return uiTotalSize;
}
