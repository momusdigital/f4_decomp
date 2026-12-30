// Functions of game/script/BGSGameScriptProfiler in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <ctype.h>
#include <new>
#include <BSSpinLock.h>
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "BSTArray_inst.h"
#include "types/BSLog.h"
#include "types/BSTimer.h"

// @f4 0x1413423b0  game/script/BGSGameScriptProfiler.cpp:162
namespace ns_GameScript_Profiler_DropAllRunningData {
// src: PC_PDB_2019 (class BSFixedString, 8 bytes); the destructor is bound in the shared symbol map
class BSFixedString
{
public:
    ~BSFixedString();

    void* pData;
};

// src: PC_PDB_2019 (class name); only the destructor is called here
class BSLog
{
public:
    ~BSLog();

    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

// src: PC_PDB_2019 (struct BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear()
    {
        if (this->data)
        {
            DestructItems(0, size);
            Allocator::Deallocate();
            size = 0;
        }
    }

private:
    // src: PC_PDB_2019 private BSTArray<T>::DestructItems(unsigned int, unsigned int) (kept copies e.g. 0x140035cb0)
    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pItems = static_cast<T*>(this->data) + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i)
            pItems[i].~T();
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::entry_type entry_type;

    // Empties the table, handing every entry to the functor first.
    template <class F>
    void Clear(F& arFunctor, bool abFreeMemory)
    {
        KillTable(arFunctor, abFreeMemory);
    }

private:
    void Deallocate(entry_type* apEntries);

    // src: PC_PDB_2019 private template KillTable<F>(F&, bool) (kept copies e.g. 0x14016e430)
    template <class F>
    void KillTable(F& aFunctor, bool abFreeMemory)
    {
        entry_type* pEntry = pTable;
        if (pEntry)
        {
            unsigned int uiCount = uiSize;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    aFunctor(pEntry->key, pEntry->value);
                    pEntry->pNext = 0;
                    pEntry->~entry_type();
                }
                ++pEntry;
            }
            if (abFreeMemory)
            {
                Deallocate(pTable);
                uiSize = 0;
                pTable = 0;
            }
        }
        else
        {
            uiSize = 0;
        }
        uiFree = uiSize;
        uiLastFree = uiSize;
    }

    unsigned int uiUnk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
    uint64_t uiUnk18;
    entry_type* pTable;
};

template <class Key, class Value>
struct BSTHashMapTraits
{
    typedef BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> entry_type;
};

// The word in front of a hash map's scatter table.  src: reasoned (8 bytes)
struct BSTHashMapHead
{
    uint64_t uiUnk00;
};

// src: PC_PDB_2019 (BSTHashMap, 48 bytes: an 8-byte head, then the scatter table)
template <class Key, class Value>
class BSTHashMap : public BSTHashMapHead, public BSTScatterTableBase<BSTHashMapTraits<Key, Value> >
{
};

namespace GameScript
{
class Profiler
{
public:
    void DropAllRunningData();

private:
    // Deletes the log a watch entry owns.
    struct DeleteLogFunctor
    {
        template <class Key>
        void operator()(const Key& akKey, BSLog* const& apLog) const
        {
            delete apLog;
        }
    };

    void* pVtable;                                                                     // 0x00 (BSScript::IProfilePolicy)
    BSSpinLock kDataLock;                                                              // 0x08
    BSLog* pGlobalProfilingLog;                                                        // 0x10
    BSTHashMap<unsigned int, BSLog*> kWatchedStacks;                                   // 0x18
    BSTHashMap<BSFixedString, BSLog*> kWatchedScripts;                                 // 0x48
    BSTHashMap<unsigned __int64, BSLog*> kWatchedObjects;                              // 0x78
    BSTArray<BSTTuple<BSFixedString, unsigned __int64>, BSTArrayHeapAllocator> WatchedStackRoots;  // 0xA8
};

// src: PC_PDB_2019 0x1413423b0
void Profiler::DropAllRunningData()
{
    BSAutoLock<BSSpinLock> kLocker(kDataLock);
    delete pGlobalProfilingLog;
    pGlobalProfilingLog = 0;
    DeleteLogFunctor kDeleteLog;
    kWatchedStacks.Clear(kDeleteLog, false);
    kWatchedScripts.Clear(kDeleteLog, false);
    kWatchedObjects.Clear(kDeleteLog, false);
    WatchedStackRoots.Clear();
}
}
}   // namespace ns_GameScript_Profiler_DropAllRunningData

// @f4 0x1413427d0  game/script/BGSGameScriptProfiler.cpp:200
namespace ns_GameScript_Profiler_RegisterStackForProfile {
// src: PC_PDB_2019 0x1400431d0
int FormatTextBuffer(char* buffer, size_t capacity, const char* format, ...);

namespace BSCRC32 {
// src: PC_PDB_2019 0x141b107a0
void GenerateCRC(unsigned int& crc, unsigned int key, unsigned int seed);
}

// src: PC_PDB_2019 0x141cf37f0, 0x141cf3d20
class BSLog {
public:
    BSLog(const char* name, const char* directory, bool append, unsigned int count, unsigned int bufferSize);
    bool WriteEntry(const char* entry, bool flush);
};


template <class Key>
struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Entry>
struct BSTScatterTableHeapAllocator {
    void* heap;
    Entry* entries;
};

template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned int MinimumSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
    typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel {
protected:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::Entry Entry;

public:
    struct NoOpPreviousValueFunctor {};

    template <class PreviousValueFunctor>
    bool SetAt(Entry* entries, unsigned int hash, const Key& key, const Value& value,
        PreviousValueFunctor& previousValue);

protected:
    unsigned int allocatorState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    Entry* sentinel;
    typename Traits::AllocatorType allocator;

    const Entry* GetAt(const Entry* entries, unsigned int hash, const Key& key) const
    {
        const Entry* result = nullptr;
        if (entries) {
            const size_t bucketIndex = hash & (capacity - 1);
            const Entry* entry = entries + bucketIndex;
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    void Rehash();

    static unsigned int HashKey(unsigned int key)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        return crc;
    }

public:
    bool Find(typename Traits::KeyType key, typename Traits::ValueType& value) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        const typename Traits::Entry* entry = this->GetAt(this->allocator.entries, hash, key);
        bool found = entry != nullptr;
        if (found)
            value = entry->value;
        return found;
    }

    void SetAt(const typename Traits::KeyType& key, const typename Traits::ValueType& value, unsigned int keyValue)
    {
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor previousValue;
        const unsigned int hash = HashKey(keyValue);
        while (!BSTScatterTableKernel<Traits>::SetAt(this->allocator.entries, hash, key, value, previousValue))
            Rehash();
    }
};

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<Key>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage>>, 8>> {
public:
    virtual ~BSTHashMap();
};

// src: PC_PDB_2019 profiler layout
template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};


