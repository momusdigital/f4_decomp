#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSTEventSink.h"
#include <intrin.h>
#include <new>

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x14160f060 (function name, parameters and the local)
// src: PDB 1.10.155 (class, struct, member, method and layout of the stand-in types; untouched ranges are gaps named by their offset)

struct AnimationDataCleanupEvent;
struct AnimationDataSetupEvent;
enum BSEventNotifyControl;
template <class TSourceEvent> class BSTEventSource;

namespace BSStringPool
{
    class Entry;
}

class AnimationClipDataSingleton;
class BoundAnimationData;
class LoadedGraphData;
struct SubgraphClipData;

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiInitialValue);
}

// src: PDB 1.10.155 (struct template BSIntToType)
template <int TypeValue>
struct BSIntToType
{
};

namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int auiInitialValue, BSIntToType<8>)
    {
        unsigned int auiCRC;
        GenerateCRC(auiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), auiInitialValue);
        return auiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int auiInitialValue)
    {
        return CRC(aData, auiInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct SubgraphIdentifier: the constructors, the copy assignment, the comparison and the member)
struct SubgraphIdentifier
{
    SubgraphIdentifier(const unsigned __int64 aulIdentifier);
    SubgraphIdentifier();
    SubgraphIdentifier& operator=(const SubgraphIdentifier& arIdentifier);
    bool operator==(const SubgraphIdentifier& arIdentifier) const { return ulIdentifier == arIdentifier.ulIdentifier; }

    unsigned __int64 ulIdentifier;    // 00
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the key, the value, QKey and QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage base and pNext)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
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

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the nested functors, HashToEntry and GetAt;
// SetAt is declared only, where the game's copy is)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct AlwaysMatchFunctor
    {
    };

    struct NoOpPreviousValueFunctor
    {
    };

    static void NoOpFunctor(const KeyType&, const ValueType&);

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }
    const EntryType* HashToEntry(const EntryType* apTable, unsigned int auiHashValue) const
    {
        return &apTable[HashToIndex(auiHashValue)];
    }
    EntryType* HashToEntry(EntryType* apTable, unsigned int auiHashValue)
    {
        return &apTable[HashToIndex(auiHashValue)];
    }

    const EntryType* GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = HashToEntry(apTable, auiHashValue);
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

    template <class TPrevFunc>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue,
        TPrevFunc& arPreviousValueHandler);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, GetAtImpl and the table; Rehash is declared only,
// where the game's copy is)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    ~BSTScatterTableBase() { ClearImpl(true); }

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const EntryType* pEntry = this->GetAt(pTable, this->Hash(aKey), aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue)
    {
        unsigned int auiHashValue = this->Hash(aKey);
        typename BSTScatterTableKernel<TTraits>::NoOpPreviousValueFunctor aPreviousValueHandler;
        bool bInserted = this->SetAt(pTable, auiHashValue, aKey, aValue, aPreviousValueHandler);
        while (!bInserted)
        {
            this->Rehash();
            bInserted = this->SetAt(pTable, auiHashValue, aKey, aValue, aPreviousValueHandler);
        }
        return bInserted;
    }

    void ClearImpl(bool abFreeMemory) { KillTable(BSTScatterTableKernel<TTraits>::NoOpFunctor, abFreeMemory); }

    EntryType* pTable;

