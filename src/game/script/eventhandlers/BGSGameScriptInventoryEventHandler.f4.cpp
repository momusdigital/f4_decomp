// Functions of game/script/eventhandlers/BGSGameScriptInventoryEventHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "BSFixedString.h"
#include <functional>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTSetKeyValuePolicy.h"
#include "shared/VarType.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include "TESForm.h"
#include "BSTEventSource.h"
#include "NiPointer.h"
#include "TESObjectREFR.h"
#include "shared/BSTScatterTableBase.h"
#include "types/HolotapeChatterEvent.h"
#include "types/TESContainerChangedEvent.h"
#include "types/HolotapePlayEvent.h"

// @f4 0x141326bb0  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:330
namespace ns_GameScript_InventoryEventHandler_DropAllRunningData {
extern __declspec(thread) int etMemContextS;

struct AllocationTagScope {
    int previous;
    AllocationTagScope(int tag) { previous = etMemContextS; etMemContextS = tag; }
    ~AllocationTagScope() { etMemContextS = previous; }
};

struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { lock->Lock(0); }
    ~AutoLock() { if (lock) lock->Unlock(); }
};

struct FilterEntry {
    void* key;
    void* value;
    FilterEntry* next;
};

struct InventoryEventHandler {
    char pad_00[0x40];
    BSSpinLock filterLock;
    char pad_48[0xc];
    uint32_t count;
    uint32_t freeCount;
    uint32_t freeIndex;
    char pad_60[0x10];
    FilterEntry* entries;
    void DropAllRunningData();
};

void BSTScatterTableKernel_NoOpFunctor_InventoryFilter(FilterEntry* entry, void** value);
void BSTScatterTableDefaultKVStorage_dtor_InventoryFilter(FilterEntry* entry);

void InventoryEventHandler::DropAllRunningData()
{
    AllocationTagScope tag(0x12);
    AutoLock guard(&filterLock);
    FilterEntry* entry = entries;
    if (entry) {
        uint32_t remaining = count;
        if (remaining) {
            do {
                remaining--;
                if (entry->next) {
                    BSTScatterTableKernel_NoOpFunctor_InventoryFilter(entry, &entry->value);
                    entry->next = 0;
                    BSTScatterTableDefaultKVStorage_dtor_InventoryFilter(entry);
                }
                entry++;
            } while (remaining);
        }
    } else {
        count = 0;
    }
    freeCount = count;
    freeIndex = count;
}
}   // namespace ns_GameScript_InventoryEventHandler_DropAllRunningData

// @f4 0x141326cb0  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:341
namespace ns_GameScript_InventoryEventHandler_SaveGame {
namespace BSStorageDefs {
enum ErrorCode { kSuccess = 0 };
struct StreamBuffer {
  void *pStart;
  void *pEnd;
  char *pCurrent;
};
} // namespace BSStorageDefs
class BSStorage {
public:
  virtual ~BSStorage();
  virtual void FUN_vslot1();
  virtual void FUN_vslot2();
  virtual void FUN_vslot3();
  virtual void FUN_vslot4();
  virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiSize, const void *apData);

  BSStorageDefs::ErrorCode WriteData(unsigned __int64 auiSize, const void *apData) {
    BSStorageDefs::ErrorCode eResult;
    if (UseStreamBuffer && upStreamBuffer) {
      eResult = PrepareStreamBuffer(auiSize);
      if (eResult == BSStorageDefs::kSuccess) {
        BSStorageDefs::StreamBuffer *pBuffer = upStreamBuffer;
        *reinterpret_cast<unsigned int *>(pBuffer->pCurrent) = *static_cast<const unsigned int *>(apData);
        pBuffer->pCurrent += auiSize;
      }
    } else {
      eResult = Write(auiSize, apData);
    }
    return eResult;
  }

protected:
  BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);

public:
  BSIntrusiveRefCounted kRefCount;
  BSStorageDefs::StreamBuffer *upStreamBuffer;
  bool UseStreamBuffer;
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *pObject;
};
namespace BSScript {
class Object;
class IVirtualMachine;
class IVMSaveLoadInterface {
public:
  virtual ~IVMSaveLoadInterface();
};
} // namespace BSScript

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}
template <class Key, class Value> struct BSTScatterTableEntry {
  Key kKey;
  Value kValue;
  BSTScatterTableEntry *pNext;
};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Key, class Value> class BSTScatterTable {
public:
  typedef BSTScatterTableEntry<Key, Value> entry_type;
  class const_iterator {
  public:
    const_iterator(entry_type *apData, unsigned int auiCapacity) : pEntry(0), pEnd(0) {
      if (apData) {
        pEntry = apData;
        pEnd = apData + auiCapacity;
        while (!Done())
          ++pEntry;
      }
    }
    bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
    const_iterator &operator++() {
      do {
        ++pEntry;
      } while (pEntry < pEnd && !pEntry->pNext);
      return *this;
    }
    bool operator!=(const const_iterator &rhs) const { return pEntry != rhs.pEntry; }
    // The end position.
    const_iterator(entry_type *apEntry) : pEntry(apEntry), pEnd(apEntry) {}
    entry_type *pEntry;
    entry_type *pEnd;
  };
  template <class F> __forceinline void ForEach(F &arFunctor) const {
    const_iterator it = begin();
    const_iterator itEnd = end();
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
      eResult = arFunctor.BGSGameScriptInventoryEventHandler_lambda_131d4fd0_operator_call(it.pEntry->kKey, it.pEntry->kValue);
  }
  const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
  const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
  unsigned int QSize() const { return uiCapacity - uiFree; }

  unsigned int uiPad00;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiGood;
  entry_type *pSentinel;
  unsigned __int64 uiAllocatorPad;
  entry_type *pEntries;
};
template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTable<Key, Value> {};

