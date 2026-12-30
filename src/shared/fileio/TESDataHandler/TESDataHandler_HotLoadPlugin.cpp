#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSSIMPLELIST_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

#include <string.h>
#include <stddef.h>
#include <stdint.h>
#include <new>

#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSSimpleList.h"
#include "BSTEventSource.h"
#include "BSTSingletonSDM.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "AIProcess.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "shared/BSIntToType.h"
#include "shared/BSTArrayIterator.h"
#include "shared/ArrayEqualFunctor.h"
#include "types/BGSStoryEvent.h"
#include "types/BGSStoryManagerTreeForm.h"

inline void* operator new(size_t auiSize)
{
    return MemoryManager::Instance().Allocate(auiSize, 0, false);
}

inline int BSstrcpy(char* apDest, size_t auiSize, const char* apSrc)
{
    return strcpy_s(apDest, auiSize, apSrc);
}

inline int BSstrcat(char* apDest, size_t auiSize, const char* apSrc)
{
    return strcat_s(apDest, auiSize, apSrc);
}

inline int BSstricmp(const char* apStr1, const char* apStr2)
{
    return _stricmp(apStr1, apStr2);
}

template <class T>
inline T BSMIN(T a, T b)
{
    return a < b ? a : b;
}

class GridCellArray;
class NiAVObject;
class NiNode;
class NiPoint3;
class TESObjectCELL;
class TESQuest;
class NavMesh;
class PeriodicUpdateTimer;
class PlayerCharacter;
class QueuedPromoteQuestTask;

enum IO_TASK_PRIORITY : int
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5
};

namespace BSContainer
{
    enum ForEachResult : int
    {
        Stop = 0,
        Continue = 1
    };
}


namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);

    // Bits is our name for the two CRC input conversions.
    inline unsigned int Bits(unsigned int aValue) { return aValue; }

    template <class T, class H>
    inline unsigned int Bits(const BSPointerHandle<T,H>& h) { return h.iBits; }

    template <class T>
    inline unsigned int CRC(const T& arData, unsigned int auiStart, BSIntToType<4>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, Bits(arData), auiStart);
        return uiCRC;
    }

    template <class T>
    inline unsigned int CRC(const T& arData, unsigned int auiStart = 0)
    {
        return CRC(arData, auiStart, BSIntToType<sizeof(T)>());
    }
}

namespace BSSystemFileStreamer
{
    void UncacheAll(bool abBlock);
}

extern __declspec(thread) bool TESDataHandler_bHotLoading;
extern __declspec(thread) bool TESDataHandler_bSaveLoad;

// ---------------------------------------------------------------------------
// BSTArrayIterator / BSTArrayAlg / BSScrapArray
// ---------------------------------------------------------------------------
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator() : pCurrent(0) {}
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& arRhs) : pCurrent(arRhs.pCurrent) {}
    ~BSTArrayConstIterator() {}

    const BSTArrayConstIterator& operator=(const BSTArrayConstIterator& arRhs)
    {
        pCurrent = arRhs.pCurrent;
        return *this;
    }

    bool operator!=(const BSTArrayConstIterator& arRhs) const { return pCurrent != arRhs.pCurrent; }
    bool operator==(const BSTArrayConstIterator& arRhs) const { return pCurrent == arRhs.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++() { ++pCurrent; return *this; }

    const T* pCurrent;
};



template <class T, class Functor, class Allocator, class U>
unsigned int Find(const BSTArray<T, Allocator>& arArray, const U& arValue, unsigned int aiStartIndex, const Functor& arFunctor)
{
    const unsigned int uiSize = arArray.size;
    unsigned int uiFound = uint32_t(-1);
    for (unsigned int i = aiStartIndex; i < uiSize && uiFound == uint32_t(-1); ++i)
    {
        if (arFunctor(static_cast<const T*>(arArray.data)[i], arValue))
            uiFound = i;
    }
    return uiFound;
}

template <class T, class Allocator, class U>
unsigned int Find(const BSTArray<T, Allocator>& arArray, const U& arValue, unsigned int aiStartIndex = 0)
{
    return Find(arArray, arValue, aiStartIndex, ArrayEqualFunctor<T, U>());
}

template <class T, class Functor, class Allocator, class U>
bool IsInArray(const BSTArray<T, Allocator>& arArray, const U& arValue, const Functor& arFunctor)
{
    return Find(arArray, arValue, 0, arFunctor) != uint32_t(-1);
}

template <class T, class Allocator, class U>
bool IsInArray(const BSTArray<T, Allocator>& arArray, const U& arValue)
{
    return IsInArray(arArray, arValue, ArrayEqualFunctor<T, U>());
}

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
    ~BSScrapArray()
    {
        Clear(true);
    }

    unsigned int QSize() const { return this->size; }

    void DestructItems(unsigned int aiStart, unsigned int aiCount)
    {
        T* pBuf = static_cast<T*>(this->QBuffer()) + aiStart;
        for (unsigned int i = 0; i < aiCount; ++i)
            (pBuf + i)->~T();
    }

    void Clear(bool abFreeMemory = true)
    {
        if (this->QBuffer())
        {
            DestructItems(0, this->size);
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }

    BSTArrayIterator<T> begin()
    {
        return BSTArrayIterator<T>(!this->size ? 0 : static_cast<T*>(this->QBuffer()));
    }

    BSTArrayIterator<T> end()
    {
        return BSTArrayIterator<T>(!this->size ? 0 : static_cast<T*>(this->QBuffer()) + this->size);
    }

    unsigned int AddUninitialized()
    {
        return this->BSTArrayBase::AddUninitialized(
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this),
            this->QAllocSize(),
            sizeof(T));
    }

    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, const T& arItem)
    {
        T* pSlot = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            if (pSlot + i)
                ::new (pSlot + i) T(arItem);
        }
    }

    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, T&& arItem)
    {
        T* pSlot = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            if (pSlot + i)
                ::new (pSlot + i) T(static_cast<T&&>(arItem));
        }
    }

    unsigned int Add(const T& arItem)
    {
        unsigned int uiIndex = AddUninitialized();
        if (uiIndex != uint32_t(-1))
        {
            ConstructItems(uiIndex, 1, arItem);
        }
        return uiIndex;
    }

    // Q14: The rvalue path constructs directly. The lvalue path checks the index.
    unsigned int Add(T&& arItem)
    {
        unsigned int uiIndex = AddUninitialized();
        ConstructItems(uiIndex, 1, static_cast<T&&>(arItem));
        return uiIndex;
    }

    void MoveItems(unsigned int aiDest, unsigned int aiSrc, unsigned int aiCount)
    {
        this->BSTArrayBase::MoveItems(this->QBuffer(), aiDest, aiSrc, aiCount, sizeof(T));
    }

    void RemoveFast(unsigned int aiIndex, unsigned int aiCount = 1)
    {
        const unsigned int uiSize = this->QSize();
        const unsigned int uiMoveCount = BSMIN(uiSize - aiIndex - aiCount, aiCount);
        MoveItems(aiIndex, uiSize - uiMoveCount, uiMoveCount);
        this->size -= aiCount;
    }

    T& operator[](unsigned int i) { return static_cast<T*>(this->QBuffer())[i]; }
    const T& operator[](unsigned int i) const { return static_cast<const T*>(this->data)[i]; }
};

template <class T>
unsigned int AddUnique(BSScrapArray<T>& arArray, const T& arValue)
{
    unsigned int uiIndex = Find(arArray, arValue);
    if (uiIndex == uint32_t(-1))
        uiIndex = arArray.Add(arValue);
    return uiIndex;
}

template <class T, class Allocator>
class BSTArrayWithOps : public BSTArray<T, Allocator>
{
public:
    BSTArrayConstIterator<T> begin() const
    {
        if (this->size == 0)
            return BSTArrayConstIterator<T>();
        return BSTArrayConstIterator<T>(static_cast<const T*>(this->QBuffer()));
    }

