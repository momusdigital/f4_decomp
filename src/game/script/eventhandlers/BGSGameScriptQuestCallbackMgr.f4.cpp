// Functions of game/script/eventhandlers/BGSGameScriptQuestCallbackMgr in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include <string.h>
#include "BSTArray.h"
#include <memory>
#include "TESForm.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/CallbackObj.h"
#include "shared/FuncBase.h"
#include "shared/ScrapFunc.h"
#include "shared/SmallBufGuard.h"
#include "shared/SmartPtr.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSingletonSDM.h"
#include "shared/TESCondition.h"
#include "shared/BGSLocalizedStringDL.h"
#include "types/TESQuestStageItemDoneEvent.h"
#include "enums/BSContainer.h"

// @f4 0x141349720  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:623
namespace ns_GameScript_QuestCallbackMgr_ctor {
struct QuestMapTraits {};
struct QuestHashPolicy {};
class QuestMapKernel : public QuestMapTraits, public QuestHashPolicy {
public:
    unsigned int uiSize, uiFree, uiLastFree;
    void* pTerminator;
    QuestMapKernel(void* terminator) : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(terminator) {}
};
struct QuestMapAllocator {};
class QuestScatterTable : public QuestMapKernel, public QuestMapAllocator {
public:
    void* pTable;
    QuestScatterTable(void* terminator) : QuestMapKernel(terminator), pTable(0) {}
};
struct QuestHashMapTraits {};
class QuestIdSet : public QuestHashMapTraits, public QuestScatterTable {
public:
    QuestIdSet(void* terminator) : QuestScatterTable(terminator) {}
};
namespace GameScript { class QuestCallbackMgr; }
extern GameScript::QuestCallbackMgr* BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr;
struct QuestSingletonTraits {};
struct QuestSingletonBuffer {};
template<class T> class QuestSingleton : public QuestSingletonTraits, public QuestSingletonBuffer {
public:
    QuestSingleton() { BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr = static_cast<T*>(this); }
};
struct TESQuestStageItemDoneEvent;
struct TESQuestStartStopEvent;
struct BGSEventProcessedEvent;
class InitializingSpinLock : public BSSpinLock {
public:
    InitializingSpinLock() {
        BSSpinLock& lock = *this;
        lock.owningThread = 0;
        lock.lockCount = 0;

    }
};
extern unsigned int BSTScatterTableKernel_deadbeef_WaitingOnQuestStartScripts, BSTScatterTableKernel_deadbeef_WaitingOnQuestStageScripts, BSTScatterTableKernel_deadbeef_WaitingOnProcessEventScripts;
void TESObjectREFR_Events_RegisterForQuestStageItemDone(BSTEventSink<TESQuestStageItemDoneEvent>*);
void TESObjectREFR_Events_RegisterForQuestStartStop(BSTEventSink<TESQuestStartStopEvent>*);
void TESObjectREFR_Events_RegisterForEventProcessed(BSTEventSink<BGSEventProcessedEvent>*);
namespace GameScript {
class QuestCallbackMgr : public QuestSingleton<QuestCallbackMgr>, public BSTEventSink<TESQuestStageItemDoneEvent>, public BSTEventSink<TESQuestStartStopEvent>, public BSTEventSink<BGSEventProcessedEvent> {
public:
    InitializingSpinLock kWaitingOnQuestStartLock;
    QuestIdSet kWaitingOnQuestStart;
    InitializingSpinLock kWaitingOnQuestStageLock;
    QuestIdSet kWaitingOnQuestStage;
    InitializingSpinLock kWaitingOnProcessEventLock;
    QuestIdSet kWaitingOnProcessEvent;
    QuestCallbackMgr();
    virtual ~QuestCallbackMgr();
};
// src: PC_PDB_2019 0x141349720
QuestCallbackMgr::QuestCallbackMgr()
    : kWaitingOnQuestStart(&BSTScatterTableKernel_deadbeef_WaitingOnQuestStartScripts), kWaitingOnQuestStage(&BSTScatterTableKernel_deadbeef_WaitingOnQuestStageScripts), kWaitingOnProcessEvent(&BSTScatterTableKernel_deadbeef_WaitingOnProcessEventScripts)
{
    TESObjectREFR_Events_RegisterForQuestStageItemDone(this);
    TESObjectREFR_Events_RegisterForQuestStartStop(this);
    TESObjectREFR_Events_RegisterForEventProcessed(this);
}
}
}   // namespace ns_GameScript_QuestCallbackMgr_ctor

