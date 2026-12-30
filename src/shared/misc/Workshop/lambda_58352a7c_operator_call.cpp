#include "f4_common.h"

#include "ActorValue.h"
#include "PowerUtils_GridConnection.h"
#include "TESObjectREFR.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/BGSKeyword.h"


namespace PowerUtils
{
    class PowerGrid;
}

class KeywordQuery
{
public:
    virtual ~KeywordQuery();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData = nullptr) const;
};

struct lambda_58352a7c0672e3ce445d6e4d5e18229a
{
    bool operator()(const TESObjectREFR& arItem) const;
    PowerUtils::PowerGrid* pGrid;
};

namespace BSCRC32
{

    void GenerateCRC(unsigned int& auiCRC, unsigned int auiData, unsigned int auiInitialValue);
}

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

template <class TLookup>
class BSTScatterTableDefaultHashPolicy
{
public:
};

template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

    TLookupKey Key;
    TMappedValue Value;
};

template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    typedef TStorage<TLookup, TStored> StorageType;

    const TLookup& QKey() const { return StorageType::QKey(); }
    const TStored& QValue() const { return StorageType::QValue(); }

    BSTScatterTableEntry* pNext;
};


template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator,
          unsigned int CHUNK>
class BSTScatterTableTraits
{
public:
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::EntryType EntryType;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    template <class TFunctor>
    void ForEachImpl(const TFunctor& arFunctor) const;

    using BSTScatterTableKernel<TTraits>::uiSize;
    using BSTScatterTableKernel<TTraits>::pTerminator;

    EntryType* pTable;
};

template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy,
          template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>,
                                                                             TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage,
                                                      BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

template <class TLookup, class TStored, class TTable>
class BSTHashMapTraits
{
public:
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::TableType::EntryType EntryType;
    using TTraits::TableType::uiSize;
    using TTraits::TableType::pTerminator;
    using TTraits::TableType::pTable;

};

template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

template <class TLookup, class TStored>
class BSTSetKeyValuePolicy
{
public:
    const TLookup& QKey() const { return Key; }
    const TStored& QValue() const { return Key; }

    TLookup Key;
};

template <class TLookup, template <class> class THashPolicy, template <class> class TAllocator>
class BSTSetTraits
{
public:
    typedef BSTScatterTable<TLookup, TLookup, BSTSetKeyValuePolicy, THashPolicy, TAllocator, 8> TableType;
};

template <class TTraits>
class BSTSetBase : public TTraits, protected TTraits::TableType
{
public:
    template <class TFunctor>
    class SetForEachConstShimFunctor
    {
    public:
        SetForEachConstShimFunctor(const TFunctor& arFunctor) : rFunctor(arFunctor) {}

        BSContainer::ForEachResult operator()(const typename TTraits::TableType::KeyType& arKey,
                                              const typename TTraits::TableType::KeyType& arValue) const;

        const TFunctor& rFunctor;
    };

    template <class TFunctor>
    void ForEach(const TFunctor& arFunctor) const
    {
        SetForEachConstShimFunctor<TFunctor> shim(arFunctor);
        this->ForEachImpl(shim);
    }
};

template <class TLookup, template <class> class THashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<TLookup, THashPolicy, BSTScatterTableHeapAllocator> >
{
};

extern BGSKeyword* PowerUtils_PowerConnectionKeyword_pForm;

namespace PowerUtils
{

    class PowerGrid
    {
    public:

        struct GatherPoweredLambda
        {
            GatherPoweredLambda(bool& arfoundConnector) : foundConnector(arfoundConnector) {}

            bool& foundConnector;

            BSContainer::ForEachResult operator()(const GridConnection& arConnection) const;
        };

        BSTHashMap<unsigned int, BSTSet<GridConnection, BSTScatterTableDefaultHashPolicy>*, BSTDefaultScatterTable> AdjacencyMap;
    };
}

typedef decltype(PowerUtils::PowerGrid::AdjacencyMap) GridMap;
static_assert(offsetof(GridMap, uiSize) == 0xc, "capacity");
static_assert(offsetof(GridMap, pTerminator) == 0x18, "sentinel");
static_assert(offsetof(GridMap, pTable) == 0x28, "table pointer");
static_assert(offsetof(GridMap::EntryType, pNext) == 0x10, "entry link");
static_assert(offsetof(ActorValue, pPOWER_RADIATION) == 0x348, "radiation");
static_assert(offsetof(ActorValue, pPOWER_GENERATED) == 0x340, "generated power");
static_assert(offsetof(ActorValue, pWORKSHOP_POWER_CONNECTION) == 0x400, "power connection");
static_assert(sizeof(KeywordQuery) == sizeof(IKeywordFormBase), "Keyword interface");
static_assert(offsetof(PowerUtils::PowerGrid, AdjacencyMap) == 0, "Grid adjacency");

typedef decltype(PowerUtils::PowerGrid::AdjacencyMap) AdjacencyMapType;
typedef AdjacencyMapType::EntryType AdjacencyEntry;
typedef BSTSet<PowerUtils::GridConnection, BSTScatterTableDefaultHashPolicy> ConnectionSet;

static inline AdjacencyEntry* FindEntry(const AdjacencyMapType& rMap, const unsigned int& auiKey)
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, auiKey, 0);
    AdjacencyEntry* found = NULL;
    AdjacencyEntry* entry = rMap.pTable;
    if (entry)
    {
        entry = &entry[hash & (rMap.uiSize - 1)];
        if (entry && entry->pNext != NULL)
        {
            do
            {
                if (entry->QKey() == auiKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != rMap.pTerminator);
        }
    }
    return found;
}
static inline bool GetAt(const AdjacencyMapType& rMap, const unsigned int& auiKey, ConnectionSet*& rpSet)
{
    AdjacencyEntry* found = FindEntry(rMap, auiKey);
    const bool hasEntry = found != NULL;
    if (hasEntry)
        rpSet = found->QValue();
    return hasEntry;

}
static inline bool HasNoConnector(const ConnectionSet& rSet)
{
    bool foundConnector = false;
    rSet.ForEach(PowerUtils::PowerGrid::GatherPoweredLambda(foundConnector));
    return !foundConnector;
}
static inline float BaseValue(const TESObjectREFR& r, const ActorValueInfo& i) { return r.GetBaseActorValue(i); }
static inline float Value(const TESObjectREFR& r, const ActorValueInfo& i) { return r.GetActorValue(i); }
static inline bool HasKeyword(const TESObjectREFR& r, const BGSKeyword* k) { return reinterpret_cast<const KeywordQuery&>(static_cast<const IKeywordFormBase&>( r)).HasKeyword(k); }

// src: PC_PDB_2019 0x140202360
bool lambda_58352a7c0672e3ce445d6e4d5e18229a::operator()(const TESObjectREFR& arItem) const
{
    bool bResult = false;
    if (BaseValue(arItem, *ActorValue::QInstance().pPOWER_RADIATION) > 0.0f)
    {
        if (Value(arItem, *ActorValue::QInstance().pWORKSHOP_POWER_CONNECTION) != 0.0f || HasKeyword(arItem, PowerUtils_PowerConnectionKeyword_pForm))
        {
            if (!(BaseValue(arItem, *ActorValue::QInstance().pPOWER_GENERATED) > 0.0f))
            {
                const unsigned int formID = arItem.GetFormID();
                ConnectionSet* adjacentSet = NULL;
                if (GetAt(pGrid->AdjacencyMap, formID, adjacentSet) && adjacentSet)
                    bResult = HasNoConnector(*adjacentSet);
            }
        }
    }
    return bResult;
}