    BSTArrayConstIterator<T> end() const
    {
        if (this->size == 0)
            return BSTArrayConstIterator<T>();
        return BSTArrayConstIterator<T>(static_cast<const T*>(this->QBuffer()) + this->size);
    }

    unsigned int AddHeap(const T& arVal)
    {
        const unsigned int uiIdx = this->BSTArrayBase::AddUninitialized(
            BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), sizeof(T));
        if (uiIdx != uint32_t(-1))
        {
            T* pSlot = static_cast<T*>(this->QBuffer()) + uiIdx;
            if (pSlot)
                *pSlot = arVal;
        }
        return uiIdx;
    }

    template <class TFunctor>
    BSContainer::ForEachResult ForEach(const TFunctor& arFunctor) const
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (const T& item : *this)
        {
            result = arFunctor(item);
            if (result == BSContainer::Stop)
                break;
        }
        return result;
    }
};

static_assert(sizeof(BSScrapArray<unsigned int>) == 0x20, "BSScrapArray size");

// ---------------------------------------------------------------------------
// BSSimpleList helpers (IsInList / AddTail / GetNext)
// ---------------------------------------------------------------------------
template <class T>
class BSSimpleListExt : public BSSimpleList<T>
{
public:
    BSSimpleListExt<T>* GetNext() { return static_cast<BSSimpleListExt<T>*>(this->m_pkNext); }
    const BSSimpleListExt<T>* GetNext() const { return static_cast<const BSSimpleListExt<T>*>(this->m_pkNext); }

    bool IsInList(const T& item) const
    {
        for (const BSSimpleList<T>* pNode = this; pNode; pNode = pNode->m_pkNext)
        {
            if (pNode->m_item == item)
                return true;
        }
        return false;
    }

    void AddTail(const T& item, BSSimpleList<T>* (*apAllocateFn)(T, void*) = 0, void* apArg = 0)
    {
        if (!item)
            return;
        BSSimpleList<T>* pTail = this;
        while (pTail->m_pkNext)
            pTail = pTail->m_pkNext;
        if (pTail->m_item)
            pTail->m_pkNext = apAllocateFn ? apAllocateFn(item, apArg) : new BSSimpleList<T>(item);
        else
            pTail->m_item = item;
    }
};

// ---------------------------------------------------------------------------
// BSTScatterTable / BSTHashMap / BSTScrapHashMap (exact PDB hierarchy)
// ---------------------------------------------------------------------------
class ScrapHeap
{
public:
    void* Allocate(unsigned __int64 auiSize, unsigned __int64 auiAlignment);
    void Deallocate(void* apMem);
};

extern char BSTScatterTableKernel_deadbeef_BSPointerHandle_char;

// HandleDetail and AsKeyStorage are our names for handle-key access by value.
namespace HandleDetail
{
    template <class K, class V>
    struct AsKeyStorage
    {
        AsKeyStorage() {}
        AsKeyStorage(K aKey, const V& arValue) : Key(aKey), Value(arValue) {}
        AsKeyStorage(const AsKeyStorage& arOther) : Key(arOther.Key), Value(arOther.Value) {}
        ~AsKeyStorage() {}

        K QKey() const { return Key; }
        const V& QValue() const { return Value; }
        void SetValue(const V& arValue) { Value = arValue; }
        void Set(K aKey, const V& arValue) { Key = aKey; Value = arValue; }
        void Set(const AsKeyStorage& arOther) { Key = arOther.Key; Value = arOther.Value; }

        K Key;
        V Value;
    };
}

template <class K, class V>
struct BSTScatterTableDefaultKVStorage
{
    BSTScatterTableDefaultKVStorage() {}
    BSTScatterTableDefaultKVStorage(const K& arKey, const V& arValue) : Key(arKey), Value(arValue) {}
    ~BSTScatterTableDefaultKVStorage() {}

    const K& QKey() const { return Key; }
    const V& QValue() const { return Value; }
    void SetValue(const V& arValue) { Value = arValue; }
    void Set(const K& arKey, const V& arValue) { Key = arKey; Value = arValue; }

    K Key;
    V Value;
};

template <class T, class HandleType, class V>
struct BSTScatterTableDefaultKVStorage<BSPointerHandle<T, HandleType>, V>
    : public HandleDetail::AsKeyStorage<BSPointerHandle<T, HandleType>, V>
{
    typedef HandleDetail::AsKeyStorage<BSPointerHandle<T, HandleType>, V> Base;
    BSTScatterTableDefaultKVStorage() {}
    BSTScatterTableDefaultKVStorage(BSPointerHandle<T, HandleType> aKey, const V& arValue)
        : Base(aKey, arValue) {}
    BSTScatterTableDefaultKVStorage(const BSTScatterTableDefaultKVStorage& arOther)
        : Base(arOther) {}
    ~BSTScatterTableDefaultKVStorage() {}
};

