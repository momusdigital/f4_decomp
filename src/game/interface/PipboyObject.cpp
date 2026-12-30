// Functions of game/interface/PipboyObject in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include <vector>
#include "BSTArray.h"
#include "BSFixedString.h"
#include <string.h>
#include <intrin.h>
#include <new>
#include "BSTArray_inst.h"
#include <stdint.h>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/ChainTarget.h"
#include "shared/HashMap.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/BSIntToType.h"
#include "types/BSByteBuffer.h"
#include "shared/BSTSetKeyValuePolicy.h"
#include "shared/PipboyValue.h"
#include "enums/BSContainer.h"

// @f4 0x140c312d0  game/interface/PipboyObject.cpp:27
namespace ns_PipboyObject_ctor {
extern "C" uint32_t BSTScatterTableKernel_deadbeef_PipboyValue;
extern "C" uint32_t BSTScatterTableKernel_deadbeef_uint_BSTSetKeyValuePolicy;
extern "C" void BSTArrayBase_ctor(BSTArrayBase* apBase);
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);

class PipboyValue {
public:
    PipboyValue(unsigned __int64 aParent);
    virtual void vfn0();

    uint32_t uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

template <uint32_t* Sentinel>
struct ScatterTableStandin {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiCapacity;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    void* pSentinel;
    uint64_t unk20;
    void* pEntries;

    ScatterTableStandin()
        : uiCapacity(0),
          uiFreeCount(0),
          uiLastFree(0),
          pSentinel(Sentinel),
          pEntries(0) {}
};

struct HeapArrayStandin {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    HeapArrayStandin() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

class PipboyObject : public PipboyValue {
public:
    PipboyObject(PipboyValue* apParent);

    ScatterTableStandin<&BSTScatterTableKernel_deadbeef_PipboyValue> MemberMap;
    ScatterTableStandin<&BSTScatterTableKernel_deadbeef_uint_BSTSetKeyValuePolicy> AddedMemberIds;
    HeapArrayStandin RemovedMemberIds;
    bool bNewlyCreated;
};

// src: PC_PDB_2019 0x140c312d0
PipboyObject::PipboyObject(PipboyValue* apParent)
    : PipboyValue(reinterpret_cast<unsigned __int64>(apParent)),
      bNewlyCreated(true) {}
}   // namespace ns_PipboyObject_ctor

// @f4 0x140c31350  game/interface/PipboyObject.cpp:32
namespace ns_PipboyObject_dtor {
// src: RTTI (PipboyObject : PipboyValue). Destructor: clears its entries (Clear), destroys its array
// (+0x78) and its members at +0x50 (BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy) and +0x20 (BSTScatterTableBase_dtor_PipboyValue), then the PipboyValue part
// (PipboyValue_dtor).

void BSTArrayBase_dtor(BSTArrayBase* base) throw();                     // ~BSTArrayBase
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();       // ~BSTArrayHeapAllocator

class PipboyValue;
void PipboyValue_dtor(PipboyValue* value) throw();   // PipboyValue::~PipboyValue

// src: RTTI (PipboyValue)
class __declspec(novtable) PipboyValue
{
public:
    virtual ~PipboyValue() { PipboyValue_dtor(this); }

    char unk08[0x20 - 0x08];
};

struct NameMap
{
    ~NameMap() throw() { BSTScatterTableBase_dtor_PipboyValue(); }
    void BSTScatterTableBase_dtor_PipboyValue() throw();

    char unk00[0x30];
};

struct Member
{
    ~Member() throw() { BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy(); }
    void BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy() throw();

    char unk00[0x28];
};

struct PodArray
{
    ~PodArray() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

// src: RTTI (PipboyObject)
class PipboyObject : public PipboyValue
{
public:
    virtual ~PipboyObject();
    void Clear() throw();

    NameMap names;     // 20
    Member members;    // 50
    PodArray order;    // 78
};

PipboyObject::~PipboyObject()
{
    Clear();
}
}   // namespace ns_PipboyObject_dtor

// @f4 0x140c313d0  game/interface/PipboyObject.cpp:51
namespace ns_PipboyObject_RemoveMember {
// PipboyObject::RemoveMember (0x140c313d0): drops a named member, recording its ID as removed.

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
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.pData, 0);
        return uiHash;
    }
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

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

class PipboyValue
{
public:
    virtual ~PipboyValue();

    unsigned int GetId() const;

    unsigned int uiId;              // 08
    bool IsDirtyToGame;             // 0c
    bool IsDirtyToCompanion;        // 0d
    PipboyValue* pParentValue;      // 10
};

class PipboyObject : public PipboyValue
{
public:
    void RemoveMember(const BSFixedString& arName);

private:
    void RecordRemovedMember(unsigned int auiId);

public:
    BSTHashMap<BSFixedString, PipboyValue*> MemberMap;    // 18
};

// src: PC_PDB_2019 0x140c313d0
void PipboyObject::RemoveMember(const BSFixedString& arName)
{
    const BSFixedString* const& rpName = &arName;
    const unsigned __int64 ulData = (unsigned __int64)rpName->pData;
    PipboyValue* pmember = 0;
    MemberMap.RemoveAtData(*rpName, ulData, pmember);
    if (pmember)
    {
        RecordRemovedMember(pmember->GetId());
        delete pmember;
    }
}
}   // namespace ns_PipboyObject_RemoveMember

