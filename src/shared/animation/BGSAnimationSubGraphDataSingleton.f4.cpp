// Functions of shared/animation/BGSAnimationSubGraphDataSingleton in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "Setting.h"
#include <cstdint>
#include <type_traits>
#include <new>
#include "BSReadWriteLock.h"
#include "BSTSmallArrayHeapAllocator_8.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "IKeywordFormBase.h"
#include "TESForm.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTSmallArrayHeapAllocatorCore.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "BSTSingletonSDM.h"
#include "shared/SubgraphIdentifier.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/BGSKeyword.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/SubGraphData.h"
#include "types/SubGraphDataArray.h"
#include "types/RaceSubGraphData.h"
#include "types/IRaceSubGraphDataFunctor.h"
#include "types/ScrapHeap.h"

// @f4 0x1400301e0  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:121
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BGSAnimationSubGraphDataSingleton_AddSubGraphData {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace BSStringPool { class Entry; }


template <class T, class Allocator, unsigned int N>
class BSTObjectArena;



// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT {
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

// The block of a small array: bit 31 of the capacity is set while the items sit in the object itself.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return (uiCapacity & 0x80000000u) ? &kData : kData.pHeapBuffer; }

    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];   // the real inline element storage of a small array
    } kData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->GetData())[auiIndex]; }
};

template <class T>
class BSTArray<T, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(QBuffer())[auiIndex]; }
};

// The game's own copy of this accessor (0x140011fe0) returns the block pointer.

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {
};


template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
struct BSTDefaultScatterTable;

// The race-to-index map; its layout is not used here.
template <class Key, class Value, class Table>
class BSTHashMap {
public:
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
};

class RaceSubGraphData;

class BGSAnimationSubGraphDataSingleton
    : public BSTSingletonSDM<BGSAnimationSubGraphDataSingleton, BSTSingletonSDMOpStaticBuffer> {
public:
    enum Role {
    };

    bool AddSubGraphData(unsigned int aOwningRaceFormIDC, unsigned int aAddingRaceFormIDC, const Role& areRole,
                         const BSScrapArray<const BGSKeyword*>& arActorKeywordA,
                         const BSScrapArray<const BGSKeyword*>& arTargetKeywordA, bool abFirst,
                         const BSFixedString& arGraphName,
                         const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arAnimationPathA);

private:
    unsigned int GetOrCreateSubGraphIndex(unsigned int aRaceFormID, bool abCreate);

    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> RaceToSubGraphDataIndexMap;
    BSTArray<RaceSubGraphData, BSTArrayHeapAllocator> RaceSubGraphDataA;
    BSReadWriteLock DataLock;
};



// One race's sub-graph data (512 bytes).
class RaceSubGraphData {
public:
    bool AddData(uint32_t aAddingRaceFormIDC, const BGSAnimationSubGraphDataSingleton::Role& areRole,
                 const BSScrapArray<const BGSKeyword*>& arActorKeywordA,
                 const BSScrapArray<const BGSKeyword*>& arTargetKeywordA, bool abFirst,
                 const BSFixedString& arGraphName,
                 const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arAnimationPathA);

    SubGraphDataArray SubGraphDataArrayA[10];   // one list per role, and per first / not first
    BSTSmallArray<uint32_t, 2> OwnedRaceA;
    uint8_t ucUseCount;
};

// src: PC_PDB_2019 0x1400301e0
bool BGSAnimationSubGraphDataSingleton::AddSubGraphData(unsigned int aOwningRaceFormIDC, unsigned int aAddingRaceFormIDC,
                                                        const Role& areRole,
                                                        const BSScrapArray<const BGSKeyword*>& arActorKeywordA,
                                                        const BSScrapArray<const BGSKeyword*>& arTargetKeywordA,
                                                        bool abFirst, const BSFixedString& arGraphName,
                                                        const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arAnimationPathA)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(115), false, 0, 0);
    bool bAdded = false;
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLock(DataLock);

    uint32_t uiIndex = GetOrCreateSubGraphIndex(aOwningRaceFormIDC, true);
    if (uiIndex < RaceSubGraphDataA.size) {
        uint32_t uiOwningRace = RaceSubGraphDataA[uiIndex].OwnedRaceA.size != 0 ? RaceSubGraphDataA[uiIndex].OwnedRaceA[0] : 0xffffffff;
        if (aOwningRaceFormIDC == uiOwningRace)
            bAdded = RaceSubGraphDataA[uiIndex].AddData(aAddingRaceFormIDC, areRole, arActorKeywordA, arTargetKeywordA, abFirst, arGraphName,
                                   arAnimationPathA);
    }
    return bAdded;
}
}   // namespace ns_BGSAnimationSubGraphDataSingleton_AddSubGraphData
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140030420  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:161
namespace ns_BGSAnimationSubGraphDataSingleton_AddMatchedRace {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};


class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& target) : lock(&target) { lock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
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

// @f4-second-body 0x1400345a0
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

class RaceSubGraphData {
public:
    void RemoveDataForRace(unsigned int auiRaceFormID);
    void DecrementUseCount();
    void IncrementUseCount() { ++cUseCount; }

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint8_t cUseCount;
};

class BGSAnimationSubGraphDataSingleton {
public:
    bool AddMatchedRace(unsigned int auiRaceFormID, unsigned int auiRaceToMatch);

private:
    unsigned int GetOrCreateSubGraphIndex(unsigned int auiRaceFormID, bool abCreate);

    uint64_t unk00;
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> RaceToSubGraphDataIndexMap;
    RaceSubGraphData* pRaceSubGraphData;
    uint32_t RaceSubGraphDataA_iAllocSize;
    uint32_t unk44;
    uint32_t uiRaceSubGraphDataCount;
    uint32_t unk4C;
    BSReadWriteLock DataLock;
};

// src: PC_PDB_2019 0x140030420
bool BGSAnimationSubGraphDataSingleton::AddMatchedRace(unsigned int auiRaceFormID, unsigned int auiRaceToMatch)
{
    AutoMemContext context(0x73);
    BSAutoWriteLock lock(DataLock);

    unsigned int uiindexToWrite = GetOrCreateSubGraphIndex(auiRaceToMatch, false);
    unsigned int uiindex;
    if (RaceToSubGraphDataIndexMap.GetAt(auiRaceFormID, uiindex) && uiindex < uiRaceSubGraphDataCount) {
        pRaceSubGraphData[uiindex].RemoveDataForRace(auiRaceFormID);
        pRaceSubGraphData[uiindex].DecrementUseCount();
    }

    if (uiindexToWrite != 0xffffffff) {
        RaceToSubGraphDataIndexMap.SetAt(auiRaceFormID, uiindexToWrite);
        pRaceSubGraphData[uiindexToWrite].IncrementUseCount();
    }
    return uiindexToWrite != 0xffffffff;
}
}   // namespace ns_BGSAnimationSubGraphDataSingleton_AddMatchedRace

// @f4 0x140030600  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:186
namespace ns_BGSAnimationSubGraphDataSingleton_ClearSubGraphData {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};


class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& target) : lock(&target) { lock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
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

    template <class T>
    bool GetAndRemoveAt(Entry* table, unsigned int hash, const Key& key, T& value)
    {
        bool removed = false;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (!entry->IsEmpty()) {
                Entry* previous = 0;
                do {
                    if (Traits::Hasher::Equal(entry->GetKey(), key)) {
                        Entry* next = entry->GetNext();
                        value = entry->GetValue();
                        if (next == sentinel) {
                            if (previous)
                                previous->SetNext(sentinel);
                            entry->SetNext(0);
                        } else {
                            entry->SetNext(0);
                            entry->Relocate(*next);
                            next->SetNext(0);
                        }
                        ++freeCount;
                        removed = true;
                        break;
                    }
                    previous = entry;
                    entry = entry->GetNext();
                } while (entry != sentinel);
            }
        }
        return removed;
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

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool RemoveAt(const typename Kernel::Key& key, typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAndRemoveAt(this->entries, hash, key, value);
    }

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
    bool RemoveAt(const K& key, V& value) { return table.RemoveAt(key, value); }
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};


