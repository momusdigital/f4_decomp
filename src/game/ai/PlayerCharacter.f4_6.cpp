// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <string.h>
#include <new>
#include "shared/BSIntToType.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTArrayIterator.h"
#include "types/BGSQuestObjective.h"
#include "types/BGSInstancedQuestObjective.h"

// @f4 0x140ea4e80  game/ai/PlayerCharacter.cpp:7345
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

struct MemoryContextScope
{
    explicit MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

namespace BSCRC32
{
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}


template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    explicit BSTArray(uint32_t auiReserve)
    {
        BSTArrayAllocatorFunctor<TAllocator> kFunctor(this);
        InitialReserve(kFunctor, auiReserve, sizeof(T));
    }
    ~BSTArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            this->size = 0;
        }
    }

    bool QEmpty() const { return size == 0; }
    uint32_t QSize() const { return size; }
    T& operator[](uint32_t i) { return this->QBuffer()[i]; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    int Find(const T& arItem) const
    {
        int iIndex = -1;
        uint32_t uiSize = size;
        for (uint32_t i = 0; i < uiSize && iIndex == -1; ++i)
        {
            if (static_cast<const T*>(this->data)[i] == arItem)
                iIndex = i;
        }
        return iIndex;
    }

    uint32_t Add(const T& arItem)
    {
        uint32_t uiIndex;
        {
            BSTArrayAllocatorFunctor<TAllocator> kFunctor(this);
            uiIndex = AddUninitialized(kFunctor, this->capacity, sizeof(T));
        }
        if (uiIndex != 0xFFFFFFFF)
            new (&static_cast<T*>(this->data)[uiIndex]) T(arItem);
        return uiIndex;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
    explicit BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};

template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage
{
    BSTScatterTableDefaultKVStorage(const TLookup& aKey, const TStored& aValue) : Key(aKey), Value(aValue) {}
    TLookup Key;
    TStored Value;
};

template <class TLookup, class TStored, template <class, class> class TKVStorage>
struct BSTScatterTableEntry : public TKVStorage<TLookup, TStored>
{
    BSTScatterTableEntry(const TLookup& aKey, const TStored& aValue, BSTScatterTableEntry* apNext)
        : TKVStorage<TLookup, TStored>(aKey, aValue), pNext(apNext)
    {
    }
    TStored& QValue() { return this->Value; }
    const TLookup& QKey() const { return this->Key; }
    const TStored& QValue() const { return this->Value; }

    BSTScatterTableEntry* pNext;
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

template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const ValueType&) {}
    };

    unsigned int HashToIndex(unsigned int auiHash) const { return auiHash & (uiSize - 1); }

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = apTable + HashToIndex(aHashValue);
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    EntryType* GetNewEntry(EntryType* apTable);

    template <class TFunctor>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue, TFunctor& arPreviousValueHandler);

    template <class TFunctor>
    __forceinline bool RemoveAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, TFunctor& arFunctor)
    {
        if (!apTable)
            return false;
        EntryType* pEntry = apTable + HashToIndex(auiHashValue);
        if (!pEntry->pNext)
            return false;
        EntryType* pPrev = 0;
        do
        {
            if (pEntry->QKey() == aKey)
            {
                arFunctor(pEntry->QValue());
                EntryType* pNext = pEntry->pNext;
                if (pNext == pTerminator)
                {
                    if (pPrev)
                        pPrev->pNext = pTerminator;
                    pEntry->pNext = 0;
                }
                else
                {
                    pEntry->pNext = 0;
                    memcpy_s(pEntry, sizeof(EntryType), pNext, sizeof(EntryType));
                    pNext->pNext = 0;
                }
                ++uiFree;
                return true;
            }
            pPrev = pEntry;
            pEntry = pEntry->pNext;
        } while (pEntry != pTerminator);
        return false;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// @f4-second-body 0x140ed4130
template <class TTraits>
template <class TFunctor>
bool BSTScatterTableKernel<TTraits>::SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue, TFunctor& arPreviousValueHandler)
{
    if (!apTable)
        return false;

    EntryType* pBucket = apTable + HashToIndex(auiHashValue);
    if (!pBucket->pNext)
    {
        new (pBucket) EntryType(aKey, aValue, pTerminator);
        --uiFree;
        return true;
    }

    EntryType* pCurr = pBucket;
    do
    {
        if (pCurr->QKey() == aKey)
        {
            arPreviousValueHandler(pCurr->QValue());
            pCurr->QValue() = aValue;
            return true;
        }
        pCurr = pCurr->pNext;
    } while (pCurr != pTerminator);

    EntryType* pFree = GetNewEntry(apTable);
    if (!pFree)
        return false;

    EntryType* pHome = apTable + HashToIndex(this->Hash(pBucket->QKey()));
    if (pBucket == pHome)
    {
        new (pFree) EntryType(aKey, aValue, pBucket->pNext);
        pBucket->pNext = pFree;
    }
    else
    {
        EntryType* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;

        memcpy_s(pFree, sizeof(EntryType), pBucket, sizeof(EntryType));
        pPrev->pNext = pFree;

        new (pBucket) EntryType(aKey, aValue, pTerminator);
    }
    return true;
}