// @f4 0x140c31460  game/interface/PipboyObject.cpp:64
namespace ns_PipboyObject_Clear {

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
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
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
class BSTScatterTableKernel
{
public:
    static void NoOpFunctor(const typename Traits::key_type& arKey, const typename Traits::value_type& arValue);
};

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

    // Destroy every entry and keep the storage.
    void Clear()
    {
        if (pEntries)
        {
            entry_type* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    BSTScatterTableKernel<Traits>::NoOpFunctor(pEntry->kKey, pEntry->kValue);
                    pEntry->pNext = 0;
                    pEntry->kKey.~key_type();
                }
                ++pEntry;
            }
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

protected:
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

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

template <class Key, template <class> class HashPolicy>
class BSTSet
{
public:
    char cTableData[0x30];
};

// src: reasoned names (vtable, id and dirty flag, parent)
class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();

    unsigned int GetId() const;

    unsigned int uiID;
    bool bDirtyToGame;
    PipboyValue* pParent;
};

class PipboyObject : public PipboyValue
{
public:
    void Clear();

private:
    void RecordRemovedMember(unsigned int auiID);

public:
    BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable> MemberMap;
    BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy> AddedMemberIds;
};

// src: PC_PDB_2019 0x140c31460
void PipboyObject::Clear()
{
    for (BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable>::const_iterator it = MemberMap.begin(); it != MemberMap.end(); ++it)
    {
        PipboyValue* pValue = 0;
        if (it.operator->())
            pValue = it->kValue;
        RecordRemovedMember(pValue->GetId());
        delete pValue;
    }
    MemberMap.Clear();
}
}   // namespace ns_PipboyObject_Clear

// @f4 0x140c31580  game/interface/PipboyObject.cpp:99
namespace ns_PipboyObject_ClearDirtyToGame {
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
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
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

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

template <class Key, template <class> class HashPolicy>
class BSTSet
{
public:
    char cTableData[0x30];
};

// src: reasoned names (vtable, parent and id before the dirty flag)
class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();

    unsigned int uiID;
    bool bDirtyToGame;
    PipboyValue* pParent;
};

class PipboyObject : public PipboyValue
{
public:
    virtual void ClearDirtyToGame();

    BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable> MemberMap;
    BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy> AddedMemberIds;
};

// src: PC_PDB_2019 0x140c31580
void PipboyObject::ClearDirtyToGame()
{
    bDirtyToGame = false;
    for (BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable>::const_iterator it = MemberMap.begin(), itEnd = MemberMap.end(); it != itEnd; ++it)
    {
        if (it->kValue->bDirtyToGame)
            it->kValue->ClearDirtyToGame();
    }
}
}   // namespace ns_PipboyObject_ClearDirtyToGame