class BGSAnimationSubGraphDataSingleton {
public:
    void ClearSubGraphData(unsigned int aRaceFormIDC);

private:
    unsigned int GetOrCreateSubGraphIndex(unsigned int auiRaceFormID, bool abCreate);

    uint64_t unk00;
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> RaceToSubGraphDataIndexMap;
    RaceSubGraphData* pRaceSubGraphData;
    uint32_t RaceSubGraphDataA_iAllocSize;
    uint32_t unk44;
    uint32_t uiRaceSubGraphDataCount;
    uint32_t unk4C;
    BSReadWriteLock DataLock;
};

// src: PC_PDB_2019 0x140030600
void BGSAnimationSubGraphDataSingleton::ClearSubGraphData(unsigned int aRaceFormIDC)
{
    AutoMemContext context(0x73);
    BSAutoWriteLock lock(DataLock);

    unsigned int uiindex;
    if (RaceToSubGraphDataIndexMap.RemoveAt(aRaceFormIDC, uiindex) && uiindex < uiRaceSubGraphDataCount) {
        pRaceSubGraphData[uiindex].RemoveDataForRace(aRaceFormIDC);
        pRaceSubGraphData[uiindex].DecrementUseCount();
    }
}
}   // namespace ns_BGSAnimationSubGraphDataSingleton_ClearSubGraphData

// @f4 0x1400307b0  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:229
namespace ns_BGSAnimationSubGraphDataSingleton_GetMatchedSubGraphData {
struct Slot {
    uint32_t key;
    uint32_t index;
    Slot* next;
};


struct BGSAnimationSubGraphDataSingleton {
    uint8_t unk00[0x14];
    uint32_t RaceToSubGraphDataIndexMap_uiSize;
    uint64_t unk18;
    Slot* RaceToSubGraphDataIndexMap_pTerminator;
    uint64_t unk28;
    Slot* RaceToSubGraphDataIndexMap_pTable;
    RaceSubGraphData* RaceSubGraphDataA_pBuffer;
    uint64_t unk40;
    uint32_t RaceSubGraphDataA_iSize;
    uint32_t unk4c;
    uint64_t DataLock;
    bool GetMatchedSubGraphData(uint32_t key, void* areRole, void* arRefr, void* arTargetA, bool flag, uint64_t value1, uint64_t value2, uint64_t value3);
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
bool RaceSubGraphData_GetBestMatch(RaceSubGraphData* element, void* arg1, void* arg2, void* arg3, uint8_t flag, uint64_t value1, uint64_t value2, uint64_t value3);

static inline bool Find(BGSAnimationSubGraphDataSingleton* table, uint32_t key, uint32_t* index)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);

    Slot* found = 0;
    if (table->RaceToSubGraphDataIndexMap_pTable) {
        Slot* slot = &table->RaceToSubGraphDataIndexMap_pTable[hash & (table->RaceToSubGraphDataIndexMap_uiSize - 1)];
        if (slot && slot->next) {
            do {
                if (slot->key == key) {
                    found = slot;
                    break;
                }
                slot = slot->next;
                if (!slot)
                    break;
            } while (slot != table->RaceToSubGraphDataIndexMap_pTerminator);
        }
    }
    bool any = found != 0;
    if (any)
        *index = found->index;
    return any;
}

struct ReadGuard {
    void* lock;
    explicit ReadGuard(void* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~ReadGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

bool BGSAnimationSubGraphDataSingleton::GetMatchedSubGraphData(uint32_t auiRaceFormID, void* areRole, void* arRefr, void* arTargetA, bool abFirst, uint64_t arIdentifier, uint64_t arGraphName, uint64_t arAnimationPathA)
{
    bool result = false;
    ReadGuard guard(&DataLock);
    uint32_t index;
    if (Find(this, auiRaceFormID, &index)) {
        if (index < RaceSubGraphDataA_iSize) {
            RaceSubGraphData* element = &RaceSubGraphDataA_pBuffer[index];
            result = RaceSubGraphData_GetBestMatch(element, areRole, arRefr, arTargetA, abFirst, arIdentifier, arGraphName, arAnimationPathA);
        }
    }
    return result;
}
}   // namespace ns_BGSAnimationSubGraphDataSingleton_GetMatchedSubGraphData

// @f4 0x1400309c0  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:273
namespace ns_BGSAnimationSubGraphDataSingleton_HasSubgraphData {
struct Object {
    uint8_t unk00[0x10];
    uint32_t count;
    uint8_t unk14[0x1c];
};

struct Block {
    Object entries[10];
    uint8_t unk1e0[0x20];
};

struct Slot {
    uint32_t key;
    uint32_t index;
    Slot* next;
};

struct BGSAnimationSubGraphDataSingleton {
    uint8_t unk00[0x14];
    uint32_t RaceToSubGraphDataIndexMap_uiSize;
    uint8_t unk18[8];
    Slot* RaceToSubGraphDataIndexMap_pTerminator;
    uint8_t unk28[8];
    Slot* RaceToSubGraphDataIndexMap_pTable;
    Block* RaceSubGraphDataA_pBuffer;
    uint8_t unk40[8];
    uint32_t RaceSubGraphDataA_iSize;
    uint8_t unk4c[4];
    uint64_t DataLock;
    bool HasSubgraphData(uint32_t key, uint32_t* valuePtr, bool flag);
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);

struct ReadGuard {
    void* lock;
    explicit ReadGuard(void* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~ReadGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

static inline bool Find(BGSAnimationSubGraphDataSingleton* table, uint32_t key, uint32_t* indexOut)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);

    Slot* found = 0;
    if (table->RaceToSubGraphDataIndexMap_pTable) {
        Slot* slot = &table->RaceToSubGraphDataIndexMap_pTable[hash & (table->RaceToSubGraphDataIndexMap_uiSize - 1)];
        if (slot && slot->next) {
            do {
                if (slot->key == key) {
                    found = slot;
                    break;
                }
                slot = slot->next;
                if (!slot)
                    break;
            } while (slot != table->RaceToSubGraphDataIndexMap_pTerminator);
        }
    }

    bool any = found != 0;
    if (any)
        *indexOut = found->index;
    return any;
}

bool BGSAnimationSubGraphDataSingleton::HasSubgraphData(uint32_t auiRaceFormID, uint32_t* areRole, bool abFirst)
{
    bool result = false;
    ReadGuard guard(&DataLock);
    uint32_t index;
    if (Find(this, auiRaceFormID, &index)) {
        if (index < RaceSubGraphDataA_iSize) {
            uint32_t value = *areRole;
            uint64_t combined = (uint64_t)(value * 2) | (uint64_t)abFirst;
            result = RaceSubGraphDataA_pBuffer[index].entries[combined].count > 0;
        }
    }
    return result;
}
}   // namespace ns_BGSAnimationSubGraphDataSingleton_HasSubgraphData

// @f4 0x140030b50  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:315
namespace ns_BGSAnimationSubGraphDataSingleton_RetrieveSubGraphData_BSScrapArray {
// Looks up the animation subgraph data of a race and identifier under the singleton's read lock; when found, copies
// its graph name out and appends its animation paths to the caller's array, and answers whether it was found.
// Class, function and member names from the PDB (src: PDB 1.10.155); the lock scope after CommonLibF4 BSLock.h
// (BSAutoReadLock); the types are private stand-ins with offset names for the ranges this function does not touch.


void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);  // BSReadWriteLock::LockForRead (src: F4SE 0.6.23 GameTypes.h)
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);  // BSReadWriteLock::UnlockRead (src: F4SE 0.6.23 GameTypes.h)

// src: CommonLibF4 BSLock.h (BSAutoReadLock: takes the read lock, releases it when the scope ends)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~BSAutoReadLock()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