private:
    template <class TFunctor>
    void KillTable(TFunctor& aKillFunctor, bool abFreeMemory);

    void Rehash();
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy,
    template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage,
    THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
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

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and GetAt and SetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const
    {
        return this->GetAtImpl(aKey, aValue);
    }

    bool SetAt(const typename TTraits::KeyType& aKey, const typename TTraits::ValueType& aValue)
    {
        return this->SetAtImpl(aKey, aValue);
    }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (struct BSIntrusiveRefCounted: the member, the constructor, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (struct template BSTSmartPointerIntrusiveRefCount: Acquire and Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template BSTSmartPointer: the constructors, the destructor, the assignments and the
// dereference; the count is the pointed-to object's own reference count)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther)
    {
        pPtr = arspOther.pPtr;
        if (arspOther.pPtr)
            arspOther.pPtr->IncRef();
    }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            pPtr = RefCountPolicy<T>::Acquire(apPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arspOther)
    {
        if (arspOther.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(arspOther.pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    bool operator!() const { return pPtr == 0; }

    T* pPtr;
};

// src: PDB 1.10.155 (class BoundAnimationData: the base, the destructor, operator delete with its parameter and the
// members; the size, 0x38)
class BoundAnimationData : public BSIntrusiveRefCounted
{
public:
    ~BoundAnimationData();

    static void operator delete(void* apMem)
    {
        if (apMem)
            MemoryManager::Instance().Deallocate(apMem, false);
    }

    uint8_t unknown008[0x10];
    uint8_t unknown018[0x10];
    BSFixedString AnimationFilepath;    // 28
    float Duration;                     // 30
    unsigned char EventCount;           // 34
    bool bBindingsAddedToSingleton;     // 35
    uint8_t unknown036[0x2];
};

// src: PDB 1.10.155 (class template BSTArray: the bases, the constructor, the destructor and Clear)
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
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }
};

// src: PDB 1.10.155 (class BSReadWriteLock: LockForWrite, UnlockWrite and the other lock operations, the members; the size, 0x8)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;    // 00
    unsigned int uiLock;            // 04
};

// src: PDB 1.10.155 (struct SubgraphClipData: the constructors, the copy assignment, the members and the size, 0x58)
struct SubgraphClipData
{
    SubgraphClipData(const SubgraphClipData& arCopy);
    SubgraphClipData(const BSFixedString& arRootBehaviorC,
                     BSTHashMap<BSFixedString, BSFixedString, BSTDefaultScatterTable>& rmAnimationToAnimationFilepath,
                     BSTArray<BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>& aspBoundAnimHolder,
                     const bool abShouldBePermanent, const bool abBindingsAddedToSingletonC);
    SubgraphClipData& operator=(const SubgraphClipData& arCopy);

    BSFixedString RootBehaviorName;                                                         // 00
    BSTHashMap<BSFixedString, BSFixedString, BSTDefaultScatterTable> mAnimationToAnimationFilepath;    // 08
    BSTArray<BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> spBoundAnimHolderA;    // 38
    bool bPermanent;                                                                        // 50
    bool bBindingsAddedToSingleton;                                                         // 51
};

// src: PDB 1.10.155 (struct template BSAutoLockWriteLockPolicy: Lock and Unlock)
template <class TLockObj>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(TLockObj& aLock) { aLock.LockForWrite(); }
    static void Unlock(TLockObj& aLock) { aLock.UnlockWrite(); }
};

// src: PDB 1.10.155 (struct template BSAutoLockReadLockPolicy: Lock and Unlock)
template <class TLockObj>
struct BSAutoLockReadLockPolicy
{
    static void Lock(TLockObj& aLock) { aLock.LockForRead(); }
    static void Unlock(TLockObj& aLock) { aLock.UnlockRead(); }
};

// src: PDB 1.10.155 (struct _FILETIME, dwLowDateTime and dwHighDateTime at their offsets; the size, 0x8)
struct _FILETIME
{
    unsigned long dwLowDateTime;    // 00
    unsigned long dwHighDateTime;   // 04
};

// src: PDB 1.10.155 (struct template BSTSDMTraits; the size, 0x1)
template <class TSDMInstance, class TSDMOp>
struct BSTSDMTraits
{
};

// src: PDB 1.10.155 (struct template BSTSingletonSDMOpStaticBuffer: the constructors, the copy assignment, the destructor; the size, 0x1)
template <class TSDMInstance>
struct BSTSingletonSDMOpStaticBuffer
{
    BSTSingletonSDMOpStaticBuffer(const BSTSingletonSDMOpStaticBuffer<TSDMInstance>&);
    BSTSingletonSDMOpStaticBuffer();
    ~BSTSingletonSDMOpStaticBuffer();
    const BSTSingletonSDMOpStaticBuffer<TSDMInstance>& operator=(const BSTSingletonSDMOpStaticBuffer<TSDMInstance>&);
};

// src: PDB 1.10.155 (class template BSTSingletonSDMBase: the bases, the constructors, the copy assignment and the destructor; the size, 0x1)
template <class TSDMInstance>
struct BSTSingletonSDMBase : public TSDMInstance, private BSTSingletonSDMOpStaticBuffer<AnimationClipDataSingleton>
{
    BSTSingletonSDMBase(const BSTSingletonSDMBase<TSDMInstance>&);
    BSTSingletonSDMBase();
    ~BSTSingletonSDMBase();
    const BSTSingletonSDMBase<TSDMInstance>& operator=(const BSTSingletonSDMBase<TSDMInstance>&);
};