// @f4 0x140c31770  game/interface/PipboyObject.cpp:138
namespace ns_PipboyObject_SerializeChanges {
class BSBinarySerializer {
public:
  BSByteBuffer *buffer;
};
class PipboyValue {
public:
  virtual ~PipboyValue();
  virtual void CleanDirtyToGame();
  virtual void Serialize(void *);
  virtual void SerializeChanges(BSBinarySerializer &, bool);
  virtual unsigned char GetType();
  virtual void NotifyChange();
  unsigned id;
  bool dirtyGame, dirtyCompanion;
  PipboyValue *parent;
};
extern void PipboyValue_SerializeChanges(PipboyValue *, BSBinarySerializer &, bool);
extern unsigned PipboyValue_GetId(const PipboyValue *);
extern void BSByteBuffer_Write(BSByteBuffer *, const void *, unsigned __int64);
extern void BSCRC32_GenerateCRC_2(unsigned &, unsigned, unsigned);
extern unsigned BSFixedString_QLength(const BSFixedString *);
extern const char *BSFixedString_QString(const BSFixedString *);
extern unsigned __int64 BSBinarySerializer_Serialize(BSBinarySerializer *, const char *,
                                      unsigned __int64);
extern void BSTScatterTableKernel_NoOpFunctor_uint_BSTSetKeyValuePolicy(const unsigned &, const unsigned &);
inline void writeCount(BSBinarySerializer &out, unsigned short n) {
  BSByteBuffer_Write(out.buffer, &n, sizeof(n));
}
struct Member {
  BSFixedString name;
  PipboyValue *value;
  Member *next;
};
struct Id {
  unsigned key;
  Id *next;
};
template <class Entry> struct Table {
  unsigned policy, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  unsigned count() const { return capacity - freeCount; }
};
struct Visitor {
  bool &full;
  BSBinarySerializer &serializer;
};
extern void BSTScatterTableBase_ForEachImpl_lambda_63c61677(Table<Member> *, Visitor &);
struct RemovedIds : BSTArrayHeapAllocator, BSTArrayBase {
  void clear() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  unsigned *begin() { return size == 0 ? 0 : static_cast<unsigned *>(data); }
  unsigned *end() {
    return size == 0 ? 0 : static_cast<unsigned *>(data) + size;
  }
};
struct MemberIterator {
  Member *item;
  Member *limit;
  enum Position { First, End };
  MemberIterator(const Table<Member> &table, Position position)
      : item(0), limit(0) {
    if (position == First) {
      if (table.entries) {
        limit = table.entries + table.capacity;
        item = table.entries;
        skip();
      }
    } else {
      item = table.entries ? table.entries + table.capacity : 0;
      limit = item;
    }
  }
  bool occupiedOrEnd() const { return item >= limit || item->next != 0; }
  void skip() {
    while (!occupiedOrEnd())
      ++item;
  }
  Member &operator*() const { return *item; }
  MemberIterator &operator++() {
    do {
      ++item;
    } while (item < limit && !item->next);
    return *this;
  }
  bool operator!=(const MemberIterator &rhs) const { return item != rhs.item; }
};
struct ObjectMembers {
  void *policy;
  Table<Member> table;
  MemberIterator begin() const {
    return MemberIterator(table, MemberIterator::First);
  }
  MemberIterator end() const {
    return MemberIterator(table, MemberIterator::End);
  }
};
struct AddedIds {
  void *policy;
  Table<Id> table;
  bool contains(const unsigned &key) const {
    unsigned crc;
    BSCRC32_GenerateCRC_2(crc, key, 0);
    if (table.entries) {
      Id *entry = table.entries + (crc & (table.capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key == key)
            return true;
          entry = entry->next;
        } while (entry && entry != table.sentinel);
      }
    }
    return false;
  }
  void clear() {
    Id *entry = table.entries;
    if (entry) {
      for (unsigned i = table.capacity; i--; ++entry) {
        if (entry->next) {
          BSTScatterTableKernel_NoOpFunctor_uint_BSTSetKeyValuePolicy(entry->key, entry->key);
          entry->next = 0;
        }
      }
    } else
      table.capacity = 0;
    table.freeIndex = table.freeCount = table.capacity;
  }
};
class PipboyObject : public PipboyValue {
  ObjectMembers MemberMap;
  AddedIds AddedMemberIds;
  RemovedIds RemovedMemberIds;
  bool bNewlyCreated;

public:
  virtual void SerializeChanges(BSBinarySerializer &, bool);
};
// src: PC_PDB_2019 0x140c31770
void PipboyObject::SerializeChanges(BSBinarySerializer &arSerializer,
                                    bool abFullSerialize) {
  {
    Visitor visitor = {abFullSerialize, arSerializer};
    BSTScatterTableBase_ForEachImpl_lambda_63c61677(&MemberMap.table, visitor);
  }
  bool added = AddedMemberIds.table.count() != 0;
  bool removed = RemovedMemberIds.size != 0;
  if (!added && !removed && !abFullSerialize && !bNewlyCreated) {
    dirtyCompanion = false;
    return;
  }
  PipboyValue_SerializeChanges(this, arSerializer, abFullSerialize);
  unsigned n =
      abFullSerialize ? MemberMap.table.count() : AddedMemberIds.table.count();
  writeCount(arSerializer, static_cast<unsigned short>(n));
  if (added || abFullSerialize) {
    for (auto &entry : MemberMap) {
      unsigned id = PipboyValue_GetId(entry.value);
      if (abFullSerialize || AddedMemberIds.contains(id)) {
        BSByteBuffer_Write(arSerializer.buffer, &id, sizeof(id));
        const BSFixedString &name = entry.name;
        const unsigned length = BSFixedString_QLength(&name);
        BSBinarySerializer_Serialize(&arSerializer, BSFixedString_QString(&name), length);
      }
    }
  }
  unsigned deleted = abFullSerialize ? 0 : RemovedMemberIds.size;
  writeCount(arSerializer, static_cast<unsigned short>(deleted));
  if (removed && !abFullSerialize)
    for (auto &value : RemovedMemberIds)
      BSByteBuffer_Write(arSerializer.buffer, &value, sizeof(value));
  AddedMemberIds.clear();
  RemovedMemberIds.clear();
  bNewlyCreated = false;
}
}   // namespace ns_PipboyObject_SerializeChanges

// @f4 0x140c31a60  game/interface/PipboyObject.cpp:40
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_PipboyObject_AddMember {
#define BSFIXEDSTRING_SPECIAL_MEMBERS


namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
    void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);

    template <class T>
    inline unsigned int CRC(const T& arData, unsigned int auiSeed, BSIntToType<4>)
    {
        unsigned int hash;
        GenerateCRC(hash, reinterpret_cast<const unsigned int&>(arData), auiSeed);
        return hash;
    }

    template <class T>
    inline unsigned int CRC(const T& arData, unsigned int auiSeed, BSIntToType<8>)
    {
        unsigned int hash;
        GenerateCRC(hash, reinterpret_cast<const unsigned __int64&>(arData), auiSeed);
        return hash;
    }

    template <class T>
    inline unsigned int CRC(const T& arData, unsigned int auiSeed = 0)
    {
        return CRC(arData, auiSeed, BSIntToType<sizeof(T)>());
    }
}