struct BSTSingletonSDMBase {};
struct TESEquipEvent;
class GameVM;

namespace GameScript {
class HandlePolicy;
namespace Internal {
class InventoryFilter;
}
class InventoryEventHandler : public BSTEventSink<HolotapeChatterEvent>,
                              public BSTEventSink<HolotapePlayEvent>,
                              public BSTEventSink<TESContainerChangedEvent>,
                              public BSTEventSink<TESEquipEvent>,
                              public BSTSingletonSDM<InventoryEventHandler, BSTSingletonSDMOpStaticBuffer> {
public:
  typedef BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<Internal::InventoryFilter> > FilterMap;
  // The SaveGame lambda's captures; its call operator is out of line (a lambda type cannot be named here).
  struct SaveFilterFunctor {
    BSContainer::ForEachResult BGSGameScriptInventoryEventHandler_lambda_131d4fd0_operator_call(const BSTSmartPointer<BSScript::Object> &arObject,
                       const BSTSmartPointer<Internal::InventoryFilter> &arFilter) const;
    bool *pbResult;
    BSStorage *pStorage;
    const BSScript::IVMSaveLoadInterface *pInterface;
  };

  bool SaveGame(const BSScript::IVMSaveLoadInterface &arInterface, BSStorage &arStorage) const;

  GameVM *prGameVM;
  HandlePolicy *prHandlePolicy;
  BSTSmartPointer<BSScript::IVirtualMachine> pVM;
  mutable BSSpinLock InventoryFilterLock;
  FilterMap InventoryFilters;
};

// src: PC_PDB_2019 0x141326cb0
bool InventoryEventHandler::SaveGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, BSStorage &arStorage) const {
  BSAutoLock<BSSpinLock> kLock(InventoryFilterLock);
  unsigned int uiCount = InventoryFilters.QSize();
  bool bretVal = arStorage.WriteData(4, &uiCount) == BSStorageDefs::kSuccess;
  if (bretVal) {
    SaveFilterFunctor saveFunctor = {&bretVal, &arStorage, &aSaveLoadInterface};
    InventoryFilters.ForEach(saveFunctor);
  }
  return bretVal;
}
} // namespace GameScript
}   // namespace ns_GameScript_InventoryEventHandler_SaveGame

// @f4 0x141327160  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:430
namespace ns_GameScript_InventoryEventHandler_AddInventoryEventFilter {
extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

extern uint32_t BSTScatterTableKernel_deadbeef_uint_BSTSetKeyValuePolicy;


namespace BSScript {
class Object {
public:
    void IncRef();
    unsigned int DecRef();
};
}

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;
template <class K>
class BSTSet;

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
    bool operator==(const BSTSmartPointer& other) const { return pPtr == other.pPtr; }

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
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}



template <class K, class V, class Storage>
struct BSTScatterTableEntry {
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
        BSCRC32::GenerateCRC(hash, *reinterpret_cast<const unsigned __int64*>(&key), 0);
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

// @f4-second-body 0x14132c610

template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (!entry->next) {
            new (&entry->first) Key(key);
            new (&entry->second) Value(value);
            entry->next = sentinel;
            --freeCount;
            return true;
        }
        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->first, key)) {
                functor(current->second);
                current->second = value;
                return true;
            }
            current = current->next;
        } while (current != sentinel);
        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->first));
            if (entry == home) {
                new (&fresh->first) Key(key);
                new (&fresh->second) Value(value);
                fresh->next = entry->next;
                entry->next = fresh;
            } else {
                while (home->next != entry)
                    home = home->next;
                memcpy_s(fresh, sizeof(Entry), entry, sizeof(Entry));
                home->next = fresh;
                new (&entry->first) Key(key);
                new (&entry->second) Value(value);
                entry->next = sentinel;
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

    BSTScatterTableBase() : BSTScatterTableKernel<Traits>(reinterpret_cast<typename Kernel::Entry*>(&BSTScatterTableKernel_deadbeef_uint_BSTSetKeyValuePolicy)) { this->entries = 0; }
protected:
    ~BSTScatterTableBase();
    template <class K, class V, template <class, class> class Table>
    friend class BSTHashMap;
    template <class K>
    friend class BSTSet;
public:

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

template <class K>
class BSTSet {
public:
    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, K, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, K, BSTSetKeyValuePolicy> >, 8> > table;
};

namespace GameScript {
namespace Internal {
class InventoryFilter : public BSIntrusiveRefCounted {
public:
    InventoryFilter() {}

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    void AddFilter(const TESForm* apFilter);

    BSTSet<unsigned int> kFormIDs;
};
}

class InventoryEventHandler {
public:
    void AddInventoryEventFilter(const BSTSmartPointer<BSScript::Object>& apObject, const TESForm* apFilter);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    BSSpinLock kFilterLock;
    BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<Internal::InventoryFilter>, BSTDefaultScatterTable> kFilters;
};

// src: PC_PDB_2019 0x141327160
void InventoryEventHandler::AddInventoryEventFilter(const BSTSmartPointer<BSScript::Object>& apObject, const TESForm* apFilter)
{
    AutoMemContext context(0x12);
    BSAutoLock<BSSpinLock> lock(kFilterLock);

    BSTSmartPointer<Internal::InventoryFilter> pfilter;
    if (!kFilters.GetAt(apObject, pfilter) || !pfilter) {
        pfilter = new Internal::InventoryFilter();
        kFilters.SetAt(apObject, pfilter);
    }
    pfilter->AddFilter(apFilter);
}
}
}   // namespace ns_GameScript_InventoryEventHandler_AddInventoryEventFilter