// @f4 0x1413498f0  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:644
namespace ns_GameScript_QuestCallbackMgr_WaitForQuestStage {
extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

extern char BSTScatterTableKernel_deadbeef_WaitingOnQuestStageItemScripts[];
void BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts(void* entry);

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static __forceinline void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        T* object = other.pPtr;
        if (object)
            Manager::Acquire(object);
    }
    BSTSmartPointer(T* object) : pPtr(object)
    {
        if (object)
            Manager::Acquire(object);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            Manager::Release(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    BSTSmartPointer& operator=(T* object)
    {
        T* previous = pPtr;
        if (previous != object) {
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    operator bool() const { return pPtr != 0; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        new (&entry.first) K(key);
        new (&entry.second) V(value);
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    BSTScatterTableHeapAllocator() {}

    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    BSTScatterTableKernel(Entry* marker) : size(0), freeCount(0), lastFree(0), sentinel(marker) {}

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x14134e870
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    BSTScatterTableBase() : BSTScatterTableKernel<Traits>(reinterpret_cast<typename Kernel::Entry*>(BSTScatterTableKernel_deadbeef_WaitingOnQuestStageItemScripts)) { this->entries = 0; }
    typedef void (*DestroyFunction)(void*);
    ~BSTScatterTableBase() { BSTScatterTableBase_KillTable_WaitingOnQuestStageItemScripts(BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts, true); }
    void BSTScatterTableBase_KillTable_WaitingOnQuestStageItemScripts(DestroyFunction destroy, bool release);

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

namespace BSScript {
class IVirtualMachine;
}

namespace GameScript {
namespace QuestMgrInternal {
class WaitingOnQuestStageItemScripts;

class WaitingOnQuestStageScripts : public BSIntrusiveRefCounted {
public:
    WaitingOnQuestStageScripts(unsigned int auiQuestFormID) : uiQuestFormID(auiQuestFormID) {}

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    bool AddWaitingScript(unsigned int auiStageToWaitFor, unsigned int auiStackID, BSScript::IVirtualMachine* apVM);

    unsigned int uiQuestFormID;
    BSTHashMap<unsigned int, BSTSmartPointer<WaitingOnQuestStageItemScripts>, BSTDefaultScatterTable> kStages;
};
}

class QuestCallbackMgr {
public:
    bool WaitForQuestStage(unsigned int auiQuestFormID, unsigned int auiStageToWaitFor, unsigned int auiStackID, BSScript::IVirtualMachine* apVM);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    BSSpinLock kWaitingOnQuestStageLock;
    BSTHashMap<unsigned int, BSTSmartPointer<QuestMgrInternal::WaitingOnQuestStageScripts>, BSTDefaultScatterTable> kWaitingOnQuestStage;
};

// src: PC_PDB_2019 0x1413498f0
bool QuestCallbackMgr::WaitForQuestStage(unsigned int auiQuestFormID, unsigned int auiStageToWaitFor, unsigned int auiStackID, BSScript::IVirtualMachine* apVM)
{
    AutoMemContext context(0x12);
    bool bresult = false;
    BSAutoLock<BSSpinLock> lock(kWaitingOnQuestStageLock);

    BSTSmartPointer<QuestMgrInternal::WaitingOnQuestStageScripts> pwaitingScripts;
    if (!kWaitingOnQuestStage.GetAt(auiQuestFormID, pwaitingScripts) || !pwaitingScripts) {
        pwaitingScripts = new QuestMgrInternal::WaitingOnQuestStageScripts(auiQuestFormID);
        kWaitingOnQuestStage.SetAt(auiQuestFormID, pwaitingScripts);
    }
    if (pwaitingScripts)
        bresult = pwaitingScripts->AddWaitingScript(auiStageToWaitFor, auiStackID, apVM);
    return bresult;
}
}
}   // namespace ns_GameScript_QuestCallbackMgr_WaitForQuestStage

// @f4 0x141349b80  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:664
namespace ns_GameScript_QuestCallbackMgr_ClearStageWait {
// GameScript::QuestCallbackMgr::ClearStageWait (0x141349b80): stops one script stack waiting on a quest stage, and
// forgets the quest once nothing waits on it.

extern __declspec(thread) unsigned int etMemContextS;   // the thread's memory context id

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    unsigned int uiPrevious;
};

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

template <>
struct BSTScatterTableDefaultHashPolicy<unsigned int>
{
    unsigned int operator()(const unsigned int& kKey) const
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

    entry_type* FindIn(entry_type* apEntries, unsigned int uiHash, const key_type& kKey) const
    {
        entry_type* pFound = 0;
        if (apEntries)
        {
            entry_type* pEntry = &apEntries[uiHash & (uiCapacity - 1)];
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

public:
    template <class V>
    __forceinline bool GetValueData(const key_type& kKey, unsigned __int64 aulData, V& rValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        return GetValueImpl(kKey, uiHash, rValue);
    }

protected:

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindIn(pEntries, uiHash, kKey);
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

    // Copies out the key's value; false when the key is not there.
    template <class V>
    bool GetAt(const entry_type* apEntries, unsigned int auiHash, const key_type& akKey, V& arValue) const;

    template <class V>
    __forceinline bool GetAt(const key_type& akKey, V& arValue) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        return GetAt(this->pEntries, uiHash, akKey, arValue);
    }

    // Removes whatever entry the key has.
    struct AlwaysMatchFunctor
    {
        bool operator()(value_type&) { return true; }
    };

    __forceinline void Remove(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchFunctor kFunctor;
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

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

// Unlinks the key's entry if the functor accepts it.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pEntry = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pEntry->pNext)
        return false;
    entry_type* pPrev = 0;
    while (!(pEntry->kKey == akKey))
    {
        pPrev = pEntry;
        pEntry = pEntry->pNext;
        if (pEntry == this->pSentinel)
            return false;
    }
    if (!arFunctor(pEntry->kValue))
        return false;
    if (pEntry->pNext == this->pSentinel)
    {
        if (pPrev)
            pPrev->pNext = this->pSentinel;
        pEntry->pNext = 0;
    }
    else
    {
        // Pull the next entry of the chain into this bucket, then free its old slot.
        entry_type* pNext = pEntry->pNext;
        entry_type* pHome = &apEntries[typename Traits::hash_policy()(pNext->kKey) & (this->uiCapacity - 1)];
        if (pHome != pEntry)
        {
            entry_type* pWalk = pHome;
            while (pWalk->pNext != pNext)
                pWalk = pWalk->pNext;
            pWalk->pNext = pEntry;
        }
        memcpy_s(pEntry, sizeof(entry_type), pNext, sizeof(entry_type));
        pNext->pNext = 0;
        if (this->uiGood == (unsigned int)(pNext - apEntries))
            this->uiGood = (unsigned int)(pEntry - apEntries);
    }
    ++this->uiFree;
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
public:
    bool BSTHashMapBase_Remove_WaitingOnQuestStageScripts(const Key& akKey);     // BSTHashMapBase<...>::Remove
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr && !pPtr->DecRef())
            delete pPtr;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        if (pPtr == arRhs.pPtr)
            return *this;
        T* pNew = arRhs.pPtr;
        if (pNew)
            pNew->IncRef();
        T* pOld = pPtr;
        pPtr = pNew;
        if (pOld && !pOld->DecRef())
            delete pOld;
        return *this;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

template <class T>
struct BSTScatterTableDefaultHashPolicy<BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> >
{
    unsigned int operator()(const BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.pPtr, 0);
        return uiHash;
    }
};

enum BSEventNotifyControl
{
    BSEventNotifyControl_kContinue = 0,
    BSEventNotifyControl_kStop = 1
};


namespace GameScript
{
    namespace
    {
        class WaitingOnQuestStageItemScripts;
    }

    namespace QuestMgrInternal
    {
        // The scripts waiting on the stages of one quest.
        class WaitingOnQuestStageScripts
        {
        public:
            void IncRef() { _InterlockedIncrement(&uiRefCount); }
            long DecRef() { return _InterlockedDecrement(&uiRefCount); }
            bool Empty() const { return kItems.QSize() == 0; }
            void ClearWait(unsigned int auiStage, unsigned int auiStackID);

            void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

            typedef BSTSmartPointer<WaitingOnQuestStageItemScripts, BSTSmartPointerIntrusiveRefCount> ItemPtr;

            static void BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts(ItemPtr& arItem);     // releases one entry's value

            struct ItemMap : public BSTScatterTableBase<BSTScatterTableTraits<unsigned int, ItemPtr, BSTScatterTableDefaultKVStorage,
                                                                             BSTScatterTableDefaultHashPolicy<unsigned int>,
                                                                             BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ItemPtr, BSTScatterTableDefaultKVStorage> >,
                                                                             8> >
            {
                ~ItemMap() { BSTScatterTableBase_KillTable_WaitingOnQuestStageItemScripts(&BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts, true); }
                void BSTScatterTableBase_KillTable_WaitingOnQuestStageItemScripts(void (*apfnRelease)(ItemPtr&), bool abFree);     // KillTable
            };

            volatile long uiRefCount;   // 00
            char cPad04[0xc];
            ItemMap kItems;             // 10
        };
    }

    class QuestCallbackMgr
    {
    public:
        void ClearStageWait(unsigned int auiQuestFormID, unsigned int auiStageToWaitFor, unsigned int auiStackID);

        char cPad00[0x58];
        BSSpinLock kWaitingOnQuestStageLock;    // 58
        BSTHashMap<unsigned int, BSTSmartPointer<QuestMgrInternal::WaitingOnQuestStageScripts, BSTSmartPointerIntrusiveRefCount> > kWaitingOnQuestStage;   // 60
    };
}

// src: PC_PDB_2019 0x141349b80
void GameScript::QuestCallbackMgr::ClearStageWait(unsigned int auiQuestFormID, unsigned int auiStageToWaitFor, unsigned int auiStackID)
{
    BSAutoLock<BSSpinLock> kLock(kWaitingOnQuestStageLock);
    BSTSmartPointer<QuestMgrInternal::WaitingOnQuestStageScripts> pWaiting;
    if (kWaitingOnQuestStage.GetValue(auiQuestFormID, pWaiting) && pWaiting)
    {
        MemoryContextScope kContext(0x12);
        pWaiting->ClearWait(auiStageToWaitFor, auiStackID);
        if (pWaiting->Empty())
            kWaitingOnQuestStage.Remove(auiQuestFormID);
    }
}
}   // namespace ns_GameScript_QuestCallbackMgr_ClearStageWait

// @f4 0x141349d60  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:681
namespace ns_GameScript_QuestCallbackMgr_ProcessEvent_TESQuestStageItemDoneEvent {
// Source: disassembly of 0x141349d60 + PDB function facts (GameScript::QuestCallbackMgr::ProcessEvent, params arEvt, __formal)
// and PDB class layouts of GameScript::QuestCallbackMgr, TESQuestStageItemDoneEvent,
// GameScript::QuestMgrInternal::WaitingOnQuestStageScripts, BSIntrusiveRefCounted, BSTHashMap / BSTHashMapBase /
// BSTDefaultScatterTable / BSTScatterTable / BSTScatterTableBase / BSTScatterTableKernel / BSTScatterTableEntry /
// BSTScatterTableDefaultKVStorage; shared headers BSSpinLock.h, MemoryManager.h

// src: PC_PDB_2019 return type of the BSTEventSink<T>::ProcessEvent overrides (decorated W4BSEventNotifyControl)
enum BSEventNotifyControl { kContinue, kStop };   // src: reasoned (0 = keep notifying)



struct TESQuestStartStopEvent;
struct BGSEventProcessedEvent;

namespace BSCRC32 {
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiData, unsigned int auiSeed);   // shared symbol map (parameter names: src: reasoned)
}

// the thread's memory-context word (.tls offset 0x9c0); the symbol map has no name for it
extern __declspec(thread) uint32_t etMemContextS;

// sets the thread's memory context for a scope and puts the old one back at exit
struct MemoryContextScope {   // src: reasoned (save/set/restore of the context word)
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;   // src: reasoned
};

template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 BSTScatterTableDefaultKVStorage<K,V> (Key 0x0, Value 0x8)
template <class K, class V> struct BSTScatterTableDefaultKVStorage {
    K Key;
    V Value;
};

// src: PC_PDB_2019 BSTScatterTableEntry<K,V,Storage> (pNext 0x10)
template <class K, class V, template <class, class> class S> struct BSTScatterTableEntry : public S<K, V> {
    BSTScatterTableEntry* pNext;
};

template <class K> struct BSTScatterTableDefaultHashPolicy {   // src: PC_PDB_2019 (empty)
    unsigned int CalculateHash(const K& akKey) const   // src: reasoned (CRC of the key)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey, 0);
        return uiHash;
    }
};
template <class E> struct BSTScatterTableHeapAllocator {};       // src: PC_PDB_2019 (empty)

template <class K, class V, template <class, class> class S, class H, class A, int N>
struct BSTScatterTableTraits {   // src: PC_PDB_2019 (empty)
    typedef K KeyType;   // src: reasoned
    typedef BSTScatterTableEntry<K, V, S> EntryType;   // src: reasoned
};

// src: PC_PDB_2019 BSTScatterTableKernel<Traits> (uiSize 0x4, uiFree 0x8, uiLastFree 0xc, pTerminator 0x10)
template <class Tr, class H> class BSTScatterTableKernel : public Tr, public H {
public:
    typedef typename Tr::EntryType EntryType;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PC_PDB_2019 BSTScatterTableBase<Traits> (pTable 0x20)
template <class Tr> class BSTScatterTableBase;
template <class K, class V, template <class, class> class S, class H, class A, int N>
class BSTScatterTableBase<BSTScatterTableTraits<K, V, S, H, A, N> >
    : public BSTScatterTableKernel<BSTScatterTableTraits<K, V, S, H, A, N>, H>, public A {
public:
    typedef BSTScatterTableEntry<K, V, S> EntryType;
    ~BSTScatterTableBase();
    bool empty() const { return this->uiSize - this->uiFree == 0; }   // src: reasoned
    EntryType* FindEntry(const K& akKey, unsigned int auiHash) const   // src: reasoned (the bucket of the hash, then its chain to the terminator)
    {
        EntryType* pFound = 0;   // src: reasoned
        if (pTable) {
            EntryType* pEntry = &pTable[auiHash & (this->uiSize - 1)];
            if (pEntry && pEntry->pNext) {   // src: reasoned (an empty bucket has no next link)
                do {
                    if (pEntry->Key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != this->pTerminator);
            }
        }
        return pFound;
    }
private:
    template <class F> void KillTable(F& afnRelease, bool abFree);   // shared symbol map (parameter names: src: reasoned)
public:
    EntryType* pTable;
};

template <class K, class V, template <class, class> class S, template <class> class H, template <class> class A, int N>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<K, V, S, H<K>, A<BSTScatterTableEntry<K, V, S> >, N> > {};

template <class K, class V> struct BSTDefaultScatterTable
    : public BSTScatterTable<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8> {};

template <class K, class V, class T> struct BSTHashMapTraits {};   // src: PC_PDB_2019 (empty)

// src: PC_PDB_2019 BSTHashMapBase<Traits> (traits at 0x0, the table at 0x8)
template <class Tr> class BSTHashMapBase;
template <class K, class V, class T>
class BSTHashMapBase<BSTHashMapTraits<K, V, T> > : public BSTHashMapTraits<K, V, T>, public T {
public:
    bool GetValue(const K& akKey, V& arValue) const   // src: reasoned
    {
        const unsigned int uiHash = this->CalculateHash(akKey);
        typename T::EntryType* pFound = this->FindEntry(akKey, uiHash);
        const bool bFound = pFound != 0;   // Q14: the result is kept as a flag and tested, as the game does (setne, test)
        if (bFound)
            arValue = pFound->Value;
        return bFound;
    }
    bool Remove(const K& akKey);   // shared symbol map
};

template <class K, class V, template <class, class> class T>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<K, V, T<K, V> > > {};

namespace GameScript {
    namespace { class WaitingOnQuestStageItemScripts; }
    namespace QuestMgrInternal {
        class WaitingOnQuestStartScripts;
        class WaitingOnQuestStageScripts;
    }
}

// the table's do-nothing release callback (3 bytes); the symbol map has no name for it
void BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts(const unsigned int&, const BSTSmartPointer<GameScript::WaitingOnQuestStageItemScripts, BSTSmartPointerIntrusiveRefCount>&);

typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::WaitingOnQuestStageItemScripts, BSTSmartPointerIntrusiveRefCount>,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::WaitingOnQuestStageItemScripts, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage> >, 8> >
    StageItemTableBase;   // src: reasoned (short name for the stage table's base)

template <>
inline StageItemTableBase::~BSTScatterTableBase() { KillTable(BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts, true); }   // src: reasoned (the release callback does nothing)


namespace GameScript {
namespace QuestMgrInternal {

// src: PC_PDB_2019 GameScript::QuestMgrInternal::WaitingOnQuestStageScripts (uiQuestFormID 0x4, kStages 0x8)
class WaitingOnQuestStageScripts : public BSIntrusiveRefCounted {
public:
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }   // src: reasoned (the game frees through the memory manager)
    void HandleItemDone(unsigned int auiStage, unsigned int auiItem);   // shared symbol map (parameter names: src: reasoned)

    unsigned int uiQuestFormID;
    BSTHashMap<unsigned int, BSTSmartPointer<WaitingOnQuestStageItemScripts, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kStages;
};

}  // namespace QuestMgrInternal
}  // namespace GameScript

// src: PC_PDB_2019 class layout BSTSmartPointer (pPtr)
template <>
class BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts, BSTSmartPointerIntrusiveRefCount> {
public:
    typedef GameScript::QuestMgrInternal::WaitingOnQuestStageScripts T;   // src: reasoned
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount)) == 0)
            delete p;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)   // src: reasoned
    {
        T* pOld = pPtr;
        if (pOld != arRhs.pPtr) {
            T* pNew = arRhs.pPtr;   // Q14: the new pointer read once into a local, then stored and its count raised, as the game's register use shows
            pPtr = pNew;
            if (pPtr)
                _InterlockedIncrement(reinterpret_cast<long*>(&pNew->uiRefCount));
            if (pOld && _InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
                delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pPtr; }   // src: reasoned
    operator bool() const { return pPtr != 0; }   // src: reasoned

    T* pPtr;
};

template <class Tr> struct BSTSingletonSDMBase : public Tr, public Tr::OpType {};   // src: PC_PDB_2019 (traits at 0, the op at 1)

namespace GameScript {

// src: PC_PDB_2019 GameScript::QuestCallbackMgr (200 bytes)
class QuestCallbackMgr : public BSTEventSink<TESQuestStageItemDoneEvent>,
                         public BSTEventSink<TESQuestStartStopEvent>,
                         public BSTEventSink<BGSEventProcessedEvent>,
                         public BSTSingletonSDM<QuestCallbackMgr, BSTSingletonSDMOpStaticBuffer> {
public:
    virtual BSEventNotifyControl ProcessEvent(const TESQuestStageItemDoneEvent& arEvt, BSTEventSource<TESQuestStageItemDoneEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESQuestStartStopEvent& arEvt, BSTEventSource<TESQuestStartStopEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const BGSEventProcessedEvent& arEvt, BSTEventSource<BGSEventProcessedEvent>*);

    BSSpinLock kWaitingOnQuestStartLock;   // 0x1c
    BSTHashMap<unsigned int, BSTSmartPointer<QuestMgrInternal::WaitingOnQuestStartScripts, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kWaitingOnQuestStart;   // 0x28
    BSSpinLock kWaitingOnQuestStageLock;   // 0x58
    BSTHashMap<unsigned int, BSTSmartPointer<QuestMgrInternal::WaitingOnQuestStageScripts, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kWaitingOnQuestStage;   // 0x60
};

// src: PC_PDB_2019 0x141349d60
BSEventNotifyControl QuestCallbackMgr::ProcessEvent(const TESQuestStageItemDoneEvent& arEvt, BSTEventSource<TESQuestStageItemDoneEvent>*)
{
    BSAutoLock<BSSpinLock> kLock(kWaitingOnQuestStageLock);   // src: reasoned
    BSTSmartPointer<QuestMgrInternal::WaitingOnQuestStageScripts, BSTSmartPointerIntrusiveRefCount> spWaiting;   // src: reasoned
    if (kWaitingOnQuestStage.GetValue(arEvt.uiQuestFormID, spWaiting) && spWaiting) {
        MemoryContextScope kContext(0x12);   // src: reasoned
        spWaiting->HandleItemDone(arEvt.usStageID, arEvt.ucItemID);
        if (spWaiting->kStages.empty())
            kWaitingOnQuestStage.Remove(arEvt.uiQuestFormID);
    }
    return kContinue;
}

}  // namespace GameScript
}   // namespace ns_GameScript_QuestCallbackMgr_ProcessEvent_TESQuestStageItemDoneEvent

// @f4 0x14134a290  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:745
namespace ns_GameScript_QuestCallbackMgr_ProcessEvent_BGSEventProcessedEvent {
// GameScript::QuestCallbackMgr::ProcessEvent(BGSEventProcessedEvent) (0x14134a290): resumes the scripts waiting on a
// story manager event and forgets the event.

extern __declspec(thread) unsigned int etMemContextS;   // the thread's memory context id

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    unsigned int uiPrevious;
};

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

template <>
struct BSTScatterTableDefaultHashPolicy<unsigned int>
{
    unsigned int operator()(const unsigned int& kKey) const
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

    entry_type* FindIn(entry_type* apEntries, unsigned int uiHash, const key_type& kKey) const
    {
        entry_type* pFound = 0;
        if (apEntries)
        {
            entry_type* pEntry = &apEntries[uiHash & (uiCapacity - 1)];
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

public:
    template <class V>
    __forceinline bool GetValueData(const key_type& kKey, unsigned __int64 aulData, V& rValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        return GetValueImpl(kKey, uiHash, rValue);
    }

protected:

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindIn(pEntries, uiHash, kKey);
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

    // Copies out the key's value; false when the key is not there.
    template <class V>
    bool GetAt(const entry_type* apEntries, unsigned int auiHash, const key_type& akKey, V& arValue) const;

    template <class V>
    __forceinline bool GetAt(const key_type& akKey, V& arValue) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        return GetAt(this->pEntries, uiHash, akKey, arValue);
    }

    // Removes whatever entry the key has.
    struct AlwaysMatchFunctor
    {
    };

    __forceinline void Remove(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchFunctor kFunctor;
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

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
public:
    bool BSTHashMapBase_Remove_WaitingOnQuestStageScripts(const Key& akKey);     // BSTHashMapBase<...>::Remove
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr && !pPtr->DecRef())
            delete pPtr;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        if (pPtr == arRhs.pPtr)
            return *this;
        T* pNew = arRhs.pPtr;
        if (pNew)
            pNew->IncRef();
        T* pOld = pPtr;
        pPtr = pNew;
        if (pOld && !pOld->DecRef())
            delete pOld;
        return *this;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

template <class T>
struct BSTScatterTableDefaultHashPolicy<BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> >
{
    unsigned int operator()(const BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.pPtr, 0);
        return uiHash;
    }
};

enum BSEventNotifyControl
{
    BSEventNotifyControl_kContinue = 0,
    BSEventNotifyControl_kStop = 1
};


struct BGSEventProcessedEvent
{
    unsigned int uiEventID;     // 00
    bool bStartedQuest;         // 04
};

namespace GameScript
{
    namespace QuestMgrInternal
    {
        // The scripts waiting for one story manager event to be processed.
        class WaitingOnProcessEventScripts
        {
        public:
            void IncRef() { _InterlockedIncrement(&uiRefCount); }
            long DecRef() { return _InterlockedDecrement(&uiRefCount); }
            void ResumeAllScripts(bool abStartedQuest);

            void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

            // BSTArray<ScriptWithStage>
            struct ScriptArray
            {
                ~ScriptArray() { BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(); }
                void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor();       // ~BSTArray

                void* pData;
                unsigned int uiCapacity;
                unsigned int uiSize;
            };

            volatile long uiRefCount;   // 00
            ScriptArray kScripts;       // 08
        };
    }

    class QuestCallbackMgr
    {
    public:
        virtual BSEventNotifyControl ProcessEvent(const BGSEventProcessedEvent& arEvt, BSTEventSource<BGSEventProcessedEvent>*);

        char cPad08[0x78];
        BSSpinLock kWaitingOnProcessEventLock;  // 80
        BSTHashMap<unsigned int, BSTSmartPointer<QuestMgrInternal::WaitingOnProcessEventScripts, BSTSmartPointerIntrusiveRefCount> > kWaitingOnProcessEvent;   // 88
    };
}

// src: PC_PDB_2019 0x14134a290
BSEventNotifyControl GameScript::QuestCallbackMgr::ProcessEvent(const BGSEventProcessedEvent& arEvt, BSTEventSource<BGSEventProcessedEvent>*)
{
    BSAutoLock<BSSpinLock> kLock(kWaitingOnProcessEventLock);
    BSTSmartPointer<QuestMgrInternal::WaitingOnProcessEventScripts> pWaiting;
    if (kWaitingOnProcessEvent.GetValue(arEvt.uiEventID, pWaiting) && pWaiting)
    {
        MemoryContextScope kContext(0x12);
        pWaiting->ResumeAllScripts(arEvt.bStartedQuest);
        kWaitingOnProcessEvent.Remove(arEvt.uiEventID);
    }
    return BSEventNotifyControl_kContinue;
}
}   // namespace ns_GameScript_QuestCallbackMgr_ProcessEvent_BGSEventProcessedEvent

// @f4 0x14134a450  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:761
namespace ns_GameScript_QuestCallbackMgr_SaveGame {
class BSStorage {
public:
  virtual ~BSStorage();
  virtual size_t getSize() const = 0;
  virtual size_t getPosition() const = 0;
  virtual int seek(size_t, int) const = 0;
  virtual int read(size_t, unsigned char *) const = 0;
  virtual int write(size_t, const unsigned char *) = 0;
  struct Buffer {
    size_t size;
    char *start;
    char *cursor;
  };
  unsigned references;
  unsigned char streamFlags[4];
  Buffer *buffer;
  bool buffered;
  int PrepareStreamBuffer(size_t);
  template <class T> int writeValue(T value) {
    int result = 0;
    if (buffered && buffer) {
      result = PrepareStreamBuffer(sizeof(T));
      if (!result) {
        Buffer *active = buffer;
        memcpy(active->cursor, &value, sizeof(value));
        active->cursor += sizeof(T);
      }
    } else
      result =
          write(sizeof(T), reinterpret_cast<const unsigned char *>(&value));
    return result;
  }
};

struct WriteIntMapFunctor {
  bool success, writeKey;
  BSStorage &storage;
  WriteIntMapFunctor(BSStorage &s)
      : success(true), writeKey(true), storage(s) {}
};
struct ScatterTable {
  unsigned indexMask, capacity, freeCount;
  char entriesState[28];
  unsigned size() const { return capacity - freeCount; }
};
struct WaitingMap {
  void *allocator;
  ScatterTable table;
};
extern void BSTScatterTableBase_ForEachImpl_WaitingOnQuestStartScripts(const ScatterTable &, WriteIntMapFunctor &);
extern void BSTScatterTableBase_ForEachImpl_WaitingOnQuestStageScripts(const ScatterTable &, WriteIntMapFunctor &);
extern void BSTScatterTableBase_ForEachImpl_WaitingOnProcessEventScripts(const ScatterTable &, WriteIntMapFunctor &);
struct LockGuard {
  BSSpinLock *lock;
  LockGuard(BSSpinLock &value) : lock(&value) { lock->Lock(); }
  ~LockGuard() {
    if (lock)
      lock->Unlock();
  }
};
namespace GameScript {
class QuestCallbackMgr {
public:
  char eventSinks[28];
  mutable BSSpinLock kWaitingOnQuestStartLock;
  WaitingMap kWaitingOnQuestStart;
  mutable BSSpinLock kWaitingOnQuestStageLock;
  WaitingMap kWaitingOnQuestStage;
  mutable BSSpinLock kWaitingOnProcessEventLock;
  WaitingMap kWaitingOnProcessEvent;
  bool SaveGame(BSStorage &arkStorage) const;
};
} // namespace GameScript
// src: PC_PDB_2019 0x14134a450
bool GameScript::QuestCallbackMgr::SaveGame(BSStorage &arkStorage) const {
  bool success = true;
  {
    LockGuard guard(kWaitingOnQuestStartLock);
    int err = arkStorage.writeValue(kWaitingOnQuestStart.table.size());
    success = !err;
    if (success) {
      WriteIntMapFunctor kfunctor(arkStorage);
      BSTScatterTableBase_ForEachImpl_WaitingOnQuestStartScripts(kWaitingOnQuestStart.table, kfunctor);
      success = kfunctor.success;
    }
  }
  {
    LockGuard guard(kWaitingOnQuestStageLock);
    if (success && !arkStorage.writeValue(kWaitingOnQuestStage.table.size())) {
      WriteIntMapFunctor kfunctor(arkStorage);
      BSTScatterTableBase_ForEachImpl_WaitingOnQuestStageScripts(kWaitingOnQuestStage.table, kfunctor);
      success = kfunctor.success;
    } else
      success = false;
  }
  {
    LockGuard guard(kWaitingOnProcessEventLock);
    if (success &&
        !arkStorage.writeValue(kWaitingOnProcessEvent.table.size())) {
      WriteIntMapFunctor kfunctor(arkStorage);
      BSTScatterTableBase_ForEachImpl_WaitingOnProcessEventScripts(kWaitingOnProcessEvent.table, kfunctor);
      success = kfunctor.success;
    } else
      success = false;
  }
  return success;
}
}   // namespace ns_GameScript_QuestCallbackMgr_SaveGame

// @f4 0x14134ae70  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:871
namespace ns_GameScript_QuestCallbackMgr_DropAllRunningData {
extern __declspec(thread) unsigned etMemContextS;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
class MemoryManager;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
extern void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(void *);
extern void BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStartScripts(unsigned const &, void *);
extern void BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageScripts(unsigned const &, void *);
extern void BSTScatterTableKernel_NoOpFunctor_WaitingOnProcessEventScripts(unsigned const &, void *);
typedef void Visit(unsigned const &, void *);
extern void BSTScatterTableBase_KillTable_WaitingOnQuestStageScripts(void *, Visit &, bool);

struct MemoryContextScope {
  unsigned previous;
  MemoryContextScope(unsigned current) : previous(etMemContextS) {
    etMemContextS = current;
  }
  ~MemoryContextScope() { etMemContextS = previous; }
};
namespace GameScript {
struct WaitingScripts {
  long refs;
  unsigned alignment;
  char callbacks[1];
};
struct WaitingEntry {
  unsigned quest;
  WaitingScripts *scripts;
  WaitingEntry *next;
};
struct WaitingTable {
  unsigned traits;
  unsigned capacity, freeCount, lastFree;
  void *sentinel;
  void *allocator;
  WaitingEntry *entries;
};
struct WaitingMap {
  void *policy;
  WaitingTable table;
};
class QuestCallbackMgr {
  void *eventSinks[3];
  unsigned singleton;
  BSSpinLock kWaitingOnQuestStartLock;
  WaitingMap kWaitingOnQuestStart;
  BSSpinLock kWaitingOnQuestStageLock;
  WaitingMap kWaitingOnQuestStage;
  BSSpinLock kWaitingOnProcessEventLock;
  WaitingMap kWaitingOnProcessEvent;

public:
  void DropAllRunningData();
};
// src: PC_PDB_2019 0x14134ae70
void QuestCallbackMgr::DropAllRunningData() {
  MemoryContextScope context(18);
  {
    BSAutoLock<BSSpinLock> lock(kWaitingOnQuestStartLock);
    WaitingEntry *entry = kWaitingOnQuestStart.table.entries;
    if (entry) {
      for (unsigned left = kWaitingOnQuestStart.table.capacity; left != 0;
           ++entry) {
        --left;
        if (!entry->next)
          continue;
        BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStartScripts(entry->quest, &entry->scripts);
        WaitingScripts *scripts = entry->scripts;
        entry->next = 0;
        if (scripts && !_InterlockedDecrement(&scripts->refs)) {
          BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(scripts->callbacks);
          if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
          MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer),
                        scripts, false);
        }
      }
    } else {
      kWaitingOnQuestStart.table.capacity = 0;
    }
    kWaitingOnQuestStart.table.lastFree = kWaitingOnQuestStart.table.freeCount =
        kWaitingOnQuestStart.table.capacity;
  }
  {
    BSAutoLock<BSSpinLock> lock(kWaitingOnQuestStageLock);
    BSTScatterTableBase_KillTable_WaitingOnQuestStageScripts(&kWaitingOnQuestStage.table, BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageScripts, false);
  }
  {
    BSAutoLock<BSSpinLock> lock(kWaitingOnProcessEventLock);
    WaitingEntry *entry = kWaitingOnProcessEvent.table.entries;
    if (entry) {
      for (unsigned left = kWaitingOnProcessEvent.table.capacity; left != 0;
           ++entry) {
        --left;
        if (!entry->next)
          continue;
        BSTScatterTableKernel_NoOpFunctor_WaitingOnProcessEventScripts(entry->quest, &entry->scripts);
        WaitingScripts *scripts = entry->scripts;
        entry->next = 0;
        if (scripts && !_InterlockedDecrement(&scripts->refs)) {
          BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(scripts->callbacks);
          if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
          MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer),
                        scripts, false);
        }
      }
    } else {
      kWaitingOnProcessEvent.table.capacity = 0;
    }
    kWaitingOnProcessEvent.table.lastFree =
        kWaitingOnProcessEvent.table.freeCount =
            kWaitingOnProcessEvent.table.capacity;
  }
}
}
}   // namespace ns_GameScript_QuestCallbackMgr_DropAllRunningData

