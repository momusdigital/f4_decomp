#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#include "shared/NiQuaternion.h"
#include "shared/SubgraphIdentifier.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/_FILETIME.h"

// Q14: the engine's global deallocation over its memory manager
inline void operator delete(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

namespace BSStringUtilities
{
    char* Rstrip(char* apString);
}


// src: PC_PDB_2019 (the absolute position after the vtable)
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(int aiNumBytes) = 0;
    virtual unsigned __int64 GetPosition() const = 0;
    virtual void SetEndianSwap(bool abDoSwap) = 0;
    virtual unsigned __int64 DoRead(void* apvBuffer, unsigned __int64 auiBytes) = 0;
    virtual unsigned __int64 DoWrite(const void* apvBuffer, unsigned __int64 auiBytes) = 0;

    unsigned __int64 Read(void* apvBuffer, unsigned __int64 auiBytes)
    {
        unsigned __int64 uiRead = DoRead(apvBuffer, auiBytes);
        m_uiAbsoluteCurrentPos += uiRead;
        return uiRead;
    }

    unsigned __int64 m_uiAbsoluteCurrentPos;
};

// src: PC_PDB_2019 (class, the base and the members, 0x30)
class BSResourceNiBinaryStream : public NiBinaryStream
{
public:
    unsigned int GetLine(char* apBuffer, unsigned int auiMaxBytes, int aiDelimiter);

    void* spStream;
    void* pBuffer;
    unsigned __int64 uiStreamPos;
    int eLastError;
};

// SaveLoadBinaryHelpers::LoadString
void SaveLoadBinaryHelpers_LoadFixedString(BSResourceNiBinaryStream& arStream, BSFixedString& arString);





template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    explicit BSTArray(unsigned int auiInitialCount) { InitialReserve(auiInitialCount); }
    ~BSTArray() { Clear(true); }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    bool InitialReserve(unsigned int auiCount)
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<TAllocator>(this), auiCount, sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        unsigned int uiIndex = AddUninitialized(static_cast<IAllocatorFunctor&>(BSTArrayAllocatorFunctor<TAllocator>(this)), this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + uiIndex) T(arItem);
        return uiIndex;
    }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->data);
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

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

template <class T0, class T1>
struct BSTTuple
{
    T0 first;
    T1 second;
};

namespace TupleUtils
{
    template <class T0, class T1>
    struct FirstObjectSortingFunctor
    {
    };
}

template <class T, class TFunctor, class TAllocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, TAllocator>& arA, const TFunctor& arFunctor, unsigned int auiLow, unsigned int auiHigh);
template <class T, class TFunctor, class TAllocator>
void ArrayQuickSortRecursive(BSTArray<T, TAllocator>& arA, const TFunctor& arFunctor, unsigned int auiLow, unsigned int auiHigh);

// Q14: the sort's first level, inlined over the array
template <class T, class TFunctor, class TAllocator>
inline void ArrayQuickSort(BSTArray<T, TAllocator>& arA, const TFunctor& arFunctor)
{
    unsigned int uiCount = arA.size;
    if (uiCount > 1)
    {
        unsigned int uiHigh = uiCount - 1;
        if (uiHigh != 0)
        {
            unsigned int uiPivot = ArrayPartitionRecursive(arA, arFunctor, 0, uiHigh);
            if (uiPivot != 0)
                ArrayQuickSortRecursive(arA, arFunctor, 0, uiPivot - 1);
            if (uiPivot < arA.size - 1)
                ArrayQuickSortRecursive(arA, arFunctor, uiPivot + 1, uiHigh);
        }
    }
}

// src: PC_PDB_2019 (the reference count first)
class BoundAnimationData
{
public:
    ~BoundAnimationData();

    unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apPtr)
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount));
    }
    template <class T>
    static void Release(T* apPtr)
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&apPtr->uiRefCount)) == 0)
            delete apPtr;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.pPtr;
        pPtr = pNew;
        if (pNew)
            RefManager::Acquire(pNew);
    }
    ~BSTSmartPointer()
    {
        T* pOld = pPtr;
        if (pOld)
            RefManager::Release(pOld);
    }

    T* pPtr;
};


