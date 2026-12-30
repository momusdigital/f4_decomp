// Functions of bspathfinding/BSPathEventManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSPathingRequest.h"

// @f4 0x142532a80  bspathfinding/BSPathEventManager.cpp:36
namespace ns_BSPathEventManager_dtor {
class BSPathEventManager;
class BSPathingRequest;

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern BSPathEventManager* BSTSingletonSDMBase_pinstanceS_BSPathEventManager;

void MemoryManager_UpdateInitState(char* apManager, uint32_t* apInitState);
void MemoryManager_Deallocate(char* apManager, void* apMemory, bool abAligned);
void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

inline void FreeMemory(void* apMemory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apMemory, false);
}

// The list of callback ids waiting on one pathing request.
class CallbackIDArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ~CallbackIDArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }

    static void operator delete(void* apMemory) { FreeMemory(apMemory); }
};

struct CallbackEntry
{
    const BSPathingRequest* pRequest;
    CallbackIDArray* pCallbackIDs;
    CallbackEntry* pNext;
};

struct CallbackTableBase
{
    uint32_t uiReserved;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    CallbackEntry* pSentinel;
    void* pAllocatorState;
    CallbackEntry* pEntries;
};

void BSTScatterTableBase_dtor_BSPathingRequest_BSTArray(CallbackTableBase* apTable);

// Pathing request -> callback id list; owns the lists.
class CallbackMap
{
public:
    ~CallbackMap() { BSTScatterTableBase_dtor_BSPathingRequest_BSTArray(&table); }

    uint64_t uiHashState;
    CallbackTableBase table;
};

struct PathEventSource
{
    uint64_t sinkState[11];
};

void BSTEventSource_BSPathEvent_dtor(PathEventSource* apSource);

struct PathEventSourceBase : PathEventSource
{
    ~PathEventSourceBase() { BSTEventSource_BSPathEvent_dtor(this); }
};

struct PathEventManagerSingleton
{
    ~PathEventManagerSingleton() { BSTSingletonSDMBase_pinstanceS_BSPathEventManager = 0; }

    uint8_t ucSingletonState;
};

class BSPathEventManager : public PathEventManagerSingleton, public PathEventSourceBase
{
public:
    virtual ~BSPathEventManager();

    CallbackMap PathingCallbacks;
    uint32_t uiNextUniqueID;
};

// src: PC_PDB_2019 0x142532a80
BSPathEventManager::~BSPathEventManager()
{
    // Free every callback id list and empty the table before the members go away.
    CallbackTableBase& rTable = PathingCallbacks.table;
    if (rTable.pEntries)
    {
        CallbackEntry* pEntry = rTable.pEntries;
        for (uint32_t uiRemaining = rTable.uiCapacity; uiRemaining != 0; ++pEntry)
        {
            --uiRemaining;
            if (pEntry->pNext)
            {
                delete pEntry->pCallbackIDs;
                pEntry->pNext = 0;
            }
        }
    }
    else
    {
        rTable.uiCapacity = 0;
    }
    rTable.uiFree = rTable.uiCapacity;
    rTable.uiLastFree = rTable.uiCapacity;
}
}   // namespace ns_BSPathEventManager_dtor

// @f4 0x142532b80  bspathfinding/BSPathEventManager.cpp:46
namespace ns_BSPathEventManager_AddRequest {
// BSPathEventManager::AddRequest (0x142532b80): gives a pathing request a new callback id and records it among the
// request's ids.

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
struct BSTDefaultScatterTable : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                                public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                                   BSTScatterTableDefaultHashPolicy<Key>,
                                                                                   BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                                   8> >
{
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap : public Table<Key, Value>
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    explicit BSTArray(unsigned int auiReserve);

    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    uint32_t push_back(const T& arItem)
    {
        const uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1)
            ::new (static_cast<T*>(data) + uiIndex) T(arItem);
        return uiIndex;
    }
};


class BSPathEventManager
{
public:
    unsigned int AddRequest(const BSPathingRequest* apRequest);

    char cPad00[0x68];
    BSTHashMap<const BSPathingRequest*, BSTArray<unsigned int>*, BSTDefaultScatterTable> PathingCallbacks;    // 68
    unsigned int uiNextUniqueID;                                                                            // 98
};

// src: PC_PDB_2019 0x142532b80
unsigned int BSPathEventManager::AddRequest(const BSPathingRequest* apRequest)
{
    unsigned int uiID = (unsigned int)-1;
    if (apRequest)
    {
        BSTArray<unsigned int>* pcallbacks = 0;
        PathingCallbacks.GetValue(apRequest, pcallbacks);
        if (!pcallbacks)
        {
            pcallbacks = new BSTArray<unsigned int>(1);
            PathingCallbacks.SetAt(apRequest, pcallbacks);
        }
        uiID = uiNextUniqueID++;
        pcallbacks->push_back(uiID);
    }
    return uiID;
}
}   // namespace ns_BSPathEventManager_AddRequest