// @f4 0x14134b0d0  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:895
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_QuestCallbackMgr_WaitForQuestStartImpl {
#define BSTARRAY_SPECIAL_MEMBERS

extern char BSTScatterTableKernel_deadbeef_CallbackList[];

template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

namespace BSScript {
class IVirtualMachine;
}

extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray();
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object)
            Manager::Release(object);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    BSTSmartPointer& operator=(T* object)
    {
        T* previous = pPtr;
        if (object != previous) {
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
};

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    const Entry* GetAt(const Entry* table, unsigned int hash, const Key& key) const
    {
        const Entry* found = 0;
        if (table) {
            const Entry* entry = table + (hash & (size - 1));
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(const Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        const Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    BSTScatterTableKernel(Entry* marker) : size(0), freeCount(0), lastFree(0), sentinel(marker) {}

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1413569e0
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    BSTScatterTableBase() : Kernel(BSTScatterTableKernel_deadbeef_CallbackList) { this->entries = 0; }

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

namespace BSScript {
class IVirtualMachine;
}

namespace GameScript {
namespace {
struct ScriptWithStage;
}
namespace QuestMgrInternal {
class WaitingOnQuestStartScripts : public BSIntrusiveRefCounted {
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }
    void AddWaitingScript(bool abSetStageOnStart, unsigned int auiStageToSet, unsigned int auiStackID, BSScript::IVirtualMachine* apVM);
    BSTArray<ScriptWithStage, BSTArrayHeapAllocator> kWaitingScripts;
};
}

class QuestCallbackMgr {
private:
    void WaitForQuestStartImpl(unsigned int auiQuestFormID, bool abSetStageOnStart, unsigned int auiStageToSet, unsigned int auiStackID, BSScript::IVirtualMachine* apVM);

    uint8_t pad00[0x1c];
    BSSpinLock kWaitingOnQuestStartLock;
    uint32_t pad24;
    BSTHashMap<unsigned int, BSTSmartPointer<QuestMgrInternal::WaitingOnQuestStartScripts, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kWaitingOnQuestStart;
};

// src: PC_PDB_2019 0x14134b0d0
void QuestCallbackMgr::WaitForQuestStartImpl(unsigned int auiQuestFormID, bool abSetStageOnStart, unsigned int auiStageToSet, unsigned int auiStackID, BSScript::IVirtualMachine* apVM)
{
    AutoMemContext context(0x12);
    BSAutoLock<BSSpinLock> lock(kWaitingOnQuestStartLock);
    BSTSmartPointer<QuestMgrInternal::WaitingOnQuestStartScripts, BSTSmartPointerIntrusiveRefCount> pwaitingScripts;
    if (!kWaitingOnQuestStart.GetAt(auiQuestFormID, pwaitingScripts) || !pwaitingScripts.pPtr) {
        pwaitingScripts = new QuestMgrInternal::WaitingOnQuestStartScripts;
        kWaitingOnQuestStart.SetAt(auiQuestFormID, pwaitingScripts);
    }
    if (pwaitingScripts.pPtr) {
        pwaitingScripts->AddWaitingScript(abSetStageOnStart, auiStageToSet, auiStackID, apVM);
    }
}

}
}   // namespace ns_GameScript_QuestCallbackMgr_WaitForQuestStartImpl
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14134b360  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:913
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_QuestCallbackMgr_WaitForProcessEventImpl {
#define BSTARRAY_SPECIAL_MEMBERS

extern char BSTScatterTableKernel_deadbeef_CallbackList[];

template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

namespace BSScript {
class IVirtualMachine;
}

extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray();
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object)
            Manager::Release(object);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    BSTSmartPointer& operator=(T* object)
    {
        T* previous = pPtr;
        if (object != previous) {
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
};

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    const Entry* GetAt(const Entry* table, unsigned int hash, const Key& key) const
    {
        const Entry* found = 0;
        if (table) {
            const Entry* entry = table + (hash & (size - 1));
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(const Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        const Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    BSTScatterTableKernel(Entry* marker) : size(0), freeCount(0), lastFree(0), sentinel(marker) {}

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1413569e0
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    BSTScatterTableBase() : Kernel(BSTScatterTableKernel_deadbeef_CallbackList) { this->entries = 0; }

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

namespace BSScript {
class IVirtualMachine;
}

namespace GameScript {
namespace {
struct ScriptWithStage;
}
namespace QuestMgrInternal {
class WaitingOnProcessEventScripts : public BSIntrusiveRefCounted {
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }
    void AddWaitingScript(unsigned int auiStackID, BSScript::IVirtualMachine* apVM);
    BSTArray<ScriptWithStage, BSTArrayHeapAllocator> kWaitingScripts;
};
}

class QuestCallbackMgr {
private:
    void WaitForProcessEventImpl(unsigned int auiEventID, unsigned int auiStackID, BSScript::IVirtualMachine* apVM);

    uint8_t pad00[0x90];
    BSSpinLock kWaitingOnProcessEventLock;
    BSTHashMap<unsigned int, BSTSmartPointer<QuestMgrInternal::WaitingOnProcessEventScripts, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kWaitingOnProcessEvent;
};

// src: PC_PDB_2019 0x14134b360
void QuestCallbackMgr::WaitForProcessEventImpl(unsigned int auiEventID, unsigned int auiStackID, BSScript::IVirtualMachine* apVM)
{
    AutoMemContext context(0x12);
    BSAutoLock<BSSpinLock> lock(kWaitingOnProcessEventLock);
    BSTSmartPointer<QuestMgrInternal::WaitingOnProcessEventScripts, BSTSmartPointerIntrusiveRefCount> pwaitingScripts;
    if (!kWaitingOnProcessEvent.GetAt(auiEventID, pwaitingScripts) || !pwaitingScripts.pPtr) {
        pwaitingScripts = new QuestMgrInternal::WaitingOnProcessEventScripts;
        kWaitingOnProcessEvent.SetAt(auiEventID, pwaitingScripts);
    }
    if (pwaitingScripts.pPtr) {
        pwaitingScripts->AddWaitingScript(auiStackID, apVM);
    }
}

}
}   // namespace ns_GameScript_QuestCallbackMgr_WaitForProcessEventImpl
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14134b5e0  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:59
namespace ns_GameScript_ScriptWithStage_Save {
// Reference count carried inside the reference-counted engine objects.
class BSIntrusiveRefCounted
{
public:
    long uiRefCount;    // 0x08, behind the virtual table
};

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kErrorNone = 0
    };

    // Buffer that collects small writes before they reach the file.
    class StreamBuffer
    {
    public:
        unsigned __int64 uiSize;     // 0x00
        unsigned __int8* pBegin;     // 0x08
        unsigned __int8* pHead;      // 0x10
    };
}

class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const;
    virtual unsigned __int64 GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(__int64 a_offset, int a_mode) const;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 a_size, unsigned __int8* apBuffer) const;
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 a_size, const unsigned __int8* apData);

    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;    // 0x10
    bool UseStreamBuffer;                                           // 0x18
};