private:
    BSReadWriteLock* lock;
};

class BSFixedString
{
public:
    BSFixedString& BSFixedString_operator_assign(const BSFixedString& other);   // BSFixedString::operator= (src: PDB 1.10.155)

    uint8_t unknown000[8];
};

template <class T> class BSScrapArray;

// The subgraph's array of animation paths.
class AnimationPathArray
{
public:
    bool BSTArray_AppendTo_BSFixedString_BSTSmallArrayHeapAllocator_8(BSScrapArray<BSFixedString>& destination) const;   // AppendTo (src: PDB 1.10.155)

    uint8_t unknown000[0x18];
};


// src: PDB 1.10.155 (type and member names)
struct SubGraphData
{
    uint8_t            unknown000[0x38];
    AnimationPathArray AnimationPathA;   // 38
    uint8_t            unknown050[0x8];
    BSFixedString      GraphName;        // 58
};

// src: PDB 1.10.155 (class, function and member names)
class BGSAnimationSubGraphDataSingleton
{
public:
    bool RetrieveSubGraphData(uint32_t raceFormID, const SubgraphIdentifier& identifier, BSFixedString& graphName,
                              BSScrapArray<BSFixedString>& animationPaths) const;

    // RetrieveSubGraphDataHelper (src: PDB 1.10.155)
    const SubGraphData* BGSAnimationSubGraphDataSingleton_RetrieveSubGraphDataHelper(uint32_t raceFormID, const SubgraphIdentifier& identifier) const;

    uint8_t                 unknown000[0x50];
    mutable BSReadWriteLock DataLock;   // 50
};

bool BGSAnimationSubGraphDataSingleton::RetrieveSubGraphData(uint32_t auiRaceFormID, const SubgraphIdentifier& arIdentifier,
                                                             BSFixedString& arGraphName,
                                                             BSScrapArray<BSFixedString>& arAnimationPathA) const
{
    bool found = false;
    BSAutoReadLock lock(&DataLock);
    const SubGraphData* data = BGSAnimationSubGraphDataSingleton_RetrieveSubGraphDataHelper(auiRaceFormID, arIdentifier);
    if (data)
    {
        found = true;
        arGraphName.BSFixedString_operator_assign(data->GraphName);
        data->AnimationPathA.BSTArray_AppendTo_BSFixedString_BSTSmallArrayHeapAllocator_8(arAnimationPathA);
    }
    return found;
}
}   // namespace ns_BGSAnimationSubGraphDataSingleton_RetrieveSubGraphData_BSScrapArray

// @f4 0x140030bf0  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:335
namespace ns_BGSAnimationSubGraphDataSingleton_RetrieveSubGraphData_SubGraphData {

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    explicit ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        BSReadWriteLock_LockForRead(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            BSReadWriteLock_UnlockRead(m_lock);
        }
    }
};

struct Obj0030bf0 {
    uint8_t unk00[0x50];
    BSReadWriteLock lock50;
};

extern void* BGSAnimationSubGraphDataSingleton_RetrieveSubGraphDataHelper(Obj0030bf0* self, uint32_t a2, void* a3);
extern void SubGraphData_operator_assign(void* a4, void* p);

// src: PC_PDB_2019 0x140030bf0
bool LocalFn(Obj0030bf0* self, uint32_t auiRaceFormID, void* arIdentifier, void* arSubgraphData) {
    bool ok = false;
    ScopedReadLock guard(&self->lock50);
    void* p = BGSAnimationSubGraphDataSingleton_RetrieveSubGraphDataHelper(self, auiRaceFormID, arIdentifier);
    if (p) {
        SubGraphData_operator_assign(arSubgraphData, p);
        ok = true;
    }
    return ok;
}
}   // namespace ns_BGSAnimationSubGraphDataSingleton_RetrieveSubGraphData_SubGraphData

// @f4 0x140030c80  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:352
namespace ns_BGSAnimationSubGraphDataSingleton_ForEachDataOfRace {
namespace BSCRC32 {
void GenerateCRC(uint32_t& arCRC, uint32_t auiData, uint32_t auiSeed);
}


class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;
};

template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;          // 00
        V value;        // 04
        Entry* pNext;   // 08
    };
    bool GetAt(const K& arKey, V& arValue) const {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        Entry* pFound = 0;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        bool bFound = pFound != 0;
        if (bFound)
            arValue = pFound->value;
        return bFound;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiCapacity;    // 0c
    uint32_t uiFree;        // 10
    uint32_t uiGood;        // 14
    Entry* pSentinel;       // 18
    uint64_t unk20;
    Entry* pEntries;        // 28
};



template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }
};

class BGSAnimationSubGraphDataSingleton {
public:
    void ForEachDataOfRace(uint32_t auiRaceFormID, IRaceSubGraphDataFunctor& arFunctor) const;

    uint64_t unk00;
    BSTHashMap<uint32_t, uint32_t> RaceToSubGraphDataIndexMap;   // 08
    BSTArray<RaceSubGraphData> RaceSubGraphDataA;                // 38
    mutable BSReadWriteLock DataLock;                            // 50
};

// src: PC_PDB_2019 0x140030c80
void BGSAnimationSubGraphDataSingleton::ForEachDataOfRace(uint32_t auiRaceFormID, IRaceSubGraphDataFunctor& arFunctor) const {
    BSAutoReadLock lock(&DataLock);
    uint32_t uiIndex;
    if (RaceToSubGraphDataIndexMap.GetAt(auiRaceFormID, uiIndex) && uiIndex < RaceSubGraphDataA.size)
        RaceSubGraphDataA[uiIndex].ForEachData(arFunctor);
}
}   // namespace ns_BGSAnimationSubGraphDataSingleton_ForEachDataOfRace

// @f4 0x140030d50  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:363
namespace ns_BGSAnimationSubGraphDataSingleton_ForEachDataOfRace_2 {
template<class T> struct BSAutoReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};
namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned int, unsigned int); }
template<class T, class A = BSTArrayHeapAllocator> class BSTArray : public A, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
};
class SmallRaceArrayAllocator {
    std::aligned_storage<16,8>::type ExtendedBuffer;
};
class RaceSubGraphData {
public:
    SubGraphDataArray SubGraphDataArrayA[10];
    BSTArray<unsigned int,SmallRaceArrayAllocator> OwnedRaceA;
    unsigned char ucUseCount;
};
struct RaceFunctorClosure { IRaceSubGraphDataFunctor* functor; };
// src: PC_PDB_2019 RaceSubGraphData::ForEachSubGraphData, specialized for this callback.
extern "C" void RaceSubGraphData_ForEachSubGraphData_lambda_2b465da3(const RaceSubGraphData*, unsigned int, const RaceFunctorClosure*);
struct RaceIndexEntry {
    unsigned int key, value;
    RaceIndexEntry* pNext;
};
class RaceMapTraits {};
class RaceScatterTraits {};
class RaceHashPolicy {};
class RaceScatterAllocator {};
class RaceScatterKernel : public RaceScatterTraits, public RaceHashPolicy {
public:
    unsigned int uiSize, uiFree, uiLastFree;
    RaceIndexEntry* pTerminator;
};
class RaceScatterTable : public RaceScatterKernel, public RaceScatterAllocator {
public:
    RaceIndexEntry* pTable;
};
class RaceIndexMap : public RaceMapTraits, public RaceScatterTable {
    const RaceIndexEntry* GetEntry(const unsigned int& key) const {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        RaceIndexEntry* result = 0;
        if (pTable) {
            RaceIndexEntry* entry = pTable + (hash & (uiSize - 1));
            if (entry && entry->pNext) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return result;
    }

public:
    bool GetAt(const unsigned int& key, unsigned int& index) const {
        const RaceIndexEntry* entry = GetEntry(key);
        const bool found = entry != 0;
        if (found) index = entry->value;
        return found;
    }
};
class SingletonStorage { unsigned __int64 singletonState; };
class BGSAnimationSubGraphDataSingleton : public SingletonStorage {
public:
    RaceIndexMap RaceToSubGraphDataIndexMap;
    BSTArray<RaceSubGraphData> RaceSubGraphDataA;
    mutable BSReadWriteLock DataLock;
    void ForEachDataOfRace(unsigned int aRaceFormID, unsigned int aAddedRaceFilterID,
        IRaceSubGraphDataFunctor& arFunctor) const;
};

// src: PC_PDB_2019 0x140030d50
void BGSAnimationSubGraphDataSingleton::ForEachDataOfRace(unsigned int aRaceFormID,
    unsigned int aAddedRaceFilterID, IRaceSubGraphDataFunctor& arFunctor) const {
    BSAutoLock<BSReadWriteLock,BSAutoReadLockPolicy> guard(DataLock);
    unsigned int index;
    if (RaceToSubGraphDataIndexMap.GetAt(aRaceFormID, index) && index < RaceSubGraphDataA.size) {
        RaceFunctorClosure callback = { &arFunctor };
        RaceSubGraphData_ForEachSubGraphData_lambda_2b465da3(&RaceSubGraphDataA[index], aAddedRaceFilterID, &callback);
    }
}
}   // namespace ns_BGSAnimationSubGraphDataSingleton_ForEachDataOfRace_2