template <class K>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class K, class V, class S>
struct BSTScatterTableEntry
{
    BSTScatterTableEntry(const K& arKey, const V& arValue) : key(arKey), value(arValue) {}

    K key;
    V value;
    BSTScatterTableEntry* pNext;
};


template <class K, class V, class S, class H, class A, int N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
};

extern char BSTScatterTableKernel_deadbeef_BSFixedString_BSTScatterTableHeapAllocator;   // the scatter tables' end-of-chain sentinel

template <class Traits>
class BSTScatterTableKernel
{
public:
    static void NoOpFunctor(const typename Traits::key_type& arKey, const typename Traits::value_type& arValue);

    unsigned __int64 unk00;
};

// Q14: the scatter table's fields and its inline insert, as the engine's template code reads
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type K;
    typedef typename Traits::value_type V;
    typedef typename Traits::entry_type Entry;

    BSTScatterTableBase() : uiCapacity(0), uiFree(0), uiLastFree(0), pSentinel(reinterpret_cast<Entry*>(&BSTScatterTableKernel_deadbeef_BSFixedString_BSTScatterTableHeapAllocator)), pEntries(0) {}
    // Q14: inlined into the owner's scope in the game
    __forceinline ~BSTScatterTableBase()
    {
        if (pEntries)
        {
            Entry* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount--)
            {
                if (pEntry->pNext)
                {
                    BSTScatterTableKernel<Traits>::NoOpFunctor(pEntry->key, pEntry->value);
                    pEntry->pNext = 0;
                    pEntry->~Entry();
                }
                ++pEntry;
            }
            MemoryManager::Instance().Deallocate(pEntries, false);
        }
    }

    void Reserve(unsigned int auiCount) { ReserveImpl(auiCount); }

    static unsigned int Hash(const K& arKey)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        return uiCRC;
    }

    Entry* GetFreeEntry()
    {
        Entry* pFree = 0;
        if (uiFree)
        {
            do
            {
                uiLastFree = (uiLastFree - 1) & (uiCapacity - 1);
                Entry* pEntry = &pEntries[uiLastFree];
                if (!pEntry->pNext)
                    pFree = pEntry;
            } while (!pFree);
            --uiFree;
        }
        return pFree;
    }

    // Q14: inlined into the insert in the game
    __forceinline bool SetAt(Entry* apEntries, unsigned int auiHash, const K& arKey, const V& arValue)
    {
        if (!apEntries)
            return false;
        Entry* pIdeal = &apEntries[auiHash & (uiCapacity - 1)];
        if (!pIdeal->pNext)
        {
            new (pIdeal) Entry(arKey, arValue);
            --uiFree;
            pIdeal->pNext = pSentinel;
            return true;
        }
        Entry* pEntry = pIdeal;
        do
        {
            if (pEntry->key.pData == arKey.pData)
            {
                pEntry->value = arValue;
                return true;
            }
            pEntry = pEntry->pNext;
        } while (pEntry != pSentinel);
        Entry* pFree = GetFreeEntry();
        if (!pFree)
            return false;
        Entry* pHome = &apEntries[Hash(pIdeal->key) & (uiCapacity - 1)];
        if (pIdeal == pHome)
        {
            Entry* pNext = pIdeal->pNext;
            new (pFree) Entry(arKey, arValue);
            pFree->pNext = pNext;
            pIdeal->pNext = pFree;
        }
        else
        {
            Entry* pPrev = pHome;
            while (pPrev->pNext != pIdeal)
                pPrev = pPrev->pNext;
            memcpy_s(pFree, sizeof(Entry), pIdeal, sizeof(Entry));
            pPrev->pNext = pFree;
            new (pIdeal) Entry(arKey, arValue);
            pIdeal->pNext = pSentinel;
        }
        return true;
    }

    // Q14: the insert is inlined into the caller in the game
    __forceinline void Insert(const K& arKey, const V& arValue)
    {
        const unsigned int uiHash = Hash(arKey);
        while (!SetAt(pEntries, uiHash, arKey, arValue))
            Rehash();
    }

protected:
    void ReserveImpl(unsigned int auiCount);

