// Functions of game/script/BGSGameScriptFragmentSystem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"

// @f4 0x1412d4b40  game/script/BGSGameScriptFragmentSystem.cpp:25
namespace ns_GameScript_FragmentSystem_SetQuestFragment {
extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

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
    ~BSTSmartPointer()
    {
        if (pPtr)
            Manager::Release(pPtr);
    }
    BSTSmartPointer(T* object) : pPtr(object)
    {
        if (pPtr)
            Manager::Acquire(pPtr);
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

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* pData;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

extern char BSTScatterTableKernel_deadbeef_Fragment[];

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

// @f4-second-body 0x1412da370
// @f4-second-body 0x1412daa00
// @f4-second-body 0x1412da850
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

    BSTScatterTableBase() : BSTScatterTableKernel<Traits>(reinterpret_cast<typename Kernel::Entry*>(BSTScatterTableKernel_deadbeef_Fragment)) { this->entries = 0; }
    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        unsigned int hash = crc;
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

public:
    template <class F>
    void Destroy(F& destroy) { KillTable(destroy, true); }
private:
    template <class F>
    void KillTable(F& destroy, bool release);
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    __forceinline void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

namespace GameScript {
class FragmentSystem {
public:
    class Fragment;
    class QuestStageFragments;
    class QuestFragments;

    void SetQuestFragment(unsigned int auiQuestFormID, unsigned int auiStageID, unsigned int auiItemID, const BSFixedString& asObjectName, const BSFixedString& asFunctionName);

private:
    void GetOrCreateQuestFragments(unsigned int auiQuestFormID, BSTSmartPointer<QuestFragments>& aspFragments);

    BSTHashMap<unsigned int, BSTSmartPointer<QuestFragments>, BSTDefaultScatterTable> kQuestFragments;
    BSSpinLock kQuestFragmentSpinLock;
};
}

void BSTScatterTableKernel_NoOpFunctor_Fragment(const unsigned int& key, const BSTSmartPointer<GameScript::FragmentSystem::Fragment>& value);
void BSTScatterTableKernel_NoOpFunctor_QuestStageFragments(const unsigned int& key, const BSTSmartPointer<GameScript::FragmentSystem::QuestStageFragments>& value);

class GameScript::FragmentSystem::Fragment : public BSIntrusiveRefCounted {
public:
    Fragment(const BSFixedString& asObjectName, const BSFixedString& asFunctionName) : sObjectName(asObjectName), sFunctionName(asFunctionName) {}

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    BSFixedString sObjectName;
    BSFixedString sFunctionName;
};

class GameScript::FragmentSystem::QuestStageFragments : public BSIntrusiveRefCounted {
public:
    QuestStageFragments() {}
    ~QuestStageFragments() { kFragments.table.Destroy(BSTScatterTableKernel_NoOpFunctor_Fragment); }

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    BSTHashMap<unsigned int, BSTSmartPointer<Fragment>, BSTDefaultScatterTable> kFragments;
};

class GameScript::FragmentSystem::QuestFragments : public BSIntrusiveRefCounted {
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    ~QuestFragments() { kStageFragments.table.Destroy(BSTScatterTableKernel_NoOpFunctor_QuestStageFragments); }

    BSTHashMap<unsigned int, BSTSmartPointer<QuestStageFragments>, BSTDefaultScatterTable> kStageFragments;
};

// @f4-second-body 0x1412d8830
inline void GameScript::FragmentSystem::GetOrCreateQuestFragments(unsigned int auiQuestFormID, BSTSmartPointer<QuestFragments>& aspFragments)
{
    if (!kQuestFragments.GetAt(auiQuestFormID, aspFragments) || !aspFragments) {
        AutoMemContext context(0x16);
        aspFragments = new QuestFragments;
        kQuestFragments.SetAt(auiQuestFormID, aspFragments);
    }
}

// src: PC_PDB_2019 0x1412d4b40
void GameScript::FragmentSystem::SetQuestFragment(unsigned int auiQuestFormID, unsigned int auiStageID, unsigned int auiItemID, const BSFixedString& asObjectName, const BSFixedString& asFunctionName)
{
    AutoMemContext context(0x16);
    BSAutoLock<BSSpinLock> lock(kQuestFragmentSpinLock);
    BSTSmartPointer<QuestFragments> kquest;
    GetOrCreateQuestFragments(auiQuestFormID, kquest);
    BSTSmartPointer<QuestStageFragments> kstage;
    if (!kquest->kStageFragments.GetAt(auiStageID, kstage) || !kstage) {
        kstage = new QuestStageFragments;
        kquest->kStageFragments.SetAt(auiStageID, kstage);
    }
    BSTSmartPointer<Fragment> kfragment(new Fragment(asObjectName, asFunctionName));
    kstage->kFragments.SetAt(auiItemID, kfragment);
}
}   // namespace ns_GameScript_FragmentSystem_SetQuestFragment

// @f4 0x1412d5280  game/script/BGSGameScriptFragmentSystem.cpp:71
namespace ns_GameScript_FragmentSystem_SetTopicInfoBeginFragment {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& a_other);
    ~BSFixedString();
    const char* data;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer()
    {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            delete ptr;
        }
    }
    const BSTSmartPointer& operator=(T* a_ptr);
    T* operator->() const { return ptr; }

    T* ptr;
};

extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

namespace GameScript {

class FragmentSystem {
public:
    class Fragment {
    public:
        Fragment(const BSFixedString& a_objectName, const BSFixedString& a_functionName)
            : refCount(0), objectName(a_objectName), functionName(a_functionName) {}
        static void* operator new(size_t a_size) throw() { return MemoryManager::Instance().Allocate(a_size, 0, false); }
        static void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

        volatile long refCount;                                                 // +0x00
        BSFixedString objectName;                                               // +0x08
        BSFixedString functionName;                                             // +0x10
    };

    class BeginEndFragments {
    public:
        ~BeginEndFragments();
        static void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

        volatile long refCount;                                                 // +0x00
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> begin;      // +0x08
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> end;        // +0x10
    };

    void SetTopicInfoBeginFragment(uint32_t auiTopicInfoFormID, const BSFixedString& asObjectName,
                                   const BSFixedString& asFunctionName);

private:
    // Q14: noalias stands in for what the game's compiler saw (the body is in the same file: it fills the pointer and
    // keeps no address of it), so the pointer stays in a register across the later calls, as in the game.
    __declspec(noalias) void GetOrCreateTopicInfoFragments(uint32_t auiTopicInfoFormID,
                                       BSTSmartPointer<BeginEndFragments, BSTSmartPointerIntrusiveRefCount>& arFragments);

    uint8_t unk00[0x68];
    BSSpinLock dataLock;                                                        // +0x68
};

// src: PC_PDB_2019 0x1412d5280
// Sets the script fragment run when a topic info begins: under the system's lock, with the thread's memory context set
// to 0x16 meanwhile, the topic info's fragment pair is found or made and its begin fragment replaced.
void FragmentSystem::SetTopicInfoBeginFragment(uint32_t auiTopicInfoFormID, const BSFixedString& asObjectName,
                                               const BSFixedString& asFunctionName)
{
    MemoryContextScope context(0x16);
    BSAutoLock<BSSpinLock> guard(dataLock);
    BSTSmartPointer<BeginEndFragments, BSTSmartPointerIntrusiveRefCount> pfragments;
    GetOrCreateTopicInfoFragments(auiTopicInfoFormID, pfragments);
    pfragments->begin = new Fragment(asObjectName, asFunctionName);
}

}  // namespace GameScript
}   // namespace ns_GameScript_FragmentSystem_SetTopicInfoBeginFragment

// @f4 0x1412d53f0  game/script/BGSGameScriptFragmentSystem.cpp:84
namespace ns_GameScript_FragmentSystem_SetTopicInfoEndFragment {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& a_other);
    ~BSFixedString();
    const char* data;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer()
    {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            delete ptr;
        }
    }
    const BSTSmartPointer& operator=(T* a_ptr);
    T* operator->() const { return ptr; }

    T* ptr;
};

extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

namespace GameScript {

class FragmentSystem {
public:
    class Fragment {
    public:
        Fragment(const BSFixedString& a_objectName, const BSFixedString& a_functionName)
            : refCount(0), objectName(a_objectName), functionName(a_functionName) {}
        static void* operator new(size_t a_size) throw() { return MemoryManager::Instance().Allocate(a_size, 0, false); }
        static void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

        volatile long refCount;                                                 // +0x00
        BSFixedString objectName;                                               // +0x08
        BSFixedString functionName;                                             // +0x10
    };

    class BeginEndFragments {
    public:
        ~BeginEndFragments();
        static void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

        volatile long refCount;                                                 // +0x00
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> begin;      // +0x08
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> end;        // +0x10
    };

    void SetTopicInfoEndFragment(uint32_t auiTopicInfoFormID, const BSFixedString& asObjectName,
                                   const BSFixedString& asFunctionName);

private:
    // Q14: noalias stands in for what the game's compiler saw (the body is in the same file: it fills the pointer and
    // keeps no address of it), so the pointer stays in a register across the later calls, as in the game.
    __declspec(noalias) void GetOrCreateTopicInfoFragments(uint32_t auiTopicInfoFormID,
                                       BSTSmartPointer<BeginEndFragments, BSTSmartPointerIntrusiveRefCount>& arFragments);

    uint8_t unk00[0x68];
    BSSpinLock dataLock;                                                        // +0x68
};

// src: PC_PDB_2019 0x1412d53f0
// Sets the script fragment run when a topic info ends: under the system's lock, with the thread's memory context set
// to 0x16 meanwhile, the topic info's fragment set is found or made and its end fragment replaced.
void FragmentSystem::SetTopicInfoEndFragment(uint32_t auiTopicInfoFormID, const BSFixedString& asObjectName,
                                               const BSFixedString& asFunctionName)
{
    MemoryContextScope context(0x16);
    BSAutoLock<BSSpinLock> guard(dataLock);
    BSTSmartPointer<BeginEndFragments, BSTSmartPointerIntrusiveRefCount> pfragments;
    GetOrCreateTopicInfoFragments(auiTopicInfoFormID, pfragments);
    pfragments->end = new Fragment(asObjectName, asFunctionName);
}

}  // namespace GameScript
}   // namespace ns_GameScript_FragmentSystem_SetTopicInfoEndFragment

// @f4 0x1412d5560  game/script/BGSGameScriptFragmentSystem.cpp:98
namespace ns_GameScript_FragmentSystem_GetTopicInfoBeginFragment {
namespace BSStringPool { struct Entry; }

class BSFixedString;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
void atexit_BSFixedString_QEmptyString_empty();

class BSFixedString
{
public:
    BSFixedString(const char*);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);

    static const BSFixedString& QEmptyString()
    {
        if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            new (&BSFixedString_QEmptyString_empty) BSFixedString("");
            atexit(atexit_BSFixedString_QEmptyString_empty);
        }
        return BSFixedString_QEmptyString_empty;
    }

    BSStringPool::Entry* pData;
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned int, unsigned int); }

struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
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
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager::Release(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            pPtr = object;
            if (object)
                RefManager::Acquire(object);
            if (previous)
                RefManager::Release(previous);
        }
        return *this;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template <class K, class V>