// @f4 0x140030e20  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:376
namespace ns_BGSAnimationSubGraphDataSingleton_ForEachDataOfRace_Role {
struct Slot {
    uint32_t key;
    uint32_t index;
    Slot* next;
};

struct BGSAnimationSubGraphDataSingleton {
    uint8_t unk00[0x14];
    uint32_t RaceToSubGraphDataIndexMap_uiSize;
    uint8_t unk18[8];
    Slot* RaceToSubGraphDataIndexMap_pTerminator;
    uint8_t unk28[8];
    Slot* RaceToSubGraphDataIndexMap_pTable;
    uint8_t* RaceSubGraphDataA_pBuffer;
    uint8_t unk40[8];
    uint32_t RaceSubGraphDataA_iSize;
    uint8_t unk4c[4];
    uint8_t lock[8];
    void ForEachDataOfRace(uint32_t key, uint32_t* values, bool flag, void* extra);
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
void BSTArray_ForEach_SubGraphData(void* ptr, void* extra);

static inline bool Find(BGSAnimationSubGraphDataSingleton* table, uint32_t key, uint32_t* index)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);

    Slot* found = 0;
    if (table->RaceToSubGraphDataIndexMap_pTable) {
        Slot* slot = &table->RaceToSubGraphDataIndexMap_pTable[hash & (table->RaceToSubGraphDataIndexMap_uiSize - 1)];
        if (slot && slot->next) {
            do {
                if (slot->key == key) {
                    found = slot;
                    break;
                }
                slot = slot->next;
                if (!slot)
                    break;
            } while (slot != table->RaceToSubGraphDataIndexMap_pTerminator);
        }
    }

    bool any = found != 0;
    if (any)
        *index = found->index;
    return any;
}

