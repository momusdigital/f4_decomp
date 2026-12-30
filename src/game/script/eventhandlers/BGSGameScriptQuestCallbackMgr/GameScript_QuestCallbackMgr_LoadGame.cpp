#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <windows.h>
#include "shared/BSTScatterTableDefaultKVStorage.h"

void BSSpinLock::Lock(const char*)
{
    const uint32_t threadId = GetCurrentThreadId();
    if (owningThread == threadId) {
        _InterlockedIncrement((long*)&lockCount);
    } else {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange((long*)&lockCount, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        owningThread = threadId;
        _mm_mfence();
    }
}

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedExchangeAdd(&uiRefCount, -1) - 1; }

    long uiRefCount;
};

class BSStorage {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual int Seek(uint64_t aOffset, int aSeekMode) const;
    virtual int Read(uint64_t aNumBytes, void* apBytes) const;

    template <class T>
    __forceinline bool ReadData(T& out) const
    {
        __declspec(align(8)) T temp;
        int err = Read(sizeof(T), &temp);
        if (err == 0)
            out = temp;
        return err == 0;
    }

    BSIntrusiveRefCounted kRefCount;
    void* upStreamBuffer;
    bool UseStreamBuffer;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    __forceinline static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    __forceinline static void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& o) : pPtr(o.pPtr)
    {
        if (pPtr)
            Manager::Acquire(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& o)
    {
        return operator=(o.pPtr);
    }
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object)
            Manager::Release(object);
    }
    BSTSmartPointer& operator=(T* object)
    {
        if (object != pPtr) {
            T* previous = pPtr;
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

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray()
    {
        T* items = static_cast<T*>(this->QBuffer());
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            size = 0;
        }
    }
};

extern char BSTScatterTableKernel_deadbeef_WaitingOnQuestStageItemScripts[];

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class K>
struct BSTScatterTableDefaultHashPolicy;
template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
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

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
    {
        if (!table || freeCount == 0)
            return false;
        unsigned int mask = size - 1;
        unsigned int idx = hash & mask;
        Entry* slot = &table[idx];
        if (slot->next == 0) {
            slot->first = key;
            slot->second = value;
            slot->next = sentinel;
            --freeCount;
            return true;
        }
        Entry* cur = slot;
        while (cur != sentinel) {
            if (cur->first == key) {
                functor(cur->second);
                cur->second = value;
                return true;
            }
            cur = cur->next;
        }
        unsigned int freeIdx = lastFree;
        while (table[freeIdx].next != 0) {
            if (freeIdx == 0)
                freeIdx = size;
            --freeIdx;
        }
        lastFree = freeIdx;
        Entry* freeSlot = &table[freeIdx];
        unsigned int slotHash;
        BSCRC32::GenerateCRC(slotHash, slot->first, 0);
        unsigned int homeIdx = slotHash & mask;
        if (homeIdx != idx) {
            Entry* prev = &table[homeIdx];
            while (prev->next != slot)
                prev = prev->next;
            freeSlot->first = slot->first;
            freeSlot->second = slot->second;
            freeSlot->next = slot->next;
            prev->next = freeSlot;
            slot->first = key;
            slot->second = value;
            slot->next = sentinel;
        } else {
            freeSlot->first = key;
            freeSlot->second = value;
            freeSlot->next = slot->next;
            slot->next = freeSlot;
        }
        --freeCount;
        return true;
    }

    BSTScatterTableKernel(Entry* marker) : size(0), freeCount(0), lastFree(0), sentinel(marker) {}

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