template <class K, class V, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<K, V>
{
    BSTScatterTableEntry() : pNext(0) {}
    BSTScatterTableEntry(BSTScatterTableEntry* apNext, const K& aKey, const V& aValue)
        : Storage<K, V>(aKey, aValue)
        , pNext(apNext)
    {}
    ~BSTScatterTableEntry() {}

    BSTScatterTableEntry* pNext;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy
{
    BSTScatterTableDefaultHashPolicy() {}
    ~BSTScatterTableDefaultHashPolicy() {}
    unsigned int Hash(const K& aKey) const
    {
        return BSCRC32::CRC(aKey);
    }
};

template <class Entry>
class BSTScatterTableHeapAllocator
{
public:
};

template <class Entry>
class BSTScatterTableScrapAllocator
{
public:
    BSTScatterTableScrapAllocator()
        : pThreadScrapHeap(MemoryManager::Instance().GetThreadScrapHeap())
    {}
    Entry* Allocate(unsigned int auiCount)
    {
        return reinterpret_cast<Entry*>(
            pThreadScrapHeap->Allocate(static_cast<unsigned __int64>(auiCount) * sizeof(Entry), 16));
    }
    void Deallocate(Entry* apTable)
    {
        pThreadScrapHeap->Deallocate(apTable);
    }
    ScrapHeap* pThreadScrapHeap;
};

template <
    class K,
    class V,
    template <class, class> class Storage,
    class HashPolicy,
    class Allocator,
    unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef K KeyType;
    typedef V ValueType;
    typedef BSTScatterTableEntry<K, V, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
    static const unsigned int uiMinSize = MinSize;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType KeyType;
    typedef typename Traits::ValueType ValueType;
    typedef typename Traits::EntryType EntryType;

    static void NoOpFunctor(const KeyType&, const ValueType&);

    struct NoOpPreviousValueFunctor
    {
        void operator()(const ValueType&) const {}
    };

    BSTScatterTableKernel()
        : uiSize(0)
        , uiFree(0)
        , uiLastFree(0)
        , pTerminator(QTerminatorAddr())
    {}

    static EntryType* QTerminatorAddr()
    {
        return reinterpret_cast<EntryType*>(&BSTScatterTableKernel_deadbeef_BSPointerHandle_char);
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

    static EntryType* GetOccupied(EntryType* apStart, const EntryType* apEnd)
    {
        bool bFound = false;
        while (!bFound && apStart < apEnd)
        {
            if (apStart->pNext)
                bFound = true;
            else
                ++apStart;
        }
        return apStart;
    }

    const EntryType* GetAt(const EntryType* apTable, unsigned int auiHash, const KeyType& aKey) const
    {
        const EntryType* pResult = 0;
        if (apTable)
        {
            const EntryType* pEntry = HashToEntry(apTable, auiHash);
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

    static void ConstructEntry(EntryType* apEntry, EntryType* apNext, const KeyType& aKey, const ValueType& aValue)
    {
        ::new (apEntry) EntryType(apNext, aKey, aValue);
    }

    static void DestructEntry(EntryType* apEntry)
    {
        apEntry->pNext = 0;
        apEntry->~EntryType();
    }

    void InitializeTable(EntryType* apTable, unsigned int auiSize)
    {
        if (apTable)
        {
            while (auiSize)
            {
                --auiSize;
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
        if (0 < uiFree)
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

    template <class PrevFunctor>
    bool SetAt(EntryType* apTable, unsigned int auiHash, const KeyType& aKey, const ValueType& aValue, PrevFunctor& arPrev)
    {
        bool bReturn = false;
        if (apTable)
        {
            EntryType* pBucket = HashToEntry(apTable, auiHash);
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
                        arPrev(pEntry->QValue());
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

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType
{
public:
    typedef typename Traits::KeyType KeyType;
    typedef typename Traits::ValueType ValueType;
    typedef typename Traits::EntryType EntryType;

    struct ConstIterator
    {
        ConstIterator() : pCurr(0), pEnd(0) {}
        ConstIterator(EntryType* apCurr, const EntryType* apEnd) : pCurr(apCurr), pEnd(apEnd) {}
        ConstIterator(const ConstIterator& arRhs) : pCurr(arRhs.pCurr), pEnd(arRhs.pEnd) {}
        ~ConstIterator() {}

        const ConstIterator& operator=(const ConstIterator& arRhs)
        {
            pCurr = arRhs.pCurr;
            pEnd = arRhs.pEnd;
            return *this;
        }

        bool operator!=(const ConstIterator& arRhs) const { return pCurr != arRhs.pCurr; }
        bool operator==(const ConstIterator& arRhs) const { return pCurr == arRhs.pCurr; }

        const ConstIterator& operator++()
        {
            do
            {
                ++pCurr;
            } while (pCurr < pEnd && !pCurr->pNext);
            return *this;
        }

        EntryType* pCurr;
        const EntryType* pEnd;
    };

    struct Iterator : public ConstIterator
    {
        Iterator() : ConstIterator() {}
        Iterator(EntryType* apCurr, const EntryType* apEnd) : ConstIterator(apCurr, apEnd) {}
        Iterator(const Iterator& arRhs) : ConstIterator(arRhs) {}
        ~Iterator() {}

        const Iterator& operator=(const Iterator& arRhs)
        {
            this->pCurr = arRhs.pCurr;
            this->pEnd = arRhs.pEnd;
            return *this;
        }

        const Iterator& operator++()
        {
            ConstIterator::operator++();
            return *this;
        }
    };

    BSTScatterTableBase() : pTable(0) {}

    Iterator BeginImpl()
    {
        EntryType* pCurr = 0;
        const EntryType* pEnd = 0;
        if (pTable)
        {
            pEnd = pTable + this->uiSize;
            pCurr = this->BSTScatterTableKernel<Traits>::GetOccupied(pTable, pEnd);
        }
        return Iterator(pCurr, pEnd);
    }

    Iterator EndImpl()
    {
        EntryType* pEnd = pTable ? (pTable + this->uiSize) : 0;
        return Iterator(pEnd, pEnd);
    }

    void GetAtImpl(const ConstIterator& aIter, KeyType& aKey, ValueType& aValue) const
    {
        if (aIter.pCurr)
        {
            aKey = aIter.pCurr->QKey();
            aValue = aIter.pCurr->QValue();
        }
    }

    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const unsigned int uiHash = this->Hash(aKey);
        const EntryType* pEntry = this->BSTScatterTableKernel<Traits>::GetAt(pTable, uiHash, aKey);
        const bool bFound = (pEntry != 0);
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

    template <class PrevFunctor>
    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue, PrevFunctor& arPrev)
    {
        const unsigned int uiHash = this->Hash(aKey);
        while (!this->BSTScatterTableKernel<Traits>::SetAt(pTable, uiHash, aKey, aValue, arPrev))
        {
            Rehash();
        }
        return true;
    }

    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue)
    {
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor functor;
        return SetAtImpl(aKey, aValue, functor);
    }

    EntryType* pTable;

private:
    void Rehash();

protected:
    ~BSTScatterTableBase();
};

template <class Traits>
BSTScatterTableBase<Traits>::~BSTScatterTableBase()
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
                    BSTScatterTableKernel<Traits>::NoOpFunctor(pCur->QKey(), pCur->QValue());
                    this->BSTScatterTableKernel<Traits>::DestructEntry(pCur);
                }
                ++pCur;
            } while (uiCount);
        }
        Traits::AllocatorType::Deallocate(pTable);
        this->uiSize = 0;
        this->uiFree = 0;
        pTable = 0;
        this->uiLastFree = 0;
    }
    else
    {
        this->uiSize = 0;
        this->uiFree = 0;
        this->uiLastFree = 0;
    }
}

template <class Traits>
void BSTScatterTableBase<Traits>::Rehash()
{
    unsigned int uiOldSize = this->uiSize;
    EntryType* pOld = pTable;
    unsigned int uiNewSize = uiOldSize ? uiOldSize * 2 : Traits::uiMinSize;
    pTable = Traits::AllocatorType::Allocate(uiNewSize);
    this->SetTableCounters(uiNewSize);
    this->InitializeTable(pTable, uiNewSize);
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
                this->BSTScatterTableKernel<Traits>::SetAt(pTable, uiHash, pCur);
            }
            ++pCur;
        }
        Traits::AllocatorType::Deallocate(pOld);
    }
}

template <
    class K,
    class V,
    template <class, class> class Storage,
    template <class> class HashPolicy,
    template <class> class Allocator,
    unsigned int MinSize>
class BSTScatterTable
    : public BSTScatterTableBase<
        BSTScatterTableTraits<
            K, V, Storage, HashPolicy<K>, Allocator<BSTScatterTableEntry<K, V, Storage> >, MinSize> >
{
public:
};

template <class K, class V>
struct BSTDefaultScatterTable
    : public BSTScatterTable<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

template <class K, class V>
class BSTDefaultScrapScatterTable
    : public BSTScatterTableBase<
        BSTScatterTableTraits<
            K, V, BSTScatterTableDefaultKVStorage,
            BSTScatterTableDefaultHashPolicy<K>,
            BSTScatterTableScrapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
{
public:
};