// @f4 0x1413273c0  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:446
namespace ns_GameScript_InventoryEventHandler_RemoveInventoryEventFilter {
// GameScript::InventoryEventHandler::RemoveInventoryEventFilter (0x1413273c0): takes one form out of a script
// object's inventory event filter, and drops the filter once it is empty.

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
    bool BSTHashMapBase_Remove_InventoryFilter(const Key& akKey);     // BSTHashMapBase<...>::Remove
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


namespace BSScript
{
    class Object;
}

namespace GameScript
{
    namespace Internal
    {
        // The forms a script object listens for in inventory events.
        class InventoryFilter
        {
        public:
            void IncRef() { _InterlockedIncrement(&uiRefCount); }
            long DecRef() { return _InterlockedDecrement(&uiRefCount); }
            bool Empty() const { return kForms.QSize() == 0; }
            void RemoveFilter(const TESForm* apForm);

            void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

            volatile long uiRefCount;       // 00
            char cPad04[0xc];
            struct FormSet : public BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, BSTSetKeyValuePolicy,
                                                                             BSTScatterTableDefaultHashPolicy<unsigned int>,
                                                                             BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTSetKeyValuePolicy> >,
                                                                             8> >
            {
                ~FormSet() { BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy(); }
                void BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy();       // ~BSTScatterTableBase
            } kForms;                       // 10
        };
    }

    class InventoryEventHandler
    {
    public:
        void RemoveInventoryEventFilter(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject, const TESForm* apFilter);

        char cPad00[0x40];
        BSSpinLock InventoryFilterLock;     // 40
        BSTHashMap<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
                   BSTSmartPointer<Internal::InventoryFilter, BSTSmartPointerIntrusiveRefCount> > InventoryFilters;   // 48
    };
}

// src: PC_PDB_2019 0x1413273c0
void GameScript::InventoryEventHandler::RemoveInventoryEventFilter(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject, const TESForm* apFilter)
{
    MemoryContextScope kContext(0x12);
    BSAutoLock<BSSpinLock> kLock(InventoryFilterLock);
    BSTSmartPointer<Internal::InventoryFilter> pFilter;
    if (InventoryFilters.GetValue(apObject, pFilter) && pFilter)
    {
        pFilter->RemoveFilter(apFilter);
        if (pFilter->Empty())
            InventoryFilters.BSTHashMapBase_Remove_InventoryFilter(apObject);
    }
}
}   // namespace ns_GameScript_InventoryEventHandler_RemoveInventoryEventFilter

// @f4 0x141327540  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:461
namespace ns_GameScript_InventoryEventHandler_RemoveAllInventoryEventFilters {
// GameScript::InventoryEventHandler::RemoveAllInventoryEventFilters (0x141327540): drops every inventory event
// filter a script object registered.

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
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    // Lets go of the object, deleting it with its last reference.
    void Reset()
    {
        T* pOld = pPtr;
        if (pOld)
        {
            pPtr = 0;
            if (!_InterlockedDecrement(&pOld->uiRefCount))
                delete pOld;
        }
    }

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

namespace BSScript
{
    class Object;
}

namespace GameScript
{
    namespace Internal
    {
        class InventoryFilter;
    }

    class InventoryEventHandler
    {
    public:
        void RemoveAllInventoryEventFilters(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject);

        char cPad00[0x40];
        BSSpinLock InventoryFilterLock;     // 40
        BSTHashMap<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
                   BSTSmartPointer<Internal::InventoryFilter, BSTSmartPointerIntrusiveRefCount> > InventoryFilters;   // 48
    };
}

// src: PC_PDB_2019 0x141327540
void GameScript::InventoryEventHandler::RemoveAllInventoryEventFilters(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject)
{
    MemoryContextScope kContext(0x12);
    BSAutoLock<BSSpinLock> kLock(InventoryFilterLock);
    const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>* const& rpObject = &apObject;
    InventoryFilters.Remove(*rpObject);
}
}   // namespace ns_GameScript_InventoryEventHandler_RemoveAllInventoryEventFilters

