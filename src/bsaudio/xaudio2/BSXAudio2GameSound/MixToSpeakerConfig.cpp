#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include "shared/BSIntToType.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "types/ScrapHeap.h"



namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiVal, unsigned int auiInitial = 0);

    template <class T>
    inline unsigned int CRC(const T& arData, unsigned int auiStart, BSIntToType<4>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *&arData, auiStart);
        return uiCRC;
    }

    template <class T>
    inline unsigned int CRC(const T& arData, unsigned int auiStart = 0)
    {
        return CRC(arData, auiStart, BSIntToType<sizeof(T)>());
    }
}

extern unsigned char BSTScatterTableKernel_deadbeef_uint_float_BSTScatterTableScrapAllocator[];


template <class TKey>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TKey& arKey) const
    {
        return BSCRC32::CRC(arKey);
    }
};

template <class TKey, class TValue, class TKVStorage>
struct BSTScatterTableEntry
{
    BSTScatterTableEntry() : pNext(0) {}
    BSTScatterTableEntry(BSTScatterTableEntry* apNext, const TKey& aKey, const TValue& aValue)
        : Key(aKey), Value(aValue), pNext(apNext) {}
    ~BSTScatterTableEntry() {}

    const TKey& QKey() const { return Key; }
    const TValue& QValue() const { return Value; }
    void SetValue(const TValue& arValue) { Value = arValue; }

    TKey Key;
    TValue Value;
    BSTScatterTableEntry* pNext;
};

template <class TEntry>
class BSTScatterTableScrapAllocator
{
public:
    BSTScatterTableScrapAllocator()
        : pThreadScrapHeap(MemoryManager::Instance().GetThreadScrapHeap())
    {
    }

    TEntry* Allocate(unsigned int auiSize)
    {
        return static_cast<TEntry*>(pThreadScrapHeap->Allocate(static_cast<uint64_t>(auiSize) * sizeof(TEntry), 16));
    }

    void Deallocate(TEntry* apTable)
    {
        if (apTable)
            pThreadScrapHeap->Deallocate(apTable);
    }

    ScrapHeap* pThreadScrapHeap;
};

template <class TKey, class TValue, class TKVStorage, class THashPolicy, class TAllocator, unsigned int uiMinSizeV>
struct BSTScatterTableTraits
{
    typedef TKey KeyType;
    typedef TValue ValueType;
    typedef TKVStorage KVStorageType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
    typedef BSTScatterTableEntry<TKey, TValue, TKVStorage> EntryType;
    static const unsigned int uiMinSize = uiMinSizeV;
};

