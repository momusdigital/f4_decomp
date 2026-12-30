// Functions of shared/facegen/BSFaceGenModelMap in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "BSFixedString.h"
#include "BSNonReentrantSpinLock.h"
#include "BSTArray_inst.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include <intrin.h>
#include <string.h>
#include "shared/AlwaysMatch.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/HashEntry.h"
#include "shared/RefPtr.h"
#include "types/BSFaceGenModel.h"
#include "types/BSFaceGenModelMeshData.h"

// @f4 0x14067ff10  shared/facegen/BSFaceGenModelMap.cpp:67
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSFaceGenModelMap_SetAt_char {
// BSFaceGenModelMap::SetAt
// src: PC_PDB_2019 (0x14067ff10)

#define BSFIXEDSTRING_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64(void);


// src: PC_PDB_2019
class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) {
        pLock->LockForWrite();
    }
    ~BSAutoWriteLock() {
        if (pLock) {
            pLock->UnlockWrite();
        }
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019
namespace BSCRC32 {
    void GenerateCRC(unsigned int& auiCRC, uint64_t auiVal, unsigned int auiInit);
}

// src: PC_PDB_2019
class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) {
        _InterlockedIncrement(reinterpret_cast<long*>(&ms_uiObjects));
    }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }
    void DecRefCount() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) == 0) {
            DeleteThis();
        }
    }

    static unsigned int ms_uiObjects;
    unsigned int m_uiRefCount;
    unsigned char pad_000c[4];
};

// src: PC_PDB_2019
template <class T>
class NiPointer {
public:
    NiPointer() {}
    NiPointer(T* apObject) : m_pObject(apObject) {
        m_pObject->IncRefCount();
    }

    T* m_pObject;
};



// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(const Key& arKey) {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<uint64_t>(arKey.pData), 0);
        return uiHash;
    }
};


// src: PC_PDB_2019
template <class EntryType>
struct BSTScatterTableHeapAllocator {
    EntryType* pEntries;
};

// src: PC_PDB_2019
template <
    class Key,
    class Value,
    class Storage,
    class HashPolicy,
    class Allocator,
    unsigned int MinSize
>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
    typedef Allocator allocator_type;
};

// src: PC_PDB_2019
template <class Traits>
class BSTScatterTableKernel {
public:
    struct AlwaysMatchFunctor {};
    struct NoOpPreviousValueFunctor {};

    template <class Functor>
    bool ConditionalRemoveAt(
        typename Traits::entry_type* apEntries,
        unsigned int auiHash,
        const typename Traits::key_type& arKey,
        Functor& arFunctor);

    template <class Functor>
    bool SetAt(
        typename Traits::entry_type* apEntries,
        unsigned int auiHash,
        const typename Traits::key_type& arKey,
        const typename Traits::mapped_type& arValue,
        Functor& arFunctor);

    unsigned char pad_00[0x20];
};

// src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool RemoveAt(const typename Traits::key_type& arKey) {
        unsigned int uiHash = Traits::hash_policy::Hash(arKey);
        typename Kernel::AlwaysMatchFunctor kFunctor;
        return this->ConditionalRemoveAt(kAllocator.pEntries, uiHash, arKey, kFunctor);
    }

    bool SetAt(const typename Traits::key_type& arKey, const typename Traits::mapped_type& arValue) {
        unsigned int uiHash = Traits::hash_policy::Hash(arKey);
        typename Kernel::NoOpPreviousValueFunctor kFunctor;
        while (!Kernel::SetAt(kAllocator.pEntries, uiHash, arKey, arValue, kFunctor)) {
            Rehash();
        }
        return true;
    }

private:
    void Rehash();

    typename Traits::allocator_type kAllocator;
};

// src: PC_PDB_2019
class BSFaceGenModelMap {
public:
    class Entry : public NiRefObject {
    public:
        static void* operator new(size_t auiSize) {
            return MemoryManager::Instance().Allocate(auiSize, 0, false);
        }