struct ReadGuard {
    void* lock;
    explicit ReadGuard(void* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~ReadGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

void BGSAnimationSubGraphDataSingleton::ForEachDataOfRace(uint32_t auiRaceFormID, uint32_t* areRole, bool abFirst, void* arFunctor)
{
    ReadGuard guard(lock);
    uint32_t index;
    if (Find(this, auiRaceFormID, &index)) {
        if (index < RaceSubGraphDataA_iSize) {
            uint32_t v = *areRole;
            uint64_t selector = (uint64_t)(v + v) | (uint64_t)abFirst;
            uint8_t* ptr = RaceSubGraphDataA_pBuffer + (selector * 48 + (uint64_t)index * 512);
            BSTArray_ForEach_SubGraphData(ptr, arFunctor);
        }
    }
}
}   // namespace ns_BGSAnimationSubGraphDataSingleton_ForEachDataOfRace_Role

// @f4 0x140030f00  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:387
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSAnimationSubGraphDataSingleton_GetOrCreateSubGraphIndex {
#define BSTARRAY_SPECIAL_MEMBERS

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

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

    Entry* GetNewEntry(Entry* table);

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1400345a0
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

        Entry* fresh = GetNewEntry(table);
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

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    T& operator[](uint32_t i) { return static_cast<T*>(this->data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(this->data)[i]; }

    template <class U>
    uint32_t Add(const U& value)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (index != 0xffffffff)
            ConstructItems(index, 1, value);
        return index;
    }

private:
    template <class U>
    void ConstructItems(uint32_t index, uint32_t count, U value);
};

template <class T, int Capacity>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<Capacity * sizeof(T)> > {
public:
    uint32_t QAllocSize() const { return *reinterpret_cast<const uint32_t*>(this->ExtendedBuffer) & 0x7fffffff; }
    T* QBuffer()
    {
        if (*reinterpret_cast<const uint32_t*>(this->ExtendedBuffer) & 0x80000000)
            return reinterpret_cast<T*>(this->ExtendedBuffer + 8);
        return *reinterpret_cast<T**>(this->ExtendedBuffer + 8);
    }
    const T* QBuffer() const
    {
        if (*reinterpret_cast<const uint32_t*>(this->ExtendedBuffer) & 0x80000000)
            return reinterpret_cast<const T*>(this->ExtendedBuffer + 8);
        return *reinterpret_cast<T* const*>(this->ExtendedBuffer + 8);
    }
    T& operator[](uint32_t i) { return QBuffer()[i]; }
    const T& operator[](uint32_t i) const { return QBuffer()[i]; }

    void Add(const T& item)
    {
        uint32_t index = this->AddUninitialized(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<Capacity * sizeof(T)> >(this), QAllocSize(), sizeof(T));
        if (index != 0xffffffff)
            new (QBuffer() + index) T(item);
    }
};

class RaceSubGraphData {
public:
    uint8_t SubGraphDataArrayA[0x1e0];
    BSTSmallArray<unsigned int, 2> OwnedRaceA;
    uint8_t ucUseCount;
};



class BGSAnimationSubGraphDataSingleton : public BSTSingletonSDM<BGSAnimationSubGraphDataSingleton, BSTSingletonSDMOpStaticBuffer> {
public:
    unsigned int GetOrCreateSubGraphIndex(unsigned int auiRaceFormID, bool abShouldAddToMap);

    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> RaceToSubGraphDataIndexMap;
    BSTArray<RaceSubGraphData, BSTArrayHeapAllocator> RaceSubGraphDataA;
    BSReadWriteLock DataLock;
};

// src: PC_PDB_2019 0x140030f00
unsigned int BGSAnimationSubGraphDataSingleton::GetOrCreateSubGraphIndex(unsigned int auiRaceFormID, bool abShouldAddToMap)
{
    unsigned int uiindex = 0xffffffff;
    if (!RaceToSubGraphDataIndexMap.GetAt(auiRaceFormID, uiindex)) {
        uint32_t count = RaceSubGraphDataA.size;
        for (uint32_t i = 0; i < count && uiindex == 0xffffffff; ++i) {
            BSTSmallArray<unsigned int, 2>& owned = RaceSubGraphDataA[i].OwnedRaceA;
            unsigned int owner = owned.size ? owned[0] : 0xffffffff;
            uiindex = (owner == auiRaceFormID) ? i : 0xffffffff;
        }
        for (uint32_t i = 0; i < count && uiindex == 0xffffffff; ++i) {
            uiindex = (RaceSubGraphDataA[i].ucUseCount > 0) ? 0xffffffff : i;
        }
        if (uiindex == 0xffffffff) {
            uiindex = RaceSubGraphDataA.Add(auiRaceFormID);
        } else {
            RaceSubGraphData* data = &RaceSubGraphDataA[uiindex];
            if (data->OwnedRaceA.size == 0)
                data->OwnedRaceA.Add(auiRaceFormID);
        }

        if (abShouldAddToMap) {
            RaceSubGraphData* data = &RaceSubGraphDataA[uiindex];
            ++data->ucUseCount;
            RaceToSubGraphDataIndexMap.SetAt(auiRaceFormID, uiindex);
        }
    }
    return uiindex >= RaceSubGraphDataA.size ? 0xffffffff : uiindex;
}
}   // namespace ns_BGSAnimationSubGraphDataSingleton_GetOrCreateSubGraphIndex
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140031d60  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:598
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_RaceSubGraphData_InitializeData {
#define BSTARRAY_SPECIAL_MEMBERS

// src: reasoned - one entry of a race's animation sub-graph list
struct SubGraphNode
{
    char pad_00[0x18];
    unsigned int startIndex;
    char pad_1c[0x54];
};

// src: reasoned - the nodes and their sorted index table
struct SubGraphData
{
    BSTArray<SubGraphNode, BSTArrayHeapAllocator> nodes;
    BSTArray<unsigned int, BSTArrayHeapAllocator> nodeIndices;
};

class RaceSubGraphData
{
public:
    SubGraphData SubGraphDataArrayA[10];
    char pad_1e0[0x20];

    void InitializeData();
};

extern "C"
{
    unsigned int ArrayPartitionRecursive_SubGraphData(BSTArray<SubGraphNode, BSTArrayHeapAllocator>& nodes, bool& descending,
        unsigned int first, unsigned int last);
    void ArrayQuickSortRecursive_SubGraphData(BSTArray<SubGraphNode, BSTArrayHeapAllocator>& nodes, bool& descending,
        unsigned int first, unsigned int last);
}

// src: PC_PDB_2019 0x140031d60
void RaceSubGraphData::InitializeData()
{
    for (SubGraphData* graph = SubGraphDataArrayA; graph != SubGraphDataArrayA + 10; ++graph)
    {
        unsigned int count = graph->nodes.size;
        struct SortOrder { bool descending; } order = {};
        if (count > 1)
        {
            unsigned int last = --count;
            if (last != 0)
            {
                unsigned int pivot = ArrayPartitionRecursive_SubGraphData(graph->nodes, order.descending, 0, last);
                if (pivot != 0)
                    ArrayQuickSortRecursive_SubGraphData(graph->nodes, order.descending, 0, pivot - 1);
                if (pivot < graph->nodes.size - 1)
                    ArrayQuickSortRecursive_SubGraphData(graph->nodes, order.descending, pivot + 1, last);
            }
        }

        if (graph->nodes.size != 0)
        {
            unsigned int startIndex = static_cast<SubGraphNode*>(graph->nodes.data)[0].startIndex;
            if (graph->nodeIndices.data != 0)
            {
                graph->nodeIndices.Deallocate();
                graph->nodeIndices.size = 0;
            }
            unsigned int capacity = graph->nodeIndices.capacity;
            unsigned int indexCount = startIndex + 1;
            unsigned int newCapacity = indexCount + graph->nodeIndices.size;
            if (graph->nodeIndices.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&graph->nodeIndices),
                capacity, newCapacity, sizeof(unsigned int)))
            {
                unsigned int* index = static_cast<unsigned int*>(graph->nodeIndices.data) + graph->nodeIndices.size;
                if (indexCount != 0)
                {
                    for (__int64 i = indexCount; i != 0; --i)
                    {
                        if (index != 0)
                            *index = 0xFFFFFFFF;
                        ++index;
                    }
                }
                graph->nodeIndices.size += indexCount;
            }
            for (unsigned int j = 0; j < graph->nodes.size; ++j)
            {
                if (indexCount == 0)
                    break;
                unsigned int start = static_cast<SubGraphNode*>(graph->nodes.data)[j].startIndex;
                if (start < indexCount)
                {
                    for (unsigned int k = start; k < indexCount; ++k)
                        static_cast<unsigned int*>(graph->nodeIndices.data)[k] = j;
                    indexCount = start;
                }
            }
        }
    }
}
}   // namespace ns_RaceSubGraphData_InitializeData
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140031f30  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:639
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_RaceSubGraphData_GetBestMatch {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS

class BGSKeyword : public TESForm {
  public:
    bool IsAnimationKeyword() const { return (static_cast<unsigned char>(sInGameFormFlags) & 1) != 0; }
};
class BGSAnimationSubGraphDataSingleton {
  public:
    enum Role : unsigned;
};
typedef BGSAnimationSubGraphDataSingleton::Role Role;
template <class T, class A, unsigned N> class BSTObjectArena;
typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> PathArena;

enum VisitAction { Stop, Continue };
struct FilterKeywords {
    VisitAction operator()(const BGSKeyword* keyword, bool& remove) const {
        remove = !keyword->IsAnimationKeyword();
        return Continue;
    }
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
  public:
    explicit BSScrapArray(unsigned count) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
        InitialReserve(allocator, count, sizeof(T));
    }
    ~BSScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    struct IteratorBase {
        ~IteratorBase() {}
    };
    struct Iterator : IteratorBase {
        T* item;
        explicit Iterator(T* p) : item(p) {}
        Iterator(const Iterator& rhs) : item(rhs.item) {}
        Iterator& operator=(const Iterator& rhs) {
            if (this != &rhs)
                item = rhs.item;
            return *this;
        }
        bool operator==(const Iterator& other) const { return item == other.item; }
        bool operator!=(const Iterator& other) const { return !(*this == other); }
        T& operator*() const { return *item; }
        void operator++() { ++item; }
    };
    Iterator GetIterator(unsigned index) { return Iterator(empty() ? 0 : buffer() + index); }
    T* buffer() { return static_cast<T*>(QBuffer()); }
    unsigned GetSize() const { return size; }
    bool empty() const { return GetSize() == 0; }
    Iterator begin() {
        T* p = buffer();
        if (empty())
            p = 0;
        return Iterator(p);
    }
    Iterator end() { return GetIterator(size); }
    void RemoveSwap(unsigned index) {
        unsigned count = 1;
        unsigned avail = size - index - count;
        if (avail < count)
            count = avail;
        MoveItems(data, index, size - count, count, sizeof(T));
        --size;
    }
    Iterator RemoveSwap(Iterator pos) {
        unsigned index = static_cast<unsigned>(pos.item - buffer());
        RemoveSwap(index);
        return GetIterator(index);
    }
    template <class F> __forceinline void ConditionalRemove(const F& visit) {
        VisitAction action = Continue;
        Iterator it = begin();
        while (it != end() && action == Continue) {
            bool remove;
            action = visit(*it, remove);
            if (remove)
                it = RemoveSwap(it);
            else
                ++it;
        }
    }
    T& operator[](int i) { return buffer()[i]; }
    int Find(const T& item) {
        int index = -1;
        for (unsigned i = 0; i < GetSize() && index == -1; ++i) {
            if ((*this)[i] == item)
                index = i;
        }
        return index;
    }
    bool Contains(const T& item) { return Find(item) != -1; }
};

typedef BSScrapArray<const BGSKeyword*> ActorKeywords;
typedef BSScrapArray<const IKeywordFormBase*> Targets;
// Slot two takes the output array and a zero flag. Its shared declaration lacks both parameters.
struct KeywordFormVTable {
    void* destroy;
    void* hasKeyword;
    void (*CollectKeywords)(const IKeywordFormBase*, ActorKeywords&, bool);
};