// BSStorage::PrepareStreamBuffer
BSStorageDefs::ErrorCode BSStorage_PrepareStreamBuffer(BSStorage* apStorage, unsigned __int64 a_size);

namespace BSScript
{
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
    };
}

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(0)
    {
        if (arOther.pPtr != 0)
        {
            pPtr = arOther.pPtr;
            _InterlockedIncrement(&pPtr->uiRefCount);
        }
    }
    ~BSTSmartPointer()
    {
        if (pPtr != 0 && _InterlockedDecrement(&pPtr->uiRefCount) == 0)
            delete pPtr;
    }

    T* pPtr;
};

class GameVM
{
public:
    BSTSmartPointer<BSScript::IVirtualMachine> GetVM() const { return impl; }

    char reserved000[0xB0];                                 // 0x00
    BSTSmartPointer<BSScript::IVirtualMachine> impl;        // 0xB0
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

namespace GameScript
{
    class ScriptWithStage
    {
    public:
        bool Save(BSStorage& arkStorage) const;     // src: PC_PDB_2019 0x14134b5e0
        bool Load(const BSStorage& arkStorage);

        unsigned __int8 bSetStageOnStart;                   // 0x00, written as a flag
        unsigned int uiStageToSet;                          // 0x04
        unsigned int uiStackID;                             // 0x08
        BSTSmartPointer<BSScript::IVirtualMachine> vm;      // 0x10
    };
}

bool GameScript::ScriptWithStage::Save(BSStorage& arkStorage) const
{
    BSTSmartPointer<BSScript::IVirtualMachine> vm = BSTSingletonSDMBase_pinstanceS_GameVM->GetVM();

    if (vm.pPtr != this->vm.pPtr)
        return false;

    bool bStageOnStart = bSetStageOnStart != 0;
    if (arkStorage.UseStreamBuffer && arkStorage.upStreamBuffer.get() != 0)
    {
        if (BSStorage_PrepareStreamBuffer(&arkStorage, sizeof(bool)) != BSStorageDefs::kErrorNone)
            return false;
        BSStorageDefs::StreamBuffer* pBuffer = arkStorage.upStreamBuffer.get();
        *pBuffer->pHead = bStageOnStart;
        pBuffer->pHead += sizeof(bool);
    }
    else if (arkStorage.Write(sizeof(bool), reinterpret_cast<const unsigned __int8*>(&bStageOnStart)) != BSStorageDefs::kErrorNone)
    {
        return false;
    }

    unsigned int uiStageToSet = this->uiStageToSet;
    if (arkStorage.UseStreamBuffer && arkStorage.upStreamBuffer.get() != 0)
    {
        if (BSStorage_PrepareStreamBuffer(&arkStorage, sizeof(uiStageToSet)) != BSStorageDefs::kErrorNone)
            return false;
        BSStorageDefs::StreamBuffer* pBuffer = arkStorage.upStreamBuffer.get();
        *reinterpret_cast<unsigned int*>(pBuffer->pHead) = uiStageToSet;
        pBuffer->pHead += sizeof(uiStageToSet);
    }
    else if (arkStorage.Write(sizeof(uiStageToSet), reinterpret_cast<const unsigned __int8*>(&uiStageToSet)) != BSStorageDefs::kErrorNone)
    {
        return false;
    }

    unsigned int uiStackID = this->uiStackID;
    if (arkStorage.UseStreamBuffer && arkStorage.upStreamBuffer.get() != 0)
    {
        if (BSStorage_PrepareStreamBuffer(&arkStorage, sizeof(uiStackID)) != BSStorageDefs::kErrorNone)
            return false;
        BSStorageDefs::StreamBuffer* pBuffer = arkStorage.upStreamBuffer.get();
        *reinterpret_cast<unsigned int*>(pBuffer->pHead) = uiStackID;
        pBuffer->pHead += sizeof(uiStackID);
    }
    else if (arkStorage.Write(sizeof(uiStackID), reinterpret_cast<const unsigned __int8*>(&uiStackID)) != BSStorageDefs::kErrorNone)
    {
        return false;
    }

    return true;
}
}   // namespace ns_GameScript_ScriptWithStage_Save