struct BSTScatterTableDefaultKVStorage
{
    K Key;
    V Value;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
struct BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    const entry_type* GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey) const
    {
        const entry_type* pFound = 0;
        if (apTable) {
            const entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class V>
    bool GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, V& arValue) const
    {
        const entry_type* pEntry = GetAt(apTable, auiHashValue, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

protected:
    bool GetAtImpl(const key_type& arKey, value_type& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        return this->GetAt(pTable, uiHash, arKey, arValue);
    }

    entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
public:
    typedef typename Traits::table_type table_type;

    bool GetAt(const typename table_type::key_type& arKey, typename table_type::value_type& arValue) const
    {
        return this->GetAtImpl(arKey, arValue);
    }
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

namespace GameScript
{
class FragmentSystem
{
public:
    bool GetTopicInfoBeginFragment(unsigned int auiTopicInfoFormID, BSFixedString& arsObjectName,
                                 BSFixedString& arsFunctionName) const;

    class QuestFragments;

    class Fragment : public BSIntrusiveRefCounted
    {
    public:
        const BSFixedString& QObjectName() const { return sObjectName; }
        const BSFixedString& QFunctionName() const { return sFunctionName; }
        BSFixedString sObjectName;
        BSFixedString sFunctionName;
    };

    class BeginEndFragments : public BSIntrusiveRefCounted
    {
    public:
        ~BeginEndFragments();

        static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }

        BSTSmartPointer<Fragment> spFragment0;
        BSTSmartPointer<Fragment> spFragment1;
    };

private:
    BSTHashMap<unsigned int, BSTSmartPointer<QuestFragments>, BSTDefaultScatterTable> kQuestFragments;
    BSSpinLock kQuestFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<BeginEndFragments>, BSTDefaultScatterTable> kTopicInfoFragments;
    mutable BSSpinLock kTopicInfoFragmentSpinLock;
};
}

// src: PC_PDB_2019 0x1412d5560
bool GameScript::FragmentSystem::GetTopicInfoBeginFragment(unsigned int auiTopicInfoFormID, BSFixedString& arsObjectName,
                                             BSFixedString& arsFunctionName) const
{
    BSAutoLock<BSSpinLock> lock(kTopicInfoFragmentSpinLock);
    BSTSmartPointer<BeginEndFragments> fragments;
    bool found = kTopicInfoFragments.GetAt(auiTopicInfoFormID, fragments) && fragments && fragments->spFragment0;
    arsObjectName = found ? fragments->spFragment0->sObjectName : BSFixedString::QEmptyString();
    arsFunctionName = found ? fragments->spFragment0->sFunctionName : BSFixedString::QEmptyString();
    return found;
}
}   // namespace ns_GameScript_FragmentSystem_GetTopicInfoBeginFragment

// @f4 0x1412d5730  game/script/BGSGameScriptFragmentSystem.cpp:115
namespace ns_GameScript_FragmentSystem_GetTopicInfoEndFragment {
namespace BSStringPool { struct Entry; }

class BSFixedString;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
void atexit_BSFixedString_QEmptyString_empty();

class BSFixedString
{
public:
    BSFixedString(const char*);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);

    static const BSFixedString& QEmptyString()
    {
        if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            new (&BSFixedString_QEmptyString_empty) BSFixedString("");
            atexit(atexit_BSFixedString_QEmptyString_empty);
        }
        return BSFixedString_QEmptyString_empty;
    }

    BSStringPool::Entry* pData;
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned int, unsigned int); }

struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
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
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager::Release(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            pPtr = object;
            if (object)
                RefManager::Acquire(object);
            if (previous)
                RefManager::Release(previous);
        }
        return *this;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template <class K, class V>
struct BSTScatterTableDefaultKVStorage
{
    K Key;
    V Value;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
struct BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    const entry_type* GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey) const
    {
        const entry_type* pFound = 0;
        if (apTable) {
            const entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class V>
    bool GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, V& arValue) const
    {
        const entry_type* pEntry = GetAt(apTable, auiHashValue, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

protected:
    bool GetAtImpl(const key_type& arKey, value_type& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        return this->GetAt(pTable, uiHash, arKey, arValue);
    }

    entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
public:
    typedef typename Traits::table_type table_type;

    bool GetAt(const typename table_type::key_type& arKey, typename table_type::value_type& arValue) const
    {
        return this->GetAtImpl(arKey, arValue);
    }
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

namespace GameScript
{
class FragmentSystem
{
public:
    bool GetTopicInfoEndFragment(unsigned int auiTopicInfoFormID, BSFixedString& arsObjectName,
                                 BSFixedString& arsFunctionName) const;

    class QuestFragments;

    class Fragment : public BSIntrusiveRefCounted
    {
    public:
        const BSFixedString& QObjectName() const { return sObjectName; }
        const BSFixedString& QFunctionName() const { return sFunctionName; }
        BSFixedString sObjectName;
        BSFixedString sFunctionName;
    };

    class BeginEndFragments : public BSIntrusiveRefCounted
    {
    public:
        ~BeginEndFragments();
        static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
        bool HasEnd() const { return spEndFragment.pPtr != 0; }
        const BSFixedString& EndObjectName() const { return spEndFragment->sObjectName; }
        const BSFixedString& EndFunctionName() const { return spEndFragment->sFunctionName; }
        BSTSmartPointer<Fragment> spBeginFragment;
        BSTSmartPointer<Fragment> spEndFragment;
    };

private:
    BSTHashMap<unsigned int, BSTSmartPointer<QuestFragments>, BSTDefaultScatterTable> kQuestFragments;
    BSSpinLock kQuestFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<BeginEndFragments>, BSTDefaultScatterTable> kTopicInfoFragments;
    mutable BSSpinLock kTopicInfoFragmentSpinLock;
};
}

// src: PC_PDB_2019 0x1412d5730
bool GameScript::FragmentSystem::GetTopicInfoEndFragment(unsigned int auiTopicInfoFormID, BSFixedString& arsObjectName,
                                             BSFixedString& arsFunctionName) const
{
    BSAutoLock<BSSpinLock> lock(kTopicInfoFragmentSpinLock);
    BSTSmartPointer<BeginEndFragments> fragments;
    bool found = kTopicInfoFragments.GetAt(auiTopicInfoFormID, fragments) && fragments && fragments->spEndFragment;
    arsObjectName = found ? fragments->spEndFragment->sObjectName : BSFixedString::QEmptyString();
    arsFunctionName = found ? fragments->spEndFragment->sFunctionName : BSFixedString::QEmptyString();
    return found;
}
}   // namespace ns_GameScript_FragmentSystem_GetTopicInfoEndFragment

// @f4 0x1412d5900  game/script/BGSGameScriptFragmentSystem.cpp:131
namespace ns_GameScript_FragmentSystem_SetSceneBeginFragment {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& a_other);
    ~BSFixedString();
    const char* data;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer()
    {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            delete ptr;
        }
    }
    const BSTSmartPointer& operator=(T* a_ptr);
    T* operator->() const { return ptr; }

    T* ptr;
};

extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

namespace GameScript {

class FragmentSystem {
public:
    class Fragment {
    public:
        Fragment(const BSFixedString& a_objectName, const BSFixedString& a_functionName)
            : refCount(0), objectName(a_objectName), functionName(a_functionName) {}
        static void* operator new(size_t a_size) throw() { return MemoryManager::Instance().Allocate(a_size, 0, false); }
        static void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

        volatile long refCount;                                                 // +0x00
        BSFixedString objectName;                                               // +0x08
        BSFixedString functionName;                                             // +0x10
    };

    class SceneFragments {
    public:
        ~SceneFragments();
        static void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

        volatile long refCount;                                                 // +0x00
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> begin;      // +0x08
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> end;        // +0x10
    };

    void SetSceneBeginFragment(uint32_t auiSceneFormID, const BSFixedString& asObjectName,
                                   const BSFixedString& asFunctionName);

private:
    // Q14: noalias stands in for what the game's compiler saw (the body is in the same file: it fills the pointer and
    // keeps no address of it), so the pointer stays in a register across the later calls, as in the game.
    __declspec(noalias) void GetOrCreateSceneFragments(uint32_t auiSceneFormID,
                                       BSTSmartPointer<SceneFragments, BSTSmartPointerIntrusiveRefCount>& arFragments);

    uint8_t unk00[0xa0];
    BSSpinLock dataLock;                                                        // +0xa0
};

// src: PC_PDB_2019 0x1412d5900
// Sets the script fragment run when a scene begins: under the system's lock, with the thread's memory context set
// to 0x16 meanwhile, the scene's fragment set is found or made and its begin fragment replaced.
void FragmentSystem::SetSceneBeginFragment(uint32_t auiSceneFormID, const BSFixedString& asObjectName,
                                               const BSFixedString& asFunctionName)
{
    MemoryContextScope context(0x16);
    BSAutoLock<BSSpinLock> guard(dataLock);
    BSTSmartPointer<SceneFragments, BSTSmartPointerIntrusiveRefCount> pfragments;
    GetOrCreateSceneFragments(auiSceneFormID, pfragments);
    pfragments->begin = new Fragment(asObjectName, asFunctionName);
}

}  // namespace GameScript
}   // namespace ns_GameScript_FragmentSystem_SetSceneBeginFragment

// @f4 0x1412d5a70  game/script/BGSGameScriptFragmentSystem.cpp:144
namespace ns_GameScript_FragmentSystem_SetSceneEndFragment {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& a_other);
    ~BSFixedString();
    const char* data;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer()
    {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            delete ptr;
        }
    }
    const BSTSmartPointer& operator=(T* a_ptr);
    T* operator->() const { return ptr; }

    T* ptr;
};

extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

namespace GameScript {

class FragmentSystem {
public:
    class Fragment {
    public:
        Fragment(const BSFixedString& a_objectName, const BSFixedString& a_functionName)
            : refCount(0), objectName(a_objectName), functionName(a_functionName) {}
        static void* operator new(size_t a_size) throw() { return MemoryManager::Instance().Allocate(a_size, 0, false); }
        static void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

        volatile long refCount;                                                 // +0x00
        BSFixedString objectName;                                               // +0x08
        BSFixedString functionName;                                             // +0x10
    };

    class SceneFragments {
    public:
        ~SceneFragments();
        static void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

        volatile long refCount;                                                 // +0x00
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> begin;      // +0x08
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> end;        // +0x10
    };

    void SetSceneEndFragment(uint32_t auiSceneFormID, const BSFixedString& asObjectName,
                                   const BSFixedString& asFunctionName);

private:
    // Q14: noalias stands in for what the game's compiler saw (the body is in the same file: it fills the pointer and
    // keeps no address of it), so the pointer stays in a register across the later calls, as in the game.
    __declspec(noalias) void GetOrCreateSceneFragments(uint32_t auiSceneFormID,
                                       BSTSmartPointer<SceneFragments, BSTSmartPointerIntrusiveRefCount>& arFragments);

    uint8_t unk00[0xa0];
    BSSpinLock dataLock;                                                        // +0xa0
};

// src: PC_PDB_2019 0x1412d5a70
// Sets the script fragment run when a scene ends: under the system's lock, with the thread's memory context set
// to 0x16 meanwhile, the scene's fragment set is found or made and its end fragment replaced.
void FragmentSystem::SetSceneEndFragment(uint32_t auiSceneFormID, const BSFixedString& asObjectName,
                                               const BSFixedString& asFunctionName)
{
    MemoryContextScope context(0x16);
    BSAutoLock<BSSpinLock> guard(dataLock);
    BSTSmartPointer<SceneFragments, BSTSmartPointerIntrusiveRefCount> pfragments;
    GetOrCreateSceneFragments(auiSceneFormID, pfragments);
    pfragments->end = new Fragment(asObjectName, asFunctionName);
}

}  // namespace GameScript
}   // namespace ns_GameScript_FragmentSystem_SetSceneEndFragment