// src: PC_PDB_2019 (scatter table types). Field names follow their use.
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    inline unsigned int operator()(const Key& key) const
    {
        return BSCRC32::CRC(key);
    }
};


template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    BSTScatterTableEntry(BSTScatterTableEntry* aNext, const Key& aKey, const Value& aValue)
        : key(aKey), value(aValue), next(aNext)
    {}

    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key>
struct BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy>
{
    BSTScatterTableEntry(BSTScatterTableEntry* aNext, const Key& aKey, const Key&)
        : key(aKey), next(aNext)
    {}

    Key key;
    BSTScatterTableEntry* next;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    size_t reserved;
    Entry* entries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinimumCapacity>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
    typedef Allocator allocator_type;
};

template <class Traits> class BSTScatterTableKernel;

template <class Traits>
class BSTScatterTableBase
{
    friend class BSTScatterTableKernel<Traits>;

    void Rehash();

protected:
    typedef typename Traits::entry_type entry_type;

    unsigned int reserved;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeCursor;
    entry_type* sentinel;
    typename Traits::allocator_type allocator;
};

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

public:
    struct NoOpPreviousValueFunctor
    {
        void operator()(const value_type&) {}
    };

    static void ConstructEntry(entry_type* entry, entry_type* next, const key_type& key, const value_type& value)
    {
        new (entry) entry_type(next, key, value);
    }

    // src: PC_PDB_2019 (the corresponding map kernel method)
    entry_type* GetNewEntry(entry_type* entries)
    {
        entry_type* freeEntry = nullptr;
        if (this->freeCount)
        {
            do
            {
                this->freeCursor = (this->freeCursor - 1) & (this->capacity - 1);
                entry_type* candidate = &entries[this->freeCursor];
                if (!candidate->next)
                    freeEntry = candidate;
            } while (!freeEntry);
            --this->freeCount;
        }
        return freeEntry;
    }

    template <class PreviousValueFunctor>
    bool SetAt(entry_type* entries, unsigned int hash, const key_type& key, const value_type& value,
        PreviousValueFunctor& previousValue)
    {
        if (!entries)
            return false;

        entry_type* bucket = &entries[hash & (this->capacity - 1)];
        if (!bucket->next)
        {
            ConstructEntry(bucket, this->sentinel, key, value);
            --this->freeCount;
            return true;
        }

        entry_type* entry = bucket;
        do
        {
            if (entry->key.pData == key.pData)
            {
                previousValue(entry->value);
                entry->value = value;
                return true;
            }
            entry = entry->next;
        } while (entry != this->sentinel);

        entry_type* freeEntry = GetNewEntry(entries);
        if (!freeEntry)
            return false;

        const unsigned int homeHash = typename Traits::hash_policy()(bucket->key);
        entry_type* home = &entries[homeHash & (this->capacity - 1)];
        if (bucket == home)
        {
            ConstructEntry(freeEntry, bucket->next, key, value);
            bucket->next = freeEntry;
        }
        else
        {
            entry_type* previous = home;
            while (previous->next != bucket)
                previous = previous->next;
            memcpy_s(freeEntry, sizeof(entry_type), bucket, sizeof(entry_type));
            previous->next = freeEntry;
            ConstructEntry(bucket, this->sentinel, key, value);
        }
        return true;
    }

    __forceinline void Insert(const key_type& key, const value_type& value)
    {
        unsigned int hash = typename Traits::hash_policy()(key);
        NoOpPreviousValueFunctor previousValue;
        while (!SetAt(this->allocator.entries, hash, key, value, previousValue))
            this->Rehash();
    }

    __forceinline bool InsertKeyAt(entry_type* entries, unsigned int hash, const key_type& key)
    {
        if (!entries)
            return false;

        entry_type* bucket = &entries[hash & (this->capacity - 1)];
        if (!bucket->next)
        {
            bucket->next = this->sentinel;
            bucket->key = key;
            --this->freeCount;
            return true;
        }

        entry_type* entry = bucket;
        do
        {
            if (entry->key == key)
                return true;
            entry = entry->next;
        } while (entry != this->sentinel);

        entry_type* freeEntry = GetNewEntry(entries);
        if (!freeEntry)
            return false;

        const unsigned int homeHash = typename Traits::hash_policy()(bucket->key);
        entry_type* home = &entries[homeHash & (this->capacity - 1)];
        if (bucket == home)
        {
            freeEntry->next = bucket->next;
            freeEntry->key = key;
            bucket->next = freeEntry;
        }
        else
        {
            entry_type* previous = home;
            while (previous->next != bucket)
                previous = previous->next;
            memcpy_s(freeEntry, sizeof(entry_type), bucket, sizeof(entry_type));
            previous->next = freeEntry;
            bucket->next = this->sentinel;
            bucket->key = key;
        }
        return true;
    }

    __forceinline void Insert(const key_type& key)
    {
        unsigned int hash = typename Traits::hash_policy()(key);
        while (!InsertKeyAt(this->allocator.entries, hash, key))
            this->Rehash();
    }
};

template <class Key, class Value>
struct BSTDefaultScatterTable : BSTScatterTableDefaultHashPolicy<Key>, BSTScatterTableDefaultKVStorage,
    BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap : public Table<Key, Value>
{};

