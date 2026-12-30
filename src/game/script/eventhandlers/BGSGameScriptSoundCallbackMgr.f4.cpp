// Functions of game/script/eventhandlers/BGSGameScriptSoundCallbackMgr in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <cstdint>
#include "BSSoundHandle.h"

// @f4 0x141355ba0  game/script/eventhandlers/BGSGameScriptSoundCallbackMgr.cpp:113
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_SoundCallbackMgr_WaitForSoundFinished {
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


void GameScript_SoundCallbackMgr_SoundCompletionCallback(void* apContext, bool abCompleted);

namespace GameScript {
struct SuspendedScript;

namespace SoundMgrInternal {

class WaitingOnSoundScripts : public BSIntrusiveRefCounted {
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    void AddWaitingScript(unsigned int auiStackID, BSScript::IVirtualMachine* apVM);

    BSTArray<SuspendedScript, BSTArrayHeapAllocator> kWaitingScripts;
};

}

class SoundCallbackMgr {
public:
    bool WaitForSoundFinished(BSSoundHandle& arHandle, unsigned int auiStackID, BSScript::IVirtualMachine* apVM);

private:
    uint64_t unk00;
    uint32_t unk08;
    BSSpinLock kWaitingOnSoundFinishedLock;
    BSTHashMap<unsigned int, BSTSmartPointer<SoundMgrInternal::WaitingOnSoundScripts, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kWaitingOnSoundFinished;
};

// src: PC_PDB_2019 0x141355ba0
bool SoundCallbackMgr::WaitForSoundFinished(BSSoundHandle& arHandle, unsigned int auiStackID, BSScript::IVirtualMachine* apVM)
{
    AutoMemContext context(0x12);
    bool bResult = false;
    unsigned int uihandleID = arHandle.iSoundID;
    BSAutoLock<BSSpinLock> lock(kWaitingOnSoundFinishedLock);
    BSTSmartPointer<SoundMgrInternal::WaitingOnSoundScripts, BSTSmartPointerIntrusiveRefCount> pwaitingScripts;
    if (!kWaitingOnSoundFinished.GetAt(uihandleID, pwaitingScripts) || !pwaitingScripts.pPtr) {
        pwaitingScripts = new SoundMgrInternal::WaitingOnSoundScripts;
        kWaitingOnSoundFinished.SetAt(uihandleID, pwaitingScripts);
    }
    if (pwaitingScripts.pPtr) {
        bResult = true;
        pwaitingScripts->AddWaitingScript(auiStackID, apVM);
        arHandle.SetCompletionCallback(GameScript_SoundCallbackMgr_SoundCompletionCallback, reinterpret_cast<void*>(static_cast<uintptr_t>(uihandleID)));
    }
    return bResult;
}

}
}   // namespace ns_GameScript_SoundCallbackMgr_WaitForSoundFinished
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141356240  game/script/eventhandlers/BGSGameScriptSoundCallbackMgr.cpp:213
namespace ns_GameScript_SoundCallbackMgr_DropAllRunningData {
extern "C" __declspec(thread) uint32_t etMemContextS;

struct TLSAutoTag {
    uint32_t prev;
    inline TLSAutoTag(uint32_t tag) {
        prev = etMemContextS;
        etMemContextS = tag;
    }
    inline ~TLSAutoTag() {
        etMemContextS = prev;
    }
};

struct WaitingOnSoundScripts {
    volatile long refCount;
    uint32_t unk;
    uint8_t arr[0x18];
};

struct Entry {
    uint64_t m_00;
    WaitingOnSoundScripts* m_08;
    uint64_t m_10;
};

extern "C" {
    void __fastcall BSTScatterTableKernel_NoOpFunctor_SoundMgrInternal(Entry* e, WaitingOnSoundScripts** p); // NoOpFunctor
    void __fastcall BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(void* arr); // ~BSTArray<SuspendedScript>
    void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* tlsIdx);
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern MemoryManager MemoryManager_Instance_cbuffer;
}

struct SoundCallbackMgr {
    uint8_t unk0[0xc];
    BSSpinLock m_0c;
    uint8_t unk1[0x10];
    uint32_t kWaitingOnSoundFinished_uiSize;
    uint32_t kWaitingOnSoundFinished_uiFree;
    uint32_t kWaitingOnSoundFinished_uiLastFree;
    uint8_t unk2[0x10];
    Entry* kWaitingOnSoundFinished_pTable;

    void DropAllRunningData();
};

// src: PC_PDB_2019 0x141356240
void SoundCallbackMgr::DropAllRunningData() {
    TLSAutoTag tag(0x12);
    BSAutoLock<BSSpinLock> guard(m_0c);
    Entry* e = kWaitingOnSoundFinished_pTable;
    if (e) {
        uint32_t n = kWaitingOnSoundFinished_uiSize;
        while (n != 0) {
            --n;
            if (e->m_10) {
                BSTScatterTableKernel_NoOpFunctor_SoundMgrInternal(e, &e->m_08);
                WaitingOnSoundScripts* obj = e->m_08;
                e->m_10 = 0;
                if (obj && _InterlockedDecrement(&obj->refCount) == 0) {
                    BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(obj->arr);
                    if (MemoryManager_Instance_uiinitFence != 2) {
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    }
                    MemoryManager_Instance_cbuffer.Deallocate(obj, false);
                }
            }
            ++e;
        }
    } else {
        kWaitingOnSoundFinished_uiSize = 0;
    }
    kWaitingOnSoundFinished_uiFree = kWaitingOnSoundFinished_uiSize;
    kWaitingOnSoundFinished_uiLastFree = kWaitingOnSoundFinished_uiSize;
}
}   // namespace ns_GameScript_SoundCallbackMgr_DropAllRunningData