template <class K, class V, class Table>
struct BSTHashMapTraits
{
    typedef K KeyType;
    typedef V ValueType;
    typedef Table TableType;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::TableType
{
public:
    typedef typename Traits::KeyType KeyType;
    typedef typename Traits::ValueType ValueType;
    typedef typename Traits::TableType::Iterator Iterator;
    typedef typename Traits::TableType::ConstIterator ConstIterator;

    Iterator Begin() { return this->BeginImpl(); }
    Iterator End() { return this->EndImpl(); }
    void GetAt(const ConstIterator& aIter, KeyType& aKey, ValueType& aValue) const { this->GetAtImpl(aIter, aKey, aValue); }
    bool GetAt(const KeyType& aKey, ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
    bool SetAt(const KeyType& aKey, const ValueType& aValue) { return this->SetAtImpl(aKey, aValue); }
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<K, V, Table<K, V> > >
{
public:
};

template <class K, class V>
class BSTScrapHashMap : public BSTHashMapBase<BSTHashMapTraits<K, V, BSTDefaultScrapScatterTable<K, V> > >
{
public:
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSTHashMap<unsigned int, TESForm*, BSTDefaultScatterTable> AllFormsMap;
typedef BSTScrapHashMap<ObjectRefHandle, const char*> LoadedRefModelMap;

static_assert(sizeof(AllFormsMap) == 0x30, "AllFormsMap size");
static_assert(sizeof(LoadedRefModelMap) == 0x30, "LoadedRefModelMap size");
static_assert(sizeof(AllFormsMap::Iterator) == 0x10, "AllFormsMap::Iterator size");
static_assert(offsetof(AllFormsMap, uiSize) == 0x0c, "AllFormsMap uiSize");
static_assert(offsetof(AllFormsMap, pTerminator) == 0x18, "AllFormsMap pTerminator");
static_assert(offsetof(AllFormsMap, pTable) == 0x28, "AllFormsMap pTable");
static_assert(offsetof(LoadedRefModelMap, uiSize) == 0x0c, "LoadedRefModelMap uiSize");
static_assert(offsetof(LoadedRefModelMap, pTerminator) == 0x18, "LoadedRefModelMap pTerminator");
static_assert(offsetof(LoadedRefModelMap, pThreadScrapHeap) == 0x20, "LoadedRefModelMap pThreadScrapHeap");
static_assert(offsetof(LoadedRefModelMap, pTable) == 0x28, "LoadedRefModelMap pTable");

extern AllFormsMap* TESForm_pAllForms;

// ---------------------------------------------------------------------------
// Game classes
// ---------------------------------------------------------------------------
// PC_PDB_2019 field layout. Our nested stand-ins describe only the stored data.
struct TESFullName : BaseFormComponent
{
    struct BGSLocalizedString { BSFixedString StringData; } strFullName;
};

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    void RemoveObstaclesAndDoors();
    void RemoveReference(TESObjectREFR*);
    void Detach(bool, bool);
    void ClearWaterObjects();
    void ClearReference3D();
    void Clear3D();
    void AttachToWorld(NiNode*);
    void AttachModels(bool);
    void AddReference(TESObjectREFR*, bool);
    void AddObstaclesAndDoors();
    void FreeCellHfCollision();
    void SetupCellHfCollision();

    bool GetAttached() const { return cCellState == 8; }

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    uint8_t cCellState;
};

static_assert(offsetof(TESObjectCELL, cCellState) == 0x44, "TESObjectCELL cCellState");

struct GridCell
{
    TESObjectCELL* pCell;
};

class GridArray
{
public:
    virtual ~GridArray();
    int iCenterX;
    int iCenterY;
    unsigned int iDimension;
};

class GridCellArray : public GridArray
{
public:
    GridCell* Get(unsigned int x, unsigned int y) const;

    template <class TFunctor>
    BSContainer::ForEachResult ForEachAttachedCell(const TFunctor& arFunctor, TESObjectCELL* apStartCell = 0)
    {
        (void)apStartCell;
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (unsigned int x = 0; x < iDimension; ++x)
        {
            for (unsigned int y = 0; y < iDimension; ++y)
            {
                TESObjectCELL* pCell = Get(x, y)->pCell;
                if (pCell && pCell->GetAttached())
                {
                    if (arFunctor(*pCell) == BSContainer::Stop)
                    {
                        result = BSContainer::Stop;
                        break;
                    }
                }
            }
            if (result == BSContainer::Stop)
                break;
        }
        return result;
    }

};

static_assert(offsetof(GridCellArray, iDimension) == 0x10, "GridCellArray iDimension");

namespace BSResource { namespace Archive2 { struct StreamOpenedEvent; } }
struct PositionPlayerEvent;
class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent>
{
public:
    void CancelMasterFileLoads();
    void ResumeMasterFileLoads();
    TESObjectCELL* GetSkyCell() const;
    void PurgeBufferedCells();
    void UpdateLoadedAreaBound(bool);
    bool IsCellLoaded(TESObjectCELL*, bool);
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL*, NiPoint3*);

    TESObjectCELL* GetInterior() const { return pInteriorCell; }
    NiNode* GetRoot() const { return pObjRoot; }

    template <class TFunctor>
    BSContainer::ForEachResult ForEachLoadedCell(const TFunctor& arFunc, TESObjectCELL* apStartCell = 0) const
    {
        if (TESObjectCELL* pInterior = GetInterior())
        {
            return arFunc(*pInterior);
        }
        else
        {
            BSContainer::ForEachResult result = pGridCellA->ForEachAttachedCell(arFunc, apStartCell);
            if (result == BSContainer::Continue)
            {
                TESObjectCELL* pSkyCell = GetSkyCell();
                if (pSkyCell && pSkyCell->GetAttached())
                    result = arFunc(*pSkyCell);
            }
            return result;
        }
    }

    class GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    class NiDirectionalLight* pObjLight;
    class NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
};

static_assert(offsetof(TES, pGridCellA) == 0x18, "TES pGridCellA");
static_assert(offsetof(TES, pObjRoot) == 0x20, "TES pObjRoot");
static_assert(offsetof(TES, pInteriorCell) == 0x58, "TES pInteriorCell");

extern TES* tes;

class PlayerCharacter : public Actor
{
public:
};
extern NiPointer<PlayerCharacter> pPlayer;

class ModelLoader;
extern ModelLoader* BSTSingletonSDMBase_pinstanceS_ModelLoader;

class ModelLoader : public BSTSingletonSDM<ModelLoader, BSTSingletonSDMOpStaticBuffer>
{
public:
    static ModelLoader* QInstance() { return BSTSingletonSDMBase_pinstanceS_ModelLoader; }

    bool IsReferenceQueued(const TESObjectREFR*) const;
    void QueueReference(TESObjectREFR*, IO_TASK_PRIORITY, bool);
};

struct BSHandleEntry
{
    unsigned int uiFlags;
    BSHandleRefObject* pObject;
};

extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;
template <class T, class Mgr>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPtr)
    {
        const unsigned int uiHandle = arHandle.iBits;
        if (uiHandle)
        {
            const unsigned int uiIndex = uiHandle & 0x1fffffu;
            const unsigned int uiAge = uiHandle & 0x3e00000u;
            BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arPtr = static_cast<T*>(rEntry.pObject);
            if (!(rEntry.uiFlags & (1u << 26)) ||
                (rEntry.uiFlags & 0x3e00000u) != uiAge ||
                (arPtr->m_uiRefCount >> 11) != uiIndex)
            {
                arHandle.iBits = 0;
                arPtr = 0;
            }
        }
        else
        {
            arPtr = 0;
        }
        return static_cast<T*>(arPtr) != 0;
    }
};

template <class TInterface>
class BSPointerHandleSmartPointer : public NiPointer<Actor>
{
public:
    BSPointerHandleSmartPointer(ActorHandle ahHandle)
    {
        TInterface::GetSmartPointer(ahHandle, *this);
    }
    ~BSPointerHandleSmartPointer() {}
};

class ProcessLists;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

class ProcessLists : public BSTEventSink<PositionPlayerEvent>, public BSTSingletonSDM<ProcessLists, BSTSingletonSDMOpStaticBuffer>
{
public:
    static ProcessLists* QInstance() { return BSTSingletonSDMBase_pinstanceS_ProcessLists; }

    void AddActorToTempChangeList(Actor*);

    const BSTArrayWithOps<ActorHandle, BSTArrayHeapAllocator>* QHighProcessArray() const
    {
        return static_cast<const BSTArrayWithOps<ActorHandle, BSTArrayHeapAllocator>*>(&HighActorHandleArray);
    }

    struct BSSemaphore { void* hSemaphore; } MovementSyncSema;
    float fCrimeUpdateTimer;
    float fRemoveExcessDeadTimer;
    int iNumberHighActors;
    int iNumberFullyEnabledHighActors;
    int iCrimeNumber;
    ActorHandle hStatdetect;
    bool bRunDetection;
    bool bShowDetectionStats;
    bool bProcessHigh;
    bool bProcessLow;
    bool bProcessMHigh;
    bool bProcessMLow;
    bool bProcessSche;
    bool bShowSubtitle;
    bool bUpdatingLowList;
    float fSecondsPassedNoProcess;
    BSTArray<ActorHandle, BSTArrayHeapAllocator> HighActorHandleArray;
};

static_assert(offsetof(ProcessLists, HighActorHandleArray) == 0x40, "ProcessLists HighActorHandleArray");

class NiFile
{
public:
    enum OpenMode { Read = 0 };
};