struct SmallKeywordArray : BSTArray<const BGSKeyword*, BSTSmallArrayHeapAllocator<8>> {
    struct Storage {
        unsigned capacity : 31;
        unsigned local : 1;
        union {
            const BGSKeyword** heap;
            const BGSKeyword* buffer[1];
        };
    };
    const Storage& GetStorage() const { return *reinterpret_cast<const Storage*>(ExtendedBuffer); }
    const BGSKeyword* const* buffer() const {
        const Storage& storage = GetStorage();
        return storage.local ? storage.buffer : storage.heap;
    }
    const BGSKeyword* const& operator[](unsigned index) const { return buffer()[index]; }
};
typedef BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>> AnimationPaths;
struct SubGraphData {
    SubgraphIdentifier Identifier;
    SmallKeywordArray ActorKeywordA;
    SmallKeywordArray TargetKeywordA;
    AnimationPaths AnimationPathA;
    Role eRole;
    BSFixedString GraphName;
    unsigned uiRank;
    unsigned uiOrder;
    unsigned short OwnedRaceIndex;
    bool bFirst;

    int GetTargetKeywordCount() const { return static_cast<int>(TargetKeywordA.size); }
};
struct SubGraphDataArray : BSTArray<SubGraphData, BSTArrayHeapAllocator> {
    BSTArray<unsigned, BSTArrayHeapAllocator> ActorKeywordCountStartIndexA;
    const SubGraphData* buffer() const { return static_cast<const SubGraphData*>(data); }
    const SubGraphData& operator[](unsigned i) const { return buffer()[i]; }
};
// The call passes the target collection first and the small keyword array second.n
extern bool SubGraphDataUtils_GetAllKeywordsMatch(const Targets& targets, const SmallKeywordArray& keywords);
extern bool BSTArray_AppendTo_BSFixedString_8_32(const AnimationPaths* self, PathArena& arDestObjectArena);

class RaceSubGraphData {
  public:
    SubGraphDataArray SubGraphDataArrayA[10];
    BSTArray<unsigned, BSTSmallArrayHeapAllocator<8>> OwnedRaceA;
    unsigned char ucUseCount;

    bool GetBestMatch(const Role& areRole, const IKeywordFormBase& arActor, const Targets& arTargetA,
                      bool abFirst, SubgraphIdentifier& arIdentifier, BSFixedString& arGraphName,
                      PathArena& arAnimationPathA) const;
};

// src: PC_PDB_2019 0x140031f30
bool RaceSubGraphData::GetBestMatch(const Role& areRole, const IKeywordFormBase& arActor,
                                    const Targets& arTargetA, bool abFirst, SubgraphIdentifier& arIdentifier,
                                    BSFixedString& arGraphName, PathArena& arAnimationPathA) const {
    unsigned best = -1;
    unsigned rank = -1;
    unsigned actorCount = 0;
    int targetCount = -1;
    unsigned roleOffset = areRole * 2;
    unsigned graphIndex = roleOffset | static_cast<unsigned>(abFirst);
    const SubGraphDataArray& graphs = SubGraphDataArrayA[graphIndex];
    ActorKeywords actorkeywordA(32);
    const KeywordFormVTable* methods = *reinterpret_cast<const KeywordFormVTable* const*>(&arActor);
    methods->CollectKeywords(&arActor, actorkeywordA, false);
    actorkeywordA.ConditionalRemove(FilterKeywords());

    const BSTArray<unsigned, BSTArrayHeapAllocator>& starts = graphs.ActorKeywordCountStartIndexA;
    unsigned start = actorkeywordA.GetSize() < starts.size
                         ? static_cast<unsigned*>(starts.data)[actorkeywordA.GetSize()]
                         : 0;
    bool done = false;
    for (unsigned i = start; i < graphs.size && !done; ++i) {
        const SubGraphData& graph = graphs[i];
        const unsigned& actors = graph.ActorKeywordA.size;
        if (actors >= actorCount && (actors != actorCount || (graph.GetTargetKeywordCount() >= targetCount &&
                                                              (graph.GetTargetKeywordCount() != targetCount ||
                                                               rank > graph.uiRank)))) {
            bool match = actorkeywordA.GetSize() >= graph.ActorKeywordA.size;
            for (unsigned j = 0; j < graph.ActorKeywordA.size && match; ++j)
                match = actorkeywordA.Contains(graph.ActorKeywordA[j]);
            if (match && SubGraphDataUtils_GetAllKeywordsMatch(arTargetA, graph.TargetKeywordA)) {
                best = i;
                actorCount = graph.ActorKeywordA.size;
                targetCount = graph.GetTargetKeywordCount();
                rank = graph.uiRank;
            }
        } else {
            done = true;
        }
    }
    bool result;
    if (best != -1) {
        result = true;
        arIdentifier = graphs[best].Identifier;
        arGraphName = graphs[best].GraphName;
        BSTArray_AppendTo_BSFixedString_8_32(&graphs[best].AnimationPathA, arAnimationPathA);
    } else {
        result = false;
    }
    return result;
}
}   // namespace ns_RaceSubGraphData_GetBestMatch
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140032230  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:734
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_RaceSubGraphData_HasSubGraphData {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

struct MatchCollection;
struct MatchInput {
    uint8_t pad[0x50];
};

bool FUN_0(const MatchCollection* apColl, const MatchInput* apInput);

struct FilterItem {
    uint8_t pad00[0x18];
    uint8_t flags;
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual void HasKeyword();
    virtual void GetItems(void* apOutArray, bool aFlag);
};

struct SmallItemArray {
    uint8_t pad00[0x08];
    uint32_t capacity;
    uint32_t pad0C;
    union {
        FilterItem** pHeap;
        FilterItem* aLocal[1];
    };
    uint32_t size;

    FilterItem* const* Data() const {
        return (capacity & 0x80000000U) ? aLocal : pHeap;
    }
};

struct BucketEntry {
    SmallItemArray requiredItems;
    MatchInput matchInput;
};

struct SubGraphDataArray {
    BucketEntry* pBuffer;
    uint32_t iAllocSize;
    uint32_t pad0C;
    uint32_t iSize;
    uint32_t pad14;
    uint32_t* ActorKeywordCountStartIndexA_pBuffer;
    uint32_t ActorKeywordCountStartIndexA_iAllocSize;
    uint32_t pad24;
    uint32_t ActorKeywordCountStartIndexA_iSize;
    uint32_t pad2C;
};

struct RaceSubGraphData {
    SubGraphDataArray buckets[1];
    bool HasSubGraphData(const uint32_t* apIndex, IKeywordFormBase* apProvider, const MatchCollection* apMatchColl, bool aFlag) const;
};

template <typename T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ScrapArray(uint32_t aReserve) {
        if (aReserve) {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
            InitialReserve(functor, aReserve, sizeof(T));
        }
    }

    ~ScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }

    struct Iterator {
        T* p;
        Iterator(T* aP) : p(aP) {}
        ~Iterator() {}
        bool operator!=(const Iterator& aOther) const { return p != aOther.p; }
        T& operator*() const { return *p; }
        Iterator& operator++() { ++p; return *this; }
    };

    __forceinline Iterator Begin() {
        T* p = static_cast<T*>(data);
        return Iterator((size == 0) ? 0 : p);
    }

    __forceinline Iterator End() {
        if (size == 0) {
            return Iterator(0);
        }
        return Iterator(static_cast<T*>(data) + size);
    }

    __forceinline Iterator RemoveFast(Iterator aIt) {
        T* buf = static_cast<T*>(data);
        uint32_t idx = static_cast<uint32_t>(aIt.p - buf);
        uint32_t rem = size - idx - 1;
        uint32_t moveCount = (rem < 1U) ? rem : 1U;
        MoveItems(buf, idx, size - moveCount, moveCount, sizeof(T));
        --size;
        return Iterator((size == 0) ? 0 : (static_cast<T*>(data) + idx));
    }

    __forceinline int32_t Find(const T& aVal) const {
        int32_t foundIdx = -1;
        uint32_t k = 0;
        if (size != 0) {
            T* p = static_cast<T*>(data);
            for (; k < size && foundIdx == -1; ++k, ++p) {
                if (*p == aVal) {
                    foundIdx = static_cast<int32_t>(k);
                }
            }
        }
        return foundIdx;
    }
};

