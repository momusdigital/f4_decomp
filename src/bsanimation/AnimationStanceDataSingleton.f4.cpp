// Functions of bsanimation/AnimationStanceDataSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/SubgraphIdentifier.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "BSTSingletonSDM.h"
#include "types/IAnimationStanceData.h"

// @f4 0x1416aca50  bsanimation/AnimationStanceDataSingleton.cpp:60
namespace ns_AnimationStanceDataHelperSingleton_AddStanceDataForSubgraph {



namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 aData, unsigned int auiStart);
}



// src: PC_PDB_2019 (class name)
struct BSTSmartPointerIntrusiveRefCount {
};

// src: PC_PDB_2019 (class name)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    operator T*() const { return pPtr; }

    T* pPtr;  // +0x0
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    unsigned int operator()(const K& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, aKey.ulIdentifier, 0);
        return uiCRC;
    }
};


template <class K, class V, class Storage, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits {
    typedef K KeyType;
    typedef V ValueType;
    typedef Hash HashPolicy;
    typedef BSTScatterTableEntry<K, V, Storage> EntryType;
};

template <class Traits>
struct BSTScatterTableKernel;

template <class Traits>
class BSTScatterTableBase {
    friend struct BSTScatterTableKernel<Traits>;

public:
    typedef typename Traits::KeyType KeyType;
    typedef typename Traits::ValueType ValueType;
    typedef typename Traits::EntryType EntryType;

protected:
    bool QContainsKeyImpl(const KeyType& aKey) const;
    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue);

private:
    void Rehash();

public:
    uint64_t unk00;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    uint32_t unk14;
    EntryType* pEOL;
    EntryType* pTable;
};

template <class Traits>
struct BSTScatterTableKernel : public BSTScatterTableBase<Traits> {
    typedef typename Traits::KeyType KeyType;
    typedef typename Traits::ValueType ValueType;
    typedef typename Traits::EntryType EntryType;

    struct NoOpPreviousValueFunctor {
    };

    template <class F>
    bool SetAt(EntryType* apTable, unsigned int auiHash, const KeyType& aKey, const ValueType& aValue, F& arFunctor);

    void Insert(const KeyType& aKey, const ValueType& aValue)
    {
        unsigned int uiHash = typename Traits::HashPolicy()(aKey);
        NoOpPreviousValueFunctor functor;
        while (!SetAt(this->pTable, uiHash, aKey, aValue, functor)) {
            this->Rehash();
        }
    }

    bool QContainsKey(const KeyType& aKey) const { return this->QContainsKeyImpl(aKey); }
    bool SetAtValue(const KeyType& aKey, const ValueType& aValue) { return this->SetAtImpl(aKey, aValue); }
};

struct BSTDefaultScatterTable {
};

// src: PC_PDB_2019 (class name)
template <class K, class V, class Table>
class BSTHashMap {
public:
    typedef BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
                                  BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8>
        Traits;

    uint64_t unk00;
    BSTScatterTableKernel<Traits> kTable;
};



// src: PC_PDB_2019 (class name)
class AnimationStanceDataHelperSingleton
    : public BSTSingletonSDM<AnimationStanceDataHelperSingleton, BSTSingletonSDMOpStaticBuffer> {
public:
    bool AddStanceDataForSubgraph(const SubgraphIdentifier& arIdentifierC,
                                  const BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount>& aspStanceData);

    BSTHashMap<SubgraphIdentifier, BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>
        StanceDataMap;              // +0x8
    BSReadWriteLock InternalsLock;  // +0x38
};

// src: PC_PDB_2019 0x1416aca50
bool AnimationStanceDataHelperSingleton::AddStanceDataForSubgraph(
    const SubgraphIdentifier& arIdentifierC,
    const BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount>& aspStanceData)
{
    bool bHasEntry;
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(InternalsLock);
        bHasEntry = StanceDataMap.kTable.QContainsKey(arIdentifierC);
    }
    if (!bHasEntry) {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(InternalsLock);
        if (!StanceDataMap.kTable.QContainsKey(arIdentifierC)) {
            StanceDataMap.kTable.Insert(arIdentifierC, BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount>());
        }
    }
    if (aspStanceData) {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(InternalsLock);
        StanceDataMap.kTable.SetAtValue(arIdentifierC, aspStanceData);
        return true;
    }
    return false;
}
}   // namespace ns_AnimationStanceDataHelperSingleton_AddStanceDataForSubgraph