private:
    void Rehash();
    bool MoveEntry(Entry* apEntries, unsigned int auiHash, Entry* apEntry);
    Entry* GetNewEntry(Entry* apIdeal);

public:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pSentinel;
    unsigned __int64 uiAllocatorPad;
    Entry* pEntries;
};

// Q14: same-unit bodies of the table's out-of-line members (they change only the table they are called on)
template <class Traits>
void BSTScatterTableBase<Traits>::ReserveImpl(unsigned int auiCount)
{
    if (auiCount && !pEntries && !uiCapacity)
    {
        unsigned int uiNewCapacity = 1;
        for (unsigned int uiBits = 31; uiNewCapacity < auiCount && uiBits--;)
            uiNewCapacity += uiNewCapacity;
        pEntries = static_cast<Entry*>(MemoryManager::Instance().Allocate(uiNewCapacity * sizeof(Entry), 0, false));
        if (pEntries)
        {
            uiCapacity = uiNewCapacity;
            uiFree = uiNewCapacity;
            uiLastFree = uiNewCapacity;
            Entry* pEntry = pEntries;
            for (unsigned int uiCount = uiNewCapacity; uiCount; --uiCount, ++pEntry)
                pEntry->pNext = 0;
        }
    }
}

template <class Traits>
typename BSTScatterTableBase<Traits>::Entry* BSTScatterTableBase<Traits>::GetNewEntry(Entry*)
{
    return GetFreeEntry();
}

template <class Traits>
bool BSTScatterTableBase<Traits>::MoveEntry(Entry* apEntries, unsigned int auiHash, Entry* apEntry)
{
    if (!apEntries)
        return false;
    Entry* pIdeal = &apEntries[auiHash & (uiCapacity - 1)];
    if (!pIdeal->pNext)
    {
        memcpy_s(pIdeal, sizeof(Entry), apEntry, sizeof(Entry));
        pIdeal->pNext = pSentinel;
        --uiFree;
        return true;
    }
    Entry* pFree = GetNewEntry(pIdeal);
    Entry* pHome = &apEntries[Hash(pIdeal->key) & (uiCapacity - 1)];
    if (pHome == pIdeal)
    {
        memcpy_s(pFree, sizeof(Entry), apEntry, sizeof(Entry));
        pFree->pNext = pIdeal->pNext;
        pIdeal->pNext = pFree;
    }
    else
    {
        Entry* pPrev = pHome;
        while (pPrev->pNext != pIdeal)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(Entry), pIdeal, sizeof(Entry));
        pPrev->pNext = pFree;
        memcpy_s(pIdeal, sizeof(Entry), apEntry, sizeof(Entry));
        pIdeal->pNext = pSentinel;
    }
    return true;
}

template <class Traits>
void BSTScatterTableBase<Traits>::Rehash()
{
    const unsigned int uiOldCapacity = uiCapacity;
    Entry* const pOldEntries = pEntries;
    const unsigned int uiNewCapacity = uiOldCapacity ? uiOldCapacity * 2 : 8;
    Entry* pNewEntries = static_cast<Entry*>(MemoryManager::Instance().Allocate(uiNewCapacity * sizeof(Entry), 0, false));
    uiCapacity = uiNewCapacity;
    uiFree = uiNewCapacity;
    pEntries = pNewEntries;
    uiLastFree = uiNewCapacity;
    if (pNewEntries)
    {
        Entry* pEntry = pNewEntries;
        for (unsigned int uiCount = uiNewCapacity; uiCount; --uiCount, ++pEntry)
            pEntry->pNext = 0;
    }
    if (pOldEntries)
    {
        Entry* pEntry = pOldEntries;
        for (unsigned int uiCount = uiOldCapacity; uiCount--; ++pEntry)
        {
            if (pEntry->pNext)
                MoveEntry(pEntries, Hash(pEntry->key), pEntry);
        }
        MemoryManager::Instance().Deallocate(pOldEntries, false);
    }
}

struct BSTDefaultScatterTable;

template <class K, class V, class Table>
class BSTHashMap : public BSTScatterTableKernel<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
                       BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >,
                   public BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
                       BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