namespace BSScript {
class IProfilePolicy {
public:
    virtual ~IProfilePolicy();
};
}

// src: PC_PDB_2019 0x141b1a1a0
extern const unsigned __int64 BSTimer_uiFrequency;

class BSTimer {
protected:
    __int64 GetHighPrecisionTime() const;

public:
    unsigned __int64 ElapsedMicroseconds() const
    {
        return (static_cast<unsigned __int64>(GetHighPrecisionTime()) - startTime) * 1000000 / BSTimer_uiFrequency;
    }

private:
    unsigned __int64 startTime;
};

// src: PC_PDB_2019 callee specialization
struct FixedLengthString {
    char buffer[37];
    char* text;
    unsigned short length;
    unsigned short capacity;

    FixedLengthString() : text(nullptr), length(0), capacity(0) {}
    ~FixedLengthString() {}
    const char* c_str() const { return text ? text : ""; }
};

void BSStringT_char_37_FixedLengthMemoryManagementPol_SPrintF(FixedLengthString* buffer, const char* format, ...);

namespace GameScript {
class Profiler : public BSScript::IProfilePolicy {
public:
    void RegisterStackForProfile(unsigned int auiStackID);

private:
    BSSpinLock kDataLock;
    BSLog* pGlobalProfilingLog;
    BSTHashMap<unsigned int, BSLog*> kWatchedStacks;
    BSTHashMap<BSFixedString, BSLog*> kWatchedScripts;
    BSTHashMap<unsigned __int64, BSLog*> kWatchedObjects;
    BSTArray<BSTTuple<BSFixedString, unsigned __int64>, BSTArrayHeapAllocator> WatchedStackRoots;
    BSTimer ktimer;
};
}

// src: reasoned name for the filename character filtering.
static inline void SanitizeLogName(char* name, unsigned int maximumLength)
{
    unsigned int length = static_cast<unsigned int>(strlen(name));
    if (length >= maximumLength) {
        name[maximumLength] = '\0';
        length = maximumLength;
    }
    for (unsigned int i = 0; i < length; ++i) {
        if (name[i] != '_' && !isalnum(name[i]))
            name[i] = '_';
    }
}

// src: PC_PDB_2019 0x1413427d0
void GameScript::Profiler::RegisterStackForProfile(unsigned int auiStackID)
{
    const unsigned int stackID = auiStackID;
    BSAutoLock<BSSpinLock> lock(kDataLock);
    BSLog* plog;
    if (!kWatchedStacks.Find(stackID, plog) || !plog) {
        char slogNameBuffer[260];
        FormatTextBuffer(slogNameBuffer, sizeof(slogNameBuffer), "Stack_%u", stackID);

        SanitizeLogName(slogNameBuffer, 36);

        const size_t logSize = 88;
        void* storage = MemoryManager::Instance().Allocate(logSize, 0, false);
        plog = storage ? new (storage) BSLog(slogNameBuffer, "Logs/Script/Profiling", false, 4, 2048) : nullptr;
        BSLog* const newLog = plog;
        kWatchedStacks.SetAt(auiStackID, plog, stackID);

        FixedLengthString sbuffer;
        BSStringT_char_37_FixedLengthMemoryManagementPol_SPrintF(&sbuffer, "%I64u^START^%u", ktimer.ElapsedMicroseconds(), stackID);
        newLog->WriteEntry(sbuffer.c_str(), false);
    }
}
}   // namespace ns_GameScript_Profiler_RegisterStackForProfile

// @f4 0x141342cf0  game/script/BGSGameScriptProfiler.cpp:248
namespace ns_GameScript_Profiler_RegisterStackRootForProfile {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const char* data;
};

// A pair of values.  src: PC_PDB_2019 BSTTuple<BSFixedString,unsigned __int64>
template <class T1, class T2>
struct BSTTuple {
    BSTTuple(const T1& aFirst, const T2& aSecond) : first(aFirst), second(aSecond) {}

    bool operator==(const BSTTuple& other) const { return first == other.first && second == other.second; }

    T1 first;
    T2 second;
};

typedef BSTTuple<BSFixedString, uint64_t> Unknown_Root;

// A BSTArray<BSTTuple<BSFixedString, unsigned __int64> >.
class Unknown_RootArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t GetItemIndex(const Unknown_Root& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<Unknown_Root*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const Unknown_Root& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_Root));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<Unknown_Root*>(data) + index) Unknown_Root(item);
        }
    }
};


// A hash map, not used here.
struct Unknown_HashMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

namespace GameScript {

// src: PC_PDB_2019 GameScript::Profiler
class Profiler {
public:
    virtual ~Profiler();

    void RegisterStackRootForProfile(const BSFixedString& aScriptName, uint64_t aObject);