// src: PDB 1.10.155 (class template BSTSingletonSDM: the base and the constructors; the size, 0x1)
template <class TSDMInstance, template <class> class TSDMOp>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<TSDMInstance, TSDMOp<TSDMInstance> > >
{
    BSTSingletonSDM();
    BSTSingletonSDM(const BSTSingletonSDM<TSDMInstance, TSDMOp>&);
    ~BSTSingletonSDM();
};

// src: PDB 1.10.155 (class AnimationClipDataSingleton: the bases, the constructors, the copy assignment, the destructor,
// the virtual functions and the members at their offsets; the size, 0xb0)
class AnimationClipDataSingleton : public BSTEventSink<AnimationDataSetupEvent>, public BSTEventSink<AnimationDataCleanupEvent>,
    public BSTSingletonSDM<AnimationClipDataSingleton, BSTSingletonSDMOpStaticBuffer>
{
public:
    AnimationClipDataSingleton(const AnimationClipDataSingleton& arCopy);
    AnimationClipDataSingleton();
    AnimationClipDataSingleton& operator=(const AnimationClipDataSingleton& arCopy);

    virtual ~AnimationClipDataSingleton();
    virtual BSEventNotifyControl ProcessEvent(const AnimationDataSetupEvent& arEventC, BSTEventSource<AnimationDataSetupEvent>* apSource);
    virtual BSEventNotifyControl ProcessEvent(const AnimationDataCleanupEvent& arEventC, BSTEventSource<AnimationDataCleanupEvent>* apSource);

protected:
    void RemoveSubgraphAndOffsetData(const SubgraphIdentifier& arIdentifierC);

private:
    void AddSubgraphDataHelper(const SubgraphIdentifier& arIdentifierC, const BSFixedString& arRootGraphNameC,
                               BSTHashMap<BSFixedString, BSFixedString, BSTDefaultScatterTable>& arOutputSubgraphFileToFilepath,
                               BSTArray<BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>& arBoundAnimationA,
                               const _FILETIME& arSavedTimeC, const bool abShouldBePermanentC,
                               const bool abShouldBoundAnimationsLinkC);

public:
    BSTHashMap<BSFixedString, LoadedGraphData const*, BSTDefaultScatterTable> mClipGeneratorData;          // 18
    BSTHashMap<BSFixedString, BoundAnimationData*, BSTDefaultScatterTable> mAnimationOffsetData;           // 48
    BSTHashMap<SubgraphIdentifier, SubgraphClipData*, BSTDefaultScatterTable> mSubgraphData;               // 78
    BSReadWriteLock ClipDataSingletonLock;                                                                 // a8
};

// src: PC_PDB_2019 0x14160f060
void AnimationClipDataSingleton::AddSubgraphDataHelper(const SubgraphIdentifier& arIdentifierC,
                                                       const BSFixedString& arRootGraphNameC,
                                                       BSTHashMap<BSFixedString, BSFixedString, BSTDefaultScatterTable>& arOutputSubgraphFileToFilepath,
                                                       BSTArray<BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>& arBoundAnimationA,
                                                       const _FILETIME& arSavedTimeC, const bool abShouldBePermanentC,
                                                       const bool abShouldBoundAnimationsLinkC)
{
    bool bShouldAdd = true;
    SubgraphClipData* pdataToAdd;
    SubgraphClipData* pexistingData = 0;    // Q14: the existing entry's value across the read lock, kept for the bytes (the PDB lists no such local; the first lookup written into pdataToAdd makes the target DIFFER)
    bool bFound;
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(ClipDataSingletonLock);
        bFound = mSubgraphData.GetAt(arIdentifierC, pexistingData);
    }
    if (bFound)
    {
        if (abShouldBePermanentC)
        {
            if (pexistingData)
                delete pexistingData;
        }
        else if (pexistingData)
        {
            bShouldAdd = false;
        }
    }
    else
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> writeLock(ClipDataSingletonLock);
        if (!mSubgraphData.GetAt(arIdentifierC, pexistingData))
        {
            pdataToAdd = 0;
            mSubgraphData.SetAt(arIdentifierC, pdataToAdd);
        }
    }
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(ClipDataSingletonLock);
        if (bShouldAdd)
        {
            pdataToAdd = new SubgraphClipData(arRootGraphNameC, arOutputSubgraphFileToFilepath, arBoundAnimationA,
                                              abShouldBePermanentC, abShouldBoundAnimationsLinkC);
            mSubgraphData.SetAt(arIdentifierC, pdataToAdd);
        }
    }
}