        Entry(BSFaceGenModel* apModel, uint64_t auiTime)
            : spModel(apModel)
            , uiTime(auiTime)
        {
        }

        virtual ~Entry();

        NiPointer<BSFaceGenModel> spModel;
        uint64_t uiTime;
    };

    typedef BSTScatterTableTraits<
        BSFixedString,
        NiPointer<Entry>,
        BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<BSFixedString>,
        BSTScatterTableHeapAllocator<
            BSTScatterTableEntry<BSFixedString, NiPointer<Entry>, BSTScatterTableDefaultKVStorage>
        >,
        8
    > MapTraits;

    void SetAt(const char* apName, BSFaceGenModel* apModel);

    unsigned char pad_00[8];
    BSTScatterTableBase<MapTraits> kMap;
    BSReadWriteLock kLock;
};

// src: PC_PDB_2019 (0x14067ff10)
void BSFaceGenModelMap::SetAt(const char* apName, BSFaceGenModel* apModel)
{
    if (apName && *apName) {
        BSFixedString kName(apName);
        if (!apModel) {
            BSAutoWriteLock kLockGuard(kLock);
            kMap.RemoveAt(kName);
        } else {
            Entry* pEntry = new Entry(apModel, GetTickCount64());
            NiPointer<Entry> spEntry;
            spEntry.m_pObject = pEntry;
            if (pEntry) {
                pEntry->IncRefCount();
            }
            {
                BSAutoWriteLock kLockGuard(kLock);
                kMap.SetAt(kName, spEntry);
            }
            if (pEntry) {
                pEntry->DecRefCount();
            }
        }
    }
}
}   // namespace ns_BSFaceGenModelMap_SetAt_char
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x140680260  shared/facegen/BSFaceGenModelMap.cpp:112
namespace ns_BSFaceGenModelMap_GetAt_BSTSmartPointer {
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    bool operator==(const BSFixedString& rhs) const { return pString == rhs.pString; }

    const char* pString;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}


class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};


struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& rhs);

    T* pObject;
};


class BSFaceGenModel : public NiRefObject
{
public:
    BSTSmartPointer<BSFaceGenModelMeshData> spMeshData;
};

template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
class BSTScatterTable
{
public:
    typedef BSTScatterTableEntry<Key, Value> entry_type;

    __forceinline entry_type* FindImpl(const Key& kKey, unsigned int uiHash) const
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

    __forceinline bool GetValue(const Key& kKey, Value& rValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pString, 0);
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

class BSFaceGenModelMap
{
public:
    // a map entry: the model, kept alive while it is handed out
    class Entry : public NiRefObject
    {
    public:
        NiPointer<BSFaceGenModel> spModel;
    };

    virtual ~BSFaceGenModelMap();

    bool GetAt(const char* apName, NiPointer<BSFaceGenModel>& rspModel, BSTSmartPointer<BSFaceGenModelMeshData>& rspMeshData) const;
    __forceinline bool GetEntry(const BSFixedString& kName, NiPointer<Entry>& rspEntry) const
    {
        BSAutoReadLock kLocker(&kLock);
        return kMap.GetValue(kName, rspEntry);
    }