struct FORM
{
    unsigned int form, length, flags, iFormID, iVersionControl;
    unsigned short sFormVersion, sVCVersion;
};

struct FILE_HEADER
{
    float fVersion;
    unsigned int iFormCount, iNextFormID;
};

// Our names for the stored timestamp and string layouts.
struct _FILETIME { unsigned int dwLowDateTime, dwHighDateTime; };
struct FileStringFields { char* pString; unsigned short sLen, sMaxLen; };

class TESFile
{
public:
    TESFile(const char*, const char*, unsigned int, NiFile::OpenMode, TESFile*);
    bool IsCompiledFile() const;
    bool OpenTES(NiFile::OpenMode, bool);
    bool FindForm(TESForm*);
    bool GetSmallFile() const;
    void SetCompileIndex(unsigned char);
    void SetSmallCompileIndex(unsigned short asIndex) { sSmallFileCompileIndex = asIndex; }
    bool GenIndexTable(BSSimpleList<TESFile*>*, bool);
    void SetChecked(bool);
    const char* GetFilename() const { return m_Filename; }

    unsigned int m_lastError;
    TESFile* pThreadSafeParent;
    BSTHashMap<unsigned int, TESFile*, BSTDefaultScatterTable> ThreadSafeFileMap;
    struct PageCachePointer { void* pObject; } spPageCache;
    class BSFile* m_pLockedFile;
    BSFile* m_pFile;
    class TESBitArrayFile* pFormUserDataBitArray;
    TESBitArrayFile* pFormVersionBitArray;
    TESBitArrayFile* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char* m_pBuffer;
    unsigned int m_uiBufferAllocSize, m_firstCellOffset, m_currCellOffset;
    TESObjectCELL* m_pCurrCell;
    unsigned int m_currRefOffset;
    FORM m_currentform;
    unsigned int m_currentchunkID, m_actualChunkSize, m_filesize, m_fileoffset, m_formoffset, m_chunkoffset;
    FORM m_saveform;
    unsigned int m_saveformoffset, m_savechunkoffset;
    BSSimpleList<struct FORM_GROUP*> m_grouplist;
    bool bHasGroups;
    struct Info
    {
        _FILETIME AccessTime, ModifyTime, CreateTime;
        unsigned __int64 uiFileSize;
    } m_FileInfo;
    FILE_HEADER fileHeaderInfo;
    unsigned int m_Flags;
    BSSimpleList<char*> listMasters;
    BSSimpleList<union _ULARGE_INTEGER*> listMastersData;
    unsigned int iMasterCount;
    TESFile** m_pMasterPtrs;
    _FILETIME DeletedFormTime;
    unsigned char cCompileIndex;
    uint16_t sSmallFileCompileIndex;
    FileStringFields cCreatedBy, cSummary;
    char* pDecompressedFormBuffer;
    unsigned int iDecompressedFormBufferSize;
    void* pReservedDecompressionBuffer;
    unsigned int iReservedDecompressionBufferSize;
    struct InteriorCellOffsetDataStruct;
    BSTArray<InteriorCellOffsetDataStruct, BSTArrayHeapAllocator>* pInteriorCellOffsetData;
};

static_assert(offsetof(TESFile, m_Filename) == 0x70, "TESFile m_Filename");
static_assert(offsetof(TESFile, sSmallFileCompileIndex) == 0x372, "TESFile sSmallFileCompileIndex");
static_assert(sizeof(TESFile) == 0x3c0, "TESFile size");

struct TESFileCollection
{
    BSTArray<TESFile*, BSTArrayHeapAllocator> FileA;
    BSTArray<TESFile*, BSTArrayHeapAllocator> SmallFileA;

    bool IsInCollection(TESFile* apFile) const
    {
        return IsInArray(FileA, apFile) || IsInArray(SmallFileA, apFile);
    }

    uint32_t AddNormalFile(TESFile* apFile)
    {
        return static_cast<BSTArrayWithOps<TESFile*, BSTArrayHeapAllocator>*>(&FileA)->AddHeap(apFile);
    }

    uint32_t AddSmallFile(TESFile* apFile)
    {
        return static_cast<BSTArrayWithOps<TESFile*, BSTArrayHeapAllocator>*>(&SmallFileA)->AddHeap(apFile);
    }
};

static_assert(offsetof(TESFileCollection, SmallFileA) == 0x18, "TESFileCollection SmallFileA");

struct BGSHotloadCompletedEvent
{
};

template <class T>
struct NiTPrimitiveArray
{
    virtual ~NiTPrimitiveArray();
    T* m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};

template <class T>
struct NiTList
{
    struct NiTListItem;
    NiTListItem* m_pkHead;
    NiTListItem* m_pkTail;
    struct AntiBloatAllocator { unsigned int m_uiCount; } m_kAllocator;
};

class TESDataHandler
    : public BSTEventSource<BGSHotloadCompletedEvent>
    , public BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer>
{
public:
    void HotLoadPlugin(const char*);
    void InitAllForms();
    bool ConstructObjectList(TESFile*, bool);
    bool ConstructObject(TESFile*, bool, TESForm*, bool);

    BSSimpleListExt<TESFile*>* GetFileList()
    {
        return static_cast<BSSimpleListExt<TESFile*>*>(&listFiles);
    }

    TESFile* GetListFile(const char* pname)
    {
        if (pname)
        {
            for (BSSimpleListExt<TESFile*>* pList = GetFileList(); pList; pList = pList->GetNext())
            {
                TESFile* pFile = pList->m_item;
                if (!pFile)
                    break;
                if (BSstricmp(pname, pFile->GetFilename()) == 0)
                    return pFile;
            }
        }
        return 0;
    }

    void SetSaveLoad(bool abNewbool)
    {
        TESDataHandler_bSaveLoad = abNewbool;
    }

    // Q14: AddCompiledFile is our name for this inline helper.
    void AddCompiledFile(TESFile* apFile)
    {
        if (!CompiledFileCollection.IsInCollection(apFile))
        {
            if (apFile->GetSmallFile())
            {
                const uint32_t uiIdx = CompiledFileCollection.AddSmallFile(apFile);
                apFile->SetCompileIndex(0xfe);
                apFile->SetSmallCompileIndex(static_cast<uint16_t>(uiIdx));
            }
            else
            {
                const uint32_t uiIdx = CompiledFileCollection.AddNormalFile(apFile);
                apFile->SetCompileIndex(static_cast<unsigned char>(uiIdx));
                apFile->SetSmallCompileIndex(0);
            }
        }
    }

    void BSTEventSource_BGSHotloadCompletedEvent_Notify(const BGSHotloadCompletedEvent&);

    class TESObjectList* pObjectList;
    BSTArray<TESForm*, BSTArrayHeapAllocator> pFormArrayA[159];
    class TESRegionList* pRegionList;
    NiTPrimitiveArray<TESObjectCELL*> arrayInteriorCells;
    NiTPrimitiveArray<class BGSAddonNode*> arrayAddonNodes;
    NiTList<TESForm*> listBadForms;
    unsigned int iNextID;
    TESFile* pActiveFile;
    BSSimpleList<TESFile*> listFiles;
    TESFileCollection CompiledFileCollection;
};

static_assert(offsetof(TESDataHandler, listFiles) == 0xfb0, "TESDataHandler listFiles");
static_assert(offsetof(TESDataHandler, CompiledFileCollection) == 0xfc0, "TESDataHandler CompiledFileCollection");

class TESFileArray
{
public:
    TESFile** entries;
    unsigned int count;

    unsigned int QNumElements() const { return count; }

    bool IsInArray(TESFile* file) const
    {
        const unsigned int length = QNumElements();
        return IndexInArray(file) != length;
    }

protected:
    unsigned int IndexInArray(TESFile*) const;
};

class NavMeshObstacleManager;
extern NavMeshObstacleManager* BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;

class NavMeshObstacleManager : public BSTSingletonSDM<NavMeshObstacleManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    static NavMeshObstacleManager* QInstance() { return BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager; }

    void ForceUpdateAllObstacles();
    void ClearAllObstacles();
};