// @f4 0x14134b820  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:147
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_WaitingOnQuestStageItemScripts_ctor_TESQuest {
#define BSTARRAY_SPECIAL_MEMBERS

extern unsigned int BSTScatterTableKernel_deadbeef_uint_bool; // deadbeef
namespace BSCRC32 {
    void GenerateCRC(unsigned int& result, unsigned int data, unsigned int seed);
}

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K key;
    V value;
};
template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K, V>
{
    BSTScatterTableEntry* pNext;
};
template <class K> struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const K& akKey) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, akKey, 0);
        return hash;
    }
};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;
    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiLastFree(0),
        pTerminator(reinterpret_cast<entry_type*>(&BSTScatterTableKernel_deadbeef_uint_bool)) {}
    struct NoOpPreviousValueFunctor {};

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const typename Traits::key_type& akKey,
               const typename Traits::value_type& akValue, F& afPrevious);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    BSTScatterTableBase() : pTable(0) {}
    void SetAt(const typename Traits::key_type& akKey, const typename Traits::value_type& akValue)
    {
        const unsigned int uiHash = this->hash_policy_type::operator()(akKey);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kPrevious;
        while (!BSTScatterTableKernel<Traits>::SetAt(pTable, uiHash, akKey, akValue, kPrevious))
            Rehash();
    }