    BSTScatterTable<BSFixedString, NiPointer<Entry> > kMap;
    mutable BSReadWriteLock kLock;
};

// src: PC_PDB_2019 0x140680260
bool BSFaceGenModelMap::GetAt(const char* apcKey, NiPointer<BSFaceGenModel>& aspModel, BSTSmartPointer<BSFaceGenModelMeshData>& aspModelMeshData) const
{
    bool bResult = false;
    if (apcKey && *apcKey)
    {
        NiPointer<Entry> spEntry;
        bool bFound = GetEntry(BSFixedString(apcKey), spEntry);
        if (bFound)
        {
            aspModel = spEntry->spModel;
            aspModelMeshData = aspModel->spMeshData;
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSFaceGenModelMap_GetAt_BSTSmartPointer

// @f4 0x1406803d0  shared/facegen/BSFaceGenModelMap.cpp:131
namespace ns_BSFaceGenModelMap_RemoveAllUnusedModels {
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *);
class BSWriteLockGuard {
  BSReadWriteLock *lock;

public:
  BSWriteLockGuard(BSReadWriteLock &l) : lock(&l) { BSReadWriteLock_LockForWrite(lock); }
  ~BSWriteLockGuard() {
    if (lock)
      lock->UnlockWrite();
  }
};

class BSFixedString {
public:
  const char *data;
  ~BSFixedString();
};
extern BSFixedString &BSFixedString_operator_assign(BSFixedString *self,
                                    const BSFixedString &aRhs);
extern void BSCRC32_GenerateCRC_uint64(unsigned &aiCRC, unsigned __int64 auiData,
                          unsigned aInitialValue);

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long references;
  void AddRef() { _InterlockedIncrement(&references); }
  void Release() {
    unsigned count = _InterlockedDecrement(&references);
    if (!count)
      DeleteThis();
  }
};
template <class T> class NiPointer {
  T *ptr;

public:
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    T *old = ptr;
    if (old)
      old->Release();
  }
  T *get() const { return ptr; }
  void set(T *next) {
    if (ptr != next) {
      T *old = ptr;
      ptr = next;
      if (next)
        next->AddRef();
      if (old)
        old->Release();
    }
  }
  NiPointer &operator=(const NiPointer &other) {
    T *old = ptr;
    T *next = other.ptr;
    if (old != next) {
      if (next)
        next->AddRef();
      ptr = next;
      if (old)
        old->Release();
    }
    return *this;
  }
};
struct BSTDefaultScatterTable;
template <class K, class V, class Policy> class BSTHashMap {
public:
  struct Entry {
    K key;
    V value;
    Entry *next;
    // A null link marks the bucket free before its reference is released.
    void clear() {
      auto *old = value.get();
      next = 0;
      if (old)
        value.~V();
      key.~K();
    }
  };
  unsigned __int64 allocator;
  unsigned bucketState, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocation;
  Entry *entries;

  static bool isEmpty(Entry *e, Entry *end) { return e < end && e->next == 0; }
  struct Iterator {
    Entry *current, *limit;
    ~Iterator() {}
    bool operator!=(const Iterator &other) const {
      return current != other.current;
    }
    void skip() {
      while (isEmpty(current, limit))
        ++current;
    }
  };
  Iterator end() const {
    Entry *last = entries ? entries + capacity : 0;
    Iterator it = {last, last};
    return it;
  }
  Iterator begin() const {
    Iterator it = {0, 0};
    if (entries) {
      it.current = entries;
      it.limit = entries + capacity;
      it.skip();
    }
    return it;
  }
};

class BSFaceGenModelMap {
  class Entry : public NiRefObject {
  public:
    NiRefObject *model;
  };
  typedef BSTHashMap<BSFixedString, NiPointer<Entry>, BSTDefaultScatterTable>
      ModelTable;
  ModelTable Map;
  BSReadWriteLock Lock;
  bool bHasFaceGenData;

public:
  void RemoveAllUnusedModels();
};

// src: PC_PDB_2019 0x1406803d0
void BSFaceGenModelMap::RemoveAllUnusedModels() {
  NiPointer<Entry> model;
  BSWriteLockGuard guard(Lock);
  ModelTable::Iterator first = Map.begin();
  ModelTable::Iterator iter = {first.current, first.limit};
  while (iter != Map.end()) {
    if (iter.current)
      model.set(iter.current->value.get());
    if (model.get()->model->references == 1) {
      typedef ModelTable::Entry Bucket;
      Bucket *const &slot = iter.current;
      Bucket *next = slot;
      if (slot) {
        Bucket *vacated = slot->next;
        if (vacated) {
          if (vacated == Map.sentinel) {
            unsigned hash;
            BSCRC32_GenerateCRC_uint64(
                hash, reinterpret_cast<unsigned __int64>(slot->key.data), 0);
            Bucket *previous = Map.entries + (hash & (Map.capacity - 1));
            if (previous != slot) {
              while (previous->next != slot)
                previous = previous->next;
              previous->next = Map.sentinel;
            }
            vacated = slot;
            ++next;
          } else {
            BSFixedString_operator_assign(&slot->key, vacated->key);
            slot->value = vacated->value;
            slot->next = vacated->next;
            if (vacated < slot)
              ++next;
          }
          vacated->clear();
          ++Map.freeCount;
        }
        while (ModelTable::isEmpty(next, iter.limit))
          ++next;
      }
      iter.current = next;
    } else {
      do {
        ++iter.current;
      } while (ModelTable::isEmpty(iter.current, iter.limit));
    }
  }
}
}   // namespace ns_BSFaceGenModelMap_RemoveAllUnusedModels

// @f4 0x1406806a0  shared/facegen/BSFaceGenModelMap.cpp:155
namespace ns_BSFaceGenModelMap_UnloadAllMeshData {
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *);
class BSWriteLockGuard {
  BSReadWriteLock *lock;

public:
  BSWriteLockGuard(BSReadWriteLock &l) : lock(&l) { BSReadWriteLock_LockForWrite(lock); }
  ~BSWriteLockGuard() {
    if (lock)
      lock->UnlockWrite();
  }
};

class BSFixedString {
public:
  const char *data;
  ~BSFixedString();
};
extern BSFixedString &BSFixedString_operator_assign(BSFixedString *self,
                                    const BSFixedString &aRhs);
extern void BSCRC32_GenerateCRC_uint64(unsigned &aiCRC, unsigned __int64 auiData,
                          unsigned aInitialValue);

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long references;
  void AddRef() { _InterlockedIncrement(&references); }
  void Release() {
    unsigned count = _InterlockedDecrement(&references);
    if (!count)
      DeleteThis();
  }
};
template <class T> class NiPointer {
  T *ptr;

public:
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    T *old = ptr;
    if (old)
      old->Release();
  }
  T *get() const { return ptr; }
  void set(T *next) {
    if (ptr != next) {
      T *old = ptr;
      ptr = next;
      if (next)
        next->AddRef();
      if (old)
        old->Release();
    }
  }
  NiPointer &operator=(const NiPointer &other) {
    T *old = ptr;
    T *next = other.ptr;
    if (old != next) {
      if (next)
        next->AddRef();
      ptr = next;
      if (old)
        old->Release();
    }
    return *this;
  }
};
struct BSTDefaultScatterTable;
template <class K, class V, class Policy> class BSTHashMap {
public:
  struct Entry {
    K key;
    V value;
    Entry *next;
    // A null link marks the bucket free before its reference is released.
    void clear() {
      auto *old = value.get();
      next = 0;
      if (old)
        value.~V();
      key.~K();
    }
  };
  unsigned __int64 allocator;
  unsigned bucketState, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocation;
  Entry *entries;

  static bool isEmpty(Entry *e, Entry *end) { return e < end && e->next == 0; }
  struct Iterator {
    Entry *current, *limit;
    ~Iterator() {}
    bool operator!=(const Iterator &other) const {
      return current != other.current;
    }
    void skip() {
      while (isEmpty(current, limit))
        ++current;
    }
  };
  Iterator end() const {
    Entry *last = entries ? entries + capacity : 0;
    Iterator it = {last, last};
    return it;
  }
  Iterator begin() const {
    Iterator it = {0, 0};
    if (entries) {
      it.current = entries;
      it.limit = entries + capacity;
      it.skip();
    }
    return it;
  }
};

class BSFaceGenModel : public NiRefObject {
public:
};
extern void BSFaceGenModel_UnloadMeshData(BSFaceGenModel *self);

class BSFaceGenModelMap {
  class Entry : public NiRefObject {
  public:
    BSFaceGenModel *model;
  };
  typedef BSTHashMap<BSFixedString, NiPointer<Entry>, BSTDefaultScatterTable>
      ModelTable;
  ModelTable Map;
  BSReadWriteLock Lock;
  bool bHasFaceGenData;

public:
  void UnloadAllMeshData();
};

// src: PC_PDB_2019 0x1406806a0
void BSFaceGenModelMap::UnloadAllMeshData() {
  NiPointer<Entry> model;
  BSWriteLockGuard guard(Lock);
  ModelTable::Iterator first = Map.begin();
  ModelTable::Iterator iter = {first.current, first.limit};
  while (iter != Map.end()) {
    if (iter.current)
      model.set(iter.current->value.get());
    if (model.get() && model.get()->model && (unsigned)model.get()->model->references > 1) {
      BSFaceGenModel_UnloadMeshData(model.get()->model);
      do {
        ++iter.current;
      } while (ModelTable::isEmpty(iter.current, iter.limit));
    } else {
      typedef ModelTable::Entry Bucket;
      Bucket *const &slot = iter.current;
      Bucket *next = slot;
      if (slot) {
        Bucket *vacated = slot->next;
        if (vacated) {
          if (vacated == Map.sentinel) {
            unsigned hash;
            BSCRC32_GenerateCRC_uint64(
                hash, reinterpret_cast<unsigned __int64>(slot->key.data), 0);
            Bucket *previous = Map.entries + (hash & (Map.capacity - 1));
            if (previous != slot) {
              while (previous->next != slot)
                previous = previous->next;
              previous->next = Map.sentinel;
            }
            vacated = slot;
            ++next;
          } else {
            BSFixedString_operator_assign(&slot->key, vacated->key);
            slot->value = vacated->value;
            slot->next = vacated->next;
            if (vacated < slot)
              ++next;
          }
          vacated->clear();
          ++Map.freeCount;
        }
        while (ModelTable::isEmpty(next, iter.limit))
          ++next;
      }
      iter.current = next;
    }
  }
}
}   // namespace ns_BSFaceGenModelMap_UnloadAllMeshData

// @f4 0x140680920  shared/facegen/BSFaceGenModelMap.cpp:41
namespace ns_BSFaceGenModelMap_GetAt_BSFixedString {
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


struct HashTable
{
    // size 0x28 (lock follows in Owner)
    bool Get(HashEntry* entries, uint32_t hash, const uint64_t* key, RefPtr& out);

    char pad00[0x20];
    HashEntry* entries;             // 0x20
};

struct BSFaceGenModelMap
{
    bool BSFaceGenModelMap_GetAt(const uint64_t* key, RefPtr& out);

    char pad00[8];
    HashTable table;                // 0x08
    BSReadWriteLock Lock; // 0x30
};

bool BSFaceGenModelMap::BSFaceGenModelMap_GetAt(const uint64_t* arKey, RefPtr& arValue)
{
    BSAutoWriteLock guard(&Lock);
    HashTable* t = &table;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *arKey, 0);
    return t->Get(t->entries, hash, arKey, arValue);
}
}   // namespace ns_BSFaceGenModelMap_GetAt_BSFixedString

// @f4 0x1406809b0  shared/facegen/BSFaceGenModelMap.cpp:50
namespace ns_BSFaceGenModelMap_SetAt_BSFixedString {
void BSReadWriteLock_LockForWrite(void* lock);
void BSReadWriteLock_UnlockWrite(void* lock);
bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_NiPointer_BSFaceGenModelMap_2(void* object, void* key, void* value);

struct ScopedWriteLock {
    ScopedWriteLock(void* lock) : held(lock)
    {
        BSReadWriteLock_LockForWrite(lock);
    }

