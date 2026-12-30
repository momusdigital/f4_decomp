#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include <new>
#include "types/ScrapHeap.h"


namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

namespace BSScript
{
    class BoundScript : public BSIntrusiveRefCounted
    {
    public:
        enum DiffType
        {
            DT_NONE = 0,
            DT_DIFF = 1,
            DT_REMOVED = 2,
            DT_FULL = 3
        };

        class SimpleValue
        {
        public:
            SimpleValue(const SimpleValue& arOther);
            ~SimpleValue() { DestructValue(); }

        private:
            void DestructValue();

        public:
            unsigned int uiType;
            unsigned __int64 uiData0;
            unsigned __int64 uiData1;
        };

        struct Property
        {
            BSFixedString sName;
            SimpleValue kValue;
        };

        const Property* QProperties() const { return reinterpret_cast<const Property*>(this + 1); }

        BSFixedString sType;
        DiffType eDiffType : 3;
        unsigned int uiPropertyCount : 29;
    };
}

template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aKey), 0);
        return uiCRC;
    }
};

template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage
{
    TLookup Key;
    TStored Value;
};

template <class TLookup, class TStored, template <class, class> class TKVStorage>
struct BSTScatterTableEntry : public TKVStorage<TLookup, TStored>
{
    BSTScatterTableEntry* pNext;
};

template <class TEntry>
class BSTScatterTableScrapAllocator
{
public:
    ScrapHeap* pHeap;
};

template <class TLookup, class TStored, template <class, class> class TKVStorage, class THashPolicy, class TAllocator, unsigned int uiMinSize>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TKVStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// BSTScatterTableKernel<...SimpleValue...>::NoOpFunctor (shared code)
void BSTScatterTableKernel_NoOpFunctor_SimpleValue(const BSFixedString& aKey, BSScript::BoundScript::SimpleValue& aValue);

template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct NoOpPreviousValueFunctor
    {
    };

    template <class TFunctor>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue, TFunctor& arPreviousValueHandler);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef BSTScatterTableKernel<TTraits> KernelType;
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    __forceinline explicit BSTScatterTableBase(unsigned int auiCount) { BSTScatterTableBase_ctor_BSFixedString_BSScript_BSScriptObjectBindPolicy(auiCount); }

    __forceinline void Clear()
    {
        if (pTable)
        {
            EntryType* pEntry = pTable;
            for (unsigned int n = this->uiSize; n; )
            {
                --n;
                if (pEntry->pNext)
                {
                    BSTScatterTableKernel_NoOpFunctor_SimpleValue(pEntry->Key, pEntry->Value);
                    pEntry->pNext = 0;
                    pEntry->~EntryType();
                }
                ++pEntry;
            }
            this->pHeap->Deallocate(pTable);
            this->uiSize = 0;
            pTable = 0;
        }
        else
            this->uiSize = 0;
        this->uiFree = 0;
        this->uiLastFree = 0;
    }

    template <class TFunctor>
    __forceinline bool SetAtImpl(const KeyType& aKey, const ValueType& aValue, TFunctor& arFunctor)
    {
        unsigned int uiHash = this->Hash(aKey);
        while (!KernelType::SetAt(pTable, uiHash, aKey, aValue, arFunctor))
            Rehash();
        return true;
    }

    __forceinline void Swap(BSTScatterTableBase* apOther)
    {
        unsigned int uiTmp = apOther->uiSize; apOther->uiSize = this->uiSize; this->uiSize = uiTmp;
        uiTmp = apOther->uiFree; apOther->uiFree = this->uiFree; this->uiFree = uiTmp;
        uiTmp = apOther->uiLastFree; apOther->uiLastFree = this->uiLastFree; this->uiLastFree = uiTmp;
        EntryType* pTmp = apOther->pTerminator; apOther->pTerminator = this->pTerminator; this->pTerminator = pTmp;
        pTmp = apOther->pTable; apOther->pTable = pTable; pTable = pTmp;
    }

protected:
    ~BSTScatterTableBase();

private:
    void BSTScatterTableBase_ctor_BSFixedString_BSScript_BSScriptObjectBindPolicy(unsigned int auiCount);   // constructor body
    void Rehash();                        // Rehash