    BSSpinLock kDataLock;
    BSLog* pGlobalProfilingLog;
    Unknown_HashMap kWatchedStacks;
    Unknown_HashMap kWatchedScripts;
    Unknown_HashMap kWatchedObjects;
    Unknown_RootArray WatchedStackRoots;
};

// src: PC_PDB_2019 0x141342cf0
void Profiler::RegisterStackRootForProfile(const BSFixedString& aScriptName, uint64_t aObject)
{
    BSAutoLock<BSSpinLock> guard(kDataLock);
    Unknown_Root root(aScriptName, aObject);
    if (WatchedStackRoots.GetItemIndex(root) == (uint32_t)-1) {
        WatchedStackRoots.Add(root);
    }
}

}
}   // namespace ns_GameScript_Profiler_RegisterStackRootForProfile

// @f4 0x141342e30  game/script/BGSGameScriptProfiler.cpp:258
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_GameScript_Profiler_UnregisterStackRootForProfile {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class BSTDefaultScatterTable;

namespace BSContainer {
    enum ForEachResult {
        Stop = 0,
        Continue = 1
    };
}

template <class TFirst, class TSecond>
struct BSTTuple {
    TFirst First;
    TSecond Second;
};

template <class T>
class BSTArrayConstIterator {
public:
    BSTArrayConstIterator() : pCurrent(0) {}
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& arOther) : pCurrent(arOther.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++() { ++pCurrent; return *this; }

protected:
    const T* pCurrent;
};

template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T> {
    template <class TElement, class TAllocator>
    friend class BSTArray;

public:
    BSTArrayIterator() : BSTArrayConstIterator<T>(0) {}
    BSTArrayIterator(T* apItem) : BSTArrayConstIterator<T>(apItem) {}
    BSTArrayIterator(const BSTArrayIterator& arOther) : BSTArrayConstIterator<T>(arOther) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++() { ++this->pCurrent; return *this; }

protected:
    using BSTArrayConstIterator<T>::pCurrent;
};

template <class T, class TAllocator = BSTArrayHeapAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() {
        return iterator(size == 0 ? 0 : static_cast<T*>(this->QBuffer()));
    }

    iterator end() {
        return iterator(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size);
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    iterator RemoveAt(iterator aIter) {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pCurrent - static_cast<T*>(this->QBuffer()));
        Remove(uiIndex, 1);
        if (size == 0) {
            return iterator(0);
        }
        return iterator(static_cast<T*>(this->QBuffer()) + uiIndex);
    }
};

template <class TKey, class TValue, class TTable = BSTDefaultScatterTable>
struct BSTHashMap {
    uint64_t iHighPrecisionInitTime;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t uiLastTime;
    uint64_t uiFirstTime;
    uint64_t uiDisabledLastTime;
};


namespace BSScript {
    class IProfilePolicy {
    public:
        void* vftable;
    };
}

namespace GameScript {
    class Profiler : public BSScript::IProfilePolicy {
    public:
        void UnregisterStackRootForProfile(const BSFixedString& aScriptName, unsigned __int64 aObject);

        BSSpinLock kDataLock;
        BSLog* pGlobalProfilingLog;
        BSTHashMap<unsigned int, BSLog*, BSTDefaultScatterTable> kWatchedStacks;
        BSTHashMap<BSFixedString, BSLog*, BSTDefaultScatterTable> kWatchedScripts;
        BSTHashMap<unsigned __int64, BSLog*, BSTDefaultScatterTable> kWatchedObjects;
        BSTArray<BSTTuple<BSFixedString, unsigned __int64>, BSTArrayHeapAllocator> WatchedStackRoots;
        BSTimer ktimer;
    };
}

// src: PC_PDB_2019 0x141342e30
void GameScript::Profiler::UnregisterStackRootForProfile(const BSFixedString& aScriptName, unsigned __int64 aObject) {
    BSAutoLock<BSSpinLock> lock(kDataLock);
    // Q14: inlined BSTArray::ConditionalRemove loop with its lambda predicate
    auto pred = [&](const BSTTuple<BSFixedString, unsigned __int64>& item, bool& bRemove) -> BSContainer::ForEachResult {
        bRemove = (item.First.pData == aScriptName.pData && item.Second == aObject);
        return bRemove ? BSContainer::Stop : BSContainer::Continue;
    };
    BSTArrayIterator<BSTTuple<BSFixedString, unsigned __int64> > iter = WatchedStackRoots.begin();
    BSContainer::ForEachResult eContinue = BSContainer::Continue;
    while (iter != WatchedStackRoots.end() && eContinue == BSContainer::Continue) {
        bool bRemove = false;
        eContinue = pred(*iter, bRemove);
        if (bRemove) {
            iter = WatchedStackRoots.RemoveAt(iter);
        } else {
            ++iter;
        }
    }
}
}   // namespace ns_GameScript_Profiler_UnregisterStackRootForProfile
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x141342f60  game/script/BGSGameScriptProfiler.cpp:270
namespace ns_GameScript_Profiler_RegisterScriptForProfile {
extern int FormatTextBuffer(char* apBuffer, size_t aBufferSize, const char* apFormat, ...);

extern "C" {
    extern char MemoryManager_Instance_cbuffer;
    extern unsigned int MemoryManager_Instance_uiinitFence;
}

class MemoryManager {
protected:
    static void UpdateInitState(char* apInstance, unsigned int* apState);
public:
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t aSize, unsigned int aAlign, bool abAligned);
};

class BSFixedString {
public:
    const char* data;
    const char* QString() const;
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, uint64_t aData, unsigned int aInitial);
}

class BSLog {
public:
    uint64_t m_fields[11];

    static void* operator new(size_t aSize) {
        return MemoryManager::GetSingleton()->Allocate(aSize, 0, false);
    }

    BSLog(const char* apName, const char* apDir, bool abAppend, unsigned int auiFlags, unsigned int auiBufferSize);
};


template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(const K& arKey) {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const uint64_t*>(&arKey), 0);
        return uiHash;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* next;
};