template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::HashPolicyType HashPolicyType;
    typedef typename TTraits::EntryType EntryType;

    static void NoOpFunctor(const KeyType&, const ValueType&) {}

    struct NoOpPreviousValueFunctor
    {
        void operator()(const ValueType&) const {}
    };

    static unsigned int RoundUp(unsigned int auiSize)
    {
        unsigned int uiRet = 0;
        if (auiSize)
        {
            uiRet = 1;
            unsigned int i = 31;
            while (uiRet < auiSize && i--)
            {
                uiRet <<= 1;
            }
        }
        return uiRet;
    }

    BSTScatterTableKernel(unsigned int auiSize)
        : uiSize(RoundUp(auiSize))
        , uiFree(uiSize)
        , uiLastFree(uiSize)
        , pTerminator(reinterpret_cast<EntryType*>(BSTScatterTableKernel_deadbeef_uint_float_BSTScatterTableScrapAllocator))
    {
    }

    unsigned int HashToIndex(unsigned int auiHash) const
    {
        return auiHash & (uiSize - 1);
    }

    EntryType* HashToEntry(EntryType* apTable, unsigned int auiHash) const
    {
        return apTable + HashToIndex(auiHash);
    }

    const EntryType* HashToEntry(const EntryType* apTable, unsigned int auiHash) const
    {
        return apTable + HashToIndex(auiHash);
    }

    static void ConstructEntry(EntryType* apEntry, EntryType* apNext, const KeyType& aKey, const ValueType& aValue)
    {
        ::new (apEntry) EntryType(apNext, aKey, aValue);
    }

    static void DestructEntry(EntryType* apEntry)
    {
        apEntry->pNext = 0;
        apEntry->~EntryType();
    }

    void InitializeTable(EntryType* apTable)
    {
        if (apTable)
        {
            unsigned int uiCount = uiSize;
            while (uiCount)
            {
                --uiCount;
                apTable->pNext = 0;
                ++apTable;
            }
        }
    }

    void SetTableCounters(unsigned int auiSize)
    {
        uiSize = auiSize;
        uiFree = auiSize;
        uiLastFree = auiSize;
    }

    EntryType* GetNewEntry(EntryType* apTable)
    {
        EntryType* pFree = 0;
        if (uiFree > 0)
        {
            while (!pFree)
            {
                uiLastFree = HashToIndex(uiLastFree - 1);
                EntryType* pCur = &apTable[uiLastFree];
                if (!pCur->pNext)
                    pFree = pCur;
            }
            --uiFree;
        }
        return pFree;
    }

    bool SetAt(EntryType* apTable, unsigned int auiHash, EntryType* apEntry)
    {
        bool bReturn = false;
        if (apTable)
        {
            EntryType* pBucket = HashToEntry(apTable, auiHash);
            if (!pBucket->pNext)
            {
                memcpy_s(pBucket, sizeof(EntryType), apEntry, sizeof(EntryType));
                pBucket->pNext = pTerminator;
                --uiFree;
                bReturn = true;
            }
            else
            {
                EntryType* pNewEntry = GetNewEntry(apTable);
                EntryType* pHome = HashToEntry(apTable, this->Hash(pBucket->QKey()));
                if (pBucket == pHome)
                {
                    memcpy_s(pNewEntry, sizeof(EntryType), apEntry, sizeof(EntryType));
                    pNewEntry->pNext = pBucket->pNext;
                    pBucket->pNext = pNewEntry;
                }
                else
                {
                    while (pHome->pNext != pBucket)
                        pHome = pHome->pNext;
                    memcpy_s(pNewEntry, sizeof(EntryType), pBucket, sizeof(EntryType));
                    pHome->pNext = pNewEntry;
                    memcpy_s(pBucket, sizeof(EntryType), apEntry, sizeof(EntryType));
                    pBucket->pNext = pTerminator;
                }
                bReturn = true;
            }
        }
        return bReturn;
    }

    template <class TPreviousValueFunctor>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue, TPreviousValueFunctor& arPreviousValueHandler)
    {
        bool bReturn = false;
        if (apTable)
        {
            EntryType* pBucket = HashToEntry(apTable, auiHashValue);
            if (!pBucket->pNext)
            {
                ConstructEntry(pBucket, pTerminator, aKey, aValue);
                --uiFree;
                bReturn = true;
            }
            else
            {
                EntryType* pEntry = pBucket;
                do
                {
                    if (pEntry->Key == aKey)
                    {
                        arPreviousValueHandler(pEntry->QValue());
                        pEntry->SetValue(aValue);
                        bReturn = true;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry != pTerminator);

                if (!bReturn)
                {
                    EntryType* pNewEntry = GetNewEntry(apTable);
                    if (pNewEntry)
                    {
                        EntryType* pHome = HashToEntry(apTable, this->Hash(pBucket->QKey()));
                        if (pBucket == pHome)
                        {
                            ConstructEntry(pNewEntry, pBucket->pNext, aKey, aValue);
                            pBucket->pNext = pNewEntry;
                        }
                        else
                        {
                            while (pHome->pNext != pBucket)
                                pHome = pHome->pNext;
                            memcpy_s(pNewEntry, sizeof(EntryType), pBucket, sizeof(EntryType));
                            pHome->pNext = pNewEntry;
                            ConstructEntry(pBucket, pTerminator, aKey, aValue);
                        }
                        bReturn = true;
                    }
                }
            }
        }
        return bReturn;
    }

    const EntryType* GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey) const
    {
        const EntryType* pResult = 0;
        if (apTable)
        {
            const EntryType* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key == aKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pResult;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

template <class TTraits>
class BSTScatterTableBase : public BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::HashPolicyType HashPolicyType;
    typedef typename TTraits::EntryType EntryType;
    typedef typename BSTScatterTableKernel<TTraits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    BSTScatterTableBase(unsigned int auiSize)
        : BSTScatterTableKernel<TTraits>(auiSize)
        , TTraits::AllocatorType()
        , pTable(auiSize ? this->Allocate(this->uiSize) : 0)
    {
        if (auiSize)
        {
            this->InitializeTable(pTable);
        }
    }

protected:
    ~BSTScatterTableBase();

public:
    template <class TPrevFunctor>
    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue, TPrevFunctor& arPrev)
    {
        const unsigned int uiHash = this->Hash(aKey);
        while (!BSTScatterTableKernel<TTraits>::SetAt(pTable, uiHash, aKey, aValue, arPrev))
        {
            Rehash();
        }
        return true;
    }

    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue)
    {
        NoOpPreviousValueFunctor kFunctor;
        return SetAtImpl(aKey, aValue, kFunctor);
    }

    bool GetAtImpl(const KeyType& aKey, ValueType& arValue) const
    {
        const unsigned int uiHash = this->Hash(aKey);
        const EntryType* pEntry = BSTScatterTableKernel<TTraits>::GetAt(pTable, uiHash, aKey);
        const bool bFound = (pEntry != 0);
        if (bFound)
        {
            arValue = pEntry->Value;
        }
        return bFound;
    }