    ~ScopedWriteLock()
    {
        if (held != 0)
            BSReadWriteLock_UnlockWrite(held);
    }

    void* held;
};

struct BSFaceGenModelMap {
    uint8_t unk00[0x8];
    uint8_t table[0x28];
    uint8_t lock[0x8];
    bool SetAt(void* key, void* value);
};

bool BSFaceGenModelMap::SetAt(void* arKey, void* arValue)
{
    ScopedWriteLock scope(lock);
    return BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_NiPointer_BSFaceGenModelMap_2(table, arKey, arValue);
}
}   // namespace ns_BSFaceGenModelMap_SetAt_BSFixedString

// @f4 0x140680c10  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSFaceGenModelMap {
extern void BSFixedString_dtor(void* str);

struct BSFixedString {
    uint64_t pData;
    __forceinline ~BSFixedString() {
        BSFixedString_dtor(this);
    }
};
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr {
    NiRefObject* ptr;

    __forceinline ~NiPtr() {
        NiRefObject* p = ptr;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->refCount, -1) - 1;
            if (c == 0) {
                p->DeleteThis();
            }
        }
    }

};

struct ScatterEntry {
    BSFixedString key;
    NiPtr value;
    ScatterEntry* next;

    __forceinline ~ScatterEntry() {
        next = 0;
    }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const BSFixedString* key, AlwaysMatch* pred);
};

// src: PC_PDB_2019 0x140680c10
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const BSFixedString* arKey, AlwaysMatch* arFunctor) {
    bool removed = false;
    if (apTable) {
        ScatterEntry* cur = &apTable[auiHashValue & (capacity - 1)];
        if (cur->next) {
            ScatterEntry* prev = 0;
            do {
                if (cur->key.pData == arKey->pData) {
                    ScatterEntry* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry();
                    } else {
                        cur->~ScatterEntry();
                        memcpy_s(cur, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSFaceGenModelMap

// @f4 0x140680de0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSFaceGenModelMap {
// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}




namespace BSFaceGenModelMap {
// src: PC_PDB_2019
class Entry : public NiRefObject {
};
}

// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator {
    void Deallocate(Entry* block) { MemoryManager::Instance().Deallocate(block, false); }

    uint64_t unk00;
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t ChunkSize>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
};

// src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

private:
    template <class Functor>
    void KillTable(Functor& functor, bool freeEntries);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    entry_type* sentinel;
    typename Traits::allocator_type allocator;
    entry_type* entries;
};

// Hands every used entry to the functor, destroys it and optionally frees the entry block.
// src: PC_PDB_2019 0x140680de0
template <class Traits>
template <class Functor>
void BSTScatterTableBase<Traits>::KillTable(Functor& aFunctor, bool abFreeMemory)
{
    if (entries) {
        entry_type* entry = entries;
        uint32_t count = capacity;
        while (count) {
            --count;
            if (entry->next) {
                aFunctor(entry->key, entry->value);
                entry->next = 0;
                entry->~entry_type();
            }
            ++entry;
        }
        if (abFreeMemory) {
            allocator.Deallocate(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    lastFree = capacity;
}

typedef BSTScatterTableEntry<BSFixedString, NiPointer<BSFaceGenModelMap::Entry>, BSTScatterTableDefaultKVStorage> TableEntry;
typedef BSTScatterTableTraits<BSFixedString, NiPointer<BSFaceGenModelMap::Entry>, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<TableEntry>, 8> TableTraits;

template void BSTScatterTableBase<TableTraits>::KillTable(
    void (&functor)(BSFixedString const&, NiPointer<BSFaceGenModelMap::Entry> const&), bool freeEntries);
}   // namespace ns_BSTScatterTableBase_KillTable_BSFaceGenModelMap