public:
    EntryType* pTable;
};

template <class TLookup, class TStored, template <class, class> class TKVStorage, template <class> class THashPolicy,
          template <class> class TAllocator, unsigned int uiMinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TKVStorage, THashPolicy<TLookup>,
                                                                         TAllocator<BSTScatterTableEntry<TLookup, TStored, TKVStorage> >, uiMinSize> >
{
public:
    explicit BSTScatterTable(unsigned int auiCount)
        : BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TKVStorage, THashPolicy<TLookup>,
                                                    TAllocator<BSTScatterTableEntry<TLookup, TStored, TKVStorage> >, uiMinSize> >(auiCount)
    {
    }
};

template <class TLookup, class TStored>
struct BSTDefaultScrapScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy,
                                                            BSTScatterTableScrapAllocator, 8>
{
    explicit BSTDefaultScrapScatterTable(unsigned int auiCount)
        : ::BSTScatterTable<TLookup, TStored, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableScrapAllocator, 8>(auiCount)
    {
    }
};

template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

template <class TTraits>
class BSTHashMapBase : public TTraits, public TTraits::TableType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::TableType TableType;

    explicit BSTHashMapBase(unsigned int auiCount) : TableType(auiCount) {}

    __forceinline bool SetAt(const KeyType& aKey, const ValueType& aValue)
    {
        typename TableType::KernelType::NoOpPreviousValueFunctor kFunctor;
        return this->SetAtImpl(aKey, aValue, kFunctor);
    }
};

template <class TLookup, class TStored>
class BSTScrapHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, BSTDefaultScrapScatterTable<TLookup, TStored> > >
{
public:
    explicit BSTScrapHashMap(unsigned int auiCount)
        : BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, BSTDefaultScrapScatterTable<TLookup, TStored> > >(auiCount)
    {
    }
};

typedef BSTScrapHashMap<BSFixedString, BSScript::BoundScript::SimpleValue> PropertyValueMap;

// src: PC_PDB_2019 0x1426ff8d0
void BSScript_MergeScripts(const BSScript::BoundScript* apkChild, const BSScript::BoundScript* apkParent, PropertyValueMap& arkPropertyValueMap)
{
    using namespace BSScript;
    if (!apkChild && !apkParent)
    {
        arkPropertyValueMap.Clear();
        return;
    }

    BoundScript::DiffType eDiffType = apkChild ? apkChild->eDiffType : BoundScript::DT_REMOVED;

    switch (eDiffType)
    {
    case BoundScript::DT_NONE:
    case BoundScript::DT_FULL:
        {
            PropertyValueMap kretVal(apkChild->uiPropertyCount);
            for (unsigned int i = 0, n = apkChild->uiPropertyCount; i < n; ++i)
            {
                const BoundScript::Property& rProp = apkChild->QProperties()[i];
                kretVal.SetAt(rProp.sName, rProp.kValue);
            }
            kretVal.Swap(&arkPropertyValueMap);
        }
        break;

    case BoundScript::DT_DIFF:
    case BoundScript::DT_REMOVED:
        {
            PropertyValueMap kretVal((apkChild ? apkChild->uiPropertyCount : 0) + (apkParent ? apkParent->uiPropertyCount : 0));
            if (apkParent)
            {
                for (unsigned int i = 0; i < apkParent->uiPropertyCount; ++i)
                {
                    BoundScript::SimpleValue kinheritedValue(apkParent->QProperties()[i].kValue);
                    kinheritedValue.uiType = (unsigned short)kinheritedValue.uiType | 0x20000;
                    kretVal.SetAt(apkParent->QProperties()[i].sName, kinheritedValue);
                }
            }
            if (apkChild && eDiffType == BoundScript::DT_DIFF)
            {
                for (unsigned int i = 0, n = apkChild->uiPropertyCount; i < n; ++i)
                {
                    const BoundScript::Property& rProp = apkChild->QProperties()[i];
                    kretVal.SetAt(rProp.sName, rProp.kValue);
                }
            }
            kretVal.Swap(&arkPropertyValueMap);
        }
        break;
    }
}