class IOManager
{
public:
    void LoadQueuedPriority(IO_TASK_PRIORITY);
};

struct QUEST_DATA
{
    float fQuestDelayTime;
    unsigned short usFlags;
    unsigned char ucPriority;
    unsigned char ucQuestType;
};


struct BSTSmallIndexScatterTableUtil {};
template <class Access>
struct BSTSmallIndexScatterTable : BSTSmallIndexScatterTableUtil, Access
{
    unsigned int* pTableA;
    unsigned int uiSize, uiMask, uiAvail, uiLastFree;
};

class TESQuest : public BGSStoryManagerTreeForm, public TESFullName
{
public:
    bool FillAliases(const BGSStoryEvent*, PeriodicUpdateTimer*, bool*);

    bool QEnabled() const { return (data.usFlags & 1) != 0; }
    bool QStopping() const { return ((data.usFlags >> 7) & 1) != 0; }
    bool QWaitingOnPromote() const { return spPromoteTask != 0; }
    bool QRunning() const { return bAlreadyRun && QEnabled() && !QStopping() && !QWaitingOnPromote(); }

    BSTArray<class BGSQuestInstanceText*, BSTArrayHeapAllocator> InstanceDataA;
    unsigned int uiCurrentInstanceID;
    struct FileOffset { TESFile* first; unsigned int second; };
    BSTArray<FileOffset, BSTArrayHeapAllocator> FileOffsetA;
    BSTArray<class BGSBaseAlias*, BSTArrayHeapAllocator> pAliasesA;
    BSTHashMap<unsigned int, class BGSLocation*, BSTDefaultScatterTable> pAliasedLocMap;
    struct AliasedHandles;
    BSTArray<AliasedHandles, BSTArrayHeapAllocator> hAliasedHandlesA;
    BSReadWriteLock AliasAccessLock;
    BGSLocation* pNonDormantLocation;
    class TESGlobal* pQuestCompleteXPGlobal;
    BSFixedString cSWFFile;
    QUEST_DATA data;
    unsigned int uiEventID;
    BSTArray<class TESQuestStage*, BSTArrayHeapAllocator> m_listStages;
    BSTArray<class BGSQuestObjective*, BSTArrayHeapAllocator> m_listObjectives;
    struct ListStagesAccess {};
    struct ListObjectivesAccess {};
    struct AliasesAccess {};
    BSTSmallIndexScatterTable<ListStagesAccess> StageTable;
    BSTSmallIndexScatterTable<ListObjectivesAccess> ObjectiveTable;
    BSTSmallIndexScatterTable<AliasesAccess> AliasesTable;
    struct TESCondition { class TESConditionItem* pHead; } objConditions, StoryManagerConditions;
    typedef BSTArray<class TESTopic*, BSTArrayHeapAllocator> TopicArray;
    BSTHashMap<class BGSDialogueBranch*, TopicArray*, BSTDefaultScatterTable> BranchedDialogueA[2];
    TopicArray TopicsA[6];
    BSTArray<class BGSScene*, BSTArrayHeapAllocator> ScenesA;
    BSTArray<TESGlobal*, BSTArrayHeapAllocator>* pTextGlobalA;
    unsigned int uiTotalRefsAliased;
    unsigned short usCurrentStage;
    bool bAlreadyRun;
    FileStringFields cFormEditorID;
    const BGSStoryEvent* pStartEventData;
    NiPointer<QueuedPromoteQuestTask> spPromoteTask;
};

static_assert(offsetof(TESQuest, data) == 0xf0, "TESQuest data");
static_assert(offsetof(TESQuest, bAlreadyRun) == 0x2b6, "TESQuest bAlreadyRun");
static_assert(offsetof(TESQuest, spPromoteTask) == 0x2d0, "TESQuest spPromoteTask");

class BGSStoryTeller;
extern BGSStoryTeller* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;

class BGSStoryTeller : public BSTSingletonSDM<BGSStoryTeller, BSTSingletonSDMOpStaticBuffer>
{
public:
    static BGSStoryTeller* QInstance() { return BSTSingletonSDMBase_pinstanceS_BGSStoryTeller; }

    void BeginStartUpQuest(TESQuest*);
};

struct TESChildCell { virtual ~TESChildCell(); };

class TESObjectLAND : public TESForm, public TESChildCell
{
public:
    void Detach3D();
    void MarkLoaded(bool);
    bool LoadVertices(bool, bool);

    struct OBJ_LAND { unsigned int iFlags; } Data;
    TESObjectCELL* pParentCell;
};

static_assert(offsetof(TESObjectLAND, pParentCell) == 0x30, "TESObjectLAND pParentCell");

class NavMesh : public TESForm
{
public:
};

extern IOManager* pIOManager_2;
extern const char str_esp[];
extern const char* sLocalMasterPath_uValue_str;

// Helper, WithOps and Ext suffixes, RefSlot names and obstacle functor names are ours.
// Derived helpers supply member functions absent from shared headers.
struct TESFormHelper : public TESForm
{
    TESFile* TESForm_GetOwnerMaster() const;
    static TESForm* TESForm_GetFormByNumericID(unsigned int);

    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }
    bool IsInFile(TESFile* apFile) const { return SourceFiles.pArray && SourceFiles.pArray->IsInArray(apFile); }
    bool GetInitialized() const { return ((iFormFlags >> 3) & 1) != 0; }
    bool GetDisabled() const { return ((iFormFlags >> 11) & 1) != 0; }
    bool GetDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }
    bool GetDisabledOrDeleted() const { return GetDisabled() || GetDeleted(); }
    Actor* IsActor() { return (cFormType == 0x41) ? static_cast<Actor*>(static_cast<TESObjectREFR*>(static_cast<TESForm*>(this))) : 0; }
};

struct TESObjectREFRHelper : public TESObjectREFR
{
    const char* TESObjectREFR_GetModel() const;
    ObjectRefHandle TESObjectREFR_GetHandle();
    void TESObjectREFR_AttachSound(bool);

    TESObjectCELL* GetParentCell() const { return pParentCell; }
    TESForm* GetObjectReference() const { return reinterpret_cast<TESForm*>(data.pObjectReference); }
    // Our names for the intervening virtual slots omitted by the shared header.
    virtual void RefSlot74();
    virtual void RefSlot75();
    virtual void RefSlot76();
    virtual void RefSlot77();
    virtual void RefSlot78();
    virtual void RefSlot79();
    virtual void RefSlot80();
    virtual void RefSlot81();
    virtual void RefSlot82();
    virtual void RefSlot83();
    virtual void RefSlot84();
    virtual void RefSlot85();
    virtual void RefSlot86();
    virtual void RefSlot87();
    virtual void RefSlot88();
    virtual void RefSlot89();
    virtual void RefSlot90();
    virtual void RefSlot91();
    virtual void RefSlot92();
    virtual void RefSlot93();
    virtual void RefSlot94();
    virtual void RefSlot95();
    virtual void RefSlot96();
    virtual void RefSlot97();
    virtual void RefSlot98();
    virtual void RefSlot99();
    virtual void RefSlot100();
    virtual void RefSlot101();
    virtual void RefSlot102();
    virtual void RefSlot103();
    virtual void RefSlot104();
    virtual void RefSlot105();
    virtual void RefSlot106();
    virtual void RefSlot107();
    virtual void RefSlot108();
    virtual void RefSlot109();
    virtual void RefSlot110();
    virtual void RefSlot111();
    virtual void RefSlot112();
    virtual void RefSlot113();
    virtual void RefSlot114();
    virtual void RefSlot115();
    virtual void RefSlot116();
    virtual void RefSlot117();
    virtual void RefSlot118();
    virtual void RefSlot119();
    virtual void RefSlot120();
    virtual void RefSlot121();
    virtual void RefSlot122();
    virtual void RefSlot123();
    virtual void RefSlot124();
    virtual void RefSlot125();
    virtual void RefSlot126();
    virtual void RefSlot127();
    virtual void RefSlot128();
    virtual void RefSlot129();
    virtual void RefSlot130();
    virtual void RefSlot131();
    virtual void RefSlot132();
    virtual void RefSlot133();
    virtual void RefSlot134();
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject* ap3D, bool abUpdateBound);
    virtual void RefSlot137();
    virtual void RefSlot138();
    virtual void RefSlot139();
    virtual NiAVObject* Get3D() const;
};

struct ActorHelper : public Actor
{
    void Actor_ForceUpdateCachedMovementType();
    void SetCurrentAIProcess(AIProcess* apProcess) { pCurrentProcess = apProcess; }
};

AIProcess* AIProcess_ctor(AIProcess*);
namespace
{
    struct ObstacleAdder
    {
        BSContainer::ForEachResult operator()(TESObjectCELL& arCell) const
        {
            arCell.AddObstaclesAndDoors();
            return BSContainer::Continue;
        }
    };

    struct ObstacleRemover
    {
        BSContainer::ForEachResult operator()(TESObjectCELL& arCell) const
        {
            arCell.RemoveObstaclesAndDoors();
            return BSContainer::Continue;
        }
    };
}

// src: PC_PDB_2019 0x14011b8c0
void TESDataHandler::HotLoadPlugin(const char* apPluginName)
{
    BSSystemFileStreamer::UncacheAll(true);
    TESDataHandler_bHotLoading = true;

    BSScrapArray<unsigned int> formIDsFromPlugin;
    BSScrapArray<TESForm*> runningQuests;
    LoadedRefModelMap loadedRefModelMap;

    tes->CancelMasterFileLoads();
    char szFileName[260];
    BSstrcpy(szFileName, sizeof(szFileName), apPluginName);
    if (!strstr(szFileName, str_esp))
        BSstrcat(szFileName, sizeof(szFileName), str_esp);

    tes->ForEachLoadedCell(ObstacleRemover());
    NavMeshObstacleManager::QInstance()->ForceUpdateAllObstacles();
    NavMeshObstacleManager::QInstance()->ClearAllObstacles();

    BSScrapArray<NavMesh*> pluginNavMeshes;
    bool bReloadCells = false;
    bool bCellsDetached = false;
    // Q14: Initialize with the other flags, before the first pass. bNeedsCompile is our name.
    bool bNeedsCompile = false;
    unsigned int uiPlayerCellID = 0;

    AllFormsMap::Iterator allFormsIter = TESForm_pAllForms->Begin();
    // Q14: Cache each pass's end iterator. The two end variable names are ours.
    AllFormsMap::Iterator allFormsEnd = TESForm_pAllForms->End();
    TESForm* pForm = 0;

    for (; allFormsIter != allFormsEnd; ++allFormsIter)
    {
        unsigned int uiKey;
        TESForm_pAllForms->GetAt(allFormsIter, uiKey, pForm);
        if (pForm)
        {
            const unsigned int type = static_cast<TESFormHelper*>(pForm)->GetFormType();
            if (type == 0x50)
            {
                TESQuest* pQuest = static_cast<TESQuest*>(pForm);
                if (pQuest->QRunning())
                {
                    runningQuests.Add(pForm);
                }
            }
            else if (type == 0x40)
            {
                TESObjectREFRHelper* pRef = static_cast<TESObjectREFRHelper*>(static_cast<TESObjectREFR*>(pForm));
                TESObjectCELL* pCell = pRef->GetParentCell();
                if (pCell && tes->IsCellLoaded(pCell, false))
                {
                    const char* pmodel = pRef->TESObjectREFR_GetModel();
                    if (pmodel)
                    {
                        loadedRefModelMap.SetAt(pRef->TESObjectREFR_GetHandle(), pmodel);
                    }
                }
            }
        }
    }

    TESFile* pFile = GetListFile(szFileName);
    if (pFile)
    {
        SetSaveLoad(true);
        if (pFile->IsCompiledFile())
        {
            pFile->OpenTES(NiFile::Read, false);
            allFormsIter = TESForm_pAllForms->Begin();
            allFormsEnd = TESForm_pAllForms->End();
            pForm = 0;
            for (; allFormsIter != allFormsEnd; ++allFormsIter)
            {
                unsigned int uiKey;
                TESForm_pAllForms->GetAt(allFormsIter, uiKey, pForm);
                if (pForm && static_cast<TESFormHelper*>(pForm)->IsInFile(pFile))
                {
                    const unsigned int type = static_cast<TESFormHelper*>(pForm)->GetFormType();
                    if (type == 0x3f || type == 0x4a)
                        continue;

                    formIDsFromPlugin.Add(pForm->GetFormID());

                    if (pForm->IsReference() && !bReloadCells)
                    {
                        TESObjectREFRHelper* pRef = static_cast<TESObjectREFRHelper*>(static_cast<TESObjectREFR*>(pForm));
                        const TESForm* pBase = pRef->GetObjectReference();
                        if (pBase && (pBase->GetFormID() == 0x15 || pBase->GetFormID() == 0x1f || pBase->GetFormID() == 0x20) &&
                            tes->IsCellLoaded(pRef->GetParentCell(), false))
                        {
                            bReloadCells = true;
                        }
                        else if (pRef->Get3D())
                        {
                            pRef->Set3D(0, false);
                        }
                    }
                }
            }

            if (bReloadCells)
            {
                tes->PurgeBufferedCells();
                TESObjectREFRHelper* pPlayerRef = static_cast<TESObjectREFRHelper*>(static_cast<TESObjectREFR*>(static_cast<PlayerCharacter*>(pPlayer)));
                if (TESObjectCELL* pPlayerCell = pPlayerRef->GetParentCell())
                {
                    uiPlayerCellID = pPlayerCell->GetFormID();
                    pPlayerCell->RemoveReference(pPlayerRef);
                }
                tes->ForEachLoadedCell([](TESObjectCELL& arCell) -> BSContainer::ForEachResult {
                    arCell.Detach(true, false);
                    arCell.ClearWaterObjects();
                    arCell.ClearReference3D();
                    arCell.Clear3D();
                    return BSContainer::Continue;
                });
                bCellsDetached = true;
            }

            for (unsigned int pluginFormsIter : formIDsFromPlugin)
            {
                TESForm_pAllForms->GetAt(pluginFormsIter, pForm);
                if (TESFile* pMaster = static_cast<TESFormHelper*>(pForm)->TESForm_GetOwnerMaster())
                {
                    pMaster->OpenTES(NiFile::Read, false);
                    if (pMaster->FindForm(pForm))
                        ConstructObject(pMaster, false, pForm, false);
                }
                else if (pForm->cFormType == 0x4c)
                {
                    pForm->TESForm::SetDelete(true);
                    NavMesh* pNavMesh = static_cast<NavMesh*>(pForm);
                    pluginNavMeshes.Add(pNavMesh);
                }
                else
                {
                    pForm->SetDelete(true);
                }
            }

        }
        else
        {
            bNeedsCompile = true;
        }
        SetSaveLoad(false);
    }
    else
    {
        pFile = new TESFile(sLocalMasterPath_uValue_str, szFileName, 0, NiFile::Read, 0);
        if (!GetFileList()->IsInList(pFile))
            GetFileList()->AddTail(pFile);
        bNeedsCompile = true;
    }

    if (pFile)
    {
        if (bNeedsCompile)
        {
            pFile->OpenTES(NiFile::Read, false);
            AddCompiledFile(pFile);
            pFile->GenIndexTable(&listFiles, true);
            pFile->SetChecked(true);
        }
        SetSaveLoad(true);
        ConstructObjectList(pFile, false);

        allFormsIter = TESForm_pAllForms->Begin();
        allFormsEnd = TESForm_pAllForms->End();
        pForm = 0;
        for (; allFormsIter != allFormsEnd; ++allFormsIter)
        {
            unsigned int uiKey;
            TESForm_pAllForms->GetAt(allFormsIter, uiKey, pForm);
            if (pForm && static_cast<TESFormHelper*>(pForm)->IsInFile(pFile) &&
                (!static_cast<TESFormHelper*>(pForm)->GetInitialized() || pForm->cFormType == 0x4b))
            {
                AddUnique(formIDsFromPlugin, pForm->GetFormID());

                if (pForm->cFormType == 0x4c)
                {
                    const unsigned int uiNavIdx = Find(pluginNavMeshes, pForm);
                    if (uiNavIdx != uint32_t(-1))
                        pluginNavMeshes.RemoveFast(uiNavIdx, 1);
                }
                else if (pForm->IsReference() && !bReloadCells)
                {
                    TESObjectREFRHelper* pRef = static_cast<TESObjectREFRHelper*>(static_cast<TESObjectREFR*>(pForm));
                    const TESForm* pBase = pRef->GetObjectReference();
                    if (pBase && (pBase->GetFormID() == 0x15 || pBase->GetFormID() == 0x1f || pBase->GetFormID() == 0x20))
                    {
                        if (tes->IsCellLoaded(pRef->GetParentCell(), false))
                            bReloadCells = true;
                    }
                }
            }
        }

        InitAllForms();
        SetSaveLoad(false);

        if (bReloadCells)
        {
            tes->PurgeBufferedCells();
            if (!bCellsDetached)
            {
                {
                  TESObjectREFRHelper* pPlayerRef = static_cast<TESObjectREFRHelper*>(static_cast<TESObjectREFR*>(static_cast<PlayerCharacter*>(pPlayer)));
                  if (TESObjectCELL* pPlayerCell = pPlayerRef->GetParentCell())
                  {
                      uiPlayerCellID = pPlayerCell->GetFormID();
                      pPlayerCell->RemoveReference(pPlayerRef);
                  }
                }
                tes->ForEachLoadedCell([](TESObjectCELL& arCell) -> BSContainer::ForEachResult {
                    arCell.Detach(true, false);
                    arCell.ClearWaterObjects();
                    arCell.ClearReference3D();
                    arCell.Clear3D();
                    return BSContainer::Continue;
                });
            }

            tes->ForEachLoadedCell([](TESObjectCELL& arCell) -> BSContainer::ForEachResult {
                arCell.AttachToWorld(tes->GetRoot());
                arCell.AttachModels(true);
                return BSContainer::Continue;
            });

            pForm = TESFormHelper::TESForm_GetFormByNumericID(uiPlayerCellID);
            if (pForm && pForm->cFormType == 0x3f)
                static_cast<TESObjectCELL*>(pForm)->AddReference(pPlayer, false);
        }
        else
        {
            AllFormsMap::Iterator reload3DIter = TESForm_pAllForms->Begin();
            AllFormsMap::Iterator reload3DEnd = TESForm_pAllForms->End();
            for (; reload3DIter != reload3DEnd; ++reload3DIter)
            {
                unsigned int uiKey;
                TESForm_pAllForms->GetAt(reload3DIter, uiKey, pForm);
                if (pForm && pForm->IsReference())
                {
                    TESObjectREFRHelper* pRef = static_cast<TESObjectREFRHelper*>(static_cast<TESObjectREFR*>(pForm));
                    TESObjectCELL* pCell = pRef->GetParentCell();
                    if (pCell && tes->IsCellLoaded(pCell, false) &&
                        !ModelLoader::QInstance()->IsReferenceQueued(pRef))
                    {
                        const char* pModel = pRef->TESObjectREFR_GetModel();
                        if (pModel)
                        {
                            const char* pOldModel = 0;
                            if (loadedRefModelMap.GetAt(pRef->TESObjectREFR_GetHandle(), pOldModel) && pOldModel != pModel)
                            {
                                pRef->Set3D(0, true);
                                ModelLoader::QInstance()->QueueReference(pRef, tes->GetCellPriority(pCell, 0), false);
                            }
                        }
                    }
                }
            }
        }

        for (unsigned int pluginFormsIter : formIDsFromPlugin)
        {
            TESForm_pAllForms->GetAt(pluginFormsIter, pForm);
            if (pForm)
            {
                if (pForm->IsReference())
                {
                    TESObjectREFRHelper* pRef = static_cast<TESObjectREFRHelper*>(static_cast<TESObjectREFR*>(pForm));
                    Actor* pActor = static_cast<TESFormHelper*>(pForm)->IsActor();
                    if (pActor)
                    {
                        if (!pActor->pCurrentProcess)
                        {
                            // Q14: Spell out allocation and the constructor call for the shared data-only class.
                            void* pMem = MemoryManager::Instance().Allocate(sizeof(AIProcess), 0, false);
                            static_cast<ActorHelper*>(pActor)->SetCurrentAIProcess(pMem ? AIProcess_ctor(static_cast<AIProcess*>(pMem)) : 0);
                        }
                        ProcessLists::QInstance()->AddActorToTempChangeList(pActor);
                    }

                    if (!bReloadCells)
                    {
                        TESObjectCELL* pCell = pRef->GetParentCell();
                        if (static_cast<TESFormHelper*>(pForm)->GetDisabledOrDeleted())
                        {
                            if (pCell && tes->IsCellLoaded(pCell, false) && pRef->Get3D())
                                pRef->Set3D(0, true);
                        }
                        else if (pCell && tes->IsCellLoaded(pCell, false) && !pRef->Get3D() &&
                                 !ModelLoader::QInstance()->IsReferenceQueued(pRef))
                        {
                            if (pCell->GetAttached())
                            {
                                pRef->TESObjectREFR_AttachSound(true);
                                ModelLoader::QInstance()->QueueReference(pRef, tes->GetCellPriority(pCell, 0), false);
                            }
                        }
                    }
                }
                else if (pForm->cFormType == 0x50 && IsInArray(runningQuests, pForm))
                {
                    TESQuest* pQuest = static_cast<TESQuest*>(pForm);
                    pQuest->FillAliases(0, 0, 0);
                    BGSStoryTeller::QInstance()->BeginStartUpQuest(pQuest);
                }
                else if (pForm->cFormType == 0x4b)
                {
                    TESObjectLAND* pLand = static_cast<TESObjectLAND*>(pForm);
                    const bool bLoaded = tes->IsCellLoaded(pLand->pParentCell, false);
                    pLand->Detach3D();
                    if (bLoaded)
                        pLand->pParentCell->FreeCellHfCollision();
                    pLand->MarkLoaded(false);
                    pLand->LoadVertices(bLoaded, bLoaded);
                    if (bLoaded)
                        pLand->pParentCell->SetupCellHfCollision();
                }
            }
        }

        for (unsigned int i = 0; i < pluginNavMeshes.QSize(); ++i)
            pluginNavMeshes[i]->SetDelete(true);

        tes->ForEachLoadedCell(ObstacleAdder());
        NavMeshObstacleManager::QInstance()->ForceUpdateAllObstacles();
        pIOManager_2->LoadQueuedPriority(IO_TASK_PRIORITY_HIGH);
        tes->UpdateLoadedAreaBound(true);

        // Q14: The smart pointer constructor takes a copy for handle lookup. ActorPtr is our name.
        typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > ActorPtr;
        ProcessLists::QInstance()->QHighProcessArray()->ForEach([](const ActorPtr& spActor) -> BSContainer::ForEachResult {
            if (spActor != 0)
                static_cast<ActorHelper*>(static_cast<Actor*>(spActor))->Actor_ForceUpdateCachedMovementType();
            return BSContainer::Continue;
        });
    }

    BSTEventSource_BGSHotloadCompletedEvent_Notify(BGSHotloadCompletedEvent());
    TESDataHandler_bHotLoading = false;
    tes->ResumeMasterFileLoads();
}