template <class Key, template <class> class HashPolicy>
class BSTSet : public HashPolicy<Key>, public BSTSetKeyValuePolicy,
    public BSTScatterTableKernel<BSTScatterTableTraits<Key, Key, BSTSetKeyValuePolicy, HashPolicy<Key>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy> >, 8> >
{};


// src: PC_PDB_2019 (class layout and members)
class PipboyObject : public PipboyValue
{
public:
    void RemoveMember(const BSFixedString& arName);

private:
    void AddMember(const BSFixedString& arName, PipboyValue* apMember);

    BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable> MemberMap;
    BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy> AddedMemberIds;
    BSTArray<unsigned int, BSTArrayHeapAllocator> RemovedMemberIds;
    bool bNewlyCreated;
};

static_assert(sizeof(PipboyValue) == 24, "PipboyValue layout");
static_assert(sizeof(PipboyObject) == 152, "PipboyObject layout");

// src: PC_PDB_2019 0x140c31a60
void PipboyObject::AddMember(const BSFixedString& arName, PipboyValue* apMember)
{
    RemoveMember(arName);
    MemberMap.Insert(arName, apMember);
    AddedMemberIds.Insert(apMember->GetId());
    SetDirty();
}
}   // namespace ns_PipboyObject_AddMember
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x140c31c50  game/interface/PipboyObject.cpp:84
namespace ns_PipboyObject_RecordRemovedMember {
namespace BSCRC32 {
void GenerateCRC(unsigned& crc, unsigned value, unsigned seed);
}


template <class Key>
struct BSTSet {
    struct Entry {
        Key id;
        Entry* next;
    };

    uintptr_t traitsState;
    unsigned reserved;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    Entry* sentinel;
    uintptr_t allocatorState;
    Entry* entries;

    Entry* GetBucket(unsigned crc) const
    {
        Entry* buckets = entries;
        return buckets ? buckets + (crc & (capacity - 1)) : nullptr;
    }

    bool Contains(Entry* entry, Key id) const
    {
        if (entry && entry->next) {
            do {
                if (entry->id == id)
                    return true;
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        return false;
    }
};

template <class T>
class BSTArray {
    BSTArrayHeapAllocator storage;
    BSTArrayBase array;

public:
    void PushBack(const T& value)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&storage);
        unsigned index = array.AddUninitialized(allocator, storage.capacity, sizeof(T));
        if (index != static_cast<unsigned>(-1))
            new (static_cast<T*>(storage.data) + index) T(value);
    }
};


template <class Key, class Value>
struct BSTHashMap {
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uintptr_t traitsState;
    unsigned reserved;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    Entry* sentinel;
    uintptr_t allocatorState;
    Entry* entries;
};

class PipboyObject : public PipboyValue {
    void RecordRemovedMember(unsigned id);

    BSTHashMap<BSFixedString, PipboyValue*> MemberMap;
    BSTSet<unsigned> AddedMemberIds;
    BSTArray<unsigned> RemovedMemberIds;
    bool bNewlyCreated;
};

// src: PC_PDB_2019 0x140c31c50
void PipboyObject::RecordRemovedMember(unsigned auiRemovedMemberId)
{
    {
        BSTSet<unsigned>& addedIds = AddedMemberIds;
        unsigned crc;
        BSCRC32::GenerateCRC(crc, auiRemovedMemberId, 0);
        BSTSet<unsigned>::Entry* entry;
        if (addedIds.entries && addedIds.Contains(entry = addedIds.GetBucket(crc), auiRemovedMemberId)) {
            BSCRC32::GenerateCRC(crc, auiRemovedMemberId, 0);
            if (addedIds.entries) {
                entry = addedIds.GetBucket(crc);
                if (entry->next) {
                    decltype(entry) previous = nullptr;
                    do {
                        if (entry->id == auiRemovedMemberId) {
                            auto next = entry->next;
                            if (next == addedIds.sentinel) {
                                if (previous)
                                    previous->next = addedIds.sentinel;
                                entry->next = nullptr;
                                ++addedIds.freeCount;
                                break;
                            }

                            entry->next = nullptr;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                            next->next = nullptr;
                            ++addedIds.freeCount;
                            break;
                        }
                        previous = entry;
                        entry = entry->next;
                    } while (entry != addedIds.sentinel);
                }
            }
        } else {
            RemovedMemberIds.PushBack(auiRemovedMemberId);
        }
    }

    SetDirty();
}
}   // namespace ns_PipboyObject_RecordRemovedMember

// @f4 0x140c31da0  game/interface/PipboyObject.cpp:103
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyObject_lambda_80efccc5_operator_call(char* self, char* parameter0, char* apMember)
{
    uint8_t value1 = *((apMember + 0xC));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(apMember);
        (*reinterpret_cast<void (***)(char*)>(apMember))[1](apMember);
    }
    return 1;
}

// @f4 0x140c31dd0  game/interface/PipboyObject.cpp:109
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyObject_lambda_80efccc5_helper_func_cdecl(char* parameter0, char* apMember)
{
    uint8_t value1 = *((apMember + 0xC));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(apMember);
        (*reinterpret_cast<void (***)(char*)>(apMember))[1](apMember);
    }
    return 1;
}