// Q14: the table's members are compiled ahead of the reader, as in the game's unit
template class BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, BSTScatterTableDefaultKVStorage> >, 8> >;

namespace
{
    // src: PC_PDB_2019 (struct, 0x70: the clip name, its offset and the three keyed tracks)
    struct AnimBoundDataTemp
    {
        ~AnimBoundDataTemp();

        BSFixedString animationName;
        float fOffset;
        BSScrapArray<BSTTuple<float, NiPoint3> > positionsA;
        BSScrapArray<BSTTuple<float, NiQuaternion> > rotationsA;
        BSScrapArray<BSTTuple<float, BSFixedString> > annotationsA;
    };

    void ReadBoundAnimDataBinary(unsigned int auiVersion, BSResourceNiBinaryStream& arFileToReadFrom, BSScrapArray<AnimBoundDataTemp>& arDataA);
    void ReadBoundAnimDataPlainText(unsigned int auiVersion, BSResourceNiBinaryStream& arFileToReadFrom, BSScrapArray<AnimBoundDataTemp>& arDataA);
}

struct SubgraphClipData;

class AnimationClipDataSingleton
{
private:
    bool ReadSubgraphDataHelper(BSResourceNiBinaryStream& arFileToReadFrom, SubgraphIdentifier const& arIdentifierC, _FILETIME const& arSavedTimeC,
                                bool abShouldStoreC, bool abAlwaysInMemoryC, bool abShouldBoundAnimationsLinkC);
    bool AddBoundAnimationDataHelper(const BSFixedString& arAnimationName, float afOffset, const BSScrapArray<BSTTuple<float, NiPoint3> >& arPositionsA,
                                     const BSScrapArray<BSTTuple<float, NiQuaternion> >& arRotationsA,
                                     const BSScrapArray<BSTTuple<float, BSFixedString> >& arAnnotationsA, bool abAlwaysInMemory, bool abAddRef,
                                     bool abShouldBoundAnimationsLink, BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>& arspData);
    void AddSubgraphDataHelper(const SubgraphIdentifier& arIdentifierC, const BSFixedString& arAnimationFilepath,
                               BSTHashMap<BSFixedString, BSFixedString, BSTDefaultScatterTable>& arSubgraphAnimationMapping,
                               BSTArray<BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>& arBoundAnimationDataA,
                               const _FILETIME& arSavedTimeC, bool abAlwaysInMemoryC, bool abShouldBoundAnimationsLinkC);
    bool StoreSubgraphData(const SubgraphIdentifier& arIdentifierC, SubgraphClipData* apData);
    SubgraphClipData* FindSubgraphData(const SubgraphIdentifier& arIdentifierC)
    {
        SubgraphClipData* pFound = 0;
        SubgraphEntry* pEntry = pSubgraphEntries;
        if (pEntry)
        {
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, arIdentifierC.ulIdentifier, 0);
            pEntry += uiHash & (uiSubgraphCapacity - 1);
            if (pEntry->pNext)
            {
                do
                {
                    if (pEntry->key.ulIdentifier == arIdentifierC.ulIdentifier)
                    {
                        pFound = pEntry->value;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry != pSubgraphSentinel);
            }
        }
        return pFound;
    }
    void ReleaseSubgraphData(SubgraphClipData* apData);
    void GrowSubgraphData();
    void LinkSubgraphData(const SubgraphIdentifier& arIdentifierC);
    bool StoreBoundAnimationData(const BSFixedString& arAnimationName, BoundAnimationData* apData);
    void GrowBoundAnimationData();
    void LinkBoundAnimationData(BoundAnimationData* apData, BoundAnimationData* apOther);
    BoundAnimationData* FindBoundAnimationData(const BSFixedString& arAnimationName)
    {
        BoundAnimationData* pFound = 0;
        OffsetEntry* pEntry = pOffsetEntries;
        if (pEntry)
        {
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arAnimationName.pData), 0);
            pEntry += uiHash & (uiOffsetCapacity - 1);
            if (pEntry->pNext)
            {
                do
                {
                    if (pEntry->key.pData == arAnimationName.pData)
                    {
                        pFound = pEntry->value;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry != pOffsetSentinel);
            }
        }
        return pFound;
    }