// @f4 0x1412d5be0  game/script/BGSGameScriptFragmentSystem.cpp:159
namespace ns_GameScript_FragmentSystem_SetSceneActionFragment {
extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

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
    ~BSTSmartPointer()
    {
        if (pPtr)
            Manager::Release(pPtr);
    }
    BSTSmartPointer(T* object) : pPtr(object)
    {
        if (pPtr)
            Manager::Acquire(pPtr);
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
        BSTSmartPointer temp(object);
        if (pPtr != temp.pPtr) {
            T* previous = pPtr;
            pPtr = temp.pPtr;
            temp.pPtr = previous;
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

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* pData;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

extern char BSTScatterTableKernel_deadbeef_Fragment[];
extern char BSTScatterTableKernel_deadbeef_BeginEndFragments[];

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

// @f4-second-body 0x1412da370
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

    BSTScatterTableBase(void* marker) : BSTScatterTableKernel<Traits>(static_cast<typename Kernel::Entry*>(marker)) { this->entries = 0; }
    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        unsigned int hash = crc;
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    template <class F>
    void KillTable(F& destroy, bool release);
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    __forceinline void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    BSTHashMap(void* marker) : table(marker) {}

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

namespace GameScript {
class FragmentSystem {
public:
    class Fragment;
    class BeginEndFragments;
    class SceneFragments;

    void SetSceneActionFragment(unsigned int auiSceneFormID, unsigned int auiActionID, const BSFixedString& asObjectName, const BSFixedString& asFunctionName);

private:
    void GetOrCreateSceneFragments(unsigned int auiSceneFormID, BSTSmartPointer<SceneFragments>& aspFragments);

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
    BSTHashMap<unsigned int, BSTSmartPointer<SceneFragments>, BSTDefaultScatterTable> kSceneFragments;
    BSSpinLock kSceneFragmentSpinLock;
};
}


class GameScript::FragmentSystem::Fragment : public BSIntrusiveRefCounted {
public:
    Fragment(const BSFixedString& asObjectName, const BSFixedString& asFunctionName) : sObjectName(asObjectName), sFunctionName(asFunctionName) {}

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    BSFixedString sObjectName;
    BSFixedString sFunctionName;
};

class GameScript::FragmentSystem::SceneFragments : public BSIntrusiveRefCounted {
public:
    SceneFragments() : kFragments(BSTScatterTableKernel_deadbeef_Fragment), kPhaseFragments(BSTScatterTableKernel_deadbeef_BeginEndFragments) {}
    ~SceneFragments();

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    BSTSmartPointer<Fragment> spBeginFragment;
    BSTSmartPointer<Fragment> spEndFragment;
    BSTHashMap<unsigned int, BSTSmartPointer<Fragment>, BSTDefaultScatterTable> kFragments;
    BSTHashMap<unsigned int, BSTSmartPointer<BeginEndFragments>, BSTDefaultScatterTable> kPhaseFragments;
};

// @f4-second-body 0x1412d8b70
inline void GameScript::FragmentSystem::GetOrCreateSceneFragments(unsigned int auiSceneFormID, BSTSmartPointer<SceneFragments>& aspFragments)
{
    if (!kSceneFragments.GetAt(auiSceneFormID, aspFragments) || !aspFragments) {
        AutoMemContext context(0x16);
        aspFragments = new SceneFragments;
        kSceneFragments.SetAt(auiSceneFormID, aspFragments);
    }
}

// src: PC_PDB_2019 0x1412d5be0
void GameScript::FragmentSystem::SetSceneActionFragment(unsigned int auiSceneFormID, unsigned int auiActionID, const BSFixedString& asObjectName, const BSFixedString& asFunctionName)
{
    AutoMemContext context(0x16);
    BSAutoLock<BSSpinLock> lock(kSceneFragmentSpinLock);
    BSTSmartPointer<SceneFragments> pfragments;
    GetOrCreateSceneFragments(auiSceneFormID, pfragments);
    pfragments->kFragments.SetAt(auiActionID, BSTSmartPointer<Fragment>(new Fragment(asObjectName, asFunctionName)));
}
}   // namespace ns_GameScript_FragmentSystem_SetSceneActionFragment

// @f4 0x1412d5e40  game/script/BGSGameScriptFragmentSystem.cpp:174
namespace ns_GameScript_FragmentSystem_SetScenePhaseBeginFragment {
extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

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
    ~BSTSmartPointer()
    {
        if (pPtr)
            Manager::Release(pPtr);
    }
    BSTSmartPointer(T* object) : pPtr(object)
    {
        if (pPtr)
            Manager::Acquire(pPtr);
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& other)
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
    const BSTSmartPointer& operator=(T* object)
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

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* pData;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

extern char BSTScatterTableKernel_deadbeef_Fragment[];
extern char BSTScatterTableKernel_deadbeef_BeginEndFragments[];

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

// @f4-second-body 0x1412da000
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

    BSTScatterTableBase(void* marker) : BSTScatterTableKernel<Traits>(static_cast<typename Kernel::Entry*>(marker)) { this->entries = 0; }
    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        unsigned int hash = crc;
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    template <class F>
    void KillTable(F& destroy, bool release);
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    __forceinline void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    BSTHashMap(void* marker) : table(marker) {}

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

namespace GameScript {
class FragmentSystem {
public:
    class Fragment;
    class BeginEndFragments;
    class SceneFragments;

    void SetScenePhaseBeginFragment(unsigned int auiSceneFormID, unsigned int auiPhaseIndex, const BSFixedString& asObjectName, const BSFixedString& asFunctionName);

private:
    void GetOrCreateSceneFragments(unsigned int auiSceneFormID, BSTSmartPointer<SceneFragments>& aspFragments);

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
    BSTHashMap<unsigned int, BSTSmartPointer<SceneFragments>, BSTDefaultScatterTable> kSceneFragments;
    BSSpinLock kSceneFragmentSpinLock;
};
}

void BSTScatterTableKernel_NoOpFunctor_Fragment(const unsigned int& key, const BSTSmartPointer<GameScript::FragmentSystem::Fragment>& value);

class GameScript::FragmentSystem::Fragment : public BSIntrusiveRefCounted {
public:
    Fragment(const BSFixedString& asObjectName, const BSFixedString& asFunctionName) : sObjectName(asObjectName), sFunctionName(asFunctionName) {}

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    BSFixedString sObjectName;
    BSFixedString sFunctionName;
};

class GameScript::FragmentSystem::BeginEndFragments : public BSIntrusiveRefCounted {
public:
    ~BeginEndFragments();

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    BSTSmartPointer<Fragment> spBeginFragment;
    BSTSmartPointer<Fragment> spEndFragment;
};

class GameScript::FragmentSystem::SceneFragments : public BSIntrusiveRefCounted {
public:
    SceneFragments() : kFragments(BSTScatterTableKernel_deadbeef_Fragment), kPhaseFragments(BSTScatterTableKernel_deadbeef_BeginEndFragments) {}
    ~SceneFragments();

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    BSTSmartPointer<Fragment> spBeginFragment;
    BSTSmartPointer<Fragment> spEndFragment;
    BSTHashMap<unsigned int, BSTSmartPointer<Fragment>, BSTDefaultScatterTable> kFragments;
    BSTHashMap<unsigned int, BSTSmartPointer<BeginEndFragments>, BSTDefaultScatterTable> kPhaseFragments;
};

// @f4-second-body 0x1412d8b70
inline void GameScript::FragmentSystem::GetOrCreateSceneFragments(unsigned int auiSceneFormID, BSTSmartPointer<SceneFragments>& aspFragments)
{
    if (!kSceneFragments.GetAt(auiSceneFormID, aspFragments) || !aspFragments) {
        AutoMemContext context(0x16);
        aspFragments = new SceneFragments;
        kSceneFragments.SetAt(auiSceneFormID, aspFragments);
    }
}

// src: PC_PDB_2019 0x1412d5e40
void GameScript::FragmentSystem::SetScenePhaseBeginFragment(unsigned int auiSceneFormID, unsigned int auiPhaseIndex, const BSFixedString& asObjectName, const BSFixedString& asFunctionName)
{
    AutoMemContext context(0x16);
    BSAutoLock<BSSpinLock> lock(kSceneFragmentSpinLock);
    BSTSmartPointer<SceneFragments> pfragments;
    GetOrCreateSceneFragments(auiSceneFormID, pfragments);
    BSTSmartPointer<BeginEndFragments> pbeginEndFragments;
    if (!pfragments->kPhaseFragments.GetAt(auiPhaseIndex, pbeginEndFragments) || !pbeginEndFragments) {
        pbeginEndFragments = new BeginEndFragments;
        pfragments->kPhaseFragments.SetAt(auiPhaseIndex, pbeginEndFragments);
    }
    pbeginEndFragments->spBeginFragment = new Fragment(asObjectName, asFunctionName);
}
}   // namespace ns_GameScript_FragmentSystem_SetScenePhaseBeginFragment

// @f4 0x1412d6160  game/script/BGSGameScriptFragmentSystem.cpp:195
namespace ns_GameScript_FragmentSystem_SetScenePhaseEndFragment {
class BSFixedString {
public:
  BSFixedString(const BSFixedString &);
  const char *text;
};
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern __declspec(thread) unsigned etMemContextS;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
extern void BSCRC32_GenerateCRC_2(unsigned &, unsigned, unsigned);
extern void BSTScatterTableBase_Rehash_BeginEndFragments(void *);
extern void *BSTSmartPointer_operator_assign_GameScript_FragmentSystem_Fragment_BGSGameScriptFragmentSystem_2(void *, void *);

inline MemoryManager *GetMemoryManager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
}

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  BSTSmartPointer(const BSTSmartPointer &rhs) : ptr(rhs.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refs);
  }
  ~BSTSmartPointer() {
    if (ptr && !_InterlockedDecrement(&ptr->refs)) {
      T *dead = ptr;
      dead->~T();
      MemoryManager_Deallocate(GetMemoryManager(), dead, false);
    }
  }
  BSTSmartPointer &operator=(const BSTSmartPointer &rhs) {
    if (ptr != rhs.ptr) {
      T *fresh = rhs.ptr;
      if (fresh)
        _InterlockedIncrement(&fresh->refs);
      T *old = ptr;
      if (old && !_InterlockedDecrement(&old->refs)) {
        old->~T();
        MemoryManager_Deallocate(GetMemoryManager(), old, false);
      }
      ptr = fresh;
    }
    return *this;
  }
  void reset(T *fresh) {
    T *old = ptr;
    if (fresh != old) {
      if (fresh)
        _InterlockedIncrement(&fresh->refs);
      ptr = fresh;
      if (old && !_InterlockedDecrement(&old->refs)) {
        old->~T();
        MemoryManager_Deallocate(GetMemoryManager(), old, false);
      }
    }
  }
};
template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class Storage> struct BSTScatterTableEntry {
  K key;
  V value;
  BSTScatterTableEntry *next;
  void create(const K &k, const V &v, BSTScatterTableEntry *link) {
    key = k;
    new (&value) V(v);
    next = link;
  }
};
template <class K, class V, class S, class H, class A, unsigned N>
struct BSTScatterTableTraits {
  typedef BSTScatterTableEntry<K, V, S> Entry;
  typedef K Key;
  typedef V Value;
};
extern void *BSTScatterTableKernel_GetNewEntry_BeginEndFragments(void *, void *);
template <class Traits> class BSTScatterTableKernel {
public:
  typedef typename Traits::Entry Entry;
  typedef typename Traits::Key Key;
  typedef typename Traits::Value Value;
  unsigned metadata, size, available, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  unsigned __int64 reserved;
  struct NoOpPreviousValueFunctor {};
  template <class Previous>
  bool SetAt(Entry *table, unsigned hash, const Key &key, const Value &v,
             Previous &) {
    if (!table)
      return false;
    Entry *bucket = table + (hash & (size - 1));
    if (!bucket->next) {
      bucket->create(key, v, sentinel);
      --available;
      return true;
    }
    for (Entry *entry = bucket; entry != sentinel; entry = entry->next) {
      if (entry->key == key) {
        entry->value.reset(v.ptr);
        return true;
      }
    }
    Entry *free = static_cast<Entry *>(BSTScatterTableKernel_GetNewEntry_BeginEndFragments(this, table));
    if (!free)
      return false;
    unsigned homeHash;
    BSCRC32_GenerateCRC_2(homeHash, bucket->key, 0);
    Entry *home = table + (homeHash & (size - 1));
    if (bucket == home) {
      free->create(key, v, bucket->next);
      bucket->next = free;
    } else {
      while (home->next != bucket)
        home = home->next;
      memcpy_s(free, sizeof(Entry), bucket, sizeof(Entry));
      home->next = free;
      bucket->create(key, v, sentinel);
    }
    return true;
  }
  const Entry *Find(const Entry *table, unsigned hash, const Key &key) const {
    const Entry *found = 0;
    if (table) {
      const Entry *e = table + (hash & (size - 1));
      if (e && e->next) {
        do {
          if (e->key == key) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return found;
  }
  bool GetAt(const Key &key, Value &out) const {
    unsigned hash;
    BSCRC32_GenerateCRC_2(hash, key, 0);
    const Entry *found = Find(entries, hash, key);
    const bool exists = found != 0;
    if (exists)
      out = found->value;
    return exists;
  }
};
namespace GameScript {
class FragmentSystem {
public:
  struct Fragment {
    long refs;
    BSFixedString objectName, functionName;
    Fragment(const BSFixedString &object, const BSFixedString &function)
        : refs(0), objectName(object), functionName(function) {}
    static void *operator new(size_t size) throw() {
      return MemoryManager_Allocate(GetMemoryManager(), size, 0, false);
    }
  };
  class BeginEndFragments {
  public:
    long refs;
    Fragment *begin, *end;
    BeginEndFragments() : refs(0), begin(0), end(0) {}
    ~BeginEndFragments();
    static void *operator new(size_t size) throw() {
      return MemoryManager_Allocate(GetMemoryManager(), size, 0, false);
    }
  };
  typedef BSTSmartPointer<BeginEndFragments> PhaseRef;
  typedef BSTScatterTableEntry<unsigned, PhaseRef,
                               BSTScatterTableDefaultKVStorage>
      PhaseEntry;
  typedef BSTScatterTableTraits<unsigned, PhaseRef,
                                BSTScatterTableDefaultKVStorage,
                                BSTScatterTableDefaultHashPolicy<unsigned>,
                                BSTScatterTableHeapAllocator<PhaseEntry>, 8>
      PhaseTraits;
  typedef BSTScatterTableKernel<PhaseTraits> PhaseMap;
  struct SceneFragments {
    long refs;
    char sceneData[76];
    PhaseMap phases;
    ~SceneFragments();
  };
  void SetScenePhaseEndFragment(unsigned, unsigned, const BSFixedString &,
                                const BSFixedString &);
  char kQuestFragments[48];
  BSSpinLock kQuestFragmentSpinLock;
  char kTopicInfoFragments[48];
  BSSpinLock kTopicInfoFragmentSpinLock;
  char kSceneFragments[48];
  BSSpinLock kSceneFragmentSpinLock;
};

extern void GameScript_FragmentSystem_GetOrCreateSceneFragments(void *, unsigned, void *);
struct FragmentMemoryContext {
  unsigned previous;
  FragmentMemoryContext() : previous(etMemContextS) { etMemContextS = 22; }
  ~FragmentMemoryContext() { etMemContextS = previous; }
};
// src: PC_PDB_2019 0x1412d6160
void FragmentSystem::SetScenePhaseEndFragment(
    unsigned auiSceneFormID, unsigned auiPhaseIndex,
    const BSFixedString &asObjectName, const BSFixedString &asFunctionName) {
  FragmentMemoryContext context;
  {
    BSAutoLock<BSSpinLock> guard(kSceneFragmentSpinLock);
    BSTSmartPointer<SceneFragments> pfragments;
    GameScript_FragmentSystem_GetOrCreateSceneFragments(this, auiSceneFormID, &pfragments);
    PhaseRef pbeginEndFragments;
    PhaseMap &phases = pfragments.ptr->phases;
    const bool found = phases.GetAt(auiPhaseIndex, pbeginEndFragments);
    if (!found || !pbeginEndFragments.ptr) {
      pbeginEndFragments.reset(new BeginEndFragments);
      unsigned insertHash;
      BSCRC32_GenerateCRC_2(insertHash, auiPhaseIndex, 0);
      const unsigned probe = insertHash;
      PhaseMap::NoOpPreviousValueFunctor previous;
      while (!phases.SetAt(phases.entries, probe, auiPhaseIndex,
                           pbeginEndFragments, previous))
        BSTScatterTableBase_Rehash_BeginEndFragments(&phases);
    }
    BSTSmartPointer_operator_assign_GameScript_FragmentSystem_Fragment_BGSGameScriptFragmentSystem_2(&pbeginEndFragments.ptr->end,
                  new Fragment(asObjectName, asFunctionName));
  }
}
} // namespace GameScript
}   // namespace ns_GameScript_FragmentSystem_SetScenePhaseEndFragment

// @f4 0x1412d6480  game/script/BGSGameScriptFragmentSystem.cpp:215
namespace ns_GameScript_FragmentSystem_GetSceneBeginFragment {
namespace BSStringPool { struct Entry; }

class BSFixedString;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
void atexit_BSFixedString_QEmptyString_empty();

class BSFixedString
{
public:
    BSFixedString(const char*);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);

    static const BSFixedString& QEmptyString()
    {
        if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            new (&BSFixedString_QEmptyString_empty) BSFixedString("");
            atexit(atexit_BSFixedString_QEmptyString_empty);
        }
        return BSFixedString_QEmptyString_empty;
    }

    BSStringPool::Entry* pData;
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned int, unsigned int); }

struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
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
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager::Release(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            pPtr = object;
            if (object)
                RefManager::Acquire(object);
            if (previous)
                RefManager::Release(previous);
        }
        return *this;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template <class K, class V>
struct BSTScatterTableDefaultKVStorage
{
    K Key;
    V Value;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
struct BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    const entry_type* GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey) const
    {
        const entry_type* pFound = 0;
        if (apTable) {
            const entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class V>
    bool GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, V& arValue) const
    {
        const entry_type* pEntry = GetAt(apTable, auiHashValue, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

protected:
    bool GetAtImpl(const key_type& arKey, value_type& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        return this->GetAt(pTable, uiHash, arKey, arValue);
    }

    entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
public:
    typedef typename Traits::table_type table_type;

    bool GetAt(const typename table_type::key_type& arKey, typename table_type::value_type& arValue) const
    {
        return this->GetAtImpl(arKey, arValue);
    }
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

namespace GameScript
{
class FragmentSystem
{
public:
    bool GetSceneBeginFragment(unsigned int auiSceneFormID, BSFixedString& arsObjectName,
                                 BSFixedString& arsFunctionName) const;

    class QuestFragments;
    class BeginEndFragments;

    class Fragment : public BSIntrusiveRefCounted
    {
    public:
        const BSFixedString& QObjectName() const { return sObjectName; }
        const BSFixedString& QFunctionName() const { return sFunctionName; }
        BSFixedString sObjectName;
        BSFixedString sFunctionName;
    };

    class SceneFragments : public BSIntrusiveRefCounted
    {
    public:
        ~SceneFragments();

        static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }

        BSTSmartPointer<Fragment> spFragment0;
        BSTSmartPointer<Fragment> spFragment1;
    };

private:
    BSTHashMap<unsigned int, BSTSmartPointer<QuestFragments>, BSTDefaultScatterTable> kQuestFragments;
    BSSpinLock kQuestFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<BeginEndFragments>, BSTDefaultScatterTable> kTopicInfoFragments;
    mutable BSSpinLock kTopicInfoFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<SceneFragments>, BSTDefaultScatterTable> kSceneFragments;
    mutable BSSpinLock kSceneFragmentSpinLock;
};
}

// src: PC_PDB_2019 0x1412d6480
bool GameScript::FragmentSystem::GetSceneBeginFragment(unsigned int auiSceneFormID, BSFixedString& arsObjectName,
                                             BSFixedString& arsFunctionName) const
{
    BSAutoLock<BSSpinLock> lock(kSceneFragmentSpinLock);
    BSTSmartPointer<SceneFragments> fragments;
    bool found = kSceneFragments.GetAt(auiSceneFormID, fragments) && fragments && fragments->spFragment0;
    arsObjectName = found ? fragments->spFragment0->sObjectName : BSFixedString::QEmptyString();
    arsFunctionName = found ? fragments->spFragment0->sFunctionName : BSFixedString::QEmptyString();
    return found;
}
}   // namespace ns_GameScript_FragmentSystem_GetSceneBeginFragment

// @f4 0x1412d6650  game/script/BGSGameScriptFragmentSystem.cpp:232
namespace ns_GameScript_FragmentSystem_GetSceneEndFragment {
namespace BSStringPool { struct Entry; }

class BSFixedString;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
void atexit_BSFixedString_QEmptyString_empty();

class BSFixedString
{
public:
    BSFixedString(const char*);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);

    static const BSFixedString& QEmptyString()
    {
        if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            new (&BSFixedString_QEmptyString_empty) BSFixedString("");
            atexit(atexit_BSFixedString_QEmptyString_empty);
        }
        return BSFixedString_QEmptyString_empty;
    }

    BSStringPool::Entry* pData;
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned int, unsigned int); }

struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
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
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager::Release(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            pPtr = object;
            if (object)
                RefManager::Acquire(object);
            if (previous)
                RefManager::Release(previous);
        }
        return *this;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template <class K, class V>
struct BSTScatterTableDefaultKVStorage
{
    K Key;
    V Value;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
struct BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    const entry_type* GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey) const
    {
        const entry_type* pFound = 0;
        if (apTable) {
            const entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class V>
    bool GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, V& arValue) const
    {
        const entry_type* pEntry = GetAt(apTable, auiHashValue, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

protected:
    bool GetAtImpl(const key_type& arKey, value_type& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        return this->GetAt(pTable, uiHash, arKey, arValue);
    }

    entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
public:
    typedef typename Traits::table_type table_type;

    bool GetAt(const typename table_type::key_type& arKey, typename table_type::value_type& arValue) const
    {
        return this->GetAtImpl(arKey, arValue);
    }
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

namespace GameScript
{
class FragmentSystem
{
public:
    bool GetSceneEndFragment(unsigned int auiSceneFormID, BSFixedString& arsObjectName,
                                 BSFixedString& arsFunctionName) const;

    class QuestFragments;
    class BeginEndFragments;

    class Fragment : public BSIntrusiveRefCounted
    {
    public:
        const BSFixedString& QObjectName() const { return sObjectName; }
        const BSFixedString& QFunctionName() const { return sFunctionName; }
        BSFixedString sObjectName;
        BSFixedString sFunctionName;
    };

    class SceneFragments : public BSIntrusiveRefCounted
    {
    public:
        ~SceneFragments();

        static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }

        BSTSmartPointer<Fragment> spFragment0;
        BSTSmartPointer<Fragment> spFragment1;
    };

private:
    BSTHashMap<unsigned int, BSTSmartPointer<QuestFragments>, BSTDefaultScatterTable> kQuestFragments;
    BSSpinLock kQuestFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<BeginEndFragments>, BSTDefaultScatterTable> kTopicInfoFragments;
    mutable BSSpinLock kTopicInfoFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<SceneFragments>, BSTDefaultScatterTable> kSceneFragments;
    mutable BSSpinLock kSceneFragmentSpinLock;
};
}

// src: PC_PDB_2019 0x1412d6650
bool GameScript::FragmentSystem::GetSceneEndFragment(unsigned int auiSceneFormID, BSFixedString& arsObjectName,
                                             BSFixedString& arsFunctionName) const
{
    BSAutoLock<BSSpinLock> lock(kSceneFragmentSpinLock);
    BSTSmartPointer<SceneFragments> fragments;
    bool found = kSceneFragments.GetAt(auiSceneFormID, fragments) && fragments && fragments->spFragment1;
    arsObjectName = found ? fragments->spFragment1->sObjectName : BSFixedString::QEmptyString();
    arsFunctionName = found ? fragments->spFragment1->sFunctionName : BSFixedString::QEmptyString();
    return found;
}
}   // namespace ns_GameScript_FragmentSystem_GetSceneEndFragment

// @f4 0x1412d6fd0  game/script/BGSGameScriptFragmentSystem.cpp:313
namespace ns_GameScript_FragmentSystem_SetPackageBeginFragment {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& a_other);
    ~BSFixedString();
    const char* data;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer()
    {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            delete ptr;
        }
    }
    const BSTSmartPointer& operator=(T* a_ptr);
    T* operator->() const { return ptr; }

    T* ptr;
};

extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

namespace GameScript {

class FragmentSystem {
public:
    class Fragment {
    public:
        Fragment(const BSFixedString& a_objectName, const BSFixedString& a_functionName)
            : refCount(0), objectName(a_objectName), functionName(a_functionName) {}
        static void* operator new(size_t a_size) throw() { return MemoryManager::Instance().Allocate(a_size, 0, false); }
        static void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

        volatile long refCount;                                                 // +0x00
        BSFixedString objectName;                                               // +0x08
        BSFixedString functionName;                                             // +0x10
    };

    class PackageFragments {
    public:
        ~PackageFragments();
        static void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

        volatile long refCount;                                                 // +0x00
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> begin;      // +0x08
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> end;        // +0x10
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> change;     // +0x18
    };

    void SetPackageBeginFragment(uint32_t auiPackageFormID, const BSFixedString& asObjectName,
                                   const BSFixedString& asFunctionName);

private:
    // Q14: noalias stands in for what the game's compiler saw (the body is in the same file: it fills the pointer and
    // keeps no address of it), so the pointer stays in a register across the later calls, as in the game.
    __declspec(noalias) void GetOrCreatePackageFragments(uint32_t auiPackageFormID,
                                       BSTSmartPointer<PackageFragments, BSTSmartPointerIntrusiveRefCount>& arFragments);

    uint8_t unk00[0xd8];
    BSSpinLock dataLock;                                                        // +0xd8
};

// src: PC_PDB_2019 0x1412d6fd0
// Sets the script fragment run when a package begins: under the system's lock, with the thread's memory context set
// to 0x16 meanwhile, the package's fragment set is found or made and its begin fragment replaced.
void FragmentSystem::SetPackageBeginFragment(uint32_t auiPackageFormID, const BSFixedString& asObjectName,
                                               const BSFixedString& asFunctionName)
{
    MemoryContextScope context(0x16);
    BSAutoLock<BSSpinLock> guard(dataLock);
    BSTSmartPointer<PackageFragments, BSTSmartPointerIntrusiveRefCount> pfragments;
    GetOrCreatePackageFragments(auiPackageFormID, pfragments);
    pfragments->begin = new Fragment(asObjectName, asFunctionName);
}

}  // namespace GameScript
}   // namespace ns_GameScript_FragmentSystem_SetPackageBeginFragment

// @f4 0x1412d7140  game/script/BGSGameScriptFragmentSystem.cpp:326
namespace ns_GameScript_FragmentSystem_SetPackageEndFragment {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& a_other);
    ~BSFixedString();
    const char* data;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer()
    {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            delete ptr;
        }
    }
    const BSTSmartPointer& operator=(T* a_ptr);
    T* operator->() const { return ptr; }

    T* ptr;
};

extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

namespace GameScript {

class FragmentSystem {
public:
    class Fragment {
    public:
        Fragment(const BSFixedString& a_objectName, const BSFixedString& a_functionName)
            : refCount(0), objectName(a_objectName), functionName(a_functionName) {}
        static void* operator new(size_t a_size) throw() { return MemoryManager::Instance().Allocate(a_size, 0, false); }
        static void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

        volatile long refCount;                                                 // +0x00
        BSFixedString objectName;                                               // +0x08
        BSFixedString functionName;                                             // +0x10
    };

    class PackageFragments {
    public:
        ~PackageFragments();
        static void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

        volatile long refCount;                                                 // +0x00
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> begin;      // +0x08
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> end;        // +0x10
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> change;     // +0x18
    };

    void SetPackageEndFragment(uint32_t auiPackageFormID, const BSFixedString& asObjectName,
                                   const BSFixedString& asFunctionName);

private:
    // Q14: noalias stands in for what the game's compiler saw (the body is in the same file: it fills the pointer and
    // keeps no address of it), so the pointer stays in a register across the later calls, as in the game.
    __declspec(noalias) void GetOrCreatePackageFragments(uint32_t auiPackageFormID,
                                       BSTSmartPointer<PackageFragments, BSTSmartPointerIntrusiveRefCount>& arFragments);

    uint8_t unk00[0xd8];
    BSSpinLock dataLock;                                                        // +0xd8
};

// src: PC_PDB_2019 0x1412d7140
// Sets the script fragment run when a package ends: under the system's lock, with the thread's memory context set
// to 0x16 meanwhile, the package's fragment set is found or made and its end fragment replaced.
void FragmentSystem::SetPackageEndFragment(uint32_t auiPackageFormID, const BSFixedString& asObjectName,
                                               const BSFixedString& asFunctionName)
{
    MemoryContextScope context(0x16);
    BSAutoLock<BSSpinLock> guard(dataLock);
    BSTSmartPointer<PackageFragments, BSTSmartPointerIntrusiveRefCount> pfragments;
    GetOrCreatePackageFragments(auiPackageFormID, pfragments);
    pfragments->end = new Fragment(asObjectName, asFunctionName);
}

}  // namespace GameScript
}   // namespace ns_GameScript_FragmentSystem_SetPackageEndFragment

// @f4 0x1412d72b0  game/script/BGSGameScriptFragmentSystem.cpp:339
namespace ns_GameScript_FragmentSystem_SetPackageChangeFragment {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& a_other);
    ~BSFixedString();
    const char* data;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer()
    {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            delete ptr;
        }
    }
    const BSTSmartPointer& operator=(T* a_ptr);
    T* operator->() const { return ptr; }

    T* ptr;
};

extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

namespace GameScript {

class FragmentSystem {
public:
    class Fragment {
    public:
        Fragment(const BSFixedString& a_objectName, const BSFixedString& a_functionName)
            : refCount(0), objectName(a_objectName), functionName(a_functionName) {}
        static void* operator new(size_t a_size) throw() { return MemoryManager::Instance().Allocate(a_size, 0, false); }
        static void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

        volatile long refCount;                                                 // +0x00
        BSFixedString objectName;                                               // +0x08
        BSFixedString functionName;                                             // +0x10
    };

    class PackageFragments {
    public:
        ~PackageFragments();
        static void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

        volatile long refCount;                                                 // +0x00
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> begin;      // +0x08
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> end;        // +0x10
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> change;     // +0x18
    };

    void SetPackageChangeFragment(uint32_t auiPackageFormID, const BSFixedString& asObjectName,
                                   const BSFixedString& asFunctionName);

private:
    // Q14: noalias stands in for what the game's compiler saw (the body is in the same file: it fills the pointer and
    // keeps no address of it), so the pointer stays in a register across the later calls, as in the game.
    __declspec(noalias) void GetOrCreatePackageFragments(uint32_t auiPackageFormID,
                                       BSTSmartPointer<PackageFragments, BSTSmartPointerIntrusiveRefCount>& arFragments);

    uint8_t unk00[0xd8];
    BSSpinLock dataLock;                                                        // +0xd8
};

// src: PC_PDB_2019 0x1412d72b0
// Sets the script fragment run when a package changes: under the system's lock, with the thread's memory context set
// to 0x16 meanwhile, the package's fragment set is found or made and its change fragment replaced.
void FragmentSystem::SetPackageChangeFragment(uint32_t auiPackageFormID, const BSFixedString& asObjectName,
                                               const BSFixedString& asFunctionName)
{
    MemoryContextScope context(0x16);
    BSAutoLock<BSSpinLock> guard(dataLock);
    BSTSmartPointer<PackageFragments, BSTSmartPointerIntrusiveRefCount> pfragments;
    GetOrCreatePackageFragments(auiPackageFormID, pfragments);
    pfragments->change = new Fragment(asObjectName, asFunctionName);
}

}  // namespace GameScript
}   // namespace ns_GameScript_FragmentSystem_SetPackageChangeFragment

// @f4 0x1412d7420  game/script/BGSGameScriptFragmentSystem.cpp:353
namespace ns_GameScript_FragmentSystem_GetPackageBeginFragment {
namespace BSStringPool { struct Entry; }

class BSFixedString;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
void atexit_BSFixedString_QEmptyString_empty();

class BSFixedString
{
public:
    BSFixedString(const char*);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);

    static const BSFixedString& QEmptyString()
    {
        if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            new (&BSFixedString_QEmptyString_empty) BSFixedString("");
            atexit(atexit_BSFixedString_QEmptyString_empty);
        }
        return BSFixedString_QEmptyString_empty;
    }

    BSStringPool::Entry* pData;
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned int, unsigned int); }

struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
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
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager::Release(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            pPtr = object;
            if (object)
                RefManager::Acquire(object);
            if (previous)
                RefManager::Release(previous);
        }
        return *this;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template <class K, class V>
struct BSTScatterTableDefaultKVStorage
{
    K Key;
    V Value;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
struct BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    const entry_type* GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey) const
    {
        const entry_type* pFound = 0;
        if (apTable) {
            const entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class V>
    bool GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, V& arValue) const
    {
        const entry_type* pEntry = GetAt(apTable, auiHashValue, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

protected:
    bool GetAtImpl(const key_type& arKey, value_type& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        return this->GetAt(pTable, uiHash, arKey, arValue);
    }

    entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
public:
    typedef typename Traits::table_type table_type;

    bool GetAt(const typename table_type::key_type& arKey, typename table_type::value_type& arValue) const
    {
        return this->GetAtImpl(arKey, arValue);
    }
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

namespace GameScript
{
class FragmentSystem
{
public:
    bool GetPackageBeginFragment(unsigned int auiPackageFormID, BSFixedString& arsObjectName,
                                 BSFixedString& arsFunctionName) const;

    class QuestFragments;
    class BeginEndFragments;
    class SceneFragments;

    class Fragment : public BSIntrusiveRefCounted
    {
    public:
        const BSFixedString& QObjectName() const { return sObjectName; }
        const BSFixedString& QFunctionName() const { return sFunctionName; }
        BSFixedString sObjectName;
        BSFixedString sFunctionName;
    };

    class PackageFragments : public BSIntrusiveRefCounted
    {
    public:
        ~PackageFragments();

        static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }

        BSTSmartPointer<Fragment> spFragment0;
        BSTSmartPointer<Fragment> spFragment1;
        BSTSmartPointer<Fragment> spFragment2;
    };

private:
    BSTHashMap<unsigned int, BSTSmartPointer<QuestFragments>, BSTDefaultScatterTable> kQuestFragments;
    BSSpinLock kQuestFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<BeginEndFragments>, BSTDefaultScatterTable> kTopicInfoFragments;
    mutable BSSpinLock kTopicInfoFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<SceneFragments>, BSTDefaultScatterTable> kSceneFragments;
    mutable BSSpinLock kSceneFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<PackageFragments>, BSTDefaultScatterTable> kPackageFragments;
    mutable BSSpinLock kPackageFragmentSpinLock;
};
}

// src: PC_PDB_2019 0x1412d7420
bool GameScript::FragmentSystem::GetPackageBeginFragment(unsigned int auiPackageFormID, BSFixedString& arsObjectName,
                                             BSFixedString& arsFunctionName) const
{
    BSAutoLock<BSSpinLock> lock(kPackageFragmentSpinLock);
    BSTSmartPointer<PackageFragments> fragments;
    bool found = kPackageFragments.GetAt(auiPackageFormID, fragments) && fragments && fragments->spFragment0;
    arsObjectName = found ? fragments->spFragment0->sObjectName : BSFixedString::QEmptyString();
    arsFunctionName = found ? fragments->spFragment0->sFunctionName : BSFixedString::QEmptyString();
    return found;
}
}   // namespace ns_GameScript_FragmentSystem_GetPackageBeginFragment

// @f4 0x1412d7600  game/script/BGSGameScriptFragmentSystem.cpp:370
namespace ns_GameScript_FragmentSystem_GetPackageEndFragment {
namespace BSStringPool { struct Entry; }

class BSFixedString;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
void atexit_BSFixedString_QEmptyString_empty();

class BSFixedString
{
public:
    BSFixedString(const char*);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);

    static const BSFixedString& QEmptyString()
    {
        if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            new (&BSFixedString_QEmptyString_empty) BSFixedString("");
            atexit(atexit_BSFixedString_QEmptyString_empty);
        }
        return BSFixedString_QEmptyString_empty;
    }

    BSStringPool::Entry* pData;
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned int, unsigned int); }

struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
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
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager::Release(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            pPtr = object;
            if (object)
                RefManager::Acquire(object);
            if (previous)
                RefManager::Release(previous);
        }
        return *this;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template <class K, class V>
struct BSTScatterTableDefaultKVStorage
{
    K Key;
    V Value;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
struct BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    const entry_type* GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey) const
    {
        const entry_type* pFound = 0;
        if (apTable) {
            const entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class V>
    bool GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, V& arValue) const
    {
        const entry_type* pEntry = GetAt(apTable, auiHashValue, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

protected:
    bool GetAtImpl(const key_type& arKey, value_type& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        return this->GetAt(pTable, uiHash, arKey, arValue);
    }

    entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
public:
    typedef typename Traits::table_type table_type;

    bool GetAt(const typename table_type::key_type& arKey, typename table_type::value_type& arValue) const
    {
        return this->GetAtImpl(arKey, arValue);
    }
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

namespace GameScript
{
class FragmentSystem
{
public:
    bool GetPackageEndFragment(unsigned int auiPackageFormID, BSFixedString& arsObjectName,
                                 BSFixedString& arsFunctionName) const;

    class QuestFragments;
    class BeginEndFragments;
    class SceneFragments;

    class Fragment : public BSIntrusiveRefCounted
    {
    public:
        const BSFixedString& QObjectName() const { return sObjectName; }
        const BSFixedString& QFunctionName() const { return sFunctionName; }
        BSFixedString sObjectName;
        BSFixedString sFunctionName;
    };

    class PackageFragments : public BSIntrusiveRefCounted
    {
    public:
        ~PackageFragments();

        static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }

        BSTSmartPointer<Fragment> spFragment0;
        BSTSmartPointer<Fragment> spFragment1;
        BSTSmartPointer<Fragment> spFragment2;
    };

private:
    BSTHashMap<unsigned int, BSTSmartPointer<QuestFragments>, BSTDefaultScatterTable> kQuestFragments;
    BSSpinLock kQuestFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<BeginEndFragments>, BSTDefaultScatterTable> kTopicInfoFragments;
    mutable BSSpinLock kTopicInfoFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<SceneFragments>, BSTDefaultScatterTable> kSceneFragments;
    mutable BSSpinLock kSceneFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<PackageFragments>, BSTDefaultScatterTable> kPackageFragments;
    mutable BSSpinLock kPackageFragmentSpinLock;
};
}

// src: PC_PDB_2019 0x1412d7600
bool GameScript::FragmentSystem::GetPackageEndFragment(unsigned int auiPackageFormID, BSFixedString& arsObjectName,
                                             BSFixedString& arsFunctionName) const
{
    BSAutoLock<BSSpinLock> lock(kPackageFragmentSpinLock);
    BSTSmartPointer<PackageFragments> fragments;
    bool found = kPackageFragments.GetAt(auiPackageFormID, fragments) && fragments && fragments->spFragment1;
    arsObjectName = found ? fragments->spFragment1->sObjectName : BSFixedString::QEmptyString();
    arsFunctionName = found ? fragments->spFragment1->sFunctionName : BSFixedString::QEmptyString();
    return found;
}
}   // namespace ns_GameScript_FragmentSystem_GetPackageEndFragment

// @f4 0x1412d77e0  game/script/BGSGameScriptFragmentSystem.cpp:387
namespace ns_GameScript_FragmentSystem_GetPackageChangeFragment {
namespace BSStringPool { struct Entry; }

class BSFixedString;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
void atexit_BSFixedString_QEmptyString_empty();

class BSFixedString
{
public:
    BSFixedString(const char*);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);

    static const BSFixedString& QEmptyString()
    {
        if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            new (&BSFixedString_QEmptyString_empty) BSFixedString("");
            atexit(atexit_BSFixedString_QEmptyString_empty);
        }
        return BSFixedString_QEmptyString_empty;
    }

    BSStringPool::Entry* pData;
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned int, unsigned int); }

struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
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
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager::Release(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            pPtr = object;
            if (object)
                RefManager::Acquire(object);
            if (previous)
                RefManager::Release(previous);
        }
        return *this;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template <class K, class V>
struct BSTScatterTableDefaultKVStorage
{
    K Key;
    V Value;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
struct BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    const entry_type* GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey) const
    {
        const entry_type* pFound = 0;
        if (apTable) {
            const entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class V>
    bool GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, V& arValue) const
    {
        const entry_type* pEntry = GetAt(apTable, auiHashValue, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

protected:
    bool GetAtImpl(const key_type& arKey, value_type& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        return this->GetAt(pTable, uiHash, arKey, arValue);
    }

    entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
public:
    typedef typename Traits::table_type table_type;

    bool GetAt(const typename table_type::key_type& arKey, typename table_type::value_type& arValue) const
    {
        return this->GetAtImpl(arKey, arValue);
    }
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

namespace GameScript
{
class FragmentSystem
{
public:
    bool GetPackageChangeFragment(unsigned int auiPackageFormID, BSFixedString& arsObjectName,
                                 BSFixedString& arsFunctionName) const;

    class QuestFragments;
    class BeginEndFragments;
    class SceneFragments;

    class Fragment : public BSIntrusiveRefCounted
    {
    public:
        const BSFixedString& QObjectName() const { return sObjectName; }
        const BSFixedString& QFunctionName() const { return sFunctionName; }
        BSFixedString sObjectName;
        BSFixedString sFunctionName;
    };

    class PackageFragments : public BSIntrusiveRefCounted
    {
    public:
        ~PackageFragments();

        static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }

        BSTSmartPointer<Fragment> spFragment0;
        BSTSmartPointer<Fragment> spFragment1;
        BSTSmartPointer<Fragment> spFragment2;
    };

private:
    BSTHashMap<unsigned int, BSTSmartPointer<QuestFragments>, BSTDefaultScatterTable> kQuestFragments;
    BSSpinLock kQuestFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<BeginEndFragments>, BSTDefaultScatterTable> kTopicInfoFragments;
    mutable BSSpinLock kTopicInfoFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<SceneFragments>, BSTDefaultScatterTable> kSceneFragments;
    mutable BSSpinLock kSceneFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<PackageFragments>, BSTDefaultScatterTable> kPackageFragments;
    mutable BSSpinLock kPackageFragmentSpinLock;
};
}

// src: PC_PDB_2019 0x1412d77e0
bool GameScript::FragmentSystem::GetPackageChangeFragment(unsigned int auiPackageFormID, BSFixedString& arsObjectName,
                                             BSFixedString& arsFunctionName) const
{
    BSAutoLock<BSSpinLock> lock(kPackageFragmentSpinLock);
    BSTSmartPointer<PackageFragments> fragments;
    bool found = kPackageFragments.GetAt(auiPackageFormID, fragments) && fragments && fragments->spFragment2;
    arsObjectName = found ? fragments->spFragment2->sObjectName : BSFixedString::QEmptyString();
    arsFunctionName = found ? fragments->spFragment2->sFunctionName : BSFixedString::QEmptyString();
    return found;
}
}   // namespace ns_GameScript_FragmentSystem_GetPackageChangeFragment

// @f4 0x1412d79c0  game/script/BGSGameScriptFragmentSystem.cpp:405
namespace ns_GameScript_FragmentSystem_SetPerkEntryFragment {
extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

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
    ~BSTSmartPointer()
    {
        if (pPtr)
            Manager::Release(pPtr);
    }
    BSTSmartPointer(T* object) : pPtr(object)
    {
        if (pPtr)
            Manager::Acquire(pPtr);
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
        BSTSmartPointer temp(object);
        if (pPtr != temp.pPtr) {
            T* previous = pPtr;
            pPtr = temp.pPtr;
            temp.pPtr = previous;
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

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* pData;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

extern char BSTScatterTableKernel_deadbeef_Fragment[];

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

// @f4-second-body 0x1412da370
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

    BSTScatterTableBase() : BSTScatterTableKernel<Traits>(reinterpret_cast<typename Kernel::Entry*>(BSTScatterTableKernel_deadbeef_Fragment)) { this->entries = 0; }
    ~BSTScatterTableBase() { KillTable(BSTScatterTableKernel_NoOpFunctor_Fragment, true); }

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        unsigned int hash = crc;
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    template <class F>
    void KillTable(F& destroy, bool release);
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    __forceinline void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

namespace GameScript {
class FragmentSystem {
public:
    class Fragment;
    class PerkFragments;

    void SetPerkEntryFragment(unsigned int auiPerkFormID, unsigned int auiEntryID, const BSFixedString& asObjectName, const BSFixedString& asFunctionName);

private:
    void GetOrCreatePerkFragments(unsigned int auiPerkFormID, BSTSmartPointer<PerkFragments>& aspFragments);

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
    BSTHashMap<unsigned int, BSTSmartPointer<PerkFragments>, BSTDefaultScatterTable> kPerkFragments;
    BSSpinLock kPerkFragmentSpinLock;
};
}

void BSTScatterTableKernel_NoOpFunctor_Fragment(const unsigned int& key, const BSTSmartPointer<GameScript::FragmentSystem::Fragment>& value);

class GameScript::FragmentSystem::Fragment : public BSIntrusiveRefCounted {
public:
    Fragment(const BSFixedString& asObjectName, const BSFixedString& asFunctionName) : sObjectName(asObjectName), sFunctionName(asFunctionName) {}

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    BSFixedString sObjectName;
    BSFixedString sFunctionName;
};

class GameScript::FragmentSystem::PerkFragments : public BSIntrusiveRefCounted {
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    BSTHashMap<unsigned int, BSTSmartPointer<Fragment>, BSTDefaultScatterTable> kFragments;
};

// @f4-second-body 0x1412d8ed0
inline void GameScript::FragmentSystem::GetOrCreatePerkFragments(unsigned int auiPerkFormID, BSTSmartPointer<PerkFragments>& aspFragments)
{
    if (!kPerkFragments.GetAt(auiPerkFormID, aspFragments) || !aspFragments) {
        AutoMemContext context(0x16);
        aspFragments = new PerkFragments;
        kPerkFragments.SetAt(auiPerkFormID, aspFragments);
    }
}

// src: PC_PDB_2019 0x1412d79c0
void GameScript::FragmentSystem::SetPerkEntryFragment(unsigned int auiPerkFormID, unsigned int auiEntryID, const BSFixedString& asObjectName, const BSFixedString& asFunctionName)
{
    AutoMemContext context(0x16);
    BSAutoLock<BSSpinLock> lock(kPerkFragmentSpinLock);
    BSTSmartPointer<PerkFragments> pfragments;
    GetOrCreatePerkFragments(auiPerkFormID, pfragments);
    pfragments->kFragments.SetAt(auiEntryID, BSTSmartPointer<Fragment>(new Fragment(asObjectName, asFunctionName)));
}
}   // namespace ns_GameScript_FragmentSystem_SetPerkEntryFragment

// @f4 0x1412d7ec0  game/script/BGSGameScriptFragmentSystem.cpp:441
namespace ns_GameScript_FragmentSystem_SetTerminalMenuItemFragment {
extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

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
    ~BSTSmartPointer()
    {
        if (pPtr)
            Manager::Release(pPtr);
    }
    BSTSmartPointer(T* object) : pPtr(object)
    {
        if (pPtr)
            Manager::Acquire(pPtr);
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
        BSTSmartPointer temp(object);
        if (pPtr != temp.pPtr) {
            T* previous = pPtr;
            pPtr = temp.pPtr;
            temp.pPtr = previous;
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

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* pData;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

extern char BSTScatterTableKernel_deadbeef_Fragment[];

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

// @f4-second-body 0x1412da370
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

    BSTScatterTableBase() : BSTScatterTableKernel<Traits>(reinterpret_cast<typename Kernel::Entry*>(BSTScatterTableKernel_deadbeef_Fragment)) { this->entries = 0; }
    ~BSTScatterTableBase() { KillTable(BSTScatterTableKernel_NoOpFunctor_Fragment, true); }

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        unsigned int hash = crc;
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    template <class F>
    void KillTable(F& destroy, bool release);
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    __forceinline void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

namespace GameScript {
class FragmentSystem {
public:
    class Fragment;
    class TerminalFragments;

    void SetTerminalMenuItemFragment(unsigned int auiTerminalFormID, unsigned int auiMenuItemID, const BSFixedString& asObjectName, const BSFixedString& asFunctionName);

private:
    void GetOrCreateTerminalFragments(unsigned int auiTerminalFormID, BSTSmartPointer<TerminalFragments>& aspFragments);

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
    BSTHashMap<unsigned int, BSTSmartPointer<TerminalFragments>, BSTDefaultScatterTable> kTerminalFragments;
    BSSpinLock kTerminalFragmentSpinLock;
};
}

void BSTScatterTableKernel_NoOpFunctor_Fragment(const unsigned int& key, const BSTSmartPointer<GameScript::FragmentSystem::Fragment>& value);

class GameScript::FragmentSystem::Fragment : public BSIntrusiveRefCounted {
public:
    Fragment(const BSFixedString& asObjectName, const BSFixedString& asFunctionName) : sObjectName(asObjectName), sFunctionName(asFunctionName) {}

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    BSFixedString sObjectName;
    BSFixedString sFunctionName;
};

class GameScript::FragmentSystem::TerminalFragments : public BSIntrusiveRefCounted {
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    BSTHashMap<unsigned int, BSTSmartPointer<Fragment>, BSTDefaultScatterTable> kFragments;
};

// @f4-second-body 0x1412d9080
inline void GameScript::FragmentSystem::GetOrCreateTerminalFragments(unsigned int auiTerminalFormID, BSTSmartPointer<TerminalFragments>& aspFragments)
{
    if (!kTerminalFragments.GetAt(auiTerminalFormID, aspFragments) || !aspFragments) {
        AutoMemContext context(0x16);
        aspFragments = new TerminalFragments;
        kTerminalFragments.SetAt(auiTerminalFormID, aspFragments);
    }
}

// src: PC_PDB_2019 0x1412d7ec0
void GameScript::FragmentSystem::SetTerminalMenuItemFragment(unsigned int auiTerminalFormID, unsigned int auiMenuItemID, const BSFixedString& asObjectName, const BSFixedString& asFunctionName)
{
    AutoMemContext context(0x16);
    BSAutoLock<BSSpinLock> lock(kTerminalFragmentSpinLock);
    BSTSmartPointer<TerminalFragments> pfragments;
    GetOrCreateTerminalFragments(auiTerminalFormID, pfragments);
    pfragments->kFragments.SetAt(auiMenuItemID, BSTSmartPointer<Fragment>(new Fragment(asObjectName, asFunctionName)));
}
}   // namespace ns_GameScript_FragmentSystem_SetTerminalMenuItemFragment

// @f4 0x1412d83c0  game/script/BGSGameScriptFragmentSystem.cpp:474
namespace ns_GameScript_FragmentSystem_SetFragmentBoundInfo {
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
    void BSTScatterTableEntry_dtor_BSScript_BoundScript();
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

    struct AlwaysMatchFunctor {
        bool operator()(const Value&) const { return true; }
    };

    template <class F>
    bool ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key, F& functor);

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1412da1e0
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

// @f4-second-body 0x1412d9320
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key, F& functor)
{
    bool removed = false;
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (!entry->IsEmpty()) {
            Entry* previous = 0;
            do {
                if (Traits::Hasher::Equal(entry->GetKey(), key)) {
                    if (functor(entry->GetValue())) {
                        Entry* next = entry->GetNext();
                        removed = true;
                        if (next == sentinel) {
                            if (previous)
                                previous->SetNext(sentinel);
                            entry->BSTScatterTableEntry_dtor_BSScript_BoundScript();
                        } else {
                            entry->BSTScatterTableEntry_dtor_BSScript_BoundScript();
                            entry->Relocate(*next);
                            next->SetNext(0);
                        }
                        ++freeCount;
                    }
                    break;
                }
                previous = entry;
                entry = entry->GetNext();
            } while (entry != sentinel);
        }
    }
    return removed;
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

    bool RemoveAt(const typename Kernel::Key& key)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::AlwaysMatchFunctor functor;
        return Kernel::ConditionalRemoveAt(this->entries, hash, key, functor);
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
    bool RemoveAt(const K& key) { return table.RemoveAt(key); }
    __forceinline void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

struct BSTSmartPointerIntrusiveRefCount {
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

namespace BSScript {
class BoundScript;
}

namespace GameScript {
class FragmentSystem {
public:
    void SetFragmentBoundInfo(unsigned int auiFormID, BSTSmartPointer<BSScript::BoundScript>& akBoundScript);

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
    BSTHashMap<unsigned int, BSTSmartPointer<BSScript::BoundScript>, BSTDefaultScatterTable> kBoundScripts;
    BSSpinLock kBindInfoSpinLock;
};
}

// src: PC_PDB_2019 0x1412d83c0
void GameScript::FragmentSystem::SetFragmentBoundInfo(unsigned int auiFormID, BSTSmartPointer<BSScript::BoundScript>& akBoundScript)
{
    BSAutoLock<BSSpinLock> lock(kBindInfoSpinLock);
    if (akBoundScript)
        kBoundScripts.SetAt(auiFormID, akBoundScript);
    else
        kBoundScripts.RemoveAt(auiFormID);
}
}   // namespace ns_GameScript_FragmentSystem_SetFragmentBoundInfo

// @f4 0x1412d8830  game/script/BGSGameScriptFragmentSystem.cpp:528
namespace ns_GameScript_FragmentSystem_GetOrCreateQuestFragments {
// src: PC_PDB_2019 0x1412d8830

extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" char MemoryManager_Instance_cbuffer[1];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t BSTScatterTableKernel_deadbeef_QuestStageFragments[1];

namespace BSCRC32 {
    void GenerateCRC(uint32_t& auiCRC, uint32_t auiVal, uint32_t auiSeed);
}

class MemoryManager {
protected:
    static void UpdateInitState(char* apMem, uint32_t* apState);
public:
    static __forceinline MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMem, bool abAligned);
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;
    __forceinline BSTSmartPointer(T* apObj) : pObject(apObj) {
        if (pObject) _InterlockedIncrement(&pObject->iRefCount);
    }
    __forceinline ~BSTSmartPointer() {
        if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0) {
            pObject->Destroy();
        }
    }
    __forceinline BSTSmartPointer& operator=(T* apObj) {
        BSTSmartPointer tmp(apObj);
        if (pObject != tmp.pObject) {
            T* pOld = pObject;
            pObject = tmp.pObject;
            tmp.pObject = pOld;
        }
        return *this;
    }
};

template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S, class H, class A, unsigned int N> struct BSTScatterTableTraits {};

namespace GameScript {
class FragmentSystem {
public:
    class QuestStageFragments {};
    class QuestFragments;
private:
    void GetOrCreateQuestFragments(uint32_t auiQuestFormID, BSTSmartPointer<QuestFragments>& arspFragments);
};
}

template <class Traits>
struct BSTScatterTableBase {
    uint32_t uiPad0;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    void* pSentinel;
    uint64_t uiPad2;
    void* pEntries;
protected:
    bool GetAtImpl(const uint32_t& arKey, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments>& arVal) const;
private:
    void Rehash();
    template <class Fn>
    void KillTable(Fn& afn, bool abFree);
public:
    __forceinline bool GetAt(const uint32_t& arKey, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments>& arVal) const {
        return GetAtImpl(arKey, arVal);
    }
    __forceinline void DoRehash() { Rehash(); }
    template <class Fn>
    __forceinline void ClearTable(Fn& afn, bool abFree) { KillTable<Fn>(afn, abFree); }
};

typedef BSTScatterTableTraits<uint32_t, BSTSmartPointer<GameScript::FragmentSystem::QuestStageFragments>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<uint32_t>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, BSTSmartPointer<GameScript::FragmentSystem::QuestStageFragments>, BSTScatterTableDefaultKVStorage> >, 8> StageMapTraits;
typedef BSTScatterTableTraits<uint32_t, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<uint32_t>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments>, BSTScatterTableDefaultKVStorage> >, 8> QuestMapTraits;

extern "C" void BSTScatterTableKernel_NoOpFunctor_QuestStageFragments(const uint32_t&, const BSTSmartPointer<GameScript::FragmentSystem::QuestStageFragments>&);
extern "C" bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_5(void* apTable, void* apEntries, uint32_t auiHash, const uint32_t* apKey, const void* apVal, bool* apOut);

namespace GameScript {
class FragmentSystem::QuestFragments {
public:
    volatile long iRefCount;
    uint32_t uiPad04;
    uint64_t uiPad08;
    BSTScatterTableBase<StageMapTraits> kStages;

    __forceinline QuestFragments() : iRefCount(0) {
        (&kStages.pSentinel)[0] = BSTScatterTableKernel_deadbeef_QuestStageFragments;
        kStages.uiSize = 0;
        kStages.uiFreeCount = 0;
        kStages.uiLastFree = 0;
        kStages.pEntries = 0;
    }
    __forceinline void Destroy() {
        kStages.ClearTable(BSTScatterTableKernel_NoOpFunctor_QuestStageFragments, true);
        MemoryManager::GetSingleton()->Deallocate(this, false);
    }
    static __forceinline void* operator new(size_t auiSize) {
        return MemoryManager::GetSingleton()->Allocate(auiSize, 0, false);
    }
};
}

struct BSAutoMemContext {
    uint32_t uiOld;
    __forceinline BSAutoMemContext(uint32_t uiNew) : uiOld(etMemContextS) { etMemContextS = uiNew; }
    __forceinline ~BSAutoMemContext() { etMemContextS = uiOld; }
};

void GameScript::FragmentSystem::GetOrCreateQuestFragments(uint32_t auiQuestFormID, BSTSmartPointer<QuestFragments>& apFragments) {
    BSTScatterTableBase<QuestMapTraits>* pMap = reinterpret_cast<BSTScatterTableBase<QuestMapTraits>*>(this + 8);
    if (!pMap->GetAt(auiQuestFormID, apFragments) || !apFragments.pObject) {
        BSAutoMemContext memCtx(0x16);
        apFragments = new QuestFragments();
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, auiQuestFormID, 0);
        uint32_t uiH = uiHash;
        bool bOut;
        while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_5(pMap, pMap->pEntries, uiH, &auiQuestFormID, &apFragments, &bOut)) {
            pMap->DoRehash();
        }
    }
}
}   // namespace ns_GameScript_FragmentSystem_GetOrCreateQuestFragments