private:
    void Rehash();

public:
    typename Traits::entry_type* pTable;
};

template <class K, class V>
struct BSTDefaultScatterTable
{
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> entry_type;
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<entry_type>, 8> > type;
};

template <class K, class V, class Table>
struct BSTHashMapTraits
{
    typedef typename Table::type table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type {};

template <class K, class V, template <class, class> class Table>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<K, V, Table<K, V> > > {};

template <class T> class BSTArrayIterator {
public:
    BSTArrayIterator(T* entry) : current(entry) {}
    T& operator*() const { return *current; }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
private:
    T* current;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() {
        T* first = 0;
        if (size)
            first = static_cast<T*>(data);
        return first;
    }
    BSTArrayIterator<T> end() {
        T* last = 0;
        if (size)
            last = static_cast<T*>(data) + size;
        return last;
    }
};


class TESQuest;

// Field names inferred from stage-item construction, loading and lookup.
class TESQuestStageItem {
public:
    TESCondition conditions;
    TESQuest* nextQuest;
    BGSLocalizedStringDL logEntry;
    unsigned char flags;
    unsigned char itemID;
};

class TESQuestStage {
public:
    BSTArray<TESQuestStageItem*> items;
};

class TESQuest {
public:
    TESQuestStage* GetStage(unsigned short stageID) const;
};

struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    long uiRefCount;
};

namespace GameScript {
struct SuspendedScript;
namespace {
class WaitingOnQuestStageItemScripts : public BSIntrusiveRefCounted {
public:
    WaitingOnQuestStageItemScripts(TESQuest* apQuest, unsigned int auiStageID);

    // Names inferred from construction and loading.
    BSTArray<SuspendedScript> scripts;
    BSTHashMap<unsigned int, bool, BSTDefaultScatterTable> stageItems;
    unsigned int waitingCount;
};

// src: PC_PDB_2019 0x14134b820
WaitingOnQuestStageItemScripts::WaitingOnQuestStageItemScripts(TESQuest* apQuest, unsigned int auiStageID)
    : waitingCount(0)
{
    TESQuestStage* stage = apQuest->GetStage(static_cast<unsigned short>(auiStageID));
    if (stage) {
        BSTArray<TESQuestStageItem*>& items = stage->items;
        auto item = items.begin();
        auto end = items.end();
        if (item != end) {
            const bool done = false;
            do {
                TESQuestStageItem* stageItem = *item;
                ++waitingCount;
                stageItems.SetAt(stageItem->itemID, done);
            } while (++item != end);
        }
    }
}
}
}
}   // namespace ns_GameScript_WaitingOnQuestStageItemScripts_ctor_TESQuest
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14134c280  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:418
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_QuestMgrInternal_WaitingOnQuestStartScripts_Load {
// src: PC_PDB_2019 0x14134c280
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class BSStorage {
public:
    virtual ~BSStorage();
    virtual void vfn1() const;
    virtual void vfn2() const;
    virtual void vfn3() const;
    virtual uint32_t Read(uint32_t bytes, void* out) const; // +0x20
};

struct IVirtualMachine {
    virtual void DeleteThis(uint32_t freeMemory);
    long refCount; // +0x08
};

struct ScriptWithStage {
    uint8_t flag;         // +0x00
    uint32_t stage;       // +0x04
    uint32_t extra;       // +0x08
    IVirtualMachine* ptr;   // +0x10
};

extern "C" bool GameScript_ScriptWithStage_Load(ScriptWithStage* self, const BSStorage& storage);

struct ScriptArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    ~ScriptArray();

    bool push_back(const ScriptWithStage& item) {
        uint32_t idx = AddUninitialized(
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this),
            QAllocSize(),
            sizeof(ScriptWithStage));
        if (idx != (uint32_t)-1) {
            ScriptWithStage* dst = static_cast<ScriptWithStage*>(QBuffer()) + idx;
            if (dst) {
                dst->flag = item.flag;
                dst->stage = item.stage;
                dst->extra = item.extra;
                IVirtualMachine* p = item.ptr;
                dst->ptr = p;
                if (!p) {
                    return false;
                }
                _InterlockedIncrement(&p->refCount);
            }
        }
        return true;
    }
};

namespace GameScript {
namespace QuestMgrInternal {

class WaitingOnQuestStartScripts {
public:
    uint64_t pad00;
    ScriptArray m_scripts; // +0x08