public:
    void* pSinkVtable00;
    void* pSinkVtable08;
    unsigned __int64 uiSingletonPad10;
    unsigned __int64 uiClipGeneratorData18, uiClipGeneratorData20, uiClipGeneratorData28, uiClipGeneratorData30, uiClipGeneratorData38, uiClipGeneratorData40;
    struct OffsetEntry
    {
        BSFixedString key;
        BoundAnimationData* value;
        OffsetEntry* pNext;
    };
    unsigned int uiOffsetPad48, uiOffsetPad4C;
    unsigned int uiOffsetCapacity, uiOffsetFree;
    unsigned int uiOffsetLastFree, uiOffsetPad5C;
    OffsetEntry* pOffsetSentinel;
    unsigned __int64 uiOffsetAllocatorPad;
    OffsetEntry* pOffsetEntries;
    struct SubgraphEntry
    {
        SubgraphIdentifier key;
        SubgraphClipData* value;
        SubgraphEntry* pNext;
    };
    unsigned int uiSubgraphPad78, uiSubgraphPad7C;
    unsigned int uiSubgraphCapacity, uiSubgraphFree;
    unsigned int uiSubgraphLastFree, uiSubgraphPad8C;
    SubgraphEntry* pSubgraphSentinel;
    unsigned __int64 uiSubgraphAllocatorPad;
    SubgraphEntry* pSubgraphEntries;
    BSReadWriteLock ClipDataSingletonLock;
};
// Q14: the clip data of one subgraph takes over the mapping table and the bound animation array it is built from
struct SubgraphClipData
{
    SubgraphClipData(const BSFixedString& arAnimationFilepath, BSTHashMap<BSFixedString, BSFixedString, BSTDefaultScatterTable>& arMapping,
                     BSTArray<BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>& arBoundA,
                     const _FILETIME& arSavedTimeC, bool abAlwaysInMemory, bool abLink);

    BSFixedString AnimationFilepath;
    BSFixedString* pMappingEntries;
    unsigned int uiMappingCapacity;
    unsigned int uiMappingFree;
    void* pBoundData;
    unsigned int uiBoundCapacity;
    unsigned int uiBoundSize;
    _FILETIME SavedTime;
    bool bAlwaysInMemory;
    bool bLink;
};

SubgraphClipData::SubgraphClipData(const BSFixedString& arAnimationFilepath, BSTHashMap<BSFixedString, BSFixedString, BSTDefaultScatterTable>& arMapping,
                                   BSTArray<BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>& arBoundA,
                                   const _FILETIME& arSavedTimeC, bool abAlwaysInMemory, bool abLink)
    : AnimationFilepath(arAnimationFilepath)
{
    pMappingEntries = reinterpret_cast<BSFixedString*>(arMapping.pEntries);
    uiMappingCapacity = arMapping.uiCapacity;
    uiMappingFree = arMapping.uiFree;
    arMapping.pEntries = 0;
    arMapping.uiCapacity = 0;
    arMapping.uiFree = 0;
    arMapping.uiLastFree = 0;
    pBoundData = arBoundA.data;
    uiBoundCapacity = arBoundA.capacity;
    uiBoundSize = arBoundA.size;
    arBoundA.data = 0;
    arBoundA.capacity = 0;
    arBoundA.size = 0;
    SavedTime = arSavedTimeC;
    bAlwaysInMemory = abAlwaysInMemory;
    bLink = abLink;
}