// @f4 0x1412d8ed0  game/script/BGSGameScriptFragmentSystem.cpp:580
namespace ns_GameScript_FragmentSystem_GetOrCreatePerkFragments {
// src: PC_PDB_2019 0x1412d8ed0

extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" char MemoryManager_Instance_cbuffer[1];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t BSTScatterTableKernel_deadbeef_Fragment[1];

namespace BSCRC32 {
    void GenerateCRC(uint32_t& auiCRC, uint32_t auiVal, uint32_t auiSeed);
}

class MemoryManager {
protected:
    static void UpdateInitState(char* apMem, uint32_t* apState);
public:
    static __forceinline MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMem, bool abAligned);
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;
    __forceinline BSTSmartPointer(T* apObj) : pObject(apObj) {
        if (pObject) _InterlockedIncrement(&pObject->iRefCount);
    }
    __forceinline ~BSTSmartPointer() {
        if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0) {
            pObject->Destroy();
        }
    }
    __forceinline BSTSmartPointer& operator=(T* apObj) {
        BSTSmartPointer tmp(apObj);
        if (pObject != tmp.pObject) {
            T* pOld = pObject;
            pObject = tmp.pObject;
            tmp.pObject = pOld;
        }
        return *this;
    }
};

template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S, class H, class A, unsigned int N> struct BSTScatterTableTraits {};

namespace GameScript {
class FragmentSystem {
public:
    class Fragment {};
    class PerkFragments;
private:
    void GetOrCreatePerkFragments(uint32_t auiFormID, BSTSmartPointer<PerkFragments>& arspFragments);
};
}

template <class Traits>
struct BSTScatterTableBase {
    uint32_t uiPad0;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    void* pSentinel;
    uint64_t uiPad2;
    void* pEntries;
protected:
    bool GetAtImpl(const uint32_t& arKey, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments>& arVal) const;
private:
    void Rehash();
    template <class Fn>
    void KillTable(Fn& afn, bool abFree);
public:
    __forceinline bool GetAt(const uint32_t& arKey, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments>& arVal) const {
        return GetAtImpl(arKey, arVal);
    }
    __forceinline void DoRehash() { Rehash(); }
    template <class Fn>
    __forceinline void ClearTable(Fn& afn, bool abFree) { KillTable<Fn>(afn, abFree); }
};

typedef BSTScatterTableTraits<uint32_t, BSTSmartPointer<GameScript::FragmentSystem::Fragment>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<uint32_t>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, BSTSmartPointer<GameScript::FragmentSystem::Fragment>, BSTScatterTableDefaultKVStorage> >, 8> InnerMapTraits;
typedef BSTScatterTableTraits<uint32_t, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<uint32_t>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments>, BSTScatterTableDefaultKVStorage> >, 8> OuterMapTraits;

extern "C" void BSTScatterTableKernel_NoOpFunctor_Fragment(const uint32_t&, const BSTSmartPointer<GameScript::FragmentSystem::Fragment>&);
extern "C" bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_4(void* apTable, void* apEntries, uint32_t auiHash, const uint32_t* apKey, const void* apVal, bool* apOut);

namespace GameScript {
class FragmentSystem::PerkFragments {
public:
    volatile long iRefCount;
    uint32_t uiPad04;
    uint64_t uiPad08;
    BSTScatterTableBase<InnerMapTraits> kInner;

    __forceinline PerkFragments() : iRefCount(0) {
        (&kInner.pSentinel)[0] = BSTScatterTableKernel_deadbeef_Fragment;
        kInner.uiSize = 0;
        kInner.uiFreeCount = 0;
        kInner.uiLastFree = 0;
        kInner.pEntries = 0;
    }
    __forceinline void Destroy() {
        kInner.ClearTable(BSTScatterTableKernel_NoOpFunctor_Fragment, true);
        MemoryManager::GetSingleton()->Deallocate(this, false);
    }
    static __forceinline void* operator new(size_t auiSize) {
        return MemoryManager::GetSingleton()->Allocate(auiSize, 0, false);
    }
};
}

struct BSAutoMemContext {
    uint32_t uiOld;
    __forceinline BSAutoMemContext(uint32_t uiNew) : uiOld(etMemContextS) { etMemContextS = uiNew; }
    __forceinline ~BSAutoMemContext() { etMemContextS = uiOld; }
};

void GameScript::FragmentSystem::GetOrCreatePerkFragments(uint32_t auiPerkFormID, BSTSmartPointer<PerkFragments>& apFragments) {
    BSTScatterTableBase<OuterMapTraits>* pMap = reinterpret_cast<BSTScatterTableBase<OuterMapTraits>*>(this + 0xe8);
    if (!pMap->GetAt(auiPerkFormID, apFragments) || !apFragments.pObject) {
        BSAutoMemContext memCtx(0x16);
        apFragments = new PerkFragments();
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, auiPerkFormID, 0);
        uint32_t uiH = uiHash;
        bool bOut;
        while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_4(pMap, pMap->pEntries, uiH, &auiPerkFormID, &apFragments, &bOut)) {
            pMap->DoRehash();
        }
    }
}
}   // namespace ns_GameScript_FragmentSystem_GetOrCreatePerkFragments

// @f4 0x1412d9080  game/script/BGSGameScriptFragmentSystem.cpp:593
namespace ns_GameScript_FragmentSystem_GetOrCreateTerminalFragments {
// src: PC_PDB_2019 0x1412d9080

extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" char MemoryManager_Instance_cbuffer[1];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t BSTScatterTableKernel_deadbeef_Fragment[1];

namespace BSCRC32 {
    void GenerateCRC(uint32_t& auiCRC, uint32_t auiVal, uint32_t auiSeed);
}

class MemoryManager {
protected:
    static void UpdateInitState(char* apMem, uint32_t* apState);
public:
    static __forceinline MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMem, bool abAligned);
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;
    __forceinline BSTSmartPointer(T* apObj) : pObject(apObj) {
        if (pObject) _InterlockedIncrement(&pObject->iRefCount);
    }
    __forceinline ~BSTSmartPointer() {
        if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0) {
            pObject->Destroy();
        }
    }
    __forceinline BSTSmartPointer& operator=(T* apObj) {
        BSTSmartPointer tmp(apObj);
        if (pObject != tmp.pObject) {
            T* pOld = pObject;
            pObject = tmp.pObject;
            tmp.pObject = pOld;
        }
        return *this;
    }
};

template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S, class H, class A, unsigned int N> struct BSTScatterTableTraits {};

namespace GameScript {
class FragmentSystem {
public:
    class Fragment {};
    class TerminalFragments;
private:
    void GetOrCreateTerminalFragments(uint32_t auiFormID, BSTSmartPointer<TerminalFragments>& arspFragments);
};
}

template <class Traits>
struct BSTScatterTableBase {
    uint32_t uiPad0;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    void* pSentinel;
    uint64_t uiPad2;
    void* pEntries;
protected:
    bool GetAtImpl(const uint32_t& arKey, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments>& arVal) const;
private:
    void Rehash();
    template <class Fn>
    void KillTable(Fn& afn, bool abFree);
public:
    __forceinline bool GetAt(const uint32_t& arKey, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments>& arVal) const {
        return GetAtImpl(arKey, arVal);
    }
    __forceinline void DoRehash() { Rehash(); }
    template <class Fn>
    __forceinline void ClearTable(Fn& afn, bool abFree) { KillTable<Fn>(afn, abFree); }
};

typedef BSTScatterTableTraits<uint32_t, BSTSmartPointer<GameScript::FragmentSystem::Fragment>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<uint32_t>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, BSTSmartPointer<GameScript::FragmentSystem::Fragment>, BSTScatterTableDefaultKVStorage> >, 8> InnerMapTraits;
typedef BSTScatterTableTraits<uint32_t, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<uint32_t>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments>, BSTScatterTableDefaultKVStorage> >, 8> OuterMapTraits;

extern "C" void BSTScatterTableKernel_NoOpFunctor_Fragment(const uint32_t&, const BSTSmartPointer<GameScript::FragmentSystem::Fragment>&);
extern "C" bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_8(void* apTable, void* apEntries, uint32_t auiHash, const uint32_t* apKey, const void* apVal, bool* apOut);

namespace GameScript {
class FragmentSystem::TerminalFragments {
public:
    volatile long iRefCount;
    uint32_t uiPad04;
    uint64_t uiPad08;
    BSTScatterTableBase<InnerMapTraits> kInner;

    __forceinline TerminalFragments() : iRefCount(0) {
        (&kInner.pSentinel)[0] = BSTScatterTableKernel_deadbeef_Fragment;
        kInner.uiSize = 0;
        kInner.uiFreeCount = 0;
        kInner.uiLastFree = 0;
        kInner.pEntries = 0;
    }
    __forceinline void Destroy() {
        kInner.ClearTable(BSTScatterTableKernel_NoOpFunctor_Fragment, true);
        MemoryManager::GetSingleton()->Deallocate(this, false);
    }
    static __forceinline void* operator new(size_t auiSize) {
        return MemoryManager::GetSingleton()->Allocate(auiSize, 0, false);
    }
};
}

struct BSAutoMemContext {
    uint32_t uiOld;
    __forceinline BSAutoMemContext(uint32_t uiNew) : uiOld(etMemContextS) { etMemContextS = uiNew; }
    __forceinline ~BSAutoMemContext() { etMemContextS = uiOld; }
};

void GameScript::FragmentSystem::GetOrCreateTerminalFragments(uint32_t auiTerminalFormID, BSTSmartPointer<TerminalFragments>& apFragments) {
    BSTScatterTableBase<OuterMapTraits>* pMap = reinterpret_cast<BSTScatterTableBase<OuterMapTraits>*>(this + 0x120);
    if (!pMap->GetAt(auiTerminalFormID, apFragments) || !apFragments.pObject) {
        BSAutoMemContext memCtx(0x16);
        apFragments = new TerminalFragments();
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, auiTerminalFormID, 0);
        uint32_t uiH = uiHash;
        bool bOut;
        while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_8(pMap, pMap->pEntries, uiH, &auiTerminalFormID, &apFragments, &bOut)) {
            pMap->DoRehash();
        }
    }
}
}   // namespace ns_GameScript_FragmentSystem_GetOrCreateTerminalFragments

// @f4 0x1412e0170  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_Fragment {
// An interned engine string: only its destruction is needed here.
// src: RTTI (??1BSFixedString@@QEAA@XZ)
class BSFixedString {
public:
    ~BSFixedString();

    void* data;  // 0x00
};

// src: shared symbol (?Deallocate@MemoryManager@@QEAAXPEAX_N@Z)
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// A reference-counted object holding two interned strings above its count.
// src: reasoned name (the count at +0x00 and the two string members)
struct Fragment {
    volatile long refCount;  // 0x00
    uint32_t pad004;         // 0x04
    BSFixedString sObjectName;     // 0x08
    BSFixedString sFunctionName;    // 0x10

    void Release();          // src: reasoned name (reference-counted release)

    ~Fragment()
    {
    }
};

// Drops the reference count; on the last reference, destroys the two strings
// and returns the block to the engine heap.  src: reasoned name
void Fragment::Release()
{
    if (this != NULL && _InterlockedDecrement(&refCount) == 0)
    {
        this->~Fragment();

        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_Fragment