private:
    void Rehash();

public:
    EntryType* pTable;
};

template <class TTraits>
BSTScatterTableBase<TTraits>::~BSTScatterTableBase()
{
    if (pTable)
    {
        unsigned int uiCount = this->uiSize;
        EntryType* pCur = pTable;
        if (uiCount)
        {
            do
            {
                --uiCount;
                if (pCur->pNext)
                {
                    BSTScatterTableKernel<TTraits>::NoOpFunctor(pCur->QKey(), pCur->QValue());
                    this->BSTScatterTableKernel<TTraits>::DestructEntry(pCur);
                }
                ++pCur;
            } while (uiCount);
        }
        TTraits::AllocatorType::Deallocate(pTable);
        pTable = 0;
        this->uiSize = 0;
        this->uiFree = 0;
        this->uiLastFree = 0;
    }
    else
    {
        this->uiSize = 0;
        this->uiFree = 0;
        this->uiLastFree = 0;
    }
}

template <class TTraits>
void BSTScatterTableBase<TTraits>::Rehash()
{
    unsigned int uiOldSize = this->uiSize;
    EntryType* pOld = pTable;
    unsigned int uiNewSize = uiOldSize ? uiOldSize * 2 : TTraits::uiMinSize;
    pTable = TTraits::AllocatorType::Allocate(uiNewSize);
    this->SetTableCounters(uiNewSize);
    this->InitializeTable(pTable);
    if (pOld)
    {
        EntryType* pCur = pOld;
        unsigned int uiCount = uiOldSize;
        while (uiCount)
        {
            --uiCount;
            if (pCur->pNext)
            {
                unsigned int uiHash = this->Hash(pCur->QKey());
                this->BSTScatterTableKernel<TTraits>::SetAt(pTable, uiHash, pCur);
            }
            ++pCur;
        }
        TTraits::AllocatorType::Deallocate(pOld);
    }
}

template <class TKey, class TValue>
class BSTDefaultScrapScatterTable : public BSTScatterTableBase<
    BSTScatterTableTraits<
        TKey,
        TValue,
        BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<TKey>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<TKey, TValue, BSTScatterTableDefaultKVStorage> >,
        8> >
{
public:
    typedef BSTScatterTableBase<
        BSTScatterTableTraits<
            TKey,
            TValue,
            BSTScatterTableDefaultKVStorage,
            BSTScatterTableDefaultHashPolicy<TKey>,
            BSTScatterTableScrapAllocator<BSTScatterTableEntry<TKey, TValue, BSTScatterTableDefaultKVStorage> >,
            8> > BaseType;

    BSTDefaultScrapScatterTable(unsigned int auiSize = 8)
        : BaseType(auiSize)
    {
    }
};