void BSTScatterTableBase_KillTable_WaitingOnQuestStageItemScripts(void* apTable, void (*apCallback)(const unsigned int&, const void*), bool abRelease);
void BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts(const unsigned int&, const void*);

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    BSTScatterTableBase() : Kernel(reinterpret_cast<typename Kernel::Entry*>(BSTScatterTableKernel_deadbeef_WaitingOnQuestStageItemScripts)) { this->entries = 0; }
    ~BSTScatterTableBase() { BSTScatterTableBase_KillTable_WaitingOnQuestStageItemScripts(this, BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts, true); }

    __forceinline static unsigned int HashKey(const typename Kernel::Key& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = HashKey(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash()
    {
        unsigned int newSize = this->size ? (this->size * 2) : 8;
        typename Kernel::Entry* newEntries = static_cast<typename Kernel::Entry*>(
            MemoryManager::Instance().Allocate(sizeof(typename Kernel::Entry) * newSize, 0, false));
        for (unsigned int i = 0; i < newSize; ++i)
            newEntries[i].next = 0;
        typename Kernel::Entry* oldEntries = this->entries;
        unsigned int oldSize = this->size;
        this->entries = newEntries;
        this->size = newSize;
        this->freeCount = newSize;
        this->lastFree = newSize;
        if (oldEntries) {
            typename Kernel::NoOpPreviousValueFunctor fn;
            for (unsigned int i = 0; i < oldSize; ++i) {
                if (oldEntries[i].next) {
                    unsigned int h;
                    BSCRC32::GenerateCRC(h, oldEntries[i].first, 0);
                    Kernel::SetAt(newEntries, h, oldEntries[i].first, oldEntries[i].second, fn);
                }
            }
            MemoryManager::Instance().Deallocate(oldEntries, false);
        }
    }
};

struct BSTDefaultScatterTable;

template <class K, class V, class Table>
class BSTHashMap {
public:
    __forceinline void SetAt(const K& key, const V& value) { table.SetAt(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

namespace GameScript {
namespace {
class ScriptObject {
public:
    virtual ~ScriptObject();
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedExchangeAdd(&uiRefCount, -1) - 1; }

    long uiRefCount;
};

struct ScriptWithStage {
    uint64_t unk00;
    uint64_t unk08;
    BSTSmartPointer<ScriptObject> spScript;
};

class WaitingOnQuestStageItemScripts : public BSIntrusiveRefCounted {
};
}

namespace QuestMgrInternal {
class WaitingOnQuestStartScripts : public BSIntrusiveRefCounted {
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    bool Load(const BSStorage& aStorage);

    BSTArray<ScriptWithStage, BSTArrayHeapAllocator> kScripts;
};

class WaitingOnQuestStageScripts : public BSIntrusiveRefCounted {
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    WaitingOnQuestStageScripts(unsigned int auiQuestFormID) : uiQuestFormID(auiQuestFormID) {}
    bool Load(const BSStorage& aStorage);

    unsigned int uiQuestFormID;
    BSTHashMap<unsigned int, BSTSmartPointer<WaitingOnQuestStageItemScripts>, BSTDefaultScatterTable> kStages;
};

class WaitingOnProcessEventScripts : public BSIntrusiveRefCounted {
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    bool Load(const BSStorage& aStorage);

    BSTArray<ScriptWithStage, BSTArrayHeapAllocator> kScripts;
};
}

bool ReadFormIDFromSave(const BSStorage& aStorage, unsigned int& auiFormID);

class QuestCallbackMgr {
public:
    bool LoadGame(const BSStorage& akStorage);

private:
    uint64_t unk00[3];
    uint32_t unk18;
    BSSpinLock kWaitingOnQuestStartLock;
    BSTHashMap<unsigned int, BSTSmartPointer<QuestMgrInternal::WaitingOnQuestStartScripts>, BSTDefaultScatterTable> kWaitingOnQuestStart;
    BSSpinLock kWaitingOnQuestStageLock;
    BSTHashMap<unsigned int, BSTSmartPointer<QuestMgrInternal::WaitingOnQuestStageScripts>, BSTDefaultScatterTable> kWaitingOnQuestStage;
    BSSpinLock kWaitingOnProcessEventLock;
    BSTHashMap<unsigned int, BSTSmartPointer<QuestMgrInternal::WaitingOnProcessEventScripts>, BSTDefaultScatterTable> kWaitingOnProcessEvent;
};
}

// src: PC_PDB_2019 0x14134a690
bool GameScript::QuestCallbackMgr::LoadGame(const BSStorage& akStorage)
{
    unsigned int uiquestFormID = 0;
    unsigned int uiCount = 0;
    bool bResult;
    {
        BSAutoLock<BSSpinLock> lock(kWaitingOnQuestStartLock);
        bResult = akStorage.ReadData(uiCount);
        BSTSmartPointer<QuestMgrInternal::WaitingOnQuestStartScripts> pitem;
        for (unsigned int i = 0; i < uiCount && bResult; ++i) {
            bResult = ReadFormIDFromSave(akStorage, uiquestFormID);
            if (bResult) {
                pitem = new QuestMgrInternal::WaitingOnQuestStartScripts();
                bResult = pitem->Load(akStorage);
                if (bResult)
                    kWaitingOnQuestStart.SetAt(uiquestFormID, pitem);
            }
        }
    }
    if (bResult) {
        {
            BSAutoLock<BSSpinLock> lock(kWaitingOnQuestStageLock);
            bResult = akStorage.ReadData(uiCount);
            BSTSmartPointer<QuestMgrInternal::WaitingOnQuestStageScripts> pitem;
            for (unsigned int i = 0; i < uiCount && bResult; ++i) {
                bResult = ReadFormIDFromSave(akStorage, uiquestFormID);
                if (bResult) {
                    pitem = new QuestMgrInternal::WaitingOnQuestStageScripts(uiquestFormID);
                    bResult = pitem->Load(akStorage);
                    if (bResult)
                        kWaitingOnQuestStage.SetAt(uiquestFormID, pitem);
                }
            }
        }
        if (bResult) {
            BSAutoLock<BSSpinLock> lock(kWaitingOnProcessEventLock);
            unsigned int uieventID = 0;
            bResult = akStorage.ReadData(uiCount);
            BSTSmartPointer<QuestMgrInternal::WaitingOnProcessEventScripts> pitem;
            for (unsigned int i = 0; i < uiCount && bResult; ++i) {
                bResult = ReadFormIDFromSave(akStorage, uieventID);
                if (bResult) {
                    pitem = new QuestMgrInternal::WaitingOnProcessEventScripts();
                    bResult = pitem->Load(akStorage);
                    if (bResult)
                        kWaitingOnProcessEvent.SetAt(uieventID, pitem);
                }
            }
        }
    }
    return bResult;
}