bool RaceSubGraphData::HasSubGraphData(

    const uint32_t* areRole,
    IKeywordFormBase* arActor,
    const MatchCollection* arTargetA,
    bool abFirst) const
{
    bool found = false;
    ScrapArray<FilterItem*> actorkeywordA(32);
    arActor->GetItems(&actorkeywordA, false);

    ScrapArray<FilterItem*>::Iterator it = actorkeywordA.Begin();
    while (!found && it != actorkeywordA.End()) {
        if (static_cast<uint8_t>(~(*it)->flags) & 1) {
            it = actorkeywordA.RemoveFast(it);
        } else {
            ++it;
        }
    }

    uint32_t bucketIdx = ((*areRole) << 1) | static_cast<uint32_t>(abFirst);
    const SubGraphDataArray& bucket = buckets[bucketIdx];

    uint32_t startIdx = (actorkeywordA.size < bucket.ActorKeywordCountStartIndexA_iSize) ? bucket.ActorKeywordCountStartIndexA_pBuffer[actorkeywordA.size] : 0;
    for (uint32_t i = startIdx; i < bucket.iSize && !found; ++i) {
        const BucketEntry& entry = bucket.pBuffer[i];
        bool match = (actorkeywordA.size >= entry.requiredItems.size);
        uint32_t j = 0;
        if (entry.requiredItems.size != 0) {
            size_t off = 0;
            for (; j < entry.requiredItems.size && match; ++j, off += sizeof(FilterItem*)) {
                match = (actorkeywordA.Find(*reinterpret_cast<FilterItem* const*>(reinterpret_cast<const char*>(entry.requiredItems.Data()) + off)) != -1);
            }
        }
        if (match && FUN_0(arTargetA, &entry.matchInput)) {
            found = true;
        } else {
            found = false;
        }
    }

    return found;
}
}   // namespace ns_RaceSubGraphData_HasSubGraphData
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140032cc0  bscore/BSTArray.inl:140
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_ctor_BSTObjectArenaScrapAlloc {




// Objects kept in pages of PageSize.  src: PC_PDB_2019 BSTObjectArena<BSFixedString,BSTObjectArenaScrapAlloc,32>
template <class T, class Allocator, uint32_t PageSize>
class BSTObjectArena : public Allocator {
public:
    // src: PC_PDB_2019 BSTObjectArena<...>::Page
    struct Page {
        char cBuffer[PageSize * sizeof(T)];
        Page* pNext;
    };

    // A position in the arena: the item and its page.
    class const_iterator {
    public:
        const_iterator(char* apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}

        const T& operator*() const { return *reinterpret_cast<const T*>(pPos); }
        const_iterator& operator++()
        {
            char* pEnd = pPage->cBuffer + PageSize * sizeof(T);
            pPos += sizeof(T);
            if (pPos >= pEnd) {
                pPage = pPage->pNext;
                if (pPage) {
                    pPos = pPage->cBuffer;
                }
            }
            return *this;
        }
        bool operator!=(const const_iterator& other) const { return pPos != other.pPos; }

        char* pPos;
        Page* pPage;
    };

    const_iterator end() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->cBuffer + PageSize * sizeof(T)) {
            Page* pNext = pCurr->pNext;
            if (pNext) {
                pPos = pNext->cBuffer;
            }
        }
        return const_iterator(pPos, nullptr);
    }
    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? pCurrHeadPos : nullptr, pHead);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// src: f4decomp_symbols.json (BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve)
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8> >.  src: PC_PDB_2019 0x140032cc0
class Unknown_Array {
public:

    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(BSFixedString));
    }

    // Builds the array from the strings of an arena.
    Unknown_Array* BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_ctor_BSTObjectArenaScrapAlloc(const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& aCopy);

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        uint8_t local[8];
    };
    BSTArrayBase base;
};

Unknown_Array* Unknown_Array::BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_ctor_BSTObjectArenaScrapAlloc(const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& aCopy)
{
    allocator.capacityAndFlag = 0x80000000;
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.Size);
    for (BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::const_iterator it = aCopy.begin(), last = aCopy.end(); it != last; ++it) {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(BSFixedString));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            BSFixedString* pData;
            if (allocator.capacityAndFlag & 0x80000000) {
                pData = reinterpret_cast<BSFixedString*>(&local);
            } else {
                pData = static_cast<BSFixedString*>(heap);
            }
            new (&pData[index]) BSFixedString(*it);
        }
    }
    return this;
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_ctor_BSTObjectArenaScrapAlloc

// @f4 0x140032f90  bscore/BSTArray.inl:219
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_AppendTo_BGSKeyword {
// src: PC_PDB_2019 0x140032f90
#define BSTARRAY_SPECIAL_MEMBERS

class BGSKeyword;

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    __forceinline void* QBuffer() { return (uiCapacity & 0x80000000) ? local : pHeap; }
    __forceinline const void* QBuffer() const
    {
        if (uiCapacity & 0x80000000)
            return local;
        else
            return pHeap;
    }

    __forceinline unsigned int QAllocSize() const { return uiCapacity & 0x7fffffff; }

    unsigned int uiCapacity;
    union {
        void* pHeap;
        char local[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    __forceinline T* data() { return static_cast<T*>(this->QBuffer()); }
    __forceinline const T* data() const { return static_cast<const T*>(this->QBuffer()); }

    template <class U, class A>
    bool AppendTo(BSTArray<U, A>& arDestArray) const;

    __forceinline bool Reserve(unsigned int auiCount)
    {
        if (this->QAllocSize() < auiCount)
            return SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), auiCount, sizeof(T));
        return true;
    }

    __forceinline unsigned int Grow()
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return AddUninitialized(kFunctor, this->QAllocSize(), sizeof(T));
    }

    __forceinline T* QData() const { if (this->Allocator::data) return this->Allocator::data; return 0; }
    __forceinline void Add(const T& arValue)
    {
        unsigned int uiIndex = Grow();
        if (uiIndex != 0xffffffff)
            new (data() + uiIndex) T(arValue);
    }

    __forceinline const T* begin() const
    {
        if (!size)
            return 0;
        return const_cast<BSTArray*>(this)->data();
    }
    __forceinline const T* end() const
    {
        if (!size)
            return 0;
        return data() + size;
    }
};

template <class T, class Allocator>
template <class U, class A>
bool BSTArray<T, Allocator>::AppendTo(BSTArray<U, A>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.Reserve(size + arDestArray.size)) {
        bResult = true;
        for (BSTArrayConstIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray.Add(*it);
    }
    return bResult;
}

template bool BSTArray<const BGSKeyword*, BSTSmallArrayHeapAllocator<8> >::AppendTo<const BGSKeyword*, BSTSmallArrayHeapAllocator<8> >(
    BSTArray<const BGSKeyword*, BSTSmallArrayHeapAllocator<8> >&) const;
}   // namespace ns_BSTArray_AppendTo_BGSKeyword
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1400330c0  bscore/BSTArray.inl:238
namespace ns_BSTArray_AppendTo_BSFixedString_8_32 {
// src: PC_PDB_2019 0x1400330c0



template <class T, class Alloc, int N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        Page() : pNext(0) {}