// @f4 0x1416ad0d0  bsanimation/AnimationStanceDataSingleton.cpp:50
namespace ns_AnimationStanceDataHelperSingleton_GetStanceDataForSubgraph {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock* lock;
};

struct Table
{
    char pad00[0x20];
    void* entries;                      // 0x20
    BSReadWriteLock lock;     // 0x28
};

bool BSTScatterTableKernel_GetAt_AnimationStanceDataSingleton(Table* table, void* entries, uint32_t hash, const uint64_t* key, void** out) throw();

struct AnimationStanceDataHelperSingleton
{
    char pad00[0x10];
    Table table;              // 0x10

    bool AnimationStanceDataHelperSingleton_GetStanceDataForSubgraph(const uint64_t* key, void** out);
};

bool AnimationStanceDataHelperSingleton::AnimationStanceDataHelperSingleton_GetStanceDataForSubgraph(const uint64_t* arIdentifierC, void** arspStanceData)
{
    bool result;
    {
        BSAutoWriteLock guard(&table.lock);
        Table* t = &table;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, *arIdentifierC, 0);
        if (BSTScatterTableKernel_GetAt_AnimationStanceDataSingleton(t, t->entries, hash, arIdentifierC, arspStanceData) && *arspStanceData)
            result = true;
        else
            result = false;
    }
    return result;
}
}   // namespace ns_AnimationStanceDataHelperSingleton_GetStanceDataForSubgraph

// @f4 0x1416ad9e0  bsanimation/AnimationStanceDataSingleton.cpp:89
namespace ns_AnimationStanceDataHelperSingleton_RemoveStanceDataForSubgraph {
// AnimationStanceDataHelperSingleton::RemoveStanceDataForSubgraph (0x1416ad9e0): forgets the stance data of a subgraph.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <>
struct BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>
{
    unsigned int operator()(const SubgraphIdentifier& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey.ulIdentifier, 0);
        return uiHash;
    }
};

inline bool operator==(const SubgraphIdentifier& arLhs, const SubgraphIdentifier& arRhs) { return arLhs.ulIdentifier == arRhs.ulIdentifier; }

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    // Hands the removed value to the caller.
    struct AlwaysMatchExtractValueFunctor
    {
        explicit AlwaysMatchExtractValueFunctor(value_type* apValue) : pValue(apValue) {}

        value_type* pValue;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, F& arFunctor);

    __forceinline void RemoveAtData(const key_type& akKey, unsigned __int64 aulData, value_type& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void RemoveAtHash(const key_type& akKey, unsigned int auiHash, value_type& arValue)
    {
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, auiHash, akKey, kFunctor);
    }

    __forceinline value_type RemoveAndGet(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        value_type kValue;
        AlwaysMatchExtractValueFunctor kFunctor(&kValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
        return kValue;
    }

    __forceinline void RemoveAt(const key_type& akKey, value_type& arValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};

// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};


class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

class IAnimationStanceData
{
public:
    virtual ~IAnimationStanceData();

    volatile long lRefCount;    // 08
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement(&pOld->lRefCount) == 0)
            delete pOld;
    }

    T* pObject;
};

class AnimationStanceDataHelperSingleton
{
public:
    void RemoveStanceDataForSubgraph(const SubgraphIdentifier& arIdentifierC);

    char cPad00[0x8];
    BSTHashMap<SubgraphIdentifier, BSTSmartPointer<IAnimationStanceData> > StanceDataMap;   // 08
    BSReadWriteLock InternalsLock;                                                          // 38
};

// src: PC_PDB_2019 0x1416ad9e0
void AnimationStanceDataHelperSingleton::RemoveStanceDataForSubgraph(const SubgraphIdentifier& arIdentifierC)
{
    BSAutoWriteLock kLock(&InternalsLock);
    const SubgraphIdentifier* const& rpIdentifier = &arIdentifierC;
    const unsigned __int64 ulIdentifier = rpIdentifier->ulIdentifier;
    BSTSmartPointer<IAnimationStanceData> spstanceData;
    StanceDataMap.RemoveAtData(*rpIdentifier, ulIdentifier, spstanceData);
}
}   // namespace ns_AnimationStanceDataHelperSingleton_RemoveStanceDataForSubgraph