    ~WaitingOnQuestStartScripts();
    bool Load(const BSStorage& storage);
};

bool WaitingOnQuestStartScripts::Load(const BSStorage& storage) {
    uint32_t count = 0;
    uint32_t raw;
    uint32_t err = storage.Read(4, &raw);
    if (err == 0) {
        count = raw;
    }
    bool ok = (err == 0);

    for (uint32_t i = 0; i < count && ok; ++i) {
        ScriptWithStage kitem;
        kitem.flag = 0;
        kitem.stage = 0;
        kitem.extra = 0;
        kitem.ptr = 0;

        ok = GameScript_ScriptWithStage_Load(&kitem, storage);
        if (ok) {
            if (!m_scripts.push_back(kitem)) {
                continue;
            }
        }

        if (kitem.ptr && _InterlockedDecrement(&kitem.ptr->refCount) == 0) {
            kitem.ptr->DeleteThis(1);
        }
    }

    return ok;
}

} // namespace QuestMgrInternal
} // namespace GameScript
}   // namespace ns_GameScript_QuestMgrInternal_WaitingOnQuestStartScripts_Load
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14134c3e0  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:463
namespace ns_GameScript_QuestMgrInternal_WaitingOnQuestStageScripts_AddWaitingScript {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray();
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static __forceinline void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        T* object = other.pPtr;
        if (object)
            Manager::Acquire(object);
    }
    BSTSmartPointer(T* object) : pPtr(object)
    {
        if (object)
            Manager::Acquire(object);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            Manager::Release(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    BSTSmartPointer& operator=(T* object)
    {
        T* previous = pPtr;
        if (previous != object) {
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    operator bool() const { return pPtr != 0; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        new (&entry.first) K(key);
        new (&entry.second) V(value);
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x14134e6e0
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

protected:
    ~BSTScatterTableBase();

private:
    void Rehash();
};

template <class Traits>
class BSTScatterTable : public BSTScatterTableBase<Traits> {
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTable<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

namespace BSScript {
class IVirtualMachine;
}
class TESQuest;
TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);

namespace GameScript {
struct SuspendedScript;

namespace {
class WaitingOnQuestStageItemScripts : public BSIntrusiveRefCounted {
public:
    WaitingOnQuestStageItemScripts(TESQuest* apQuest, unsigned int auiStage);

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    void AddWaitingScript(unsigned int auiStackID, BSScript::IVirtualMachine* apVM);

    BSTArray<SuspendedScript, BSTArrayHeapAllocator> unk08;
    BSTHashMap<unsigned int, bool, BSTDefaultScatterTable> unk20;
    uint64_t unk50;
};
}

namespace QuestMgrInternal {
class WaitingOnQuestStageScripts : public BSIntrusiveRefCounted {
public:
    bool AddWaitingScript(unsigned int auiStageToWaitFor, unsigned int auiStackID, BSScript::IVirtualMachine* apVM);

    unsigned int uiQuestFormID;
    BSTHashMap<unsigned int, BSTSmartPointer<WaitingOnQuestStageItemScripts>, BSTDefaultScatterTable> kStages;
};

// src: PC_PDB_2019 0x14134c3e0
bool WaitingOnQuestStageScripts::AddWaitingScript(unsigned int auiStageToWaitFor, unsigned int auiStackID, BSScript::IVirtualMachine* apVM)
{
    BSTSmartPointer<WaitingOnQuestStageItemScripts> pwaitingScripts;
    if (!kStages.GetAt(auiStageToWaitFor, pwaitingScripts) || !pwaitingScripts) {
        TESForm* form = TESForm_GetFormByNumericID(uiQuestFormID);
        if (form->cFormType == 0x50) {
            pwaitingScripts = new WaitingOnQuestStageItemScripts(reinterpret_cast<TESQuest*>(form), auiStageToWaitFor);
            kStages.SetAt(auiStageToWaitFor, pwaitingScripts);
        }
    }
    if (pwaitingScripts)
        pwaitingScripts->AddWaitingScript(auiStackID, apVM);
    return pwaitingScripts.pPtr != 0;
}
}
}
}   // namespace ns_GameScript_QuestMgrInternal_WaitingOnQuestStageScripts_AddWaitingScript

// @f4 0x14134c8e0  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:528
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_QuestMgrInternal_WaitingOnQuestStageScripts_Load {
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

class BSStorage {
public:
    virtual ~BSStorage();
    virtual size_t GetSize() const;
    virtual size_t GetPosition() const;
    virtual int Seek(size_t, unsigned) const;
    virtual int Read(size_t, void *) const;
    template <class T> int ReadValue(T &result) const {
        // The stream reads counts and stage IDs into eight-byte-aligned storage.
        typedef __declspec(align(8)) T StorageValue;
        StorageValue item;
        int status = Read(sizeof(T), &item);
        if (!status)
            result = item;
        return status;
    }
};

// Each item destroys the table kernel before the suspended array.
extern void BSTScatterTableBase_dtor_uint_bool(void *kernel);

namespace GameScript {
namespace {
class WaitingOnQuestStageItemScripts;
}
} // namespace GameScript
// The load call passes the new item as its first argument.
extern bool GameScript_WaitingOnQuestStageItemScripts_Load(GameScript::WaitingOnQuestStageItemScripts *self, const BSStorage &akStorage);
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned, unsigned);
}

extern char BSTScatterTableKernel_deadbeef_uint_bool;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy> class BSTSmartPointer {
public:
    T *pPtr;
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() {
        if (pPtr && !pPtr->DecRef())
            delete pPtr;
    }
    __forceinline BSTSmartPointer &operator=(T *p) {
        if (p != pPtr) {
            T *old = pPtr;
            if (p)
                _InterlockedIncrement(reinterpret_cast<long *>(&p->uiRefCount));
            pPtr = p;
            if (old && !old->DecRef())
                delete old;
        }
        return *this;
    }

    BSTSmartPointer(const BSTSmartPointer &rhs) : pPtr(rhs.pPtr) {
        if (rhs.pPtr)
            _InterlockedIncrement(reinterpret_cast<long *>(&rhs.pPtr->uiRefCount));
    }

private:
    BSTSmartPointer &operator=(const BSTSmartPointer &);
};

template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class Storage> struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry *next;
    BSTScatterTableEntry(BSTScatterTableEntry *link, const K &aKey, const V &aValue)
        : key(aKey), value(aValue), next(link) {}
};
template <class E> struct BSTScatterTableHeapAllocator {
    void *allocator;
    E *table;
};
template <class K, class V, class S, class H, class A, unsigned Alignment> struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef BSTScatterTableEntry<K, V, S> Entry;
    typedef A Allocator;
};
template <class Traits> class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;
    struct NoOpPreviousValueFunctor {
        void operator()(Value &) {}
    };
    unsigned policy, capacity, freeCount, freeIndex;
    Entry *sentinel;
};

template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;
    typename Traits::Allocator allocator;
    __forceinline void SetAtAndGrow(const Key &key, const Value &value);
};