template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef BSTScatterTableKernel<TTraits> KernelType;
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const EntryType* pEntry = KernelType::GetAt(pTable, this->Hash(aKey), aKey);
        bool bFound = (pEntry != 0);
        if (bFound) aValue = pEntry->QValue();
        return bFound;
    }

    template <class TFunctor>
    __forceinline bool SetAtImpl(const KeyType& aKey, const ValueType& aValue, TFunctor& arPreviousValue)
    {
        unsigned int uiHash = this->Hash(aKey);
        while (!KernelType::SetAt(pTable, uiHash, aKey, aValue, arPreviousValue))
            Rehash();
        return true;
    }

    template <class TFunctor>
    __forceinline bool RemoveAtImpl(const KeyType& aKey, TFunctor& arFunctor)
    {
        return KernelType::RemoveAt(pTable, this->Hash(aKey), aKey, arFunctor);
    }

private:
    void Rehash();

public:
    EntryType* pTable;
};

template <class TLookup, class TStored, template <class, class> class TKVStorage, template <class> class THashPolicy,
          template <class> class TAllocator, unsigned int uiMinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TKVStorage, THashPolicy<TLookup>,
                                                                         TAllocator<BSTScatterTableEntry<TLookup, TStored, TKVStorage> >, uiMinSize> >
{
};

template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy,
                                                       BSTScatterTableHeapAllocator, 8>
{
};

template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::TableType TableType;

    bool GetAt(const KeyType& aKey, ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
    __forceinline bool SetAt(const KeyType& aKey, const ValueType& aValue)
    {
        typename TableType::KernelType::NoOpPreviousValueFunctor functor;
        return this->SetAtImpl(aKey, aValue, functor);
    }
    __forceinline bool RemoveAt(const KeyType& aKey)
    {
        typename TableType::KernelType::NoOpPreviousValueFunctor functor;
        return this->RemoveAtImpl(aKey, functor);
    }
};

template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

class TESQuest;
class TESQuestTarget;



class QuestTargetArray : public BSTArray<TESQuestTarget*, BSTArrayHeapAllocator>
{
public:
    QuestTargetArray(const BSScrapArray<TESQuestTarget*>& arTargets);
    bool CheckRepath();

    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* apPtr) { MemoryManager::Instance().Deallocate(apPtr, false); }

    uint64_t uiRepathData;   // +0x18
};

// TESQuest::UpdateCurrentTargets (into the quest's persistent array)
void TESQuest_UpdateCurrentTargets_QuestTargetArray(TESQuest* apQuest, QuestTargetArray* apTargets, BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>& arObjectives, bool abForceRepath);
// TESQuest::UpdateCurrentTargets (into a scrap array)
void TESQuest_UpdateCurrentTargets_BSScrapArray(TESQuest* apQuest, BSScrapArray<TESQuestTarget*>& arTargets, BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>& arObjectives, bool abForceRepath);

class PlayerCharacter
{
public:
    void RefreshQuestTargets();

    char pad0000[0x630];
    BSSpinLock QuestTargetLock;                                                         // +0x630
    char pad0638[0x7d8 - 0x638];
    BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> listObjectives;         // +0x7d8
    BSTHashMap<TESQuest*, QuestTargetArray*, BSTDefaultScatterTable> QuestTargets;      // +0x7f0
    char pad0820[0xdfd - 0x820];
    uint8_t bRefreshQuestTargets : 1;                                                   // +0xdfd
};

// src: PC_PDB_2019 0x140ea4e80
void PlayerCharacter::RefreshQuestTargets()
{
    MemoryContextScope kContext(0x66);
    BSAutoLock<BSSpinLock> kLock(QuestTargetLock);

    BSScrapArray<TESQuest*> questArray(128);
    BSTArrayIterator<BGSInstancedQuestObjective> itObj = listObjectives.begin();
    BSTArrayIterator<BGSInstancedQuestObjective>* pitObj = &itObj;
    for (BSTArrayIterator<BGSInstancedQuestObjective> endObj = listObjectives.end(); *pitObj != endObj; ++*pitObj)
    {
        TESQuest* pQuest = (**pitObj).pObjective->pOwnerQuest;
        if (pQuest && questArray.Find(pQuest) == -1)
            questArray.Add(pQuest);
    }

    bool bRepathed = false;
    BSTArrayIterator<TESQuest*> itQuest = questArray.begin();
    BSTArrayIterator<TESQuest*>* pitQuest = &itQuest;
    for (BSTArrayIterator<TESQuest*> endQuest = questArray.end(); *pitQuest != endQuest; ++*pitQuest)
    {
        TESQuest* pcurrQuest = **pitQuest;
        QuestTargetArray* ptargetArray;
        if (QuestTargets.GetAt(pcurrQuest, ptargetArray))
        {
            bool bForce = bRefreshQuestTargets;
            if (!bForce && !bRepathed && ptargetArray->CheckRepath())
            {
                bRepathed = true;
                bForce = bRepathed;
            }
            TESQuest_UpdateCurrentTargets_QuestTargetArray(pcurrQuest, ptargetArray, listObjectives, bForce);
            if (ptargetArray->QSize() == 0)
            {
                QuestTargets.RemoveAt(pcurrQuest);
                ptargetArray->~QuestTargetArray();
                QuestTargetArray::operator delete(ptargetArray);
            }
        }
        else
        {
            BSScrapArray<TESQuestTarget*> temparray(16);
            TESQuest_UpdateCurrentTargets_BSScrapArray(pcurrQuest, temparray, listObjectives, bRefreshQuestTargets);
            if (temparray.QSize())
            {
                ptargetArray = new QuestTargetArray(temparray);
                QuestTargets.SetAt(pcurrQuest, ptargetArray);
            }
        }
    }

    bRefreshQuestTargets = false;
}
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