template <class TKey, class TValue, class TTable>
struct BSTHashMapTraits
{
    typedef TKey KeyType;
    typedef TValue ValueType;
    typedef TTable TableType;
};

template <class TTraits>
class BSTHashMapBase : public TTraits, public TTraits::TableType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::TableType TableType;

    BSTHashMapBase(unsigned int auiSize = 8)
        : TableType(auiSize)
    {
    }

    bool SetAt(const KeyType& aKey, const ValueType& aValue)
    {
        return this->SetAtImpl(aKey, aValue);
    }

    bool GetAt(const KeyType& aKey, ValueType& arValue) const
    {
        return this->GetAtImpl(aKey, arValue);
    }
};

template <class TKey, class TValue>
class BSTScrapHashMap : public BSTHashMapBase<BSTHashMapTraits<TKey, TValue, BSTDefaultScrapScatterTable<TKey, TValue> > >
{
public:
    typedef BSTHashMapBase<BSTHashMapTraits<TKey, TValue, BSTDefaultScrapScatterTable<TKey, TValue> > > BaseType;

    BSTScrapHashMap(unsigned int auiSize = 8)
        : BaseType(auiSize)
    {
    }
};

namespace
{
    inline bool IsCenterOnly(const float (&arLevelA)[8])
    {
        return (arLevelA[0] == 0.0f && arLevelA[1] == 0.0f && arLevelA[2] != 0.0f);
    }

    void HandleCenterOnlyInput(const float (&arLevelA)[8], float* apOutLevels);