// @f4 0x141327ad0  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:687
namespace ns_GameScript_InventoryEventHandler_ProcessEvent_HolotapePlayEvent {
typedef unsigned __int64 VMHandle;
enum BSEventNotifyControl { kContinue, kStop };
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const E &, BSTEventSource<E> *);
};
class GameVM;
class TESForm {
public:
  char formData[0x1a];
  unsigned char formType;
};
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;
};
class TESObjectREFR {
public:
  char formData[0x20];
  NiRefObject handleRef;
};
struct HolotapePlayEvent {
  TESForm *form;
  NiPointer<TESObjectREFR> player;
  unsigned targetFormID;
  unsigned short effectID;
};
struct TESEquipEvent;
namespace BSScript {
class Object;
class Variable;
class IStackCallbackFunctor {
public:
  virtual ~IStackCallbackFunctor();
  long refs;
  unsigned DecRefCount() { return _InterlockedDecrement(&refs); }
};
} // namespace BSScript
template <class T> class BSScrapArray;
template <class T> class ScriptPointer {
  T *ptr;
  static void ReleaseIfSet(T *p) {
    if (p && p->DecRefCount() == 0)
      delete p;
  }

public:
  ScriptPointer() : ptr(0) {}
  ~ScriptPointer() { ReleaseIfSet(ptr); }
};
namespace GameScript {
class SingleObjectRefrHandleArgument;
}
using GameScript::SingleObjectRefrHandleArgument;
typedef std::function<bool(BSScrapArray<BSScript::Variable> &)> ArgFunction;
extern ArgFunction BSCore_CreateThreadScrapFunction_SingleObjectRefrHandleArgument(SingleObjectRefrHandleArgument &&);
struct Arguments {
  ArgFunction fn;
  Arguments(SingleObjectRefrHandleArgument &&a)
      : fn(BSCore_CreateThreadScrapFunction_SingleObjectRefrHandleArgument(static_cast<SingleObjectRefrHandleArgument &&>(a))) {}
};
struct Filter {
  std::function<bool(const ScriptPointer<BSScript::Object> &)> fn;
};
typedef ScriptPointer<BSScript::IStackCallbackFunctor> Callback;
namespace BSScript {
class IVirtualMachine {
public:
  void **methods;
  void SendEvent(VMHandle handle, const BSFixedString &name,
                 const Arguments &args, const Filter &filter,
                 const Callback &callback) {
    typedef void (*Send)(IVirtualMachine *, VMHandle, const BSFixedString &,
                         const Arguments &, const Filter &, const Callback &);
    reinterpret_cast<Send>(methods[43])(this, handle, name, args, filter,
                                        callback);
  }
};
} // namespace BSScript
using BSScript::IVirtualMachine;
struct HandlePolicy {
  void **methods;
  VMHandle GetHandle(unsigned type, const TESForm *form) {
    typedef VMHandle (*Get)(HandlePolicy *, unsigned, const TESForm *);
    return reinterpret_cast<Get>(methods[7])(this, type, form);
  }
};
namespace GameScript {
class SingleObjectRefrHandleArgument {
public:
  TESObjectREFR *object;
  IVirtualMachine *vm;
  ~SingleObjectRefrHandleArgument() {
    if (object) {
      NiRefObject *base = &object->handleRef;
      long count = _InterlockedExchangeAdd(&base->m_uiRefCount, -1) - 1;
      if ((count & 0x3ff) == 0)
        base->DeleteThis();
    }
  }
};
} // namespace GameScript

extern SingleObjectRefrHandleArgument
GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer(const NiPointer<TESObjectREFR> &, IVirtualMachine &);
extern VMHandle GameScript_HandlePolicy_GetHandleForInventoryID(unsigned short, unsigned);
extern void GameVM_SendEventToRelated(const GameVM *, VMHandle, const BSFixedString &,
                          const Arguments &, const Filter &, const Callback &);
extern void GameVM_SendEventToObjectAndRelated(const GameVM *, VMHandle, const BSFixedString &,
                          const Arguments &, const Filter &, const Callback &);
extern BSFixedString sOnHolotapePlayEventC;
extern __declspec(thread) unsigned etMemContextS;

struct ScriptContext {
  unsigned previous;
  ScriptContext() : previous(etMemContextS) { etMemContextS = 18; }
  ~ScriptContext() { etMemContextS = previous; }
};
namespace GameScript {
class InventoryEventHandler : public BSTEventSink<HolotapeChatterEvent>,
                              public BSTEventSink<HolotapePlayEvent>,
                              public BSTEventSink<TESContainerChangedEvent>,
                              public BSTEventSink<TESEquipEvent> {
  char singleton;
  GameVM &rGameVM;
  HandlePolicy &rHandlePolicy;
  IVirtualMachine *pVM;

public:
  virtual BSEventNotifyControl
  ProcessEvent(const HolotapePlayEvent &arEvt,
               BSTEventSource<HolotapePlayEvent> *);
};

// src: PC_PDB_2019 0x141327ad0
BSEventNotifyControl
InventoryEventHandler::ProcessEvent(const HolotapePlayEvent &arEvt,
                                    BSTEventSource<HolotapePlayEvent> *) {
  ScriptContext context;
  if (arEvt.effectID || arEvt.form) {
    bool hasEffect = arEvt.effectID != 0;
    if (hasEffect) {
      VMHandle effect = GameScript_HandlePolicy_GetHandleForInventoryID(arEvt.effectID, arEvt.targetFormID);
      Filter filter;
      pVM->SendEvent(effect, sOnHolotapePlayEventC, GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer(arEvt.player, *pVM),
                     filter, Callback());
    }
    if (arEvt.form) {
      VMHandle handle =
          rHandlePolicy.GetHandle(arEvt.form->formType, arEvt.form);
      if (hasEffect) {
        Filter filter;
        GameVM_SendEventToRelated(&rGameVM, handle, sOnHolotapePlayEventC,
                      GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer(arEvt.player, *pVM), filter, Callback());
      } else {
        Filter filter;
        GameVM_SendEventToObjectAndRelated(&rGameVM, handle, sOnHolotapePlayEventC,
                      GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer(arEvt.player, *pVM), filter, Callback());
      }
    }
  }
  return kContinue;
}
} // namespace GameScript
}   // namespace ns_GameScript_InventoryEventHandler_ProcessEvent_HolotapePlayEvent