// Q14: same-unit body of the helper ahead of the reader: it hands the table and the array to new clip data and stores it
void AnimationClipDataSingleton::AddSubgraphDataHelper(const SubgraphIdentifier& arIdentifierC, const BSFixedString& arAnimationFilepath,
                                                       BSTHashMap<BSFixedString, BSFixedString, BSTDefaultScatterTable>& arSubgraphAnimationMapping,
                                                       BSTArray<BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>& arBoundAnimationDataA,
                                                       const _FILETIME& arSavedTimeC, bool abAlwaysInMemoryC, bool abShouldBoundAnimationsLinkC)
{
    ClipDataSingletonLock.LockForRead();
    SubgraphClipData* pExisting = FindSubgraphData(arIdentifierC);
    ClipDataSingletonLock.UnlockRead();
    if (pExisting)
        ReleaseSubgraphData(pExisting);
    void* pMemory = MemoryManager::Instance().Allocate(sizeof(SubgraphClipData), 0, false);
    SubgraphClipData* pData = pMemory ? new (pMemory) SubgraphClipData(arAnimationFilepath, arSubgraphAnimationMapping, arBoundAnimationDataA, arSavedTimeC,
                                                                       abAlwaysInMemoryC, abShouldBoundAnimationsLinkC) : 0;
    ClipDataSingletonLock.LockForWrite();
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arIdentifierC.ulIdentifier, 0);
        while (!StoreSubgraphData(arIdentifierC, pData))
            GrowSubgraphData();
        if (abAlwaysInMemoryC)
        {
            BSCRC32::GenerateCRC(uiHash, arIdentifierC.ulIdentifier, uiHash);
            while (!StoreSubgraphData(arIdentifierC, pData))
                GrowSubgraphData();
        }
    }
    ClipDataSingletonLock.UnlockWrite();
    if (pExisting)
    {
        ClipDataSingletonLock.LockForWrite();
        while (!StoreSubgraphData(arIdentifierC, pExisting))
            GrowSubgraphData();
        ClipDataSingletonLock.UnlockWrite();
    }
    if (abShouldBoundAnimationsLinkC)
    {
        ClipDataSingletonLock.LockForRead();
        if (FindSubgraphData(arIdentifierC) == pData)
            LinkSubgraphData(arIdentifierC);
        ClipDataSingletonLock.UnlockRead();
    }
}

BoundAnimationData* AnimationClipDataSingleton_ReadClipGeneratorDataHelper_part(const BSFixedString& arAnimationName, float afOffset, const BSScrapArray<BSTTuple<float, NiPoint3> >& arPositionsA,
                                  const BSScrapArray<BSTTuple<float, NiQuaternion> >& arRotationsA,
                                  const BSScrapArray<BSTTuple<float, BSFixedString> >& arAnnotationsA, bool abLink);   // stand-in: BoundAnimationData factory

// Q14: same-unit body of the helper ahead of the reader: it finds or builds the bound data and hands it back through the smart pointer
bool AnimationClipDataSingleton::AddBoundAnimationDataHelper(const BSFixedString& arAnimationName, float afOffset, const BSScrapArray<BSTTuple<float, NiPoint3> >& arPositionsA,
                                                             const BSScrapArray<BSTTuple<float, NiQuaternion> >& arRotationsA,
                                                             const BSScrapArray<BSTTuple<float, BSFixedString> >& arAnnotationsA, bool abAlwaysInMemory, bool abAddRef,
                                                             bool abShouldBoundAnimationsLink, BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>& arspData)
{
    ClipDataSingletonLock.LockForRead();
    BoundAnimationData* pData = FindBoundAnimationData(arAnimationName);
    ClipDataSingletonLock.UnlockRead();
    bool bCreated = false;
    if (!pData)
    {
        pData = AnimationClipDataSingleton_ReadClipGeneratorDataHelper_part(arAnimationName, afOffset, arPositionsA, arRotationsA, arAnnotationsA, abShouldBoundAnimationsLink);
        if (!pData)
            return false;
        ClipDataSingletonLock.LockForWrite();
        BoundAnimationData* pExisting = FindBoundAnimationData(arAnimationName);
        if (pExisting)
        {
            BSTSmartPointerIntrusiveRefCount::Release(pData);
            pData = pExisting;
        }
        else
        {
            while (!StoreBoundAnimationData(arAnimationName, pData))
                GrowBoundAnimationData();
            if (abAlwaysInMemory)
            {
                while (!StoreBoundAnimationData(arAnimationName, pData))
                    GrowBoundAnimationData();
            }
            bCreated = true;
        }
        ClipDataSingletonLock.UnlockWrite();
    }
    for (unsigned int i = 0; i < arAnnotationsA.size; ++i)
    {
        const BSTTuple<float, BSFixedString>& rKey = static_cast<const BSTTuple<float, BSFixedString>*>(arAnnotationsA.data)[i];
        if (rKey.first > afOffset)
        {
            ClipDataSingletonLock.LockForRead();
            BoundAnimationData* pOther = FindBoundAnimationData(rKey.second);
            ClipDataSingletonLock.UnlockRead();
            if (pOther && pOther != pData)
                LinkBoundAnimationData(pData, pOther);
        }
    }
    if (abAddRef)
        BSTSmartPointerIntrusiveRefCount::Acquire(pData);
    BoundAnimationData* pOld = arspData.pPtr;
    arspData.pPtr = pData;
    if (pOld)
        BSTSmartPointerIntrusiveRefCount::Release(pOld);
    return bCreated || abAddRef;
}

// src: PC_PDB_2019 0x14160f370
bool AnimationClipDataSingleton::ReadSubgraphDataHelper(BSResourceNiBinaryStream& arFileToReadFrom, SubgraphIdentifier const& arIdentifierC,
                                                        _FILETIME const& arSavedTimeC, bool abShouldStoreC, bool abAlwaysInMemoryC,
                                                        bool abShouldBoundAnimationsLinkC)
{
    char readData[1024];
    arFileToReadFrom.GetLine(readData, 1024, '\n');
    BSStringUtilities::Rstrip(readData);
    const unsigned int uiVersion = atoi(&readData[1]);

    BSFixedString rootGraphForData;
    BSTHashMap<BSFixedString, BSFixedString, BSTDefaultScatterTable> subgraphAnimationMapping;
    if (uiVersion >= 4)
    {
        SaveLoadBinaryHelpers_LoadFixedString(arFileToReadFrom, rootGraphForData);
        unsigned int numSubgraphDataMapping = 0;
        arFileToReadFrom.Read(&numSubgraphDataMapping, sizeof(numSubgraphDataMapping));
        subgraphAnimationMapping.Reserve(numSubgraphDataMapping);
        for (unsigned int i = 0; i < numSubgraphDataMapping; ++i)
        {
            BSFixedString animationName;
            BSFixedString animationFilepath;
            SaveLoadBinaryHelpers_LoadFixedString(arFileToReadFrom, animationName);
            SaveLoadBinaryHelpers_LoadFixedString(arFileToReadFrom, animationFilepath);
            subgraphAnimationMapping.Insert(animationName, animationFilepath);
        }
    }

    BSScrapArray<AnimBoundDataTemp> tempBoundAnimationDataA;
    // The store flag has no observable effect here. Copying it releases its
    // parameter slot for reuse by the mapping loop and annotation sorter.
    const bool shouldStore = abShouldStoreC;
    bool bResult = false;
    if (arFileToReadFrom)
    {
        if (uiVersion >= 3)
            ReadBoundAnimDataBinary(uiVersion, arFileToReadFrom, tempBoundAnimationDataA);
        else
            ReadBoundAnimDataPlainText(uiVersion, arFileToReadFrom, tempBoundAnimationDataA);

        if (uiVersion <= 3)
        {
            for (AnimBoundDataTemp& rData : tempBoundAnimationDataA)
            {
                TupleUtils::FirstObjectSortingFunctor<float, BSFixedString> sorter;
                ArrayQuickSort(rData.annotationsA, sorter);
            }
        }

        bResult = true;
        BSTArray<BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> boundAnimationDataA(tempBoundAnimationDataA.size);
        BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount> spboundAnimationData;
        for (AnimBoundDataTemp& rData : tempBoundAnimationDataA)
        {
            if (AddBoundAnimationDataHelper(rData.animationName, rData.fOffset, rData.positionsA, rData.rotationsA, rData.annotationsA, false, true,
                                            abShouldBoundAnimationsLinkC, spboundAnimationData))
                boundAnimationDataA.Add(spboundAnimationData);
        }
        AddSubgraphDataHelper(arIdentifierC, rootGraphForData, subgraphAnimationMapping, boundAnimationDataA, arSavedTimeC, abAlwaysInMemoryC,
                              abShouldBoundAnimationsLinkC);
    }
    return bResult;
}