// @f4 0x140c31e30  game/interface/PipboyObject.cpp:141
struct FlagHolder
{
    uint8_t value;
};

struct SourceObject
{
    FlagHolder* unknown000;
    void* unknown008;
};

struct TargetInterface
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018(void* value, uint8_t flag) = 0;

    uint8_t unknown008_data[0x05];
    uint8_t unknown00d;
};

int PipboyObject_lambda_63c61677_operator_call(SourceObject* object, void* owner, TargetInterface* target)
{
    uint8_t flag = object->unknown000->value;
    if (flag != 0 || target->unknown00d != 0)
    {
        target->unknown018(object->unknown008, flag);
    }
    return 1;
}

// @f4 0x140c31e90  game/interface/PipboyObject.cpp:164
namespace ns_PipboyObject_lambda_0001852e_operator_call {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}



class BSBinarySerializer
{
public:
    unsigned __int64 Serialize(const char* text, unsigned __int64 length);

    BSByteBuffer* buffer;  // 00
};


struct MemberIdEntry
{
    unsigned int key;       // 00
    MemberIdEntry* next;    // 08
};

struct MemberIdSet
{
    uint32_t unk00;           // 00
    uint32_t capacity;        // 04
    uint32_t free;            // 08
    uint32_t good;            // 0C
    MemberIdEntry* sentinel;  // 10
    void* allocator;          // 18
    MemberIdEntry* entries;   // 20
};

struct PipboyObjectData
{
    uint8_t unk00[0x50];
    MemberIdSet memberIds;  // 50
};

struct SerializeMembersClosure
{
    const bool* full;                  // 00
    const PipboyObjectData* object;    // 08
    BSBinarySerializer* serializer;    // 10

    BSContainer::ForEachResult PipboyObject_lambda_0001852e_operator_call(const BSFixedString& arKey, PipboyValue* apMember) const;
};

// Writes the member id and name when every member is sent or the id is in the object set.
BSContainer::ForEachResult SerializeMembersClosure::PipboyObject_lambda_0001852e_operator_call(const BSFixedString& arKey, PipboyValue* apMember) const
{
    unsigned int uimemberId = apMember->GetId();
    bool send = *full;
    if (!send)
    {
        const PipboyObjectData* data = object;
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, uimemberId, 0);
        if (data->memberIds.entries)
        {
            MemberIdEntry* entry = &data->memberIds.entries[crc & (data->memberIds.capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == uimemberId)
                    {
                        send = true;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != data->memberIds.sentinel);
            }
        }
    }
    if (send)
    {
        serializer->buffer->Write(&uimemberId, sizeof(uimemberId));
        serializer->Serialize(arKey.QString(), arKey.QLength());
    }
    return BSContainer::Continue;
}
}   // namespace ns_PipboyObject_lambda_0001852e_operator_call

// @f4 0x140c31f70  game/interface/PipboyObject.cpp:183
namespace ns_PipboyObject_lambda_7c121ccf_operator_call {
struct Owner;
struct Item;
void BSByteBuffer_Write(Owner* owner, Item* item, uint32_t kind);

// Hands each item to the captured owner as kind 4; always continues.
int PipboyObject_lambda_7c121ccf_operator_call(Owner*** capture, Item* removedMemberId)
{
    BSByteBuffer_Write(**capture, removedMemberId, 4);
    return BSContainer::Continue;
}
}   // namespace ns_PipboyObject_lambda_7c121ccf_operator_call