// @f4 0x141328570  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:587
namespace ns_GameScript_InventoryEventHandler_ProcessEvent_TESEquipEvent {
typedef unsigned __int64 VMHandle;
enum BSEventNotifyControl { kContinue, kStop };
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const E &, BSTEventSource<E> *);
};
class GameVM;
class BSFixedString;
extern BSFixedString *BSFixedString_ctor_2(BSFixedString *, const BSFixedString &);
extern void BSFixedString_dtor(BSFixedString *);
class BSFixedString {
public:
  const char *data;
  BSFixedString(const BSFixedString &key) { BSFixedString_ctor_2(this, key); }
  ~BSFixedString() { BSFixedString_dtor(this); }
};
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;
};
class TESObjectREFR {
public:
  void **methods;
  char formData[0xc];
  unsigned formID;
  char formFlags[2];
  unsigned char formType;
  char refData[5];
  NiRefObject handleRef;
};
class TESForm {
public:
  void **methods;
  char formData[0xc];
  unsigned formID;
  char formFlags[2];
  unsigned char formType;
  TESObjectREFR *AsReference() {
    typedef TESObjectREFR *(*Get)(TESForm *);
    return reinterpret_cast<Get>(methods[51])(this);
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
};
struct TESEquipEvent {
  NiPointer<TESObjectREFR> actor;
  unsigned baseObject;
  unsigned originalRefr;
  unsigned short uniqueID;
  bool equipped;
};
namespace BSScript {
class Object;
class Variable;
class IStackCallbackFunctor {
public:
  virtual ~IStackCallbackFunctor();
  long refs;
  unsigned DecRefCount() { return _InterlockedDecrement(&refs); }
};
} // namespace BSScript
template <class T> class BSScrapArray;
template <class T> class ScriptPointer {
  T *ptr;
  static void ReleaseIfSet(T *p) {
    if (p && p->DecRefCount() == 0)
      delete p;
  }

public:
  ScriptPointer() : ptr(0) {}
  ~ScriptPointer() { ReleaseIfSet(ptr); }
};
namespace GameScript {
class SingleActorArgument;
}
using GameScript::SingleActorArgument;
template <class T> struct BSTThreadScrapSTLAllocator {
  ~BSTThreadScrapSTLAllocator() {}
};
struct ArgImpl;
struct ArgMethods {
  void *operations[4];
  void (*destroy)(ArgImpl *, bool);
};
struct ArgImpl {
  ArgMethods *methods;
  ArgImpl(ArgMethods *m) : methods(m) {}
};
struct ArgFunction {
  void *storage[3];
  ArgImpl *impl;
  ~ArgFunction() {
    if (impl) {
      impl->methods->destroy(impl, static_cast<void *>(impl) != storage);
      impl = 0;
    }
  }
};
extern ArgFunction BSCore_CreateThreadScrapFunction_SingleActorArgument(SingleActorArgument &&);
struct Arguments {
  ArgFunction fn;
  Arguments(SingleActorArgument &&a)
      : fn(BSCore_CreateThreadScrapFunction_SingleActorArgument(static_cast<SingleActorArgument &&>(a))) {}
  typedef BSTThreadScrapSTLAllocator<void> Alloc;
  template <class C> void Reset(const C &capture, Alloc) {
    fn.impl = new typename C::Impl(capture);
  }
  template <class C> Arguments(const C &capture) { Reset(capture, Alloc()); }
};
struct Filter {
  std::function<bool(const ScriptPointer<BSScript::Object> &)> fn;
};
typedef ScriptPointer<BSScript::IStackCallbackFunctor> Callback;
namespace BSScript {
class IVirtualMachine {
public:
  void **methods;
  void SendEvent(VMHandle handle, const BSFixedString &name,
                 const Arguments &args, const Filter &filter,
                 const Callback &callback) {
    typedef void (*Send)(IVirtualMachine *, VMHandle, const BSFixedString &,
                         const Arguments &, const Filter &, const Callback &);
    reinterpret_cast<Send>(methods[43])(this, handle, name, args, filter,
                                        callback);
  }
};
} // namespace BSScript
using BSScript::IVirtualMachine;
struct HandlePolicy {
  void **methods;
  VMHandle GetHandle(unsigned type, const void *form) {
    typedef VMHandle (*Get)(HandlePolicy *, unsigned, const void *);
    return reinterpret_cast<Get>(methods[7])(this, type, form);
  }
};
namespace GameScript {
class SingleActorArgument {
public:
  TESObjectREFR *object;
  IVirtualMachine *vm;
  ~SingleActorArgument() {
    if (object) {
      NiRefObject *base = &object->handleRef;
      long count = _InterlockedExchangeAdd(&base->m_uiRefCount, -1) - 1;
      if ((count & 0x3ff) == 0)
        base->DeleteThis();
    }
  }
};
} // namespace GameScript

extern SingleActorArgument GameScript_SingleActorArgument_ctor_NiPointer(const NiPointer<TESObjectREFR> &,
                                         IVirtualMachine &);
extern VMHandle GameScript_HandlePolicy_GetHandleForInventoryID(unsigned short, unsigned);
extern TESForm *TESForm_GetFormByNumericID(unsigned);
extern void GameVM_SendEventToRelated(const GameVM *, VMHandle, const BSFixedString &,
                          const Arguments &, const Filter &, const Callback &);
extern void GameVM_SendEventToObjectAndRelated(const GameVM *, VMHandle, const BSFixedString &,
                          const Arguments &, const Filter &, const Callback &);
extern BSFixedString sOnEquippedEventC, sOnItemEquippedEventC, sOnItemUnequippedEventC,
    sOnUnequippedEventC;
extern __declspec(thread) unsigned etMemContextS;

struct ScriptContext {
  unsigned previous;
  ScriptContext() : previous(etMemContextS) { etMemContextS = 18; }
  ~ScriptContext() { etMemContextS = previous; }
};
extern ArgMethods std_Func_impl_vftable_lambda_0bc23d5b;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_GetThreadScrapHeap(void *);
extern void *ScrapHeap_Allocate(void *, size_t, size_t);
namespace GameScript {
class InventoryEventHandler;
}
struct ActorArguments;
struct ActorCapture {
  typedef ActorArguments Impl;
  TESForm **baseObject;
  GameScript::InventoryEventHandler *handler;
  TESObjectREFR **reference;
};
struct ActorArguments : ArgImpl {
  ActorCapture capture;
  typedef BSTThreadScrapSTLAllocator<ActorArguments> Allocator;
  Allocator allocator;
  ActorArguments(const ActorCapture &c, Allocator a = Allocator())
      : ArgImpl(&std_Func_impl_vftable_lambda_0bc23d5b), capture(c), allocator(a) {}
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
  }
};
namespace GameScript {
class InventoryEventHandler : public BSTEventSink<HolotapeChatterEvent>,
                              public BSTEventSink<HolotapePlayEvent>,
                              public BSTEventSink<TESContainerChangedEvent>,
                              public BSTEventSink<TESEquipEvent> {
  char singleton;
  GameVM &rGameVM;
  HandlePolicy &rHandlePolicy;
  IVirtualMachine *pVM;

public:
  virtual BSEventNotifyControl
  ProcessEvent(const TESEquipEvent &arEvt, BSTEventSource<TESEquipEvent> *);
};

// src: PC_PDB_2019 0x141328570
BSEventNotifyControl
InventoryEventHandler::ProcessEvent(const TESEquipEvent &arEvt,
                                    BSTEventSource<TESEquipEvent> *) {
  ScriptContext context;
  BSFixedString sactorFuncName(arEvt.equipped ? sOnItemEquippedEventC : sOnItemUnequippedEventC);
  TESForm *refForm = TESForm_GetFormByNumericID(arEvt.originalRefr);
  TESObjectREFR *prefr = refForm ? refForm->AsReference() : 0;
  VMHandle actor = rHandlePolicy.GetHandle(arEvt.actor.ptr->formType,
                                           arEvt.actor.ptr);
  TESForm *pbaseObj = TESForm_GetFormByNumericID(arEvt.baseObject);
  {
    Filter filter;
    ActorCapture capture = {&pbaseObj, this, &prefr};
    Arguments args(capture);
    GameVM_SendEventToObjectAndRelated(&rGameVM, actor, sactorFuncName, args, filter, Callback());
  }
  if (arEvt.uniqueID || prefr) {
    BSFixedString sobjFuncName(arEvt.equipped ? sOnEquippedEventC : sOnUnequippedEventC);
    bool hasUniqueID = arEvt.uniqueID != 0;
    if (hasUniqueID) {
      VMHandle effect = GameScript_HandlePolicy_GetHandleForInventoryID(arEvt.uniqueID, arEvt.actor.ptr->formID);
      Filter filter;
      pVM->SendEvent(effect, sobjFuncName, GameScript_SingleActorArgument_ctor_NiPointer(arEvt.actor, *pVM),
                     filter, Callback());
    }
    if (prefr) {
      VMHandle handle = rHandlePolicy.GetHandle(prefr->formType, prefr);
      if (hasUniqueID) {
        Filter filter;
        GameVM_SendEventToRelated(&rGameVM, handle, sobjFuncName,
                      GameScript_SingleActorArgument_ctor_NiPointer(arEvt.actor, *pVM), filter, Callback());
      } else {
        Filter filter;
        GameVM_SendEventToObjectAndRelated(&rGameVM, handle, sobjFuncName,
                      GameScript_SingleActorArgument_ctor_NiPointer(arEvt.actor, *pVM), filter, Callback());
      }
    }
  }
  return kContinue;
}
} // namespace GameScript
}   // namespace ns_GameScript_InventoryEventHandler_ProcessEvent_TESEquipEvent