    // src: PC_PDB_2019 0x141afdc60
    void MixToSpeakerConfig(const float (&arLevelA)[8], unsigned int auiChannelMask, float* apOutLevels)
    {
        switch (auiChannelMask)
        {
            case 0xFF:
            case 0x63F:
                apOutLevels[0] = arLevelA[0];
                apOutLevels[1] = arLevelA[1];
                apOutLevels[2] = arLevelA[2];
                apOutLevels[3] = arLevelA[3];
                apOutLevels[4] = arLevelA[4];
                apOutLevels[5] = arLevelA[5];
                apOutLevels[6] = arLevelA[6];
                apOutLevels[7] = arLevelA[7];
                return;

            case 0x3F:
            case 0x60F:
                apOutLevels[0] = arLevelA[0];
                apOutLevels[1] = arLevelA[1];
                apOutLevels[2] = arLevelA[2];
                apOutLevels[3] = arLevelA[3];
                apOutLevels[4] = arLevelA[6];
                apOutLevels[5] = arLevelA[7];
                return;

            case 0x3B:
                HandleCenterOnlyInput(arLevelA, apOutLevels);
                apOutLevels[2] = arLevelA[3];
                apOutLevels[3] = arLevelA[4];
                apOutLevels[4] = arLevelA[5];
                return;

            case 0x33:
                HandleCenterOnlyInput(arLevelA, apOutLevels);
                apOutLevels[2] = arLevelA[4];
                apOutLevels[3] = arLevelA[5];
                return;

            case 0x107:
                apOutLevels[0] = arLevelA[0];
                apOutLevels[1] = arLevelA[1];
                apOutLevels[2] = arLevelA[2];
                apOutLevels[3] = (arLevelA[4] + arLevelA[5]) * 0.5f;
                return;

            case 0x0B:
                HandleCenterOnlyInput(arLevelA, apOutLevels);
                apOutLevels[2] = arLevelA[3];
                return;

            case 0x03:
                HandleCenterOnlyInput(arLevelA, apOutLevels);
                return;

            case 0x04:
                if (IsCenterOnly(arLevelA))
                {
                    apOutLevels[0] = arLevelA[2];
                }
                else
                {
                    apOutLevels[0] = (arLevelA[0] + arLevelA[1]) * 0.5f;
                }
                return;

            default:
                break;
        }

        BSTScrapHashMap<unsigned int, float> levelsMap(8);

        float fleft = arLevelA[0];
        float fright = arLevelA[1];
        if (IsCenterOnly(arLevelA) && (auiChannelMask & 0x2804) == 0)
        {
            fright = arLevelA[2] * 0.5f;
            fleft = fright;
        }

        bool bCenterMapped = false;
        if (auiChannelMask & 0x3)
        {
            levelsMap.SetAt(0x1, fleft);
            levelsMap.SetAt(0x2, fright);
        }
        else if (auiChannelMask & 0xC0)
        {
            levelsMap.SetAt(0x40, fleft);
            levelsMap.SetAt(0x80, fright);
        }
        else if (auiChannelMask & 0x5000)
        {
            levelsMap.SetAt(0x1000, fleft);
            levelsMap.SetAt(0x4000, fright);
        }
        else if (auiChannelMask & 0x4)
        {
            levelsMap.SetAt(0x4, (fleft + fright) * 0.5f);
            bCenterMapped = true;
        }
        else if (auiChannelMask & 0x2000)
        {
            levelsMap.SetAt(0x2000, (fleft + fright) * 0.5f);
            bCenterMapped = true;
        }
        else if (auiChannelMask & 0x800)
        {
            levelsMap.SetAt(0x800, (fleft + fright) * 0.5f);
            bCenterMapped = true;
        }

        if (!bCenterMapped)
        {
            if (auiChannelMask & 0x4)
            {
                levelsMap.SetAt(0x4, arLevelA[2]);
            }
            else if (auiChannelMask & 0x2000)
            {
                levelsMap.SetAt(0x2000, arLevelA[2]);
            }
            else if (auiChannelMask & 0x800)
            {
                levelsMap.SetAt(0x800, arLevelA[2]);
            }
        }

        if (auiChannelMask & 0x8)
        {
            levelsMap.SetAt(0x8, arLevelA[3]);
        }

        fleft = arLevelA[6];
        fright = arLevelA[7];
        bool bBackMapped = false;
        if (auiChannelMask & 0x600)
        {
            levelsMap.SetAt(0x200, fleft);
            levelsMap.SetAt(0x400, fright);
        }
        else if (auiChannelMask & 0x30)
        {
            levelsMap.SetAt(0x10, fleft);
            levelsMap.SetAt(0x20, fright);
            bBackMapped = true;
        }
        else if (auiChannelMask & 0x100)
        {
            levelsMap.SetAt(0x100, (fleft + fright) * 0.5f);
            bBackMapped = true;
        }
        else if (auiChannelMask & 0x28000)
        {
            levelsMap.SetAt(0x8000, fleft);
            levelsMap.SetAt(0x20000, fright);
            bBackMapped = true;
        }
        else if (auiChannelMask & 0x10000)
        {
            levelsMap.SetAt(0x10000, (fleft + fright) * 0.5f);
            bBackMapped = true;
        }

        if (!bBackMapped)
        {
            fleft = arLevelA[4];
            fright = arLevelA[5];
            if (auiChannelMask & 0x30)
            {
                levelsMap.SetAt(0x10, fleft);
                levelsMap.SetAt(0x20, fright);
            }
            else if (auiChannelMask & 0x100)
            {
                levelsMap.SetAt(0x100, (fleft + fright) * 0.5f);
            }
            else if (auiChannelMask & 0x28000)
            {
                levelsMap.SetAt(0x8000, fleft);
                levelsMap.SetAt(0x20000, fright);
            }
            else if (auiChannelMask & 0x10000)
            {
                levelsMap.SetAt(0x10000, (fleft + fright) * 0.5f);
            }
        }

        unsigned int uiOutIdx = 0;
        for (unsigned int uimask = 1; uimask <= 0x20000; uimask <<= 1)
        {
            if (auiChannelMask & uimask)
            {
                float fval = 0.0f;
                levelsMap.GetAt(uimask, fval);
                apOutLevels[uiOutIdx++] = fval;
            }
        }
    }
}