// @f4 0x140c31f90  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_PipboyValue {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (dtor name)
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ScatterTableEntry
{
    BSFixedString key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks and destroys the entry)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const BSFixedString* arKey, uint64_t** arFunctor)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    **arFunctor = entry->value;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        entry->key.~BSFixedString();
                    } else {
                        entry->next = 0;
                        entry->key.~BSFixedString();
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_PipboyValue

// @f4 0x140c320c0  bscore/BSTArray.h:700
namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_ForEach_lambda_7c121ccf {
struct UIntArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    bool empty() const { return base.size == 0; }
    const uint32_t* begin() const { return empty() ? 0 : static_cast<const uint32_t*>(allocator.data); }
    const uint32_t* end() const { return empty() ? 0 : static_cast<const uint32_t*>(allocator.data) + base.size; }
};

struct Archive {
    void* stream;
};

struct Writer {
    Archive* archive;
};

void BSByteBuffer_Write(void* stream, const void* data, uint32_t length);

uint32_t BSTArray_unsigned_int_BSTArrayHeapAllocator_ForEach_lambda_7c121ccf(const UIntArray* array, Writer* functor)
{
    const uint32_t* begin = array->begin();
    const uint32_t* end = array->end();
    for (const uint32_t* item = begin; item != end; ++item) {
        BSByteBuffer_Write(functor->archive->stream, item, sizeof(*item));
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_ForEach_lambda_7c121ccf

// @f4 0x140c32140  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_0001852e {
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->next; }

struct Iterator {
    Entry* current;
    Entry* limit;

    void Skip()
    {
        while (IsEmpty(current, limit))
            current++;
    }
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;

    Iterator begin()
    {
        Iterator it = { 0, 0 };
        if (entries) {
            it.current = entries;
            it.limit = entries + count;
            it.Skip();
        }
        return it;
    }

    Entry* end()
    {
        if (entries)
            return entries + count;
        return 0;
    }
};

extern int PipboyObject_lambda_0001852e_operator_call(void* visitor, Entry* entry, void* value);

// Calls a visitor on each used entry of a hash table until it returns something other than 1.
void BSTScatterTableBase_ForEachImpl_lambda_0001852e(Table* table, void* aFunctor)
{
    Iterator it = table->begin();
    Entry* end = table->end();
    int result = 1;
    while (it.current != end && result == 1) {
        result = PipboyObject_lambda_0001852e_operator_call(aFunctor, it.current, it.current->value);
        do {
            it.current++;
        } while (it.current < it.limit && !it.current->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_0001852e

// @f4 0x140c321e0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_63c61677 {
struct Entry {
    uint64_t key;
    struct Obj* val;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

struct Obj {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Call3(void* arg, bool flag) = 0;
    uint8_t pad08[5];
    uint8_t b0d;
};
struct Visitor {
    bool* pFlag;
    void* arg;
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x140c321e0
void Traverse(Table* table, Visitor* aFunctor) {
    Iter it = table->Begin();
    Entry* end = table->End();
    while (it.cur != end) {
        Obj* obj = it.cur->val;
        bool f = *aFunctor->pFlag;
        if (f || obj->b0d) {
            obj->Call3(aFunctor->arg, f);
        }
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_63c61677

// @f4 0x140c32290  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_80efccc5 {
struct Obj {
    void (**vtbl)(...);
    uint32_t pad08;
    uint8_t bFlag;
    void Call8() {
        reinterpret_cast<void (*)(Obj*)>(vtbl[1])(this);
    }
};
struct Entry {
    uint64_t key;
    Obj* val;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x140c32290
void TraverseEntries(Table* table) {
    Iter it = table->Begin();
    Entry* end = table->End();
    while (it.cur != end) {
        if (it.cur->val->bFlag) {
            it.cur->val->Call8();
        }
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_80efccc5

// @f4 0x140c32320  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_PipboyValue {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_PipboyValue(Container* container, void (*aFunctor)(Slot*, void**), bool abFreeMemory)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    aFunctor(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = container->data;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_PipboyValue

// @f4 0x140c323e0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_PipboyValue_NoOpPreviousValueFunctor {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry* m_next;     // 10

	ScatterEntry(const BSFixedString& a_key, void* const& a_value, ScatterEntry* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_PipboyValue(ScatterEntry* a_entry, ScatterEntry* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry* m_eolPtr;   // 10

	ScatterEntry* BSTScatterTableKernel_GetNewEntry_PipboyValue(ScatterEntry* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry* Find(ScatterEntry* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BSFixedString_PipboyValue_NoOpPreviousValueFunctor(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_BSFixedString_PipboyValue_NoOpPreviousValueFunctor(ScatterEntry* a_entries, unsigned int auiHashValue, const BSFixedString& aKey, void* const& aValue)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry* entry = &a_entries[auiHashValue & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry(aKey, aValue, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry* found = Find(entry, aKey);
			if (found) {
				found->m_value = aValue;
				inserted = true;
			} else {
				ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_PipboyValue(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_PipboyValue(freeEntry, entry->m_next, aKey, aValue);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_PipboyValue(entry, m_eolPtr, aKey, aValue);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_PipboyValue_NoOpPreviousValueFunctor

// @f4 0x140c32550  bscore/BSTScatterTable.h:1058
void BSTScatterTableBase_Rehash_PipboyValue(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSFixedString_PipboyValue_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSFixedString_PipboyValue_BSTScatterTableKernel(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_PipboyValue_NoOpPreviousValueFunctor(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_PipboyValue(table);
    }
}

// @f4 0x140c32680  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_PipboyValue_ctor {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_BSFixedString_PipboyValue_ctor(void* apArg1, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(apArg1, aKey, aValue);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(aValue);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_PipboyValue_ctor

// @f4 0x140c326b0  bscore/BSTScatterTable.h:70
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_PipboyValue(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_PipboyValue(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_2(&name, s);
    val = v;
    unk10 = a;
    return this;
}

// @f4 0x140c32790  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_PipboyValue {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_PipboyValue(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool MemoryManager_Instance_cbuffer;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int MemoryManager_Instance_uiinitFence;

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_PipboyValue(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_PipboyValue(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_PipboyValue

// @f4 0x140c32930
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PipboyValue {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_PipboyValue(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PipboyValue

// @f4 0x140c32990
namespace ns_PipboyObject_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class PipboyObject;

void PipboyObject_dtor(PipboyObject* object);  // PipboyObject's destructor

// src: RTTI (slot 0 of PipboyObject's vtable, .?AVPipboyObject@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyObject* object, unsigned int flags)
{
    PipboyObject_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PipboyObject_scalar_deleting_dtor

// @f4 0x140c329f0  bscore/BSTScatterTable.h:1665
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_PipboyValue(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}

// @f4 0x140c32b70  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_PipboyValue {
void BSFixedString_ctor_2(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_PipboyValue(ChainTarget* apEntry, void* apNext, void* aKey, void** aValue)
{
    if (apEntry == 0)
        return;
    BSFixedString_ctor_2(apEntry, aKey);
    apEntry->unk08 = *aValue;
    apEntry->unk10 = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_PipboyValue

// @f4 0x140c32bc0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_PipboyValue {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_PipboyValue(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_PipboyValue

// @f4 0x140c32d10  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_PipboyValue {
// BSTScatterTableEntry<BSFixedString, PipboyValue*>: one slot of the hash table.
struct BSFixedStringPipboyValueEntry {
    void* key;
    void* value;
    BSFixedStringPipboyValueEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values PipboyValue*: the counts of a hash table.
struct BSFixedStringPipboyValueEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringPipboyValueEntry* GetNewEntry(BSFixedStringPipboyValueEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringPipboyValueEntry* BSFixedStringPipboyValueEntryKernel::GetNewEntry(BSFixedStringPipboyValueEntry* apTable)
{
    BSFixedStringPipboyValueEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_PipboyValue

// @f4 0x140c32d90  game/interface/PipboyObject.h:84
unsigned char PipboyObject_GetType(void* self)
{
    return 8;
}

// @f4 0x140c32da0  bscore/bsthashmap.h:394
namespace ns_BSTHashMapBase_GetValue_PipboyValue {
struct StandInStruct {
    uint64_t field0;
    uint64_t field8;
};

void BSTHashMapBase_GetValue_PipboyValue(uint64_t* a, StandInStruct* aWhere, uint64_t* aValue)
{
    uint64_t* ptr = (uint64_t*)aWhere->field0;
    if (ptr != 0)
    {
        *aValue = ptr[1];
    }
}
}   // namespace ns_BSTHashMapBase_GetValue_PipboyValue

// @f4 0x140c32dc0  bscore/BSTScatterTable.h:1369
namespace ns_BSTScatterTableBase_GetValueImpl_PipboyValue {
struct StandInStruct {
    uint64_t field0;
    uint64_t field8;
};

void BSTScatterTableBase_GetValueImpl_PipboyValue(uint64_t* a, StandInStruct* aWhere, uint64_t* aValue)
{
    uint64_t* ptr = (uint64_t*)aWhere->field0;
    if (ptr != 0)
    {
        *aValue = ptr[1];
    }
}
}   // namespace ns_BSTScatterTableBase_GetValueImpl_PipboyValue

// @f4 0x140c32de0  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_PipboyValue(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}

// @f4 0x140c32e00  bscore/BSTScatterTable.h:701
struct ArrayObject
{
    int32_t unk0;
    int32_t count;
};

void BSTScatterTableKernel_InitializeTable_PipboyValue(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}

// @f4 0x140c32e20  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_PipboyValue {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_PipboyValue()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_PipboyValue

// @f4 0x140c32e30  bscore/bsthashmap.h:309
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_PipboyValue(const int* bounds)
{
    return bounds[3] - bounds[4];
}

// @f4 0x140c32e40  bscore/BSTScatterTable.h:1243
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_PipboyValue(const Record* record)
{
    return record->unk04 - record->unk08;
}

// @f4 0x140c32e50  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_PipboyValue {
extern char BSTScatterTableKernel_deadbeef_PipboyValue;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_PipboyValue() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_PipboyValue() const
{
    return &BSTScatterTableKernel_deadbeef_PipboyValue;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_PipboyValue

// @f4 0x140c32e60  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_PipboyValue {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BSFixedString_PipboyValue_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_PipboyValue();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_PipboyValue() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSFixedString_PipboyValue_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_PipboyValue

// @f4 0x140c32f70  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_PipboyValue {
// BSTHashMapBase_RemoveAt_PipboyValue: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_PipboyValue(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_PipboyValue(void* const& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_PipboyValue(void* const& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_PipboyValue(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_PipboyValue

// @f4 0x140c32fd0  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_PipboyValue {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_PipboyValue(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_PipboyValue(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_PipboyValue(a, apTable, auiHashValue, aKey, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_PipboyValue

// @f4 0x140c33000  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_PipboyValue {
// BSTScatterTableBase_RemoveAtImpl_PipboyValue: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_PipboyValue(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_PipboyValue(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_PipboyValue(void* const& aKey, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_PipboyValue(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_PipboyValue

// @f4 0x140c33070  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_PipboyValue_BSTScatterTableHeapAllocator {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BSFixedString_PipboyValue_BSTScatterTableHeapAllocator(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_PipboyValue(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BSFixedString_PipboyValue_BSTScatterTableHeapAllocator(Entry* entries, uint32_t auiHashValue, const Entry* apEntry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[auiHashValue & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), apEntry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_PipboyValue(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_uint64(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), apEntry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), apEntry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_PipboyValue_BSTScatterTableHeapAllocator

// @f4 0x140c331c0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_PipboyValue_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSFixedString_PipboyValue_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_PipboyValue(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_PipboyValue_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_PipboyValue_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_PipboyValue(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_PipboyValue_BSTScatterTableHeapAllocator