// @f4 0x141329d60  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:545
namespace ns_BGSGameScriptInventoryEventHandler_lambda_ffd3f523_operator_call {
// Private stand-in types (no shared BSScript header).
struct ScriptVariable;
struct SCRIPT_LOCAL {
  union {
    unsigned __int64 bits;
    unsigned uiID;
  };
  explicit SCRIPT_LOCAL(unsigned aType) {
    bits = 0;
    uiID = aType;
  }
};
extern void BSScript_Variable_Cleanup(ScriptVariable *self);  // BSScript::Variable::Cleanup
// BSScript::TypeInfo::GetRawType: declared over the address of the variable (its TypeInfo sits at offset 0, the
// listing passes rcx = the variable) because no shared BSScript header exists.
extern int BSScript_TypeInfo_GetRawType(const void *self);
struct ScriptVariable {
  SCRIPT_LOCAL type;
  unsigned __int64 value;
  explicit ScriptVariable(const SCRIPT_LOCAL &aType) : type(aType), value(0) {}
  ~ScriptVariable() { BSScript_Variable_Cleanup(this); }
};
struct ScriptVM;
struct Arguments {
  void *heap;
  ScriptVariable *entries;
  unsigned capacity;
  unsigned size;
};
// BSTArray<Variable, BSScrapArrayAllocator>::SetSize, on the private Arguments stand-in (no template in the kit):
// heap, data pointer, capacity, size.
extern bool BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(Arguments *self, unsigned aiNewSize);
// Not in the PDB mapping: script-object binders, declared from the call sites (rcx = hidden 16-byte Variable result,
// rdx = object, r8 = VM).
extern ScriptVariable BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptInventoryEventHandler(void *aObject, ScriptVM *aVM);
extern ScriptVariable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptInventoryEventHandler(void *aObject, ScriptVM *aVM);

extern __declspec(thread) unsigned etMemContextS;  // thread memory context
struct ScriptContext {
  unsigned previous;
  ScriptContext() : previous(etMemContextS) { etMemContextS = 0x12; }
  ~ScriptContext() { etMemContextS = previous; }
};

struct EventOwner {
  char pad[0x38];
  ScriptVM *vm;
};
struct EventData {
  char pad[0xc];
  unsigned count;
};
// Captures of the lambda, in capture order.
struct Closure {
  EventOwner *owner;
  void **first;
  EventData *data;
  void **second;
};

// Variable move assignment: swap both words, the old value is cleaned up by the temporary's destructor.
// __forceinline: the listing has the swap inline at every site.
static __forceinline void takeValue(ScriptVariable *output, ScriptVariable &bound) {
  SCRIPT_LOCAL newType = bound.type;
  bound.type = output->type;
  output->type = newType;
  unsigned __int64 newValue = bound.value;
  bound.value = output->value;
  output->value = newValue;
}

// src: PC_PDB_2019 0x141329d60 (<lambda_ffd3f5230f1f91b6b2078decebfc8bd4>::operator())
// The lambda body is the target itself, written as a plain function over its closure (the kit's lambda route):
// rcx = closure, rdx = arArgs, r8 = apTargetContainerForEvent.
bool BGSGameScriptInventoryEventHandler_lambda_ffd3f523_operator_call(Closure *self, Arguments &arArgs, void *apTargetContainerForEvent) {
  ScriptContext context;
  BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(&arArgs, 4);
  ScriptVM *vm = self->owner->vm;
  {
    ScriptVariable bound = BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptInventoryEventHandler(*self->first, vm);
    takeValue(&arArgs.entries[0], bound);
  }
  {
    unsigned count = self->data->count;
    ScriptVariable bound((SCRIPT_LOCAL(3)));
    if (BSScript_TypeInfo_GetRawType(&bound) == 3)
      bound.value = count;
    takeValue(&arArgs.entries[1], bound);
  }
  {
    ScriptVariable bound = BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptInventoryEventHandler(*self->second, vm);
    takeValue(&arArgs.entries[2], bound);
  }
  {
    ScriptVariable bound = BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptInventoryEventHandler(apTargetContainerForEvent, vm);
    takeValue(&arArgs.entries[3], bound);
  }
  return true;
}
}   // namespace ns_BGSGameScriptInventoryEventHandler_lambda_ffd3f523_operator_call