namespace GameScript {
struct SuspendedScript;
}
template <>
class BSTArray<GameScript::SuspendedScript, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator,
                                                                     public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray();
};
namespace GameScript {
namespace {
struct StageMap {
    void *policy;
    unsigned hashPolicy, capacity, freeCount, freeIndex;
    void *sentinel;
    void *allocator;
    void *table;
    unsigned flags;
};
struct ScriptReferences : BSIntrusiveRefCounted {
    ScriptReferences() { uiRefCount = 0; }
};
class WaitingOnQuestStageItemScripts : public ScriptReferences {
public:
    BSTArray<SuspendedScript, BSTArrayHeapAllocator> suspended;
    StageMap stages;
    WaitingOnQuestStageItemScripts() {
        stages.capacity = 0;
        stages.freeCount = 0;
        stages.freeIndex = 0;
        stages.sentinel = &BSTScatterTableKernel_deadbeef_uint_bool;
        stages.table = 0;
        stages.flags = 0;
    }
    ~WaitingOnQuestStageItemScripts() { BSTScatterTableBase_dtor_uint_bool(&stages.hashPolicy); }
    // The null allocation path skips item construction.
    static void *operator new(size_t n) throw() { return MemoryManager::Instance().Allocate(n, 0, false); }
    static void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
};
typedef BSTSmartPointer<WaitingOnQuestStageItemScripts, BSTSmartPointerIntrusiveRefCount> ItemPointer;
} // namespace
namespace QuestMgrInternal {
class WaitingOnQuestStageScripts : public BSIntrusiveRefCounted {
public:
    unsigned uiQuestFormID;
    typedef BSTScatterTableEntry<unsigned, ItemPointer, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableTraits<unsigned, ItemPointer, BSTScatterTableDefaultKVStorage,
                                  BSTScatterTableDefaultHashPolicy<unsigned>,
                                  BSTScatterTableHeapAllocator<Entry>, 8>
        Traits;
    struct StageTable {
        void *mapPolicy;
        BSTScatterTableBase<Traits> entries;
    } kStages;
    bool Load(const BSStorage &akStorage);
};
} // namespace QuestMgrInternal
} // namespace GameScript
typedef GameScript::QuestMgrInternal::WaitingOnQuestStageScripts StageScripts;
static_assert(sizeof(StageScripts) == 56, "Quest stage table layout");
static_assert(sizeof(GameScript::WaitingOnQuestStageItemScripts) == 88, "Stage item allocation");
typedef BSTScatterTableKernel<StageScripts::Traits> StageKernel;
typedef StageScripts::Entry StageEntry;
// Both insertion attempts and rehash receive the kernel address inside kStages.
extern void BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts(BSTScatterTableBase<StageScripts::Traits> *self);
extern StageEntry *BSTScatterTableKernel_GetNewEntry_WaitingOnQuestStageItemScripts(StageKernel *, StageEntry *);
// Assignment receives the destination pointer first and the source by reference.
// @f4-second-body 0x141350120
const GameScript::ItemPointer &BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_3(GameScript::ItemPointer *self,
                                             const GameScript::ItemPointer &aRhs) {
    return *self = aRhs.pPtr;
}
// SetAt receives the kernel address first, followed by the table and insertion arguments.
// @f4-second-body 0x14134e6e0
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_2(StageKernel *self, StageEntry *apTable, unsigned auiHashValue, const unsigned &aKey,
                   const GameScript::ItemPointer &aValue,
                   StageKernel::NoOpPreviousValueFunctor &arPreviousValueHandler) {
    bool inserted = false;
    if (apTable) {
        StageEntry *target = &apTable[auiHashValue & (self->capacity - 1)];
        if (!target->next) {
            new (target) StageEntry(self->sentinel, aKey, aValue);
            --self->freeCount;
            inserted = true;
        } else {
            StageEntry *iter = target;
            do {
                if (iter->key == aKey) {
                    arPreviousValueHandler(iter->value);
                    BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_3(&iter->value, aValue);
                    inserted = true;
                    break;
                }
                iter = iter->next;
            } while (iter != self->sentinel);
            if (!inserted) {
                StageEntry *fresh = BSTScatterTableKernel_GetNewEntry_WaitingOnQuestStageItemScripts(self, apTable);
                if (fresh) {
                    unsigned hash;
                    BSCRC32::GenerateCRC(hash, target->key, 0);
                    StageEntry *home = &apTable[hash & (self->capacity - 1)];
                    if (target == home) {
                        new (fresh) StageEntry(target->next, aKey, aValue);
                        target->next = fresh;
                    } else {
                        while (home->next != target)
                            home = home->next;
                        memcpy_s(fresh, sizeof(*fresh), target, sizeof(*target));
                        home->next = fresh;
                        new (target) StageEntry(self->sentinel, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
template <class Traits>
__forceinline void BSTScatterTableBase<Traits>::SetAtAndGrow(const Key &key, const Value &value) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    const unsigned hv = hash;
    typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kNoOp;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_2(this, allocator.table, hv, key, value, kNoOp))
        BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts(this);
}

namespace GameScript {
namespace QuestMgrInternal {
// src: PC_PDB_2019 0x14134c8e0
bool WaitingOnQuestStageScripts::Load(const BSStorage &akStorage) {
    unsigned count = 0;
    bool success = akStorage.ReadValue(count) == 0;
    ItemPointer pitem;
    unsigned uistageID = 0;
    for (unsigned i = 0; i < count && success; ++i) {
        success = akStorage.ReadValue(uistageID) == 0;
        if (success) {
            pitem = new WaitingOnQuestStageItemScripts;
            success = GameScript_WaitingOnQuestStageItemScripts_Load(pitem.pPtr, akStorage);
            if (success) {
                kStages.entries.SetAtAndGrow(uistageID, pitem);
            }
        }
    }
    return success;
}
} // namespace QuestMgrInternal
} // namespace GameScript
}   // namespace ns_GameScript_QuestMgrInternal_WaitingOnQuestStageScripts_Load
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14134cba0  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:577
namespace ns_GameScript_QuestMgrInternal_WaitingOnProcessEventScripts_ResumeAllScripts {
struct BSIntrusiveRefCounted
{
    volatile long uiRefCount;
};

namespace BSScript
{

class TypeInfo
{
public:
    enum RawType
    {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    TypeInfo(RawType aeType)
    {
        data.pComplexType = 0;
        data.eRawType = aeType;
    }

    union
    {
        void* pComplexType;
        RawType eRawType;
    } data;
};

class Variable
{
public:
    explicit Variable(bool abValue) : varType(TypeInfo::kNone)
    {
        data.pValue = 0;
        SetBool(abValue);
    }
    void SetBool(bool abValue)
    {
        varType = TypeInfo(TypeInfo::kBool);
        if (abValue)
            data.uiValue = 1;
        else
            data.uiValue = 0;
    }
    ~Variable() { Cleanup(); }

private:
    void Cleanup();

    TypeInfo varType;
    union Value
    {
        void* pValue;
        uint64_t uiValue;
        bool bValue;
    };
    Value data;
};

class IVirtualMachine : public BSIntrusiveRefCounted
{
public:
    virtual ~IVirtualMachine();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void ReturnFromLatent(uint32_t auiStackID, const Variable& arReturnValue);
};

}

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace GameScript
{

struct ScriptWithStage
{
    uint64_t uiStage;
    uint32_t uiStackID;
    BSTSmartPointer<BSScript::IVirtualMachine> spVM;
};

// The waiting script list: a heap array of scripts with their owning virtual machine.
class ScriptArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    ScriptWithStage& operator[](uint32_t auiIndex) { return static_cast<ScriptWithStage*>(data)[auiIndex]; }
    static void DestructItems(ScriptWithStage* apItems, uint32_t auiCount)
    {
        for (uint32_t i = 0; i < auiCount; ++i)
        {
            apItems->~ScriptWithStage();
            ++apItems;
        }
    }
    void Clear()
    {
        if (data)
        {
            DestructItems(static_cast<ScriptWithStage*>(data), size);
            Deallocate();
            size = 0;
        }
    }
};

namespace QuestMgrInternal
{

class WaitingOnProcessEventScripts : public BSIntrusiveRefCounted
{
public:
    void ResumeAllScripts(bool abQuestStarted);

    ScriptArray kScripts;
};

// Hands every waiting script its latent result, then empties the list.
// src: PC_PDB_2019 0x14134cba0
void WaitingOnProcessEventScripts::ResumeAllScripts(bool abQuestStarted)
{
    for (uint32_t i = 0; i < kScripts.GetSize(); ++i)
    {
        ScriptWithStage& kScript = kScripts[i];
        kScript.spVM->ReturnFromLatent(kScript.uiStackID, BSScript::Variable(abQuestStarted));
    }
    kScripts.Clear();
}

}
}
}   // namespace ns_GameScript_QuestMgrInternal_WaitingOnProcessEventScripts_ResumeAllScripts

// @f4 0x14134cd70  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:607
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_QuestMgrInternal_WaitingOnProcessEventScripts_Load {
// src: PC_PDB_2019 0x14134cd70
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class BSStorage {
public:
    virtual ~BSStorage();
    virtual void vfn1() const;
    virtual void vfn2() const;
    virtual void vfn3() const;
    virtual uint32_t Read(uint32_t bytes, void* out) const; // +0x20
};

struct IVirtualMachine {
    virtual void DeleteThis(uint32_t freeMemory);
    long uiRefCount; // +0x08
};

struct ScriptWithStage {
    uint8_t flag;         // +0x00
    uint32_t stage;       // +0x04
    uint32_t extra;       // +0x08
    IVirtualMachine* ptr;   // +0x10
};

extern "C" bool GameScript_ScriptWithStage_Load(ScriptWithStage* self, const BSStorage& storage);

struct ScriptArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    ~ScriptArray();

    bool push_back(const ScriptWithStage& item) {
        uint32_t idx = AddUninitialized(
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this),
            QAllocSize(),
            sizeof(ScriptWithStage));
        if (idx != (uint32_t)-1) {
            ScriptWithStage* dst = static_cast<ScriptWithStage*>(QBuffer()) + idx;
            if (dst) {
                dst->flag = item.flag;
                dst->stage = item.stage;
                dst->extra = item.extra;
                IVirtualMachine* p = item.ptr;
                dst->ptr = p;
                if (!p) {
                    return false;
                }
                _InterlockedIncrement(&p->uiRefCount);
            }
        }
        return true;
    }
};

namespace GameScript {
namespace QuestMgrInternal {

class WaitingOnProcessEventScripts {
public:
    uint64_t pad00;
    ScriptArray m_scripts; // +0x08

    ~WaitingOnProcessEventScripts();
    bool Load(const BSStorage& storage);
};

bool WaitingOnProcessEventScripts::Load(const BSStorage& storage) {
    uint32_t count = 0;
    uint32_t raw;
    uint32_t err = storage.Read(4, &raw);
    if (err == 0) {
        count = raw;
    }
    bool ok = (err == 0);

    for (uint32_t i = 0; i < count && ok; ++i) {
        ScriptWithStage kitem;
        kitem.flag = 0;
        kitem.stage = 0;
        kitem.extra = 0;
        kitem.ptr = 0;

        ok = GameScript_ScriptWithStage_Load(&kitem, storage);
        if (ok) {
            if (!m_scripts.push_back(kitem)) {
                continue;
            }
        }

        if (kitem.ptr && _InterlockedDecrement(&kitem.ptr->uiRefCount) == 0) {
            kitem.ptr->DeleteThis(1);
        }
    }

    return ok;
}

} // namespace QuestMgrInternal
} // namespace GameScript
}   // namespace ns_GameScript_QuestMgrInternal_WaitingOnProcessEventScripts_Load
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14134cef0  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:715
namespace ns_BGSGameScriptQuestCallbackMgr_lambda_718d91b1_operator_call {
extern "C" {
    extern void* OnAliasShutdownEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t std_Func_impl_vftable_Callable_fun_BSScrapArray;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct IObjectHandlePolicy {
    virtual void v0() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual void EmptyHandle() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct Visitor {
    IObjectHandlePolicy* handlePolicy;
    void* vm;

    // Dispatches a Papyrus event for the visited form object.
    // src: PC_PDB_2019 0x14134cef0
    uint32_t Visit(const void* obj);
};

uint32_t Visitor::Visit(const void* apAlias) {
    uint64_t handle = handlePolicy->GetHandleForObject(0xa0, apAlias);
    ScrapFunc filterFunc;
    ScrapFunc argFunc(&std_Func_impl_vftable_Callable_fun_BSScrapArray, &BSScript_ZeroFunctionArguments);
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &OnAliasShutdownEventC, &argFunc, &filterFunc, &callback);
    return BSContainer::Continue;
}
}   // namespace ns_BGSGameScriptQuestCallbackMgr_lambda_718d91b1_operator_call