        char data[N * sizeof(T)];
        Page* pNext;
    };

    __forceinline Page* AllocatePage()
    {
        Page* pMem = pAvail;
        if (pMem)
            pAvail = pMem->pNext;
        else
            pMem = static_cast<Page*>(this->Allocate(sizeof(Page)));
        Page* pPage = new (pMem) Page;
        if (pPage) {
            *ppTail = pPage;
            ppTail = &pPage->pNext;
        }
        return pPage;
    }

    __forceinline void Add(const T& arValue)
    {
        if (!pCurr || pCurrAddPos == pCurr->data + sizeof(pCurr->data)) {
            Page* pPage = AllocatePage();
            pCurr = pPage;
            pCurrAddPos = reinterpret_cast<char*>(pPage);
            if (!pCurrHeadPos)
                pCurrHeadPos = reinterpret_cast<char*>(pPage);
        }
        char* pPos = pCurrAddPos;
        ++uiSize;
        pCurrAddPos = pPos + sizeof(T);
        new (pPos) T(arValue);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int uiSize;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    __forceinline void* QBuffer() { return (uiCapacity & 0x80000000) ? local : pHeap; }
    __forceinline const void* QBuffer() const
    {
        if (uiCapacity & 0x80000000)
            return local;
        else
            return pHeap;
    }

    unsigned int uiCapacity;
    union {
        void* pHeap;
        char local[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    __forceinline T* data() { return static_cast<T*>(this->QBuffer()); }
    __forceinline const T* data() const { return static_cast<const T*>(this->QBuffer()); }

    template <class U, class Alloc, int N>
    bool AppendTo(BSTObjectArena<U, Alloc, N>& arDestObjectArena) const;

    __forceinline const T* begin() const
    {
        if (!size)
            return 0;
        return const_cast<BSTArray*>(this)->data();
    }
    __forceinline const T* end() const
    {
        if (!size)
            return 0;
        return data() + size;
    }
};

template <class T, class Allocator>
template <class U, class Alloc, int N>
bool BSTArray<T, Allocator>::AppendTo(BSTObjectArena<U, Alloc, N>& arDestObjectArena) const
{
    for (BSTArrayConstIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
        arDestObjectArena.Add(*it);
    return true;
}

template bool BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8> >::AppendTo<BSFixedString, BSTObjectArenaScrapAlloc, 32>(
    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>&) const;
}   // namespace ns_BSTArray_AppendTo_BSFixedString_8_32

// @f4 0x1400332a0  bscore/BSTArray.inl:219
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_AppendTo_BSFixedString_BSTSmallArrayHeapAllocator_8_BSScrapArrayAllocator {
// src: PC_PDB_2019 0x1400332a0
#define BSTARRAY_SPECIAL_MEMBERS


template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    __forceinline void* QBuffer() { return (uiCapacity & 0x80000000) ? local : pHeap; }
    __forceinline const void* QBuffer() const
    {
        if (uiCapacity & 0x80000000)
            return local;
        else
            return pHeap;
    }

    unsigned int uiCapacity;
    union {
        void* pHeap;
        char local[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    __forceinline T* data() { return static_cast<T*>(this->QBuffer()); }
    __forceinline const T* data() const { return static_cast<const T*>(this->QBuffer()); }

    template <class U, class A>
    bool AppendTo(BSTArray<U, A>& arDestArray) const;

    __forceinline bool Reserve(unsigned int auiCount)
    {
        if (this->capacity < auiCount)
            return SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, auiCount, sizeof(T));
        return true;
    }

    __forceinline unsigned int Grow()
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return AddUninitialized(kFunctor, this->capacity, sizeof(T));
    }

    __forceinline T* QData() const { if (this->Allocator::data) return this->Allocator::data; return 0; }
    __forceinline void Add(const T& arValue)
    {
        unsigned int uiIndex = Grow();
        if (uiIndex != 0xffffffff)
            new (static_cast<T*>(this->Allocator::data) + uiIndex) T(arValue);
    }

    __forceinline const T* begin() const
    {
        if (!size)
            return 0;
        return const_cast<BSTArray*>(this)->data();
    }
    __forceinline const T* end() const
    {
        if (!size)
            return 0;
        return data() + size;
    }
};

template <class T, class Allocator>
template <class U, class A>
bool BSTArray<T, Allocator>::AppendTo(BSTArray<U, A>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.Reserve(size + arDestArray.size)) {
        bResult = true;
        for (BSTArrayConstIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray.Add(*it);
    }
    return bResult;
}

template bool BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8> >::AppendTo<BSFixedString, BSScrapArrayAllocator>(
    BSTArray<BSFixedString, BSScrapArrayAllocator>&) const;
}   // namespace ns_BSTArray_AppendTo_BSFixedString_BSTSmallArrayHeapAllocator_8_BSScrapArrayAllocator
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1400339b0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_4a7cacd2 {
struct Item { uint8_t pad00[0x18]; uint8_t flags; };
struct Ctx {
    int operator()(Item* const& e, bool& remove) const {
        uint8_t inv = static_cast<uint8_t>(~(e->flags));
        remove = ((inv & 1) != 0);
        return 1;
    }
};

struct ScrapAlloc {
    void* scrapHeap;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
};
struct Array : public ScrapAlloc, public BSTArrayBase {
    Item** Data() const { return static_cast<Item**>(data); }

    struct Iter {
        Item** ptr;
        Iter(Item** p) : ptr(p) {}
        ~Iter() {}
        bool operator!=(const Iter& o) const { return ptr != o.ptr; }
    };

    Iter begin() const { return Iter(size == 0 ? 0 : Data()); }
    Iter end() const { return Iter(size == 0 ? 0 : Data() + size); }

    void ForEachRemovable(Ctx& ctx, bool fastRemove);
};

// Iterates scrap array entries and removes items whose active flag bit is clear.
// src: PC_PDB_2019 0x1400339b0
void Array::ForEachRemovable(Ctx& aFunctor, bool abRemoveFast) {
    Iter it = begin();
    int res = 1;
    while (it != end() && res == 1) {
        bool remove = false;
        res = aFunctor(*it.ptr, remove);
        if (remove) {
            uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
            if (abRemoveFast) {
                uint32_t count = 1;
                uint32_t remain = size - idx - 1;
                if (remain < count) {
                    count = remain;
                }
                MoveItems(data, idx, size - count, count, sizeof(Item*));
                it.ptr = (--size == 0) ? 0 : (Data() + idx);
            } else {
                if (size == 1) {
                    if (data) {
                        size = 0;
                        it.ptr = 0;
                        continue;
                    }
                } else {
                    MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Item*));
                    --size;
                }
                it.ptr = (size == 0) ? 0 : (Data() + idx);
            }
        } else {
            ++it.ptr;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_4a7cacd2

// @f4 0x140033b00  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_cc347b25 {
struct Item { uint8_t pad00[0x18]; uint8_t flags; };
struct Ctx {
    int operator()(Item* const& e, bool& remove) const {
        uint8_t inv = static_cast<uint8_t>(~(e->flags));
        remove = ((inv & 1) != 0);
        return 1;
    }
};

struct ScrapAlloc {
    void* scrapHeap;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
};
struct Array : public ScrapAlloc, public BSTArrayBase {
    Item** Data() const { return static_cast<Item**>(data); }

    struct Iter {
        Item** ptr;
        Iter(Item** p) : ptr(p) {}
        ~Iter() {}
        bool operator!=(const Iter& o) const { return ptr != o.ptr; }
    };

    Iter begin() const { return Iter(size == 0 ? 0 : Data()); }
    Iter end() const { return Iter(size == 0 ? 0 : Data() + size); }

    void ForEachRemovable(Ctx& ctx, bool fastRemove);
};

// Iterates scrap array entries and removes items whose active flag bit is clear.
// src: PC_PDB_2019 0x140033b00
void Array::ForEachRemovable(Ctx& aFunctor, bool abRemoveFast) {
    Iter it = begin();
    int res = 1;
    while (it != end() && res == 1) {
        bool remove = false;
        res = aFunctor(*it.ptr, remove);
        if (remove) {
            uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
            if (abRemoveFast) {
                uint32_t count = 1;
                uint32_t remain = size - idx - 1;
                if (remain < count) {
                    count = remain;
                }
                MoveItems(data, idx, size - count, count, sizeof(Item*));
                it.ptr = (--size == 0) ? 0 : (Data() + idx);
            } else {
                if (size == 1) {
                    if (data) {
                        size = 0;
                        it.ptr = 0;
                        continue;
                    }
                } else {
                    MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Item*));
                    --size;
                }
                it.ptr = (size == 0) ? 0 : (Data() + idx);
            }
        } else {
            ++it.ptr;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_cc347b25