// @f4 0x141329f30  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:560
namespace ns_BGSGameScriptInventoryEventHandler_lambda_fde5815b_operator_call {

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiVal, unsigned int auiStart = 0);
}

extern "C"
{
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
}

class MemoryManager
{
protected:
    static void UpdateInitState(char* apInstance, unsigned int* apInitState);

public:
    void Deallocate(void* apMemory, bool abAligned);

    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
};

template <typename T>
struct BSTScatterTableDefaultHashPolicy
{
};



template <typename K, typename V, typename P, typename H, typename A, unsigned int N>
struct BSTScatterTableTraits
{
};


template <typename T>
class BSTSet : public BSTScatterTableBase<
    BSTScatterTableTraits<
        T,
        T,
        BSTSetKeyValuePolicy,
        BSTScatterTableDefaultHashPolicy<T>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<T, T, BSTSetKeyValuePolicy> >,
        8> >
{
public:
    ~BSTSet() {}
};

namespace GameScript
{
    namespace Internal
    {
        class InventoryFilter
        {
        public:
            volatile long m_refCount;
            uint32_t pad04;
            uint64_t unk08;
            BSTSet<unsigned int> m_filterSet;

            ~InventoryFilter() {}

            void IncRef()
            {
                _InterlockedIncrement(&m_refCount);
            }

            void DecRef()
            {
                if (_InterlockedDecrement(&m_refCount) == 0)
                {
                    this->~InventoryFilter();
                    MemoryManager::GetSingleton()->Deallocate(this, false);
                }
            }

            bool PassesFilter(const TESForm* apBaseObj, const TESObjectREFR* apRef) const;
        };
    }
}

template <typename T>
class BSTSmartPointer
{
public:
    T* m_ptr;

    BSTSmartPointer() : m_ptr(0) {}
    BSTSmartPointer(T* apPtr) : m_ptr(apPtr)
    {
        if (m_ptr)
        {
            m_ptr->IncRef();
        }
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : m_ptr(arOther.m_ptr)
    {
        if (m_ptr)
        {
            m_ptr->IncRef();
        }
    }
    ~BSTSmartPointer()
    {
        if (m_ptr)
        {
            m_ptr->DecRef();
        }
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (m_ptr != arOther.m_ptr)
        {
            T* pOld = m_ptr;
            m_ptr = arOther.m_ptr;
            if (m_ptr)
            {
                m_ptr->IncRef();
            }
            if (pOld)
            {
                pOld->DecRef();
            }
        }
        return *this;
    }

    T* operator->() const { return m_ptr; }
    operator bool() const { return m_ptr != 0; }
};

struct InventoryFilterEntry
{
    unsigned __int64 key;
    BSTSmartPointer<GameScript::Internal::InventoryFilter> value;
    InventoryFilterEntry* pNext;
};

struct InventoryFilterMap
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t m_uiSize;
    uint32_t m_uiFreeCount;
    uint32_t m_uiLastFree;
    const InventoryFilterEntry* m_pSentinel;
    uint64_t unk20;
    InventoryFilterEntry* m_pEntries;
};