template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    struct NoOpPreviousValueFunctor {
        uint8_t dummy;
    };

    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    uint32_t m_size;
    uint32_t m_capacity;
    uint32_t m_freeCount;
    uint32_t m_freeIdx;
    entry_type* m_sentinel;
    uint64_t m_allocator;
    entry_type* m_entries;

    template <class PrevFunctor>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const mapped_type& arVal, PrevFunctor& arPrev);
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    void Rehash();
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    bool GetAt(const key_type& arKey, mapped_type& arOut) const {
        unsigned int uiHash = BSTScatterTableDefaultHashPolicy<key_type>::Hash(arKey);
        entry_type* pEntries = this->m_entries;
        entry_type* pFound = nullptr;
        if (pEntries) {
            unsigned int uiIdx = uiHash & (this->m_capacity - 1);
            entry_type* pCur = &pEntries[uiIdx];
            if (pCur && pCur->next != pFound) {
                do {
                    if (pCur->key.data == arKey.data) {
                        pFound = pCur;
                        break;
                    }
                    pCur = pCur->next;
                } while (pCur && pCur != this->m_sentinel);
            }
        }
        bool bFound = (pFound != nullptr);
        if (bFound) {
            arOut = pFound->value;
        }
        return bFound;
    }

    void SetAt(const key_type& arKey, const mapped_type& arVal) {
        unsigned int uiHash = BSTScatterTableDefaultHashPolicy<key_type>::Hash(arKey);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor noop;
        while (!BSTScatterTableKernel<Traits>::SetAt(this->m_entries, uiHash, arKey, arVal, noop)) {
            Rehash();
        }
    }
};

typedef BSTScatterTableBase<
    BSTScatterTableTraits<
        BSFixedString,
        BSLog*,
        BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<BSFixedString>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSLog*, BSTScatterTableDefaultKVStorage>>,
        8>> WatchedScriptsTable;

namespace GameScript {

// src: PC_PDB_2019 0x141342f60
class Profiler {
public:
    void* vftable;
    BSSpinLock kDataLock;
    BSLog* pGlobalProfilingLog;
    uint64_t kWatchedStacks[6];
    uint64_t kWatchedScriptsHeader;
    WatchedScriptsTable kWatchedScripts;

    void RegisterScriptForProfile(const BSFixedString& asScriptName);
};

// src: PC_PDB_2019 0x141342f60
void Profiler::RegisterScriptForProfile(const BSFixedString& asScriptName) {
    BSAutoLock<BSSpinLock> lock(kDataLock);

    BSLog* plog;
    if (kWatchedScripts.GetAt(asScriptName, plog) && plog != nullptr) {
        return;
    }

    char slogNameBuffer[260];
    FormatTextBuffer(slogNameBuffer, sizeof(slogNameBuffer), "Script_%s", asScriptName.QString());

    unsigned int uiLen = static_cast<unsigned int>(strlen(slogNameBuffer));
    if (uiLen >= 36) {
        slogNameBuffer[36] = '\0';
        uiLen = 36;
    }

    for (unsigned int i = 0; i < uiLen; ++i) {
        if (slogNameBuffer[i] != '_' && !isalnum(slogNameBuffer[i])) {
            slogNameBuffer[i] = '_';
        }
    }

    plog = new BSLog(slogNameBuffer, "Logs/Script/Profiling", false, 4, 0x800);
    kWatchedScripts.SetAt(asScriptName, plog);
}

} // namespace GameScript
}   // namespace ns_GameScript_Profiler_RegisterScriptForProfile

// @f4 0x1413431d0  game/script/BGSGameScriptProfiler.cpp:287
namespace ns_GameScript_Profiler_UnregisterScriptForProfile {
// GameScript::Profiler::UnregisterScriptForProfile (0x1413431d0): stops profiling a script and closes its log.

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
};

class BSLog
{
public:
    ~BSLog();
};

namespace GameScript
{
    class Profiler
    {
    public:
        void UnregisterScriptForProfile(const BSFixedString& asScriptName);

        void* pVtable;                                          // 00
        BSSpinLock kDataLock;                                   // 08
        BSLog* pGlobalProfilingLog;                             // 10
        char kWatchedStacks[0x30];                              // 18
        BSTHashMap<BSFixedString, BSLog*> kWatchedScripts;      // 48
    };
}

// src: PC_PDB_2019 0x1413431d0
void GameScript::Profiler::UnregisterScriptForProfile(const BSFixedString& asScriptName)
{
    BSAutoLock<BSSpinLock> kLock(kDataLock);
    const BSFixedString* const& rpName = &asScriptName;
    BSLog* pLog;
    if (kWatchedScripts.GetValue(*rpName, pLog))
    {
        if (pLog)
        {
            pLog->~BSLog();
            MemoryManager::Instance().Deallocate(pLog, false);
        }
        kWatchedScripts.Remove(*rpName);
    }
}
}   // namespace ns_GameScript_Profiler_UnregisterScriptForProfile

// @f4 0x141343830  game/script/BGSGameScriptProfiler.cpp:347
namespace ns_GameScript_Profiler_HandleObjectMove {

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}


template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    static unsigned int Hash(Key key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};


template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int InitialSize>
struct BSTScatterTableTraits {};

template <class Traits>
struct BSTScatterTableBase
{
    typedef BSTScatterTableEntry<unsigned __int64, BSLog*, BSTScatterTableDefaultKVStorage> Entry;

    uint32_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    Entry* pSentinel;
    uint64_t ullPad18;
    Entry* pEntries;

private:
    void Rehash();

protected:
    void DoRehash() { Rehash(); }
};

template <class Traits>
struct BSTScatterTableKernel : BSTScatterTableBase<Traits>
{
    typedef BSTScatterTableEntry<unsigned __int64, BSLog*, BSTScatterTableDefaultKVStorage> Entry;

    struct NoOpPreviousValueFunctor
    {
    };

    template <class PrevFunctor>
    bool SetAt(Entry* entries, unsigned int hash, const unsigned __int64& key, BSLog* const& value, PrevFunctor& prev);

    void Insert(unsigned int hash, const unsigned __int64& key, BSLog* const& value)
    {
        NoOpPreviousValueFunctor prev;
        while (!SetAt(this->pEntries, hash, key, value, prev))
        {
            this->DoRehash();
        }
    }
};

typedef BSTScatterTableTraits<
    unsigned __int64,
    BSLog*,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned __int64>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSLog*, BSTScatterTableDefaultKVStorage> >,
    8> WatchedObjectTraits;

struct WatchedObjectMap
{
    uint64_t header;
    BSTScatterTableKernel<WatchedObjectTraits> kernel;
};

namespace BSScript {
class IProfilePolicy
{
public:
    virtual ~IProfilePolicy() {}
};
} // namespace BSScript

namespace GameScript {

class Profiler : public BSScript::IProfilePolicy
{
public:
    BSSpinLock kDataLock;
    BSLog* pGlobalProfilingLog;
    uint64_t watchedStacks[6];
    uint64_t watchedScripts[6];
    WatchedObjectMap kWatchedObjects;

    void HandleObjectMove(unsigned __int64 holdHandle, unsigned __int64 hnewHandle);
};

} // namespace GameScript


static inline bool GetAtImpl(
    BSTScatterTableKernel<WatchedObjectTraits>& table,
    unsigned __int64 key,
    BSLog*& outValue)
{
    typedef BSTScatterTableEntry<unsigned __int64, BSLog*, BSTScatterTableDefaultKVStorage> Entry;
    unsigned int oldHash;
    BSCRC32::GenerateCRC(oldHash, key, 0);
    Entry* found = 0;
    if (table.pEntries != 0)
    {
        Entry* entry = &table.pEntries[oldHash & (table.uiSize - 1)];
        if (entry != 0 && entry->pNext != 0)
        {
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry != 0 && entry != table.pSentinel);
        }
    }
    bool bFound = (found != 0);
    if (bFound)
        outValue = found->value;
    return bFound;
}

// src: PC_PDB_2019 0x141343830
void GameScript::Profiler::HandleObjectMove(unsigned __int64 holdHandle, unsigned __int64 hnewHandle)
{
    unsigned __int64 newKey = hnewHandle;
    BSAutoLock<BSSpinLock> lock(kDataLock);

    typedef BSTScatterTableEntry<unsigned __int64, BSLog*, BSTScatterTableDefaultKVStorage> Entry;
    BSTScatterTableKernel<WatchedObjectTraits>& table = kWatchedObjects.kernel;

    BSLog* plog;
    if (GetAtImpl(table, holdHandle, plog))
    {
        if (plog != 0)
        {
            unsigned int newHash = BSTScatterTableDefaultHashPolicy<unsigned __int64>::Hash(newKey);
            table.Insert(newHash, hnewHandle, plog);
        }

        unsigned int eraseHash;
        BSCRC32::GenerateCRC(eraseHash, holdHandle, 0);
        Entry* entries = table.pEntries;
        if (entries != 0)
        {
            Entry* cur = &entries[eraseHash & (table.uiSize - 1)];
            if (cur->pNext != 0)
            {
                Entry* prev = 0;
                do
                {
                    if (cur->key == holdHandle)
                    {
                        Entry* next = cur->pNext;
                        if (next == table.pSentinel)
                        {
                            if (prev != 0)
                                prev->pNext = table.pSentinel;
                            cur->pNext = 0;
                        }
                        else
                        {
                            cur->pNext = 0;
                            memcpy_s(cur, sizeof(Entry), next, sizeof(Entry));
                            next->pNext = 0;
                        }
                        ++table.uiFreeCount;
                        break;
                    }
                    prev = cur;
                    cur = cur->pNext;
                } while (cur != table.pSentinel);
            }
        }
    }
}
}   // namespace ns_GameScript_Profiler_HandleObjectMove

// @f4 0x141343c50  game/script/BGSGameScriptProfiler.cpp:424
namespace ns_GameScript_Profiler_StackFramePushQueued {
struct IFuncCallQuery {
    virtual void Release(int a);
    volatile long refCount;
};

struct RefPtr1343c50 {
    IFuncCallQuery* p;
    RefPtr1343c50(IFuncCallQuery* ptr) : p(ptr) {
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
    }
    ~RefPtr1343c50() {
        IFuncCallQuery* cur = p;
        if (cur && _InterlockedDecrement(&cur->refCount) == 0) {
            cur->Release(1);
        }
    }
};

extern void* sUninitializedC;
extern void BSFixedString_ctor_2(void* s, void* d);
extern void BSFixedString_dtor(void* s);
extern void BSScript_Variable_Cleanup(void* arr);

struct BSFixedStr {
    void* p;
    BSFixedStr() { BSFixedString_ctor_2(this, &sUninitializedC); }
    ~BSFixedStr() { BSFixedString_dtor(this); }
};

struct Arr1343c50 {
    union {
        void* p;
        uint32_t flags;
    };
    uint64_t q8;
    Arr1343c50() : p(0) { flags = 0; q8 = 0; }
    ~Arr1343c50() { BSScript_Variable_Cleanup(this); }
};

extern void* GameScript_ProfileCallQueryTranslator_vftable;

struct QueueItem1343c50 {
    void* vftable;
    RefPtr1343c50 ref;
    uint8_t b10;
    uint8_t unk11[7];
    Arr1343c50 arr18;
    BSFixedStr s28;
    BSFixedStr s30;
    BSFixedStr s38;
    QueueItem1343c50(IFuncCallQuery* ptr)
        : vftable(&GameScript_ProfileCallQueryTranslator_vftable), ref(ptr), b10(0) {}
};

struct Profiler {
    uint8_t unk00[8];
    BSSpinLock lock8;
};

extern bool GameScript_Profiler_MatchesStackRoots(Profiler* self, QueueItem1343c50* item);
extern void GameScript_Profiler_RegisterStackForProfile(Profiler* self, uint32_t id);
extern void GameScript_Profiler_EvaluateStackMessage(Profiler* self, const char* msg, uint32_t id, uint32_t flag, QueueItem1343c50* item);

// src: PC_PDB_2019 0x141343c50
void LocalFn(Profiler* self, uint32_t aStackID, uint32_t aFrameNumber, IFuncCallQuery** aFuncCallQuery) {
    QueueItem1343c50 translator(*aFuncCallQuery);
    {
        BSAutoLock<BSSpinLock> guard(self->lock8);
        if (!aFrameNumber && GameScript_Profiler_MatchesStackRoots(self, &translator)) {
            GameScript_Profiler_RegisterStackForProfile(self, aStackID);
        }
        GameScript_Profiler_EvaluateStackMessage(self, "QUEUE_PUSH", aStackID, aFrameNumber, &translator);
    }
}
}   // namespace ns_GameScript_Profiler_StackFramePushQueued

// @f4 0x141344010  game/script/BGSGameScriptProfiler.cpp:483
namespace ns_GameScript_Profiler_StackFramePopped {
namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString(const BSFixedString& aRHS);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

class BSLog {
public:
    ~BSLog();
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& auiCRC, unsigned int auiData, unsigned int auiInitial = 0);
}

template <class Key, class Value>
struct BSTScatterTableEntry {
    Key first;
    Value second;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
class BSTDefaultScatterTable {
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    static uint32_t HashKey(const Key& aKey) {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey, 0);
        return uiHash;
    }

    bool GetAt(const Key& aKey, Value& aValue) const {
        uint32_t uiHash = HashKey(aKey);
        const Entry* pFound = 0;
        const Entry* pEntry = pTable ? &pTable[uiHash & (uiSize - 1)] : 0;
        if (pEntry && pEntry->pNext) {
            do {
                if (pEntry->first == aKey) {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
            } while (pEntry && pEntry != pSentinel);
        }
        bool bFound = pFound != 0;
        if (bFound) {
            aValue = pFound->second;
        }
        return bFound;
    }

    __forceinline bool RemoveAt(const Key& aKey) {
        uint32_t uiHash = HashKey(aKey);
        bool bRemoved = false;
        if (pTable) {
            Entry* pEntry = &pTable[uiHash & (uiSize - 1)];
            if (pEntry->pNext) {
                Entry* pPrev = 0;
                do {
                    if (pEntry->first == aKey) {
                        bRemoved = true;
                        Entry* pNext = pEntry->pNext;
                        if (pNext == pSentinel) {
                            if (pPrev) {
                                pPrev->pNext = pSentinel;
                            }
                            pEntry->pNext = 0;
                        } else {
                            pEntry->pNext = 0;
                            memcpy_s(pEntry, sizeof(Entry), pNext, sizeof(Entry));
                            pNext->pNext = 0;
                        }
                        ++uiFreeCount;
                        break;
                    }
                    pPrev = pEntry;
                    pEntry = pEntry->pNext;
                } while (pEntry != pSentinel);
            }
        }
        return bRemoved;
    }

    uint32_t uiTableFlags;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    Entry* pSentinel;
    void* pAllocatorState;
    Entry* pTable;
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap {
public:
    bool GetAt(const Key& aKey, Value& aValue) const {
        return kTable.GetAt(aKey, aValue);
    }

    __forceinline bool RemoveAt(const Key& aKey) {
        return kTable.RemoveAt(aKey);
    }

    void* pTraits;
    Table<Key, Value> kTable;
};

namespace BSScript {

class TypeInfo {
public:
    enum RawType {
        kNone = 0
    };

    TypeInfo() : data(0) {
        rawType = kNone;
    }

    union {
        uint64_t data;
        uint32_t rawType;
    };
};

class Variable {
public:
    Variable() : VarType(), uiValue(0) {}
    Variable(const Variable& aRHS) : VarType(), uiValue(0) {
        Assign(aRHS);
    }
    ~Variable() {
        Cleanup();
    }

    Variable& operator=(const Variable& aRHS) {
        Assign(aRHS);
        return *this;
    }

    TypeInfo VarType;
    uint64_t uiValue;

private:
    void Assign(const Variable& aRHS);
    void Cleanup();
};

class IProfilePolicy {
public:
    virtual ~IProfilePolicy();
    virtual void StackFramePushQueued(unsigned int auiStackID, unsigned int auiFrameNumber, const void* akQuery) = 0;
    virtual void StackFramePushed(unsigned int auiStackID, unsigned int auiFrameNumber, const void* akQuery) = 0;
    virtual void StackFramePopQueued(
        unsigned int auiStackID,
        unsigned int auiFrameNumber,
        const Variable& akSelf,
        const BSFixedString& asScriptName,
        const BSFixedString& asStateName,
        const BSFixedString& asFunctionName) = 0;
    virtual void StackFramePopped(
        unsigned int auiStackID,
        unsigned int auiFrameNumber,
        const Variable& akSelf,
        const BSFixedString& asScriptName,
        const BSFixedString& asStateName,
        const BSFixedString& asFunctionName) = 0;
};

}  // namespace BSScript

namespace GameScript {

namespace Internal {

class IProfileCallQuery {
public:
    virtual void GetSelf(BSScript::Variable& arSelf) const = 0;
    virtual const BSFixedString& GetScriptName() const = 0;
    virtual const BSFixedString& GetStateName() const = 0;
    virtual const BSFixedString& GetFunctionName() const = 0;
};

}  // namespace Internal

namespace {

class RawProfileCallQuery : public Internal::IProfileCallQuery {
public:
    RawProfileCallQuery(
        const BSScript::Variable& akSelf,
        const BSFixedString& asScriptName,
        const BSFixedString& asStateName,
        const BSFixedString& asFunctionName)
        : kSelf(akSelf)
        , sScriptName(asScriptName)
        , sStateName(asStateName)
        , sFunctionName(asFunctionName) {}

    virtual void GetSelf(BSScript::Variable& arSelf) const {
        arSelf = kSelf;
    }

    virtual const BSFixedString& GetScriptName() const {
        return sScriptName;
    }

    virtual const BSFixedString& GetStateName() const {
        return sStateName;
    }

    virtual const BSFixedString& GetFunctionName() const {
        return sFunctionName;
    }

    BSScript::Variable kSelf;
    BSFixedString sScriptName;
    BSFixedString sStateName;
    BSFixedString sFunctionName;
};

}  // namespace

class Profiler : public BSScript::IProfilePolicy {
private:
    void EvaluateStackMessage(
        const char* apMessageType,
        unsigned int auiStackID,
        unsigned int auiFrameNumber,
        Internal::IProfileCallQuery* apQuery);

protected:
    virtual void StackFramePopped(
        unsigned int auiStackID,
        unsigned int auiFrameNumber,
        const BSScript::Variable& akSelf,
        const BSFixedString& asScriptName,
        const BSFixedString& asStateName,
        const BSFixedString& asFunctionName);

    BSSpinLock kDataLock;
    BSLog* pGlobalProfilingLog;
    BSTHashMap<unsigned int, BSLog*, BSTDefaultScatterTable> kWatchedStacks;
};

// src: PC_PDB_2019 0x141344010
void Profiler::StackFramePopped(
    unsigned int auiStackID,
    unsigned int auiFrameNumber,
    const BSScript::Variable& akSelf,
    const BSFixedString& asScriptName,
    const BSFixedString& asStateName,
    const BSFixedString& asFunctionName)
{
    RawProfileCallQuery kquery(akSelf, asScriptName, asStateName, asFunctionName);
    BSAutoLock<BSSpinLock> kLock(kDataLock);

    EvaluateStackMessage("POP", auiStackID, auiFrameNumber, &kquery);

    if (auiFrameNumber == 0) {
        BSLog* pLog = 0;
        if (kWatchedStacks.GetAt(auiStackID, pLog)) {
            kWatchedStacks.RemoveAt(auiStackID);
            if (pLog) {
                pLog->~BSLog();
                MemoryManager::Instance().Deallocate(pLog, false);
            }
        }
    }
}

}  // namespace GameScript
}   // namespace ns_GameScript_Profiler_StackFramePopped

// @f4 0x141344270  game/script/BGSGameScriptProfiler.cpp:501
namespace ns_GameScript_Profiler_MatchesStackRoots {
// BSFixedString construction and destruction through the engine's string pool.
class BSFixedStringRef : public BSFixedString
{
public:
    BSFixedStringRef(const BSFixedString& arString) { BSFixedString_ctor_2(arString); }
    BSFixedStringRef(const BSFixedStringRef& arString) { BSFixedString_ctor_2(arString); }
    ~BSFixedStringRef() { BSFixedString_dtor(); }
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    // BSFixedString::BSFixedString(const BSFixedString&) and BSFixedString::~BSFixedString (pdb names)
    void BSFixedString_ctor_2(const BSFixedString& arString);
    void BSFixedString_dtor();
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

namespace BSScript
{
    class Object
    {
    public:
        ~Object();
        void IncRef();
        unsigned int DecRef();
        unsigned __int64 GetHandle() const;
    };

    class IObjectHandlePolicy
    {
    public:
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle) const;
        virtual bool GetHandleType(unsigned __int64 auiHandle, unsigned int& auiType) const;
        virtual bool IsHandleLoaded(unsigned __int64 auiHandle) const;
        virtual bool IsHandleObjectAvailable(unsigned __int64 auiHandle) const;
        virtual bool ShouldAttemptToCleanHandle(unsigned __int64 auiHandle) const;
        virtual unsigned __int64 EmptyHandle() const;
    };

    class IVirtualMachine
    {
    public:
        virtual void DeleteThis(unsigned int auiFlags);
        virtual void Unknown01();
        virtual void Unknown02();
        virtual void Unknown03();
        virtual void Unknown04();
        virtual void Unknown05();
        virtual void Unknown06();
        virtual void Unknown07();
        virtual void Unknown08();
        virtual void Unknown09();
        virtual void Unknown10();
        virtual void Unknown11();
        virtual void Unknown12();
        virtual void Unknown13();
        virtual void Unknown14();
        virtual void Unknown15();
        virtual void Unknown16();
        virtual void Unknown17();
        virtual void Unknown18();
        virtual void Unknown19();
        virtual void Unknown20();
        virtual void Unknown21();
        virtual void Unknown22();
        virtual void Unknown23();
        virtual void Unknown24();
        virtual void Unknown25();
        virtual void Unknown26();
        virtual void Unknown27();
        virtual void Unknown28();
        virtual void Unknown29();
        virtual void Unknown30();
        virtual void Unknown31();
        virtual void Unknown32();
        virtual void Unknown33();
        virtual void Unknown34();
        virtual void Unknown35();
        virtual void Unknown36();
        virtual void Unknown37();
        virtual void Unknown38();
        virtual void Unknown39();
        virtual void Unknown40();
        virtual void Unknown41();
        virtual void Unknown42();
        virtual void Unknown43();
        virtual void Unknown44();
        virtual void Unknown45();
        virtual void Unknown46();
        virtual void Unknown47();
        virtual void Unknown48();
        virtual void Unknown49();
        virtual void Unknown50();
        virtual IObjectHandlePolicy& GetObjectHandlePolicy();

        volatile long uiRefCount;
    };

    class VMPointer
    {
    public:
        VMPointer(IVirtualMachine* apVM) : pObject(0)
        {
            if (apVM)
            {
                pObject = apVM;
                _InterlockedIncrement(&apVM->uiRefCount);
            }
        }
        ~VMPointer()
        {
            if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
                pObject->DeleteThis(1);
        }
        IVirtualMachine* operator->() const { return pObject; }

        IVirtualMachine* pObject;
    };
}

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arPointer)
        {
            T* p = arPointer.pObject; pObject = p; if (arPointer.pObject) p->IncRef();
        }
        ~BSTSmartPointer()
        {
            T* p = pObject;
            if (p && p->DecRef() == 0)
            {
                p->~T();
                MemoryManager::Instance().Deallocate(p, false);
            }
        }

        T* pObject;
};

namespace BSScript
{

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) {}
        union
        {
            unsigned __int64 uiData;
            unsigned int uiRawType;
        };
    };

    class Variable
    {
    public:
        Variable() { kType.uiRawType = 0; uiValue = 0; }
        ~Variable() { Cleanup(); }
        const BSTSmartPointer<Object>& AsObjectReference() const;

    private:
        void Cleanup();

    public:
        TypeInfo kType;
        unsigned __int64 uiValue;
    };

    class IProfilePolicy
    {
    public:
        virtual ~IProfilePolicy();
    };
}

class GameVM
{
public:
    char cPad[0xb0];
    BSScript::IVirtualMachine* pImpl;
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

namespace GameScript
{
    namespace Internal
    {
        class IProfileCallQuery
        {
        public:
            virtual void GetSelf(BSScript::Variable& arSelf) const = 0;
            virtual const BSFixedString& GetScriptName() const = 0;
        };
    }

    class Profiler : public BSScript::IProfilePolicy
    {
    private:
        bool MatchesStackRoots(const Internal::IProfileCallQuery& aQuery) const;

    public:

        BSSpinLock kDataLock;
        void* pGlobalProfilingLog;
        char kWatchedStacks[0x30];
        char kWatchedScripts[0x30];
        char kWatchedObjects[0x30];
        struct RootArray : BSTArrayHeapAllocator, BSTArrayBase
        {
            typedef BSTTuple<BSFixedString, unsigned __int64> Elem;
            class const_iterator
            {
            public:
                const_iterator(const Elem* p) { pItem = p; }
                const Elem& operator*() const { return *pItem; }
                const_iterator& operator++() { ++pItem; return *this; }
                bool operator!=(const const_iterator& r) const { return pItem != r.pItem; }
                const Elem* pItem;
            };
            const_iterator begin() const
            {
                return !size ? 0 : (const Elem*)data;
            }
            const_iterator end() const
            {
                return !size ? 0 : (const Elem*)data + size;
            }
            template <class F>
            void ForEach(F& arFunctor) const
            {
                for (const_iterator pIt = begin(), pEnd = end(); pIt != pEnd; ++pIt) { if (arFunctor(*pIt)) break; }
            }
        } WatchedStackRoots;
        char ktimer[0x40];
    };

    struct MatchRootFunctor
    {
        BSFixedStringRef scriptName;
        unsigned __int64 uiEmptyHandle;
        unsigned __int64 uiSelfHandle;
        bool& rRetVal;

        bool operator()(const BSTTuple<BSFixedString, unsigned __int64>& arRoot)
        {
            if (arRoot.first.pData == scriptName.pData)
                rRetVal = arRoot.second == uiEmptyHandle || arRoot.second == uiSelfHandle;
            return rRetVal;
        }
    };

    // src: PC_PDB_2019 (name, parameter and local names)
    bool Profiler::MatchesStackRoots(const Internal::IProfileCallQuery& aQuery) const
    {
        bool retVal = false;
        if (WatchedStackRoots.size > 0)
        {
            BSFixedStringRef scriptName(aQuery.GetScriptName());
            BSScript::VMPointer spvm(BSTSingletonSDMBase_pinstanceS_GameVM->pImpl);
            unsigned __int64 uiEmptyHandle = spvm->GetObjectHandlePolicy().EmptyHandle();
            BSScript::Variable kSelfVar;
            aQuery.GetSelf(kSelfVar);
            BSTSmartPointer<BSScript::Object> self(kSelfVar.AsObjectReference());
            unsigned __int64 uiSelfHandle = self.pObject ? self.pObject->GetHandle() : uiEmptyHandle;
            MatchRootFunctor kFunctor = { scriptName, uiEmptyHandle, uiSelfHandle, retVal };
            WatchedStackRoots.ForEach(kFunctor);
        }
        return retVal;
    }
}
}   // namespace ns_GameScript_Profiler_MatchesStackRoots

// @f4 0x141345000  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_uint64 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 (BSFixedString, 8 bytes; its destructor and pointer comparison)
class BSFixedString
{
public:
    ~BSFixedString();
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    BSStringPool::Entry* pData;   // 0x0
};

// src: PC_PDB_2019 (BSTTuple: a pair)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

typedef BSTTuple<BSFixedString, unsigned __int64> NamedValue;

// The lambda in BGSGameScriptProfiler.cpp that finds and removes the first entry with a name and value.
class lambda_7722992b5816cc26b2c72b1f6e43764f
{
public:
    BSContainer::ForEachResult operator()(const NamedValue& arEntry, bool& rbRemove) const
    {
        const bool bFound = arEntry.first == rName && arEntry.second == uiValue;
        rbRemove = bFound;
        return bFound ? BSContainer::Stop : BSContainer::Continue;
    }

    const BSFixedString& rName;
    unsigned __int64 uiValue;
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x141345000
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<T> it = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<NamedValue>::ConditionalRemove<lambda_7722992b5816cc26b2c72b1f6e43764f>(
    const lambda_7722992b5816cc26b2c72b1f6e43764f& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_uint64