struct BGSGameScriptInventoryEventHandler
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    BSSpinLock m_lock;
    InventoryFilterMap m_filterMap;
};

struct InventoryEventFilterFunctor
{
    BGSGameScriptInventoryEventHandler* m_pHandler;
    const TESForm* const* m_ppBaseObj;
    const TESObjectREFR* const* m_ppRef;

    bool operator()(const unsigned __int64* apObject) const;
};

// src: PC_PDB_2019 0x141329f30
bool InventoryEventFilterFunctor::operator()(const unsigned __int64* apObject) const
{
    bool bResult = false;
    BSAutoLock<BSSpinLock> lock(m_pHandler->m_lock);

    BSTSmartPointer<GameScript::Internal::InventoryFilter> spFilter;
    const InventoryFilterMap& map = m_pHandler->m_filterMap;

    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, *apObject, 0);

    InventoryFilterEntry* pFound = 0;
    if (map.m_pEntries)
    {
        InventoryFilterEntry* pEntry = &map.m_pEntries[uiHash & (map.m_uiSize - 1)];
        if (pEntry && pEntry->pNext != 0)
        {
            do
            {
                if (pEntry->key == *apObject)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
            } while (pEntry && pEntry != map.m_pSentinel);
        }
    }

    bool bFound = (pFound != 0);
    if (bFound)
    {
        spFilter = pFound->value;
    }

    if (bFound && spFilter)
    {
        bResult = spFilter->PassesFilter(*m_ppBaseObj, *m_ppRef);
    }

    return bResult;
}
}   // namespace ns_BGSGameScriptInventoryEventHandler_lambda_fde5815b_operator_call

// @f4 0x14132a950  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptInventoryEventHandler {
struct ObjectTypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;
};

struct TypePtr {
    ObjectTypeInfo* ptr;
    TypePtr() : ptr(0) {}
    ~TypePtr() {
        ObjectTypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct Variable {
    VarType type;
    uint64_t value;
};

struct IObjectHandlePolicy {
    virtual void v0(); virtual void HandleIsType(); virtual void GetHandleType(); virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable(); virtual void ShouldAttemptToCleanHandle(); virtual void EmptyHandle();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct IVirtualMachine {
    virtual void v0(); virtual void SetLoader(); virtual void SetLinkedCallback(); virtual void Update();
    virtual void UpdateTasklets(); virtual void SetOverstressed(); virtual void IsCompletelyFrozen(); virtual void RegisterObjectType();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, ObjectTypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void GetTypeIDForScriptObject(); virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType(); virtual void TypeIsValid(); virtual void ReloadType(); virtual void TasksToJobs();
    virtual void CalculateFullReloadList(); virtual void GetScriptStructType(); virtual void GetScriptStructTypeNoLoad(); virtual void GetChildStructTypes();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void CreateStruct(); virtual void v25(); virtual void v26(); virtual void BindNativeMethod();
    virtual void v28(); virtual void v29(); virtual void ForEachBoundObject();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void MoveBoundObjects(); virtual void ResetAllBoundObjects(); virtual void CastObject(); virtual void SetPropertyValue();
    virtual void GetPropertyValue(); virtual void v37(); virtual void v38(); virtual void HandleImplementsEvent();
    virtual void AddEventRelay(); virtual void RemoveEventRelay(); virtual void RemoveAllEventRelays(); virtual void SendEvent();
    virtual void DispatchStaticCall(); virtual void v45(); virtual void v46(); virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent(); virtual void ReturnFromLatent(); virtual void GetErrorLogger();
    virtual IObjectHandlePolicy* GetPolicy();
};

extern "C" {
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
VarType* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(VarType* out, TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_TESForm_BGSGameScriptInventoryEventHandler(void** objPtr, void* obj, IObjectHandlePolicy* pol, IVirtualMachine* vm);
VarType* BSScript_TypeInfo_ctor_ObjectTypeInfo(VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(Variable* v);
void BSScript_Variable_FromObject_BSScriptVariable(Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct ObjPtr {
    void* ptr;
    ObjPtr() : ptr(0) {}
    ~ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

static inline void InitType(VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar(Variable* v, const VarType& t) {
    Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x0 and stores it in the output variable.
// src: reasoned name
Variable* BindScriptObject(Variable* out, void* obj, IVirtualMachine* arVM) {
    InitType(&out->type);
    out->value = 0;
    if (obj) {
        VarType vt;
        {
            TypePtr tp;
            VarType tmp;
            VarType def;
            VarType* p;
            if (arVM->ResolveType(0x0, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        ObjPtr objPtr;
        void* handle = arVM->GetPolicy()->GetHandle(0x0, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!arVM->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (arVM->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_TESForm_BGSGameScriptInventoryEventHandler(&objPtr.ptr, obj, arVM->GetPolicy(), arVM);
            }
        }
        if (objPtr.ptr) {
            VarType tmp2;
            ResetVar(out, *BSScript_TypeInfo_ctor_ObjectTypeInfo(&tmp2, info, false));
            BSScript_Variable_FromObject_BSScriptVariable(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptInventoryEventHandler
